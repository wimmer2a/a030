
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_TstSeq.h"
	#include "GPI_Logger.h"

#ifdef __cplusplus
	};
#endif



/* Testcase Control Functionblock */
void GPI_SeqTestCaseControl(struct GPI_SeqTestCaseControl* inst)
{
	TestSequenceIntern_typ 	*pIntern;
	
	TestSequenceInternRegTstCase_typ *pRegTestCase;
	TestSeqTestCase_typ 	*pTestControl;

	/* Enable = 1 */
	if( inst->Enable == 0  )
	{
		inst->Status = 65334;
		return;
	}
	else
	{
		inst->Status = 0;
	}

	/* Ident überprüfen */
	if( (inst->Ident == 0) || (inst->RegIdent == 0) )
	{
		inst->Status = errGPI_TEST_SEQ_IDENT;	
		return;
	}
	
	/* Pointer auf interne Struktur legen */
	pIntern = (TestSequenceIntern_typ*)inst->Ident;
		
	/* Pointer auf den TestCase legen */
	pRegTestCase = (TestSequenceInternRegTstCase_typ*)inst->RegIdent;
	
	if( pRegTestCase->pData != 0 )
	{
		/* Pointer auf die Kommandostruktur legen */
		pTestControl = (TestSeqTestCase_typ*)pRegTestCase->pData;
	}
	else
	{
		/* dieser Fehler sollte nie auftreten, da in der Tabelle nur gültige Pointer stehen (sollten) */
		inst->Status = errGPI_TEST_SEQ_INTERNAL_ERROR;
		return;
	}

	/* es sind alle Pointer vorhanden -> weiter machen */
	
	/* Adresse für StepText übergeben */
	pTestControl->Status.pActStepText = (UDINT)&inst->InfoText;
	
	/* ist Logging überhaupt möglich */
	if( (pIntern->LogFile.LogIdent == 0) || 
		( brsstrlen( (UDINT)&pIntern->LogFile.Name ) == 0 ) ||
		( brsstrlen( (UDINT)&pIntern->LogFile.DeviceName ) == 0 ) )
		inst->bLoggingReady = 0;
	
	/****************************************/
	/* Schrittkette 						*/
	switch (pRegTestCase->StepNo)
	{					
		/****************************************/
		/* auf Kommando warten		  			*/
		case 0:			
			/************************/
			/* Kommandos abfragen 	*/
			
			/* soll der Test laufen?  */
			if( (pTestControl->Cmd.bStart == 1) || (pTestControl->Cmd.bStop == 1) )
			{
				/* Test starten, Stati setzen */
				pTestControl->Status.bRunning = 1;
				pTestControl->Status.bFinished = 0;
				pTestControl->Status.bError = 0;
//				/* Nur Startkommando zurücksetzen */
//				pTestControl->Cmd.bStart = 0;
				/* nächster Schritt */
				pRegTestCase->StepNo = 1;
			}
			/* Test zurücksetzen */
			else if( pTestControl->Cmd.bReset == 1)
			{
				/* Merker zurücksetzen */
				pTestControl->Status.ActCntRepeat = 0;
				
				/* Kommando zurücksetzen */
				pTestControl->Cmd.bReset = 0;	
			}
			break;
			
		/****************************************/
		/* XML-Log File öffnen					*/
		case 1:
		
			pRegTestCase->Status = TestLogOpenFile( (UDINT)&pIntern->LogFile.Name, (UDINT)&pIntern->LogFile.DeviceName, 0, pIntern->LogFile.LogIdent);
			
			/* Status auswerten */
			if( (pRegTestCase->Status == 0) || 								// keine Fehler
				(pRegTestCase->Status == ERR_LOG_FILE_ALREADY_OPEN) || 		// File ist bereits offen
				(pRegTestCase->Status == ERR_LOG_CLOSE_MARK_NOT_FOUND) )	// interner Fehler->trotzdem weitermachen
			{
				/*  XML-File öffnen und Header eintragen */
				/* nächster Schritt */
				pRegTestCase->StepNo = 2;
			}
			else if( pRegTestCase->Status != 65535 )
			{
				/* Status übergeben */
				inst->LoggingStatus = pRegTestCase->Status;
				/* nächster Schritt */
				pRegTestCase->StepNo = 3;
			}				
			break;
				
		/****************************************/
		/* Loggging vorbereiten					*/
		case 2:	
				
			/* Endlos-Modul aktiv? */
			if( (pTestControl->CmdData.bEndless == 1) || (pTestControl->CmdData.CntRepeat != 0) )
			{
				if( pTestControl->Status.ActCntRepeat == 0 )
				{
					/* Testcase starten */
					inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&pTestControl->Settings.Name, 0, TASK_CLASS_4);
				
					/* Version eintragen */
					if( brsstrlen( (UDINT)&inst->Version ) != 0 )
					{
						brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"Version: ");
						brsstrcat( (UDINT)&pRegTestCase->Description, (UDINT)&inst->Version);
						inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
					}		
					/* Testmodi */				
					brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"test started in endless/multi-run mode");
					inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
					/* SetupIndex */
					brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"SetupIdx: ");
					brsitoa( pTestControl->CmdData.SetupIdx, (UDINT)&pRegTestCase->TmpValue);
					brsstrcat( (UDINT)&pRegTestCase->Description, (UDINT)&pRegTestCase->TmpValue);
					inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
				}
			}
			else if( pTestControl->Status.ActCntRepeat == 0 )
			{
				/* Testcase starten */
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&pTestControl->Settings.Name, 0, TASK_CLASS_4);
			
				/* Version eintragen */
				if( brsstrlen( (UDINT)&inst->Version ) != 0 )
				{
					brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"Version: ");
					brsstrcat( (UDINT)&pRegTestCase->Description, (UDINT)&inst->Version);
					inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
				}
									
				/* Testmodi */				
				brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"test started in single-run mode");
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);

				/* SetupIndex */
				brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"SetupIdx: ");
				brsitoa( pTestControl->CmdData.SetupIdx, (UDINT)&pRegTestCase->TmpValue);
				brsstrcat( (UDINT)&pRegTestCase->Description, (UDINT)&pRegTestCase->TmpValue);
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
			}
							
			/* nächster Schritt */
			pRegTestCase->StepNo = 3;
			
			break;
								
		/************************************************/
		/* Startkommando weitergeben					*/
		case 3:			
			
			/* Kommando nach außen weitergeben */
			inst->CmdData.bEndless = pTestControl->CmdData.bEndless;	
			inst->CmdData.CntRepeat = pTestControl->CmdData.CntRepeat;	
			inst->CmdData.SetupIdx = pTestControl->CmdData.SetupIdx;	
			inst->Command.bStart = 1;	
			
				
			if( inst->State.bRunning == 1 )	
			{
				/* FUB intern zurücksetzen */
				inst->Command.bStart = 0;	
				/* Kommandoflag ans Framework weitergeben */
				pTestControl->Cmd.bStart = 0;
				/* nächster Schritt */
				pRegTestCase->StepNo = 4;
				
			}
			break;					
			
		/************************************************/
		/* Warten bis Test fertig ist					*/
		case 4:			
			if( (pTestControl->Cmd.bStop == 1) && (inst->Command.bStop == 0) )
			{
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)"Stop/cancel command received", 0, TASK_CLASS_4);
	
				inst->Command.bStop = 1; 
			}
			
			if( (pTestControl->Cmd.bPause == 1) && (inst->Command.bPause == 0) )
			{
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)"pause command received", 0, TASK_CLASS_4);
	
				inst->Command.bPause = 1; 
			}
					
			if( inst->State.bFinished == 1 )	
			{
				/* Kommando löschen */
				inst->Command.bStop = 0;
				pTestControl->Cmd.bStop = 0;
				/* nächster Schritt */
				pRegTestCase->StepNo = 10;
			}
			break;					
									
		/***************************************************/
		/* Testdurchlauf ist beendet, Logeintrag erstellen */
		case 10:			
	
			pTestControl->Status.ActCntRepeat++;

			/* Zusammenfassung ins XML-Logfile eintragen */
			if( (pTestControl->CmdData.bEndless == 0) && (pTestControl->CmdData.CntRepeat <= pTestControl->Status.ActCntRepeat) )
			{		
				brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"Count testrun: ");
				brsitoa( pTestControl->Status.ActCntRepeat, (UDINT)&pRegTestCase->TmpValue);
				brsstrcat( (UDINT)&pRegTestCase->Description, (UDINT)&pRegTestCase->TmpValue);
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
			
				brsstrcpy( (UDINT)&pRegTestCase->Description, (UDINT)"Test finished ");
				inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&pRegTestCase->Description, 0, TASK_CLASS_4);
			}
			
			if( IsTestcaseOpen(pIntern->LogFile.LogIdent) == 1 )
			{
				/* Testcase abschließen */				
				 inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);
			}			
			/* Status setzen */
			pTestControl->Status.bRunning = 0;
			pTestControl->Status.bFinished = 1;
			/* Schrittkette wieder auf Start stellen */
			pRegTestCase->StepNo = 0;
			break;			
	
		/**********************************************************************/
		/* FEHLERABBRUCH													  */
		case 15:
			
			/* Status setzen */
			pTestControl->Status.bRunning = 0;
			pTestControl->Status.bError = 1;
			pTestControl->Status.bFinished = 1;
			
			break;
	}
	
	if( inst->Logging.WriteTrigger != inst->LastWriteTrigger )  
	{
		/* Flag zurücksetzen */
		inst->bLoggingReady = 0;
		
		if( IsTestcaseOpen(pIntern->LogFile.LogIdent) == 0 )
		{
			/* Testcase abschließen */				
			 inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&pTestControl->Settings.Name, 0, TASK_CLASS_4);
		}			
		/* LogEntry absetzen */
		if( inst->Logging.Type == InfoLog )
			inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&inst->Logging.Text, 0, TASK_CLASS_4);
		else
			inst->LoggingStatus = TestLogEntry( pIntern->LogFile.LogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&inst->Logging.Text, 0, TASK_CLASS_4);	
		
		/* als geschrieben merken */		
		inst->LastWriteTrigger = inst->Logging.WriteTrigger;	
		/* Logging wieder freigeben */		
		inst->bLoggingReady = 1;
	}
	else
	{
		if( IsFileClosed( pIntern->LogFile.LogIdent ) == 0 )
		{
			inst->bLoggingReady = 1;
		}
		else
		{
			inst->bLoggingReady = 0;
		}		
	}
}
