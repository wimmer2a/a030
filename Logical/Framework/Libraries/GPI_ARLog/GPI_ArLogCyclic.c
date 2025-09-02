/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_ArLogCyclic
 * File: GPI_ArLogCyclic.c
 * Author: GPI
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_ARLog.h"
#include "GPI_ArLogIntern.h"

/********************************************************************
 * Funktion: GPI_ArLogCyclic()
 * Beschreibung:
 *
 ********************************************************************/
void GPI_ArLogCyclic(struct GPI_ArLogCyclic* inst)
{
	DINT					Status = 65535;
	GPI_ARLOG_HEADER_typ		*pHeader;
	GPI_ARLOG_TASK_CLASS_typ	*pTaskClass;
	USINT					i;
	UDINT					*pEntryTime;
	UDINT					*pEntryLen;
	UDINT					*pLogLevel;
	UINT					*pErrorNumber;
		
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( inst->Ident == 0 )
	{
		inst->status = errGPI_ARLOG_IDENT_INVALID;
		return;
	}	

	/* Header holen */
	pHeader = (GPI_ARLOG_HEADER_typ*)inst->Ident;


	/* Kontrolle, ein neuer Eintrag fuer den Logger vorhanden ist */
	for( i = 0 ;i < NUM_TASK_CLASSES; i++ )
	{
		pTaskClass = &pHeader->TaskClass[i];
	
		/* sind wir am Ende vom Buffer? */
		if( pTaskClass->AdrLastWriteEntry == pTaskClass->AdrLastEntryForRestart )
		{
			pTaskClass->AdrLastWriteEntry = pTaskClass->BufferStartAdr;
			/* Merker zuruecksetzen */
			pTaskClass->AdrLastEntryForRestart = 0;
		}		
	
		/* ist eine neuer Eintrag vorhanden */
		if( pTaskClass->AdrLastWriteEntry != pTaskClass->AdrNewEntry)		
		{
			/* es sind neue Eintraege vorhanden */
			pEntryTime = (UDINT*)(pTaskClass->AdrLastWriteEntry + 8);
		
			if( pEntryTime == 0 )
			{
				inst->status = errGPI_ARLOG_PARAM_INVALID;
				return;
			}
		
			/* welcher Eintrag ist der ï¿½lteste? */
			if( pHeader->Time > *pEntryTime  )
			{
				/* aeltesten Eintrag merken */
				pHeader->Time = *pEntryTime;
				pHeader->WriteTaskClass = i;
				/* Merker setzen, das ein neuer Eintrag fï¿½r den Logger vorhanden ist */
				pHeader->bWriteLoggerEntry = 1;
			}
		}
		else
		{
			/* keine neuer Eintrag */
		}
	}

	/*******************************************************
		Daten im Speicher:
		- (4Byte) Laenge des Eintrags [Byte]
		- (4Byte) Loglevel
		- (4Byte) Zeit
		- (2Byte) Error Nummer
		- (?Byte) Eintragstext 
	********************************************************/
	if( pHeader->bWriteLoggerEntry == 1 )
	{	
		/* Pointer auf den richtigen Bereich legen */
		pTaskClass = &pHeader->TaskClass[ pHeader->WriteTaskClass ];

		/* Loglevel */	
		pLogLevel = (UDINT*)(pTaskClass->AdrLastWriteEntry + 4);
		/* Zeit */	
		//pTime = (DATE_AND_TIME*)(pTaskClass->AdrLastWriteEntry + 8);
		/* ErrorNummer */
		pErrorNumber = (UINT*)(pTaskClass->AdrLastWriteEntry + 12);
		/* pEnteredBy*/
		//pEnteredBy = (STRING*)(pTaskClass->AdrLastWriteEntry + 14  );	
		/* Text	*/
		//pText = (STRING*)(pTaskClass->AdrLastWriteEntry + 14 + sizeof(pHeader->ArEventLogWrite_0.ObjectID) );
	
		/* */
		pHeader->ArEventLogWrite_0.Execute = 1;
		pHeader->ArEventLogWrite_0.Ident = pHeader->LogIdent;
		pHeader->ArEventLogWrite_0.EventID = ArEventLogMakeEventID(*pLogLevel, 0, *pErrorNumber);
		pHeader->ArEventLogWrite_0.OriginRecordID = 0;
		if( brsstrlen(pTaskClass->AdrLastWriteEntry + 14  ) != 0 )
			brsstrcpy( (UDINT)&pHeader->ArEventLogWrite_0.ObjectID, (UDINT)(pTaskClass->AdrLastWriteEntry + 14) );
		else
			brsstrcpy( (UDINT)&pHeader->ArEventLogWrite_0.ObjectID, (UDINT)"");
		pHeader->ArEventLogWrite_0.AddDataSize = brsstrlen( (pTaskClass->AdrLastWriteEntry + 14 + sizeof(pHeader->ArEventLogWrite_0.ObjectID)) );
		pHeader->ArEventLogWrite_0.AddDataFormat = 1;
		pHeader->ArEventLogWrite_0.AddData = (pTaskClass->AdrLastWriteEntry + 14 + sizeof(pHeader->ArEventLogWrite_0.ObjectID));
		pHeader->ArEventLogWrite_0.TimeStamp = 0;
		ArEventLogWrite(&pHeader->ArEventLogWrite_0);
		
		if( (pHeader->ArEventLogWrite_0.Done == 1) && (pHeader->ArEventLogWrite_0.Error == 0) )
		{
		
			pTaskClass = &pHeader->TaskClass[ pHeader->WriteTaskClass ];
			/* Adressen aktualisieren */
			pEntryLen = (UDINT*)pTaskClass->AdrLastWriteEntry;
			pTaskClass->AdrLastWriteEntry += *pEntryLen;
	
			/* Zeit zuruecksetzen */
			pHeader->Time = 0xFFFFFFFF;	
			/* Merker zuruecksetzen */
			pHeader->bWriteLoggerEntry = 0;
		}
		
		Status = pHeader->ArEventLogWrite_0.EventID;	
		
		/* FUB zurücksetzen */
		pHeader->ArEventLogWrite_0.Execute = 0;
		ArEventLogWrite(&pHeader->ArEventLogWrite_0);

		
		
	}

	/* Status zurueckgeben */
	inst->status = Status;	
}
