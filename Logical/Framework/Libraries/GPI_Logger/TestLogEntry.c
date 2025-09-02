/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestLogEntry.c
 * Author: user
 * Created: March 07, 2012
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_Logger.h"
#include "Log_intern.h"
#include "sys_lib.h"

/********************************************************************
 * Funktion: TestLogEntry()
 * Beschreibung:
 * 	Es wird ein Logbucheintrag erzeugt.
 ********************************************************************/
UINT TestLogEntry(UDINT Ident, USINT EntryType, UDINT pText, DATE_AND_TIME DateTime, USINT TaskClass)
{

	UINT				Status = ERR_LOG_NO_ERROR;
	LOG_HEADER_typ		*pHeader;
	LOG_TASK_CLASS_typ	*pTaskClass;
	USINT				*pEntryType;
	DATE_AND_TIME		*pDateTime;
	UDINT				*pEntryLen;
	UDINT				FreeMem = 0;
	UDINT				NeededMem = 0;
	USINT				*pZeroTermination;

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( pText == 0 )
	{
		return ERR_LOG_NULL_PTR;	
	}
	
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_NULL_PTR;	
	}	
	
	/* Taskklasse ueberpruefen */
	if( TaskClass > (NUM_TASK_CLASSES - 1) )
	{
		return	ERR_LOG_INVALID_TASKCLASS;
	}

	/* Eintragstyp ueberpruefen */
	if( (EntryType != LOG_TYPE_LOG_ENTRY) && 
		(EntryType != LOG_TYPE_TESTCASE_START) && 
		(EntryType != LOG_TYPE_TESTCASE_END) && 
		(EntryType != LOG_TYPE_TEST_END) && 
		(EntryType != LOG_TYPE_ERROR_ENTRY) &&
		(EntryType != LOG_TYPE_CLOSE) &&
		(EntryType != LOG_TYPE_REBOOT_INFO) )
	{
		return	ERR_LOG_INVALID_ENTRY_TYPE;	
	}
	

	/* Header holen */
	pHeader = (LOG_HEADER_typ*)Ident;

	if(pHeader->FileIdent == 0 )
		ERRxwarning( 50000, EntryType, (char*)pText);			// Ersetzen, FUB fällt mit AS6.0 weg

		
	if( (EntryType == LOG_TYPE_TESTCASE_START) || (EntryType == LOG_TYPE_LOG_ENTRY) || (EntryType == LOG_TYPE_ERROR_ENTRY) )
		pHeader->bTestcaseIsOpen = 1;		
	else if( EntryType == LOG_TYPE_TESTCASE_END)
		pHeader->bTestcaseIsOpen = 0;		

	
	/* Taskklassenbuffer holen */
	pTaskClass = &pHeader->TaskClass[ TaskClass ];

	/*******************************************************s
		Daten im Speicher:
		- (4Byte) Laenge des Eintrags [Byte]
		- (1Byte) Eintragstyp
		- (4Byte) Zeit
		- (?Byte) Eintragstext 
	********************************************************/
	
	/* Benoetigter Speicher */
	NeededMem = sizeof(NeededMem) + sizeof(EntryType) + sizeof(pDateTime) + brsstrlen( (UDINT)pText) + 2;	

	/* wieviel Speicher ist im Buffer noch frei? (Ringbuffer) */
	if( pTaskClass->AdrNewEntry >= pTaskClass->AdrLastWriteEntry )
	{
		/* Daten haben am Ende des Buffers noch Platz*/	
		if( (pTaskClass->BufferEndAdr - pTaskClass->AdrNewEntry) > NeededMem )
		{
			/* Daten haben noch komplett in einer Reihe platz */
			pEntryLen = (UDINT*)pTaskClass->AdrNewEntry;
			*pEntryLen = NeededMem;
			pTaskClass->AdrNewEntry += sizeof(UDINT);			
			pEntryType = (USINT*)pTaskClass->AdrNewEntry;
			*pEntryType = EntryType;
			pTaskClass->AdrNewEntry++;
			pDateTime = (DATE_AND_TIME*)pTaskClass->AdrNewEntry;
			*pDateTime = DateTime;
			pTaskClass->AdrNewEntry += sizeof(DATE_AND_TIME);
			brsstrcpy( (UDINT)pTaskClass->AdrNewEntry, (UDINT)pText );
			pTaskClass->AdrNewEntry += brsstrlen( (UDINT)pText );
			pTaskClass->AdrNewEntry++;
			/* String -Nullterminierung */
			pZeroTermination = (USINT*)pTaskClass->AdrNewEntry;
			*pZeroTermination = 0;
			/* ein Byte weiter fuer naechsten Eintrag */
			pTaskClass->AdrNewEntry++;
		}
		/* Daten haben am Anfang des Buffers noch Platz*/
		else if( (pTaskClass->AdrLastWriteEntry - pTaskClass->BufferStartAdr) > NeededMem )
		{

			/* letzten Eintrag im Buffer merken */
			pTaskClass->AdrLastEntryForRestart = pTaskClass->AdrNewEntry;
			/* am Anfang vom Buffer beginnen */
			pTaskClass->AdrNewEntry = pTaskClass->BufferStartAdr;
			/* Daten haben komplett in einer Reihe platz */
			pEntryLen = (UDINT*)pTaskClass->AdrNewEntry;
			*pEntryLen = NeededMem;
			pTaskClass->AdrNewEntry += sizeof(UDINT);
			pEntryType = (USINT*)pTaskClass->AdrNewEntry;
			*pEntryType = EntryType;
			pTaskClass->AdrNewEntry++;
			pDateTime = (DATE_AND_TIME*)pTaskClass->AdrNewEntry;
			*pDateTime = DateTime;
			pTaskClass->AdrNewEntry += sizeof(DATE_AND_TIME);
			brsstrcpy( (UDINT)pTaskClass->AdrNewEntry, (UDINT)pText );
			pTaskClass->AdrNewEntry += brsstrlen( (UDINT)pText );
			pTaskClass->AdrNewEntry++;			
			/* String -Nullterminierung */
			pZeroTermination = (USINT*)pTaskClass->AdrNewEntry;
			*pZeroTermination = 0;
			/* ein Byte weiter fuer naechsten Eintrag */
			pTaskClass->AdrNewEntry++;			
		}
		else
		{	
			/* Fehlerzaehler erhoehen */
			pHeader->BufferFullErrorCnt++;
			/* Fehler zurueckliefern */
			Status = ERR_LOG_BUFFER_FULL;	
		}			  	
	}
	else if( pTaskClass->AdrNewEntry < pTaskClass->AdrLastWriteEntry )
	{
		FreeMem	= pTaskClass->AdrLastWriteEntry - pTaskClass->AdrNewEntry;
		/* ist noch genug Speicher frei */
		if( NeededMem < FreeMem )
		{	
			/* Daten haben noch komplett in einer Reihe platz */
			pEntryLen = (UDINT*)pTaskClass->AdrNewEntry;
			*pEntryLen = NeededMem;			
			pTaskClass->AdrNewEntry += sizeof(UDINT);
			pEntryType = (USINT*)pTaskClass->AdrNewEntry;
			*pEntryType = EntryType;
			pTaskClass->AdrNewEntry++;
			pDateTime = (DATE_AND_TIME*)pTaskClass->AdrNewEntry;
			*pDateTime = DateTime;
			pTaskClass->AdrNewEntry += sizeof(DATE_AND_TIME);
			brsstrcpy( (UDINT)pTaskClass->AdrNewEntry, (UDINT)pText );
			pTaskClass->AdrNewEntry += brsstrlen( (UDINT)pText );
			pTaskClass->AdrNewEntry++;			
			/* String -Nullterminierung */
			pZeroTermination = (USINT*)pTaskClass->AdrNewEntry;
			*pZeroTermination = 0;
			/* ein Byte weiter fuer naechsten Eintrag */
			pTaskClass->AdrNewEntry++;
		}
		else
		{	
			/* Fehlerzaehler erhoehen */
			pHeader->BufferFullErrorCnt++;
			/* Fehler zurueckliefern */			
			Status = ERR_LOG_BUFFER_FULL;	
		}
	}
	return Status;
}
