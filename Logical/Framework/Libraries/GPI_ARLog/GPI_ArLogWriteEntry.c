/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: TestLog
 * File: GPI_ArLogWriteEntry.c
 * Author: GPI
 * Created: August 07, 2016
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_ArLog.h"
#include "GPI_ArLogIntern.h"
#include "brsystem.h"

/********************************************************************
 * Funktion: GPI_ArLogWriteEntry()
 * Beschreibung:
 * 	Es wird ein Logbucheintrag erzeugt.
 ********************************************************************/
UINT GPI_ArLogWriteEntry(UDINT Ident, UDINT LogLevel, UINT ErrorNo, UDINT pText, DATE_AND_TIME DateTime)
{

	return GPI_ArLogWriteEntryEx( Ident, LogLevel, ErrorNo, (UDINT)"", pText, DateTime);

}

UINT GPI_ArLogWriteEntryEx(UDINT Ident, UDINT LogLevel, UINT ErrorNo, UDINT pEnteredBy, UDINT pText, DATE_AND_TIME DateTime)
{

	UINT						Status = 0;
	GPI_ARLOG_HEADER_typ		*pHeader;
	GPI_ARLOG_TASK_CLASS_typ	*pTaskClass;
	UDINT						*pLogLevel;
	DATE_AND_TIME				*pDateTime;
	UDINT						*pEntryLen;
	UINT						*pErrorNo;
	UDINT						FreeMem = 0;
	UDINT						NeededMem = 0;
	USINT						*pZeroTermination;
	RTInfo_typ					RTInfo_0;

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( pText == 0 )
	{
		return errGPI_ARLOG_TEXT_INVALID;	
	}
	
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return errGPI_ARLOG_IDENT_INVALID;	
	}	

	/* Loglevel ueberpruefen */
	if( (LogLevel != arEVENTLOG_SEVERITY_SUCCESS ) &&
		(LogLevel != arEVENTLOG_SEVERITY_INFO ) &&
		(LogLevel != arEVENTLOG_SEVERITY_WARNING ) &&
		(LogLevel != arEVENTLOG_SEVERITY_ERROR ) )
	{
		return	errGPI_ARLOG_LOGLEVEL_INVALID;	
	}
	
	brsmemset( (UDINT)&RTInfo_0, 0, sizeof(RTInfo_0) );
	
	RTInfo_0.enable = 1;
	RTInfo(&RTInfo_0);
	
	/* Header holen */
	pHeader = (GPI_ARLOG_HEADER_typ*)Ident;
	
	/* Taskklassenbuffer holen */
	pTaskClass = &pHeader->TaskClass[ RTInfo_0.task_class-1 ];

	/*******************************************************
		Daten im Speicher:
		- (4Byte)  Laenge des Eintrags [Byte]
		- (4Byte)  Eintragstyp
		- (4Byte)  Zeit
		- (2Byte)  ErrorNummer
		- (20Byte) Enterded by ...		
		- (?Byte)  Eintragstext 
	********************************************************/
	
	if( brsstrlen( (UDINT)pEnteredBy) >= sizeof(pHeader->ArEventLogWrite_0.ObjectID) )
		return errGPI_ARLOG_ENTERED_BY_TO_LONG;
	
	/* Benoetigter Speicher */
	NeededMem = sizeof(NeededMem) + sizeof(LogLevel) + sizeof(ErrorNo) + sizeof(pDateTime) + sizeof(pHeader->ArEventLogWrite_0.ObjectID) + brsstrlen( (UDINT)pText) + 2;	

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
			pLogLevel = (UDINT*)pTaskClass->AdrNewEntry;
			*pLogLevel = LogLevel;
			pTaskClass->AdrNewEntry += sizeof(UDINT);
			pDateTime = (DATE_AND_TIME*)pTaskClass->AdrNewEntry;
			*pDateTime = DateTime;
			pTaskClass->AdrNewEntry += sizeof(DATE_AND_TIME);
			pErrorNo = (UINT*)pTaskClass->AdrNewEntry;
			*pErrorNo = ErrorNo;
			pTaskClass->AdrNewEntry += sizeof(UINT);

			brsstrcpy( (UDINT)pTaskClass->AdrNewEntry, (UDINT)pEnteredBy );
			pTaskClass->AdrNewEntry += brsstrlen( (UDINT)pEnteredBy );
			pTaskClass->AdrNewEntry++;
			/* String -Nullterminierung */
			pZeroTermination = (USINT*)pTaskClass->AdrNewEntry;
			*pZeroTermination = 0;
			pTaskClass->AdrNewEntry += sizeof(pHeader->ArEventLogWrite_0.ObjectID)- brsstrlen( (UDINT)pEnteredBy ) - 1;	
				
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
			pLogLevel = (UDINT*)pTaskClass->AdrNewEntry;
			*pLogLevel = LogLevel;
			pTaskClass->AdrNewEntry += sizeof(UDINT);
			pDateTime = (DATE_AND_TIME*)pTaskClass->AdrNewEntry;
			*pDateTime = DateTime;
			pTaskClass->AdrNewEntry += sizeof(DATE_AND_TIME);
			pErrorNo = (UINT*)pTaskClass->AdrNewEntry;
			*pErrorNo = ErrorNo;
			pTaskClass->AdrNewEntry += sizeof(UINT);
			
			brsstrcpy( (UDINT)pTaskClass->AdrNewEntry, (UDINT)pEnteredBy );
			pTaskClass->AdrNewEntry += brsstrlen( (UDINT)pEnteredBy );
			pTaskClass->AdrNewEntry++;
			/* String -Nullterminierung */
			pZeroTermination = (USINT*)pTaskClass->AdrNewEntry;
			*pZeroTermination = 0;
			pTaskClass->AdrNewEntry += sizeof(pHeader->ArEventLogWrite_0.ObjectID)- brsstrlen( (UDINT)pEnteredBy ) - 1;				
			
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
			Status = errGPI_ARLOG_BUFFER_FULL;	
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
			pLogLevel = (UDINT*)pTaskClass->AdrNewEntry;
			*pLogLevel = LogLevel;
			pTaskClass->AdrNewEntry += sizeof(UDINT);
			pDateTime = (DATE_AND_TIME*)pTaskClass->AdrNewEntry;
			*pDateTime = DateTime;
			pTaskClass->AdrNewEntry += sizeof(DATE_AND_TIME);
			pErrorNo = (UINT*)pTaskClass->AdrNewEntry;
			*pErrorNo = ErrorNo;
			pTaskClass->AdrNewEntry += sizeof(UINT);
			
			brsstrcpy( (UDINT)pTaskClass->AdrNewEntry, (UDINT)pEnteredBy );
			pTaskClass->AdrNewEntry += brsstrlen( (UDINT)pEnteredBy );
			pTaskClass->AdrNewEntry++;
			/* String -Nullterminierung */
			pZeroTermination = (USINT*)pTaskClass->AdrNewEntry;
			*pZeroTermination = 0;
			pTaskClass->AdrNewEntry += sizeof(pHeader->ArEventLogWrite_0.ObjectID)- brsstrlen( (UDINT)pEnteredBy ) - 1;	
			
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
			Status = errGPI_ARLOG_BUFFER_FULL;	
		}
	}
	return Status;
}
