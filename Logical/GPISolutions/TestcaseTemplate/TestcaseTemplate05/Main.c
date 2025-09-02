/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Programm: Testcase05
 * Datei: Testcase05.c
 * Autor: B&R
 * Erstellt: 09.02.2017
 ********************************************************************
 * Versionshistory:
 * ------------------------------------------------------------------
 * 1.00.0 	| user		| erste Version
 * ------------------------------------------------------------------
 * x.xx.x	| user			|
 *			|				|
 * 			|				|
 ********************************************************************/

#include <bur/plctypes.h>
#include <string.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_CHECK_INIT = 0,
	STEP_WAIT,
	STEP_OPEN_XML_LOG,
	STEP_PREPARE_LOGGING,
	STEP_START_YOUR_TEST,
	STEP_TEST_COMPLETE_LOGFILE,	
			
	STEP_ERROR = 250,

};

/********************************************************************************/
/* Initialisierung																*/
/********************************************************************************/
void _INIT Program_Init( void )
{
	/********************************************************/
	/* Testeinstellungen									*/
	/********************************************************/
	/* Name des Tests */
	strcpy( (char*)&TestControl.Settings.Name, "Testcase05" );			// MANUAL CONFIGURATION
	/* Test darf Parallel gestartet werden */
	TestControl.Settings.bParallelUsePossible = 0;						// MANUAL CONFIGURATION
	/* aktuellen Schritttext der Schrittkette �bergeben */
	TestControl.Status.pActStepText = (UDINT)&Step.Text;						
	/********************************************************/

	/********************************************************/
	/* Test registrieren									*/
	/********************************************************/
	/* Test am System anmelden */
	GPI_SeqRegTestCase_0.Enable = 1;
	GPI_SeqRegTestCase_0.Ident =  gGPI_TestSequenceIdent;
	GPI_SeqRegTestCase_0.pCaseData = (UDINT)&TestControl;
	GPI_SeqRegTestCase_0.DataLen = sizeof(TestControl);
	GPI_SeqRegTestCase_0.bOverwriteExist = gTestConfig.TestCase.bOverWriteExisting;
	GPI_SeqRegTestCase(&GPI_SeqRegTestCase_0);
}

/********************************************************************************/
/* Zyklischer Teil																*/
/********************************************************************************/
void _CYCLIC Program_Cyclic( void )
{
	/****************************/
	/* Schrittkette 			*/
	/****************************/
	switch (Step.No)
	{
		/************************************************/
		/* Initialisierung des Task hat funktioniert	*/
		/************************************************/
		case STEP_CHECK_INIT:			
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_CHECK_INIT"); 		
		
			/****************************************/
			/* hat die Registrierung funktioniert?	*/
			/****************************************/
			if( ( (GPI_SeqRegTestCase_0.Status != 0 ) && (GPI_SeqRegTestCase_0.Status != warnGPI_TEST_SEQ_TEST_REPLACED ) ) || 
				( (GPI_SeqRegTestCase_0.Status == warnGPI_TEST_SEQ_TEST_REPLACED) && (gTestConfig.TestCase.bOverWriteExisting == 0) ) )
			{
				/* Fehlerflag setzen */
				TestControl.Status.bError = 1;
				/* naechster Schritt */
				Step.No = STEP_ERROR;			
			}
			else
			{
				/* naechster Schritt */
				Step.No = STEP_WAIT;			
			}
			break;
					
		/****************************************/
		/* auf Kommando warten		  			*/
		/****************************************/
		case STEP_WAIT:			
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_WAIT"); 			
			
			/************************/
			/* Kommandos abfragen 	*/
			/************************/
			/* soll der Test laufen?  */
			if( (TestControl.Cmd.bStart == 1) || 
				(TestControl.Cmd.bStop == 1) )
			{
				/* Test starten, Stati setzen */
				TestControl.Status.bRunning = 1;
				TestControl.Status.bFinished = 0;
				TestControl.Status.bError = 0;
				/* Nur Startkommando zuruecksetzen */
				TestControl.Cmd.bStart = 0;
				/* naechster Schritt */
				Step.No = STEP_OPEN_XML_LOG;
			}
			/* Test zuruecksetzen */
			else if( TestControl.Cmd.bReset == 1)
			{
				/* Merker zuruecksetzen */
				TestControl.Status.ActCntRepeat = 0;
				/* Kommando zuruecksetzen */
				TestControl.Cmd.bReset = 0;	
			}
			break;
			
		/****************************************/
		/* XML-Log File oeffnen					*/
		/****************************************/
		case STEP_OPEN_XML_LOG:			
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_OPEN_XML_LOG"); 
			
			Status = TestLogOpenFile( (UDINT)&gLogFileName, (UDINT)&gTestConfig.FileDeviceName, 0, gLogIdent);
			
			/* Status auswerten */
			if( (Status == 0) || 							// keine Fehler
				(Status == ERR_LOG_FILE_ALREADY_OPEN) || 	// File ist bereits offen
				(Status == ERR_LOG_CLOSE_MARK_NOT_FOUND) )	// interner Fehler->trotzdem weitermachen
			{
				/*  XML-File oeffnen und Header eintragen */
				/* naechster Schritt */
				Step.No = STEP_PREPARE_LOGGING;
			}
			else if( Status != 65535 )
			{
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}				
				break;
				
		/****************************************/
		/* Loggging vorbereiten					*/
		/****************************************/
		case STEP_PREPARE_LOGGING:			
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_PREPARE_LOGGING"); 

			/* Test soll gestoppt werden */
			if( TestControl.Cmd.bStop == 1)
			{
				/* Kommando zur�cksetzen */
				TestControl.Cmd.bStop = 0;
				/* Logeintrag erstellen */
		 		TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"Test stopped by user", DTGetTime_0.DT1, TASK_CLASS_4);
				/* naechster Schritt */
				Step.No = STEP_TEST_COMPLETE_LOGFILE;
			}
			else
			{
				/* Endlos-Modul aktiv? */
				if( (TestControl.CmdData.bEndless == 1) || (TestControl.CmdData.CntRepeat != 0) )
				{
					if( TestControl.Status.ActCntRepeat == 0 )
					{
						/* Testcase starten */
						TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&TestControl.Settings.Name, DTGetTime_0.DT1, TASK_CLASS_4);
						strcpy( (char*)&Description, "test started in endless/multi-run mode, selected SetupIdx=");
						itoa( TestControl.CmdData.SetupIdx, (UDINT)&TmpValue);
						strcat( (char*)&Description, (char*)&TmpValue);
						TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					}
				}
				else if( TestControl.Status.ActCntRepeat == 0 )
				{
					/* Testcase starten */
					TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&TestControl.Settings.Name, DTGetTime_0.DT1, TASK_CLASS_4);
					strcpy( (char*)&Description, "selected SetupIdx=");
					itoa( TestControl.CmdData.SetupIdx, (UDINT)&TmpValue);
					strcat( (char*)&Description, (char*)&TmpValue);
					TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				}
								
				/* naechster Schritt */
				Step.No = STEP_START_YOUR_TEST;
			}
			break;
								
		/************************************************/
		/* Warten, bis alle Module aktiv sind			*/
		/************************************************/
		case STEP_START_YOUR_TEST:			
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_START_YOUR_TEST"); 	
		
				
			
				/* hier k�nnte ihr Testcode stehen/beginnen */
				
			 	TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"i am a good testentry", DTGetTime_0.DT1, TASK_CLASS_4);
//			 	TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)"i am a bad testentry", DTGetTime_0.DT1, TASK_CLASS_4);
			
				TestControl.Status.ActCntRepeat++;
				
				/* naechster Schritt */
				Step.No = STEP_TEST_COMPLETE_LOGFILE;	

			break;					
			
						
		/***************************************************/
		/* Testdurchlauf ist beendet, Logeintrag erstellen */
		/***************************************************/	
		case STEP_TEST_COMPLETE_LOGFILE:
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_TEST_COMPLETE_LOGFILE"); 
			
			/* Zusammenfassung ins XML-Logfile eintragen */
			if( (TestControl.CmdData.bEndless == 0) && (TestControl.CmdData.CntRepeat <= TestControl.Status.ActCntRepeat) )
			{
			
				strcpy( (char*)&Description, "Count testrun: ");
				itoa( TestControl.Status.ActCntRepeat, (UDINT)&TmpValue);
				strcat( (char*)&Description, (char*)&TmpValue);
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			
				strcpy( (char*)&Description, "Test finished ");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			}
			
			if( IsTestcaseOpen(gLogIdent) == 1 )
			{
				/* Testcase abschliessen */				
				 TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);
			}			
			/* Status setzen */
			TestControl.Status.bRunning = 0;
			TestControl.Status.bFinished = 1;
			/* Schrittkette wieder auf Start stellen */
			Step.No = STEP_WAIT;
			break;			
	
		/**********************************************************************/
		/* FEHLERABBRUCH													  */
		/**********************************************************************/
		case STEP_ERROR:
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_ERROR");
			
			/* Status setzen */
			TestControl.Status.bRunning = 0;
			TestControl.Status.bError = 1;
			TestControl.Status.bFinished = 1;
			
			break;				

	}		
}
