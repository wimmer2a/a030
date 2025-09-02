/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestLogCyclic.c
 * Author: user
 * Created: March 07, 2012
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_Logger.h"
#include "Log_intern.h"
#include <fileio.h>
#include <astime.h>


enum{
		STEP_WAIT = 0,
		STEP_CREATE_FILE_ENTRY,
		STEP_FILE_WRITE,
		STEP_FILE_WRITE_BUFFERFULL_ERROR_MSG,
};

/********************************************************************
 * Funktion: LogCyclic()
 * Beschreibung:
 *
 ********************************************************************/
UINT TestLogCyclic( UDINT Ident, UDINT AdrOptions)
{
	UINT					Status = ERR_LOG_NO_ERROR;
	LOG_HEADER_typ			*pHeader;
	LOG_TASK_CLASS_typ		*pTaskClass;
	USINT					i;
	UDINT					*pEntryTime;
	UDINT					*pEntryLen;
	UDINT					TmpAdr;
	USINT					Mark[2];
	USINT					DateTimeString[20];
	USINT					TmpString[5];
	DTStructure 			DTStruct;
	DATE_AND_TIME			*pTime;
	USINT					*pEntryType;
	LOG_OPTION_STRUCT_typ	*pOptions = 0;
	SUMMARY_HEADER_typ		*pTestSummary = 0;
	RebootTime_typ			*pRebootTime = 0;
		
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_IDENT_ZERO;
	}	
	
	/* Optionstruktur anzeigen */
	if( AdrOptions != 0 )
	{
		pOptions = (LOG_OPTION_STRUCT_typ*)AdrOptions;
		
		/* Pointer zur Testzusammenfassung holen */
		if( pOptions->pTestSumIdent != 0 )
			pTestSummary = (SUMMARY_HEADER_typ*)pOptions->pTestSumIdent;
	}
	
	/* Header holen */
	pHeader = (LOG_HEADER_typ*)Ident;
	
	PV_xgetadr("::gRebootTime", &pHeader->Adr_gRebootTime,  &pHeader->Len_gRebootTime);
	
	if( pHeader->Len_gRebootTime != sizeof(RebootTime_typ) )
	{
		// Groeße passt nicht -> Adresse löschen und Zugriff verweigern
		pHeader->Adr_gRebootTime = 0;
	}
	
	/* ist das File bereits geoeffnet? */
	if( pHeader->FileIdent == 0 )
	{
		/* es ist noch kein File angelegt */
		return ERR_LOG_NO_FILE_OPEN;
	}
	else
	{
		/* Kontrolle, ein neuer Eintrag fuer das Logfile vorhanden ist */
		for( i = 0 ;i < NUM_TASK_CLASSES - 1 ; i++ )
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
				pEntryTime = (UDINT*)(pTaskClass->AdrLastWriteEntry + 5);
			
				if( pEntryTime == 0 )
				{
					return ERR_LOG_NULL_PTR;			
				}
			
				/* welcher Eintrag ist der Aelteste? */
				if( ( pHeader->Write.Time > *pEntryTime ) && (pHeader->Write.Step.No == STEP_WAIT) )
				{
					/* ältesten Eintrag merken */
					pHeader->Write.Time = *pEntryTime;
					pHeader->Write.TaskClass = i;
					pHeader->Write.Step.No = STEP_CREATE_FILE_ENTRY;
				}
			}
			else
			{
				/* keine neuer Eintrag */
			}
		}
	}
	
	/* Schrittkette Fileschreiben */
	switch( pHeader->Write.Step.No )
	{
		/* Warteschritt */
		case STEP_WAIT:
			brsstrcpy( (UDINT)&pHeader->NewFile.Step.Text, (UDINT)"STEP_WAIT");

			break;

		/* den File Eintrag generieren */	
		case STEP_CREATE_FILE_ENTRY:
				
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */
			
			/* Startadresse des FileWriteBuffers */
			TmpAdr = pHeader->Write.AdrFileWriteBuffer;
			pTaskClass = &pHeader->TaskClass[ pHeader->Write.TaskClass ];
			/* Eintragstype unterscheiden */	
			pEntryType = (USINT*)(pTaskClass->AdrLastWriteEntry + 4);
			
			switch( *pEntryType )
			{
				case 2:
					/* Flagsetzen, das Testfall gescheitert ist bzw der Gesamttest fehlerhaft ist */
					pHeader->Write.TestCaseFailed = 1;
					pHeader->Write.TestFailed = 1;
				case 1:
					/* wurde der Testcase geoeffnet */
					if( pHeader->Write.TestcaseIsOpen == 0 )
					{
						/* Testcase automatisch oeffnen */
						brsstrcpy( (UDINT)TmpAdr, (UDINT)"<Step Name=");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
						brsstrcat( (UDINT)TmpAdr, (UDINT)"AutoOpenByLogLibrary");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
						brsstrcat( (UDINT)TmpAdr, (UDINT)" Time=");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)" />\n");		
						/* Testcase ist nun geoeffnet */
						pHeader->Write.TestcaseIsOpen = 1;
						/* Eintrag absetzen */				
						brsstrcat( (UDINT)TmpAdr, (UDINT)"<LogEintrag String=");
					}
					else
					{
						/* Eintrag absetzen */				
						brsstrcpy( (UDINT)TmpAdr, (UDINT)"<LogEintrag String=");
					}			
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					brsstrcat( (UDINT)TmpAdr, (UDINT)(pTaskClass->AdrLastWriteEntry + 9) );
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
					brsstrcat( (UDINT)TmpAdr, (UDINT)" Time=");
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					pTime = (DATE_AND_TIME*)(pTaskClass->AdrLastWriteEntry + 5);
					/* Zeit nur ausgeben, wenn nicht NULL ist */
					if( *pTime != 0 )
					{			
						DT_TO_DTStructure( *pTime, (UDINT)&DTStruct); 
					//Tag
						brsitoa( DTStruct.day, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcpy( (UDINT)&DateTimeString[0], (UDINT)"0");
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						}
						else
						{
							brsstrcpy( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						}					
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)".");	
					// Monat
						brsitoa( DTStruct.month, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)".");	
					// Jahr									
						brsitoa( DTStruct.year, (UDINT)&TmpString[0]);						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)" ");	
					// Stunde
						brsitoa( DTStruct.hour, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)":");
					// Minute				
						brsitoa( DTStruct.minute, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)":");
					// Sekunde
						brsitoa( DTStruct.second, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );						
						
						brsstrcat( (UDINT)TmpAdr, (UDINT)&DateTimeString[0]);				
					}
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					brsstrcat( (UDINT)TmpAdr, (UDINT)" />\n");		
					break;
							
				case 3:
					/* String zuruecksetzen */
					brsstrcpy( (UDINT)TmpAdr, (UDINT)"");

					/* War der Testcase schon geoeffnet -> zuerst schliessen */
					if( pHeader->Write.TestcaseIsOpen == 1)
					{
						/* Ergebnis eintragen */
						brsstrcpy( (UDINT)TmpAdr, (UDINT)"<Result Value=");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						
						if( pHeader->Write.TestCaseFailed == 1 )
							brsstrcat( (UDINT)TmpAdr, (UDINT)"FAIL");
						else
							brsstrcat( (UDINT)TmpAdr, (UDINT)"PASS");	

						pHeader->Write.TestCaseFailed = 0;
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)"/>\n");	
						/* Testfall Ende*/					
						brsstrcat( (UDINT)TmpAdr, (UDINT)"</Step>\n");					
					}
									
					/* neuen Testfall starten */
					brsstrcat( (UDINT)TmpAdr, (UDINT)"<Step Name=");
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					brsstrcat( (UDINT)TmpAdr, (UDINT)(pTaskClass->AdrLastWriteEntry + 9) );
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
					brsstrcat( (UDINT)TmpAdr, (UDINT)" Time=");
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					pTime = (DATE_AND_TIME*)(pTaskClass->AdrLastWriteEntry + 5);
					/* Zeit nur ausgeben, wenn nicht NULL ist */
					if( *pTime != 0 )
					{			
						DT_TO_DTStructure( *pTime, (UDINT)&DTStruct); 
					//Tag
						brsitoa( DTStruct.day, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcpy( (UDINT)&DateTimeString[0], (UDINT)"0");
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						}
						else
						{
							brsstrcpy( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						}					
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)".");	
					// Monat
						brsitoa( DTStruct.month, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)".");	
					// Jahr									
						brsitoa( DTStruct.year, (UDINT)&TmpString[0]);						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)" ");	
					// Stunde
						brsitoa( DTStruct.hour, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)":");
					// Minute				
						brsitoa( DTStruct.minute, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)":");
					// Sekunde
						brsitoa( DTStruct.second, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );						
						
						brsstrcat( (UDINT)TmpAdr, (UDINT)&DateTimeString[0]);				
					}
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					brsstrcat( (UDINT)TmpAdr, (UDINT)" >\n");
					
					/* Testcase wurde geoeffnet */
					pHeader->Write.TestcaseIsOpen = 1;

					break;
					
				case 4:					
					/* Testcase wurde geschlossen */
					pHeader->Write.TestcaseIsOpen = 0;
					/* Ergebnis eintragen */
					brsstrcpy( (UDINT)TmpAdr, (UDINT)"<Result Value=");
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					if( pHeader->Write.TestCaseFailed == 1 )
					{
						/* ist die Option "Testzusammenfassung" gewuenscht? */
						if( pTestSummary != 0 )
							pTestSummary->TestCaseResult = 0;

						brsstrcat( (UDINT)TmpAdr, (UDINT)"FAIL");
					}
					else
					{
						/* ist die Option "Testzusammenfassung" gewuenscht? */
						if( pTestSummary != 0 )
							pTestSummary->TestCaseResult = 1;
							
						brsstrcat( (UDINT)TmpAdr, (UDINT)"PASS");	
					}
					pHeader->Write.TestCaseFailed = 0;
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					brsstrcat( (UDINT)TmpAdr, (UDINT)"/>\n");	
					/* Testfall Ende*/					
					brsstrcat( (UDINT)TmpAdr, (UDINT)"</Step>\n");
					break;
								
				case 5:
					/* ist die Option "Testzusammenfassung" gewuenscht? */
					if( pTestSummary != 0 )
						pTestSummary->TestCaseResult = 254;

					brsstrcpy( (UDINT)TmpAdr, (UDINT)"</Steps>\n");
					brsstrcat( (UDINT)TmpAdr, (UDINT)"<Result>");
					if( pHeader->Write.TestFailed == 1 )
					{
						brsstrcat( (UDINT)TmpAdr, (UDINT)"FAIL");
					}
					else
					{
						brsstrcat( (UDINT)TmpAdr, (UDINT)"PASS");	
					}					
					brsstrcat( (UDINT)TmpAdr, (UDINT)"</Result>\n");
					brsstrcat( (UDINT)TmpAdr, (UDINT)"</Testscript>\n");
					break;			
		
				case 6:
					if( pHeader->Write.TestFailed == 1 )
					{
						brsstrcpy( (UDINT)TmpAdr, (UDINT)CLOSE_MARK_FAIL);
					}
					else
					{
						brsstrcpy( (UDINT)TmpAdr, (UDINT)CLOSE_MARK_PASS);	
					}
					break;

				case 7:
					/* wurde der Testcase geoeffnet */
					if( pHeader->Write.TestcaseIsOpen == 0 )
					{
						/* Testcase automatisch oeffnen */
						brsstrcpy( (UDINT)TmpAdr, (UDINT)"<Step Name=");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
						brsstrcat( (UDINT)TmpAdr, (UDINT)"AutoOpenByLogLibrary");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
						brsstrcat( (UDINT)TmpAdr, (UDINT)" Time=");
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)" />\n");		
						/* Testcase ist nun geoeffnet */
						pHeader->Write.TestcaseIsOpen = 1;
						/* Eintrag absetzen */				
						brsstrcat( (UDINT)TmpAdr, (UDINT)"<LogEintrag String=");
					}
					else
					{
						/* Eintrag absetzen */				
						brsstrcpy( (UDINT)TmpAdr, (UDINT)"<LogEintrag String=");
					}		
					if( pHeader->Adr_gRebootTime != 0 )	
					{
						// Pointer zuweisen
						pRebootTime = (RebootTime_typ*)pHeader->Adr_gRebootTime;
						// Daten zusammenstellen
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)"Reboot information: RebootTime=");
						
						brsmemset( (UDINT)&TmpString, 0, sizeof(TmpString));
						brsitoa( pRebootTime->RebootTime_s, (UDINT)&TmpString);
						brsstrcat( (UDINT)TmpAdr, (UDINT)&TmpString);
						brsstrcat( (UDINT)TmpAdr, (UDINT)"s, expected REASON=");
						// Welcher Reboot ist der Grund für den Neustart
						
						if( pRebootTime->RebootType == REBOOT_COLDSTART )
						{
							brsstrcat( (UDINT)TmpAdr, (UDINT)"COLDSTART");
											
							if( pRebootTime->InitReason  == COLDSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=COLDSTART");
							}
							else if( pRebootTime->InitReason == WARMSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=WARMSTART -> ERROR");
							}													
							else if( pRebootTime->InitReason == UNKNOWN )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=UNKNOWN -> ERROR");
							}													
							else if( pRebootTime->InitReason == DOWNLOAD )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=DOWNLOAD -> ERROR");
							}
						}
						else if( pRebootTime->RebootType == REBOOT_WARMSTART )
						{
							brsstrcat( (UDINT)TmpAdr, (UDINT)"WARMSTART");
											
							if( pRebootTime->InitReason  == WARMSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=WARMSTART");
							}
							else if( pRebootTime->InitReason == COLDSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=COLDSTART -> ERROR");
							}													
							else if( pRebootTime->InitReason == UNKNOWN )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=UNKNOWN -> ERROR");
							}													
							else if( pRebootTime->InitReason == DOWNLOAD )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=DOWNLOAD -> ERROR");
							}
						}						
						else if( pRebootTime->RebootType == REBOOT_POWERFAIL )
						{
							brsstrcat( (UDINT)TmpAdr, (UDINT)"POWERFAIL");
											
							if( pRebootTime->InitReason  == WARMSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=WARMSTART");
							}
							else if( pRebootTime->InitReason == COLDSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=COLDSTART -> ERROR");
							}													
							else if( pRebootTime->InitReason == UNKNOWN )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=UNKNOWN -> ERROR");
							}													
							else if( pRebootTime->InitReason == DOWNLOAD )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=DOWNLOAD -> ERROR");
							}
						}
						else
						{
							brsstrcat( (UDINT)TmpAdr, (UDINT)"UNKNOWN");
											
							if( pRebootTime->InitReason  == WARMSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=WARMSTART -> ERROR");
							}
							else if( pRebootTime->InitReason == COLDSTART )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=COLDSTART -> ERROR");
							}													
							else if( pRebootTime->InitReason == UNKNOWN )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=UNKNOWN -> ERROR");
							}													
							else if( pRebootTime->InitReason == DOWNLOAD )
							{
								brsstrcat( (UDINT)TmpAdr, (UDINT)", performed REBOOT=DOWNLOAD -> ERROR");
							}
						}
						
					}
					else
					{
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
						brsstrcat( (UDINT)TmpAdr, (UDINT)"Reboot information not available");
					
					}
						brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);			 
					brsstrcat( (UDINT)TmpAdr, (UDINT)" Time=");
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					pTime = (DATE_AND_TIME*)(pTaskClass->AdrLastWriteEntry + 5);
					/* Zeit nur ausgeben, wenn nicht NULL ist */
					if( *pTime != 0 )
					{			
						DT_TO_DTStructure( *pTime, (UDINT)&DTStruct); 
					//Tag
						brsitoa( DTStruct.day, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcpy( (UDINT)&DateTimeString[0], (UDINT)"0");
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						}
						else
						{
							brsstrcpy( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						}					
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)".");	
					// Monat
						brsitoa( DTStruct.month, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)".");	
					// Jahr									
						brsitoa( DTStruct.year, (UDINT)&TmpString[0]);						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)" ");	
					// Stunde
						brsitoa( DTStruct.hour, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)":");
					// Minute				
						brsitoa( DTStruct.minute, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)":");
					// Sekunde
						brsitoa( DTStruct.second, (UDINT)&TmpString[0]);
						if( brsstrlen( (UDINT)&TmpString ) == 1 )
						{
							brsstrcat( (UDINT)&DateTimeString[0], (UDINT)"0");
						}						
						brsstrcat( (UDINT)&DateTimeString[0], (UDINT)&TmpString[0] );						
						
						brsstrcat( (UDINT)TmpAdr, (UDINT)&DateTimeString[0]);				
					}
					brsstrcat( (UDINT)TmpAdr, (UDINT)&Mark);
					brsstrcat( (UDINT)TmpAdr, (UDINT)" />\n");		
					break;					
																		
				default:
					Status =  12345;				
					break;			
			}
			
			/* ist der Monitor bereits voll?*/
			if(pHeader->Monitor.Pos >= sizeof(pHeader->Monitor.Data.Text)/sizeof(pHeader->Monitor.Data.Text[0]) )
			{
				pHeader->Monitor.Pos--;
				/* Alle Monitorzeilen um ein hochschieben */
				brsmemmove( (UDINT)&pHeader->Monitor.Data.Text[0], (UDINT)&pHeader->Monitor.Data.Text[1], sizeof(pHeader->Monitor.Data.Text)-sizeof(pHeader->Monitor.Data.Text[0]) );
			}
			/* FileInhalt auch in den Monitor kopieren */
			if( brsstrlen((UDINT)TmpAdr) < sizeof(pHeader->Monitor.Data.Text[0]) )
			{
				brsstrcpy( (UDINT)&pHeader->Monitor.Data.Text[ pHeader->Monitor.Pos ],(UDINT)TmpAdr );
			}
			else
			{
				brsmemcpy( (UDINT)&pHeader->Monitor.Data.Text[ pHeader->Monitor.Pos ], (UDINT)TmpAdr, sizeof(pHeader->Monitor.Data.Text[ pHeader->Monitor.Pos ]) );
			}
			/* Zaehler erhoehen */
			pHeader->Monitor.Pos++;
			
			pHeader->Write.Step.No = STEP_FILE_WRITE;
			/* keine break, damit gleich mit dem Schreiben begonnen werden kann */
		
		case STEP_FILE_WRITE:
			
			/* Daten ins File schreiben */
			pHeader->Write.LogFileWrite.enable = 1;
			pHeader->Write.LogFileWrite.ident = pHeader->FileIdent;
			pHeader->Write.LogFileWrite.offset = pHeader->FileOffset;
			pHeader->Write.LogFileWrite.pSrc = pHeader->Write.AdrFileWriteBuffer;
			pHeader->Write.LogFileWrite.len = brsstrlen( (UDINT)pHeader->Write.AdrFileWriteBuffer );
			FileWrite( &pHeader->Write.LogFileWrite );
			
			/* Status auswerten */
			if( pHeader->Write.LogFileWrite.status == 0)
			{		
				pHeader->FileOffset += pHeader->Write.LogFileWrite.len;
				
				pTaskClass = &pHeader->TaskClass[ pHeader->Write.TaskClass ];
				/* Adressen aktualisieren */
				pEntryLen = (UDINT*)pTaskClass->AdrLastWriteEntry;
				pTaskClass->AdrLastWriteEntry += *pEntryLen;

				/* Zeit zuruecksetzen */
				pHeader->Write.Time = 0xFFFFFFFF;
				
				/* wurde eine Bufferfull Fehler zurueckgeliefert? */
				if( pHeader->BufferFullErrorCnt != 0 )
				{
					/* naechster Schritt */
					pHeader->Write.Step.No = STEP_FILE_WRITE_BUFFERFULL_ERROR_MSG;
				}
				else
				{
					/* naechster Schritt */
					pHeader->Write.Step.No = STEP_WAIT;
				}
			}
			else if( pHeader->Write.LogFileWrite.status != 65535 )
			{
				Status = pHeader->Write.LogFileWrite.status;
			}
			break;	
			
		case STEP_FILE_WRITE_BUFFERFULL_ERROR_MSG:
			
			/* Eintrag absetzen */				
			brsstrcpy( (UDINT)pHeader->InternalLogEntry, (UDINT)"<LogEintrag String=");
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)&Mark);
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)"LogBufferFull error occured, at least ");
			brsitoa( (UDINT)pHeader->BufferFullErrorCnt, (UDINT)&TmpString[0]);						
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)&TmpString[0] );
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)" log entries could be lost -> FAILED");
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)&Mark);
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)" Time=");
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)&Mark);			
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)&Mark);			
			brsstrcat( (UDINT)pHeader->InternalLogEntry, (UDINT)" />\n");

			/* Flagsetzen, das Testfall gescheitert ist bzw der Gesamttest fehlerhaft ist */
			pHeader->Write.TestCaseFailed = 1;
			pHeader->Write.TestFailed = 1;
										
			/* Daten ins File schreiben */
			pHeader->Write.LogFileWrite.enable = 1;
			pHeader->Write.LogFileWrite.ident = pHeader->FileIdent;
			pHeader->Write.LogFileWrite.offset = pHeader->FileOffset;
			pHeader->Write.LogFileWrite.pSrc = (UDINT)&pHeader->InternalLogEntry;
			pHeader->Write.LogFileWrite.len = brsstrlen( (UDINT)&pHeader->InternalLogEntry);
			FileWrite( &pHeader->Write.LogFileWrite );
			
			/* Status auswerten */
			if( pHeader->Write.LogFileWrite.status == 0)
			{		
				/* Fileoffset aktualisieren */
				pHeader->FileOffset += pHeader->Write.LogFileWrite.len;
				/* Zï¿½hler wieder zuruecksetzen */
				pHeader->BufferFullErrorCnt = 0;
				/* naechster Schritt */
				pHeader->Write.Step.No = STEP_WAIT;	
			}
			else if( pHeader->Write.LogFileWrite.status != 65535 )
			{
				Status = pHeader->Write.LogFileWrite.status;
			}
			break;				
			
	}


	return Status;	
}
