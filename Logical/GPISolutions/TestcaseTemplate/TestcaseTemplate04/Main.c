/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Programm: Testcase04
 * Datei: Testcase04.c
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
	STEP_TEST_WAIT_REBOOT,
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
	strcpy( (char*)&TestControl.Settings.Name, "Testcase04" );			// MANUAL CONFIGURATION
	/* Test darf Parallel gestartet werden */
	TestControl.Settings.bParallelUsePossible = 0;						// MANUAL CONFIGURATION
	/* aktuellen Schritttext der Schrittkette ï¿½bergeben */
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

	/****************************************************************************/
	/* Initialisierung fï¿½r Retain-Variablen, darf nur im Init aufgerufen werden */
	/****************************************************************************/
	for(i=0; i<(sizeof(gRetainVar.VarName)/sizeof(gRetainVar.VarName[0])); i++)
	{
		if(strlen(gRetainVar.VarName[i]) == 0) 
			break;
			
		if( i >= ((sizeof(gRetainVar.VarName)/sizeof(gRetainVar.VarName[0])) - 1) ) 
			ERRxfatal(10101,i,"GPI-Framework-RetainVar: Out of gRetainVar.VarName");		// Ersetzen, FUB fällt mit AS6.0 weg
	}
	strcpy( (char*)&gRetainVar.VarName[i], "TestcaseTe:TestControl.Status.ActCntRepeat");   // MANUAL CONFIGURATION -> Taskname:
	i++;
	strcpy( (char*)&gRetainVar.VarName[i], "TestcaseTe:bTestReboot");   					// MANUAL CONFIGURATION -> Taskname:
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
				/* nï¿½chster Schritt */
				Step.No = STEP_ERROR;			
			}
			else
			{
				/* nï¿½chster Schritt */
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
				/* Nur Startkommando zurï¿½cksetzen */
				TestControl.Cmd.bStart = 0;
				/* nï¿½chster Schritt */
				Step.No = STEP_OPEN_XML_LOG;
			}
			/* Test zurï¿½cksetzen */
			else if( TestControl.Cmd.bReset == 1)
			{
				/* Merker zurï¿½cksetzen */
				TestControl.Status.ActCntRepeat = 0;
				bTestReboot = 0;
				/* Kommando zurï¿½cksetzen */
				TestControl.Cmd.bReset = 0;	
			}
			break;
			
		/****************************************/
		/* XML-Log File ï¿½ffnen					*/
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
				/*  XML-File ï¿½ffnen und Header eintragen */
				/* nï¿½chster Schritt */
				Step.No = STEP_PREPARE_LOGGING;
			}
			else if( Status != 65535 )
			{
				/* nï¿½chster Schritt */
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
				/* Kommando zurï¿½cksetzen */
				TestControl.Cmd.bStop = 0;
				/* Logeintrag erstellen */
		 		TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"Test stopped by user", DTGetTime_0.DT1, TASK_CLASS_4);
				/* nï¿½chster Schritt */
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
			 			TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"test started in endless/multi-run mode", DTGetTime_0.DT1, TASK_CLASS_4);
					}
				}
				else if( TestControl.Status.ActCntRepeat == 0 )
				{
					/* Testcase starten */
					TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&TestControl.Settings.Name, DTGetTime_0.DT1, TASK_CLASS_4);
				}
								
				/* nï¿½chster Schritt */
				Step.No = STEP_START_YOUR_TEST;
			}
			break;
								
		/************************************************/
		/* Warten, bis alle Module aktiv sind			*/
		/************************************************/
		case STEP_START_YOUR_TEST:			
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_START_YOUR_TEST"); 	
			
			/* wurde ein Reboot durch diesen Task ausgelï¿½st? */
			if( bTestReboot == 1 )
			{
				/* Merker zurï¿½cksetzen */
				bTestReboot = 0;
				/* hier kï¿½nnte ihr Testcode stehen/beginnen */				
			 	TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"powerfail done", DTGetTime_0.DT1, TASK_CLASS_4);
				
				/* nï¿½chster Schritt */
				Step.No = STEP_TEST_COMPLETE_LOGFILE;		
			}
			else
			{
				/* hier kï¿½nnte ihr Testcode stehen/beginnen */				
				 TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"powerfail requested", DTGetTime_0.DT1, TASK_CLASS_4);
				 
				/* muss der Testcase noch geschlossen werden */
				if( IsTestcaseOpen(gLogIdent) == 1 )
				{
					/* Testcase abschlieï¿½en */				
					 TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);
				}	
				/* Merker setzen */ 
				bTestReboot = 1;
				/* Testcounter erhï¿½hen */
				TestControl.Status.ActCntRepeat++;			
				 				 
				/* Kommando ans Framework absetzen */
				gCmdToMaster.Data.Cmd = WARMRESTART_CPU;
//				gCmdToMaster.Data.Cmd = COLDRESTART_CPU;
//				gCmdToMaster.Data.Cmd = POWERFAIL_CPU;
				gCmdToMaster.bSend = 1;
				
				/* nï¿½chster Schritt */
				Step.No = STEP_TEST_WAIT_REBOOT;
			}	
			break;	
													
		/***************************************************/
		/* Auf Reboot warten 							   */
		/***************************************************/	
		case STEP_TEST_WAIT_REBOOT:
			/* Schritt-Text */
			strcpy( (char*)&Step.Text,"STEP_TEST_WAIT_REBOOT"); 		
						
			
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
				/* Testcase abschlieï¿½en */				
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
