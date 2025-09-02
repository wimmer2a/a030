
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_ARLog.h"
#ifdef __cplusplus
	};
#endif

#include "GPI_ArLogIntern.h"

/* TODO: Add your comment here */
void GPI_ArLogCreate(struct GPI_ArLogCreate* inst)
{
		
	ArEventLogGetIdent_typ		ArEventLogGetIdent_0;
	ArEventLogCreate_typ		ArEventLogCreate_0;
	USINT						i;
	UINT						Status = 0;
	UDINT						MemAdr;
	UDINT						MemLen;
	GPI_ARLOG_HEADER_typ		*pHeader;
	GPI_ARLOG_TASK_CLASS_typ	*pTaskClass;
	
	/* enable prüfen */
	if( inst->enable == 0 )
	{
		/* enable ist nicht gesetzt */
		inst->status = 65534;
	}
	else
	{
		/* ist eine Name übergeben */
		if( inst->pName == 0 )
		{
			inst->status = errGPI_ARLOG_NAME_INVALID;
			return;
		}
		
		/* ist eine Buffergröße übergeben? */
		if( inst->BufferSizePerTaskClass == 0 )
		{
			inst->status = errGPI_ARLOG_BUFFERSIZE_INVALID;
			return;
		}

		/* Speicher reservieren */

		/* Speichergröße berechnen */
		MemLen = sizeof(GPI_ARLOG_HEADER_typ) + 		/* Header für wichtige Infos */
				 inst->BufferSizePerTaskClass * 8;		/* Buffer für jede Taskklasse */
				 
		/* Bufferspeicher allokieren */
		Status = TMP_alloc( MemLen, (void**)&MemAdr);

		/* Status kontrollieren */
		if( Status == 0 )
		{
			/* reservierten Speicher löschen */
			brsmemset( (UDINT)MemAdr, 0, MemLen);								
			/* Ident zurückgeben */ 
			inst->ident	= MemAdr;
			/* Header befüllen */
			pHeader = (GPI_ARLOG_HEADER_typ*)MemAdr;
			/* Zeit initialisieren */
			pHeader->Time = 0xFFFFFFFF;
			/* Pointer auf die Taskklassen und mit Daten füllen */
			pTaskClass = &pHeader->TaskClass[0];
			/* Startadresse vom Buffer eintragen */
			pTaskClass->BufferStartAdr = MemAdr + ( MemLen - inst->BufferSizePerTaskClass * 8);
	
			for( i = 0 ;i < NUM_TASK_CLASSES; i++ )
			{
				/* Endadresse des Buffer eintragen */
				pTaskClass->BufferEndAdr = pTaskClass->BufferStartAdr + inst->BufferSizePerTaskClass;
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
			
			/********************************************************/		
			/* Speicherbereich der Funktionsblock initialisieren 	*/
			/********************************************************/		
			brsmemset( (UDINT)&ArEventLogGetIdent_0, 0, sizeof(ArEventLogGetIdent_0) );
	
			ArEventLogGetIdent_0.Execute = 1;
			brsstrcpy( (UDINT)&ArEventLogGetIdent_0.Name, (UDINT)inst->pName);
			ArEventLogGetIdent(&ArEventLogGetIdent_0);
						
			/* Status auswerten */
			if( (ArEventLogGetIdent_0.Done == 1) && (ArEventLogGetIdent_0.Error == 0) )
			{
				/* Logger exisitiert bereits -> Ident merken */
				pHeader->LogIdent = ArEventLogGetIdent_0.Ident;
				/* Status zurückgeben */
				inst->status = 0;				
				return;
			}
			/* Logger existiert noch nicht */
			else if( ArEventLogGetIdent_0.StatusID == arEVENTLOG_ERR_LOGBOOK_NOT_FOUND )
			{
				/********************************************************/		
				/* Speicherbereich der Funktionsblock initialisieren 	*/
				/********************************************************/		
				brsmemset( (UDINT)&ArEventLogCreate_0, 0, sizeof(ArEventLogCreate_0) );
				
				ArEventLogCreate_0.Execute = 1;
				brsstrcpy( (UDINT)&ArEventLogCreate_0.Name, (UDINT)inst->pName) ;
				ArEventLogCreate_0.Size = 1000000;
				ArEventLogCreate_0.Persistence = arEVENTLOG_PERSISTENCE_PERSIST;
				ArEventLogCreate_0.Info = 0;
				do
				{
					ArEventLogCreate(&ArEventLogCreate_0);				
									  
				} while (ArEventLogCreate_0.Busy == 1);
		
				if( (ArEventLogCreate_0.Done == 1) && (ArEventLogCreate_0.Error == 0) )
				{
					pHeader->LogIdent = ArEventLogCreate_0.Ident;					
				}
				else
				{
					/* Ident löschen */
					inst->ident = 0;
					/* Status übergeben */
					inst->status = ArEventLogCreate_0.StatusID;
				}
			}
			else 
			{
				/* Ident löschen */
				inst->ident = 0;
				/* Status übergeben */
				inst->status = ArEventLogGetIdent_0.StatusID;
			}
		}
		else
		{
			inst->status = Status;
		}
	}
}
