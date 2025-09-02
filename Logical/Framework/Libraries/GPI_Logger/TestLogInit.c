/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestLogInit.c
 * Author: user
 * Created: March 07, 2012
 *******************************************************************/

#include <bur/plctypes.h>
#include "Log_intern.h"
#include <fileio.h>
#include <sys_lib.h>
#include <AsTime.h>

/********************************************************************
 * Funktion: TestLogInit()
 * Beschreibung:
 * 	
 ********************************************************************/
UINT TestLogInitialisation( UDINT BufferSizePerTaskClass, UDINT pIdent)
{

	UINT				Status = ERR_LOG_NO_ERROR;
	USINT				i;
	UDINT				*pUdint;
	UDINT				MemAdr;
	UDINT				MemLen;
	LOG_HEADER_typ		*pHeader;
	LOG_TASK_CLASS_typ	*pTaskClass;
	

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( pIdent == 0 )
	{
		return ERR_LOG_NULL_PTR;	
	}
	
	/* Buffergroesse kontrollieren */
	if( BufferSizePerTaskClass == 0 )
	{
		return ERR_LOG_BUFFERSIZE;	
	}
	else
	{
		/* Speichergroesse berechnen */
		MemLen = sizeof(LOG_HEADER_typ) + 				/* Header fuer wichtige Infos */
				 BufferSizePerTaskClass * 8 +			/* Buffer fuer jede Taskklasse */
				 FILE_WRITE_BUFFER;						/* Buffer fuer den Fileeintrag */
		/* Bufferspeicher allokieren */
		Status = TMP_alloc( MemLen, (void**)&MemAdr);

		/* Status kontrollieren */
		if( Status == 0 )
		{
			/* reservierten Speicher loeschen */
			brsmemset( (UDINT)MemAdr, 0, MemLen);								
			/* Ident zurï¿½ckgeben */ 
			pUdint = (UDINT*)pIdent;
			*pUdint	= MemAdr;
			/* Header befuellen */
			pHeader = (LOG_HEADER_typ*)MemAdr;
			/* Zeit initialisieren */
			pHeader->Write.Time = 0xFFFFFFFF;
			/* Pointer auf die Taskklassen und mit Daten fuellen */
			pTaskClass = &pHeader->TaskClass[0];
			/* Startadresse vom Buffer eintragen */
			pTaskClass->BufferStartAdr = MemAdr + ( MemLen - BufferSizePerTaskClass * 8 - FILE_WRITE_BUFFER);
	
			for( i = 0 ;i < NUM_TASK_CLASSES; i++ )
			{
				/* Endadresse des Buffer eintragen */
				pTaskClass->BufferEndAdr = pTaskClass->BufferStartAdr + BufferSizePerTaskClass;
				/* Merkeradressen zum Fileschreiben merken */
				pTaskClass->AdrNewEntry = pTaskClass->BufferStartAdr;
				pTaskClass->AdrLastWriteEntry = pTaskClass->BufferStartAdr;
				/* Startadresse des nächsten Buffers eintragen */
				if( i < NUM_TASK_CLASSES - 1 )
				{	
					/* 1 Byte weiter als das Ende vom vorherigem Buffer */
					(pTaskClass + 1)->BufferStartAdr = pTaskClass->BufferEndAdr + 1;
					/* Pointer auf nächsten Buffer schieben */
					pTaskClass++;
				}	
			}
			/* Adresse des FileWriteBuffers holen */
			pHeader->Write.AdrFileWriteBuffer = pHeader->TaskClass[NUM_TASK_CLASSES - 1].BufferEndAdr + 1;			
		}
	}
	return Status;	
}

/********************************************************************
 * Funktion: IsBufferEmpty()
 * Beschreibung:
 *
 ********************************************************************/
UINT IsBufferEmpty( UDINT Ident )
{	
	UINT				Status = ERR_LOG_NO_ERROR;
	LOG_HEADER_typ		*pHeader;
	LOG_TASK_CLASS_typ	*pTaskClass;
	USINT				i;

	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_NULL_PTR;
	}	
	
	/* Header holen */
	pHeader = (LOG_HEADER_typ*)Ident;

	/* Status setzen */
	Status = ERR_LOG_BUFFER_EMPTY;
	
	/* alle Speicher ueberpruefen, ob sie noch Daten enthalten */
	for( i = 0 ;i < NUM_TASK_CLASSES - 1 ; i++ )
	{
		pTaskClass = &pHeader->TaskClass[i];
		/* ist noch ein Eintrag vorhanden */
		if( pTaskClass->AdrLastWriteEntry != pTaskClass->AdrNewEntry)		
		{
			Status = ERR_LOG_BUFFER_NOT_EMPTY;
			break;
		}
	}
		
	return Status;		
}

/********************************************************************
 * Funktion: TestLogFileClose()
 * Beschreibung:
 *
 ********************************************************************/
UINT TestLogFileClose( UDINT Ident )
{

	LOG_HEADER_typ		*pHeader;

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_NULL_PTR;
	}	
	
	/* Header holen */
	pHeader = (LOG_HEADER_typ*)Ident;

	/* File schliessen */
	pHeader->FileClose_0.enable = 1;
	pHeader->FileClose_0.ident = pHeader->FileIdent;
	FileClose(&pHeader->FileClose_0);
	
	/* FileIdent loeschen */
	if( pHeader->FileClose_0.status == 0 )
		pHeader->FileIdent = 0;
	
	return pHeader->FileClose_0.status;			
}

/********************************************************************
 * Funktion: IsFileClosed()
 * Beschreibung:
 *
 ********************************************************************/
UINT IsFileClosed( UDINT Ident )
{	
	UINT				Status = ERR_LOG_NO_ERROR;
	LOG_HEADER_typ		*pHeader;

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_NULL_PTR;
	}	
	
	/* Header holen */
	pHeader = (LOG_HEADER_typ*)Ident;

	
	if( pHeader->FileIdent == 0)
	{
		/* Status setzen */
		Status = 1;
	}
	else
	{
		/* Status setzen */
		Status = 0;	
	}
	
	return Status;		
}


