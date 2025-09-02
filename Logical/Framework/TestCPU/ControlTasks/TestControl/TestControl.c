/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: TestControl
 * File: TestControl.c
 * Author: user
 ********************************************************************
 * Implementation of program TestControl
 ********************************************************************/
 
 #include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

	#include <GPI_ArLog.h>
	
enum{
	STEP_INIT = 0,
	STEP_READ_RETAIN,
	STEP_WAIT,
	STEP_READ_TEST_SEQ_FILE,			// Test Starten
	STEP_GET_TESTCASE,
	STEP_SAVE_RETAIN,
	STEP_CHECK_MEMSIZE,
	STEP_MULTI_START_TESTCASE,
	STEP_MULTI_WAIT_FOR_FINISH,
	STEP_TEST_CANCEL,
	STEP_WAIT_CANCEL,		// 10
	STEP_FINISH_START_CMD,
	STEP_COMPLETE_RESULTS,
	STEP_WAIT_COMPLETE_RESULTS,
	
	STEP_INIT_DELETE_AR_LOG	= 50,		// Test Initialisierung 
	STEP_INIT_SAVE_RETAIN,
	STEP_INIT_WAIT_COLDRESTART,
	STEP_INIT_RESET_ALL_TESTCASES,
	STEP_INIT_DELETE_DIR,		
	STEP_INIT_CREATE_DIR,
	STEP_INIT_CREATE_LOG_FILE,
	STEP_INIT_SAVE_BUILD_INFO,
	
	STEP_WAIT_FINISH = 100,		// Test Abschluss
	STEP_FINISH_OPEN_XML_LOG,
	STEP_FINISH_GET_SYSTEMDUMP,
	STEP_FINISH_XML_LOG_END,
	STEP_FINISH_WAIT_LOG_EMPTY,
	STEP_FINISH_LOG_FILE_CLOSE,
	STEP_FINISH_DEV_LINK_MASTER,
	STEP_FINISH_COPY_DIR,
	STEP_FINISH_DEV_UNLINK_MASTER,
	
	STEP_ERROR = 240,
	STEP_ERROR_FATAL_LOG_FINISH,
	STEP_ERROR_FATAL_WAIT_COMPLETE_RESULTS,
	
	STEP_ERROR_FINISH = 250,
	
};
/****************************************************************************************/
/* INITIALISIERUNGS TEIL																*/
/* INITIALISIERUNGS TEIL																*/
/****************************************************************************************/
void _INIT ProgramInit(void)
{
	/* damit keine Build-Warnungen generiert werden */
	gTestControl.Setting.bEndless = 0;		
	gVisualisation.TestSettings.TestCpu.Repeats = 0;
	gNetworkOverview.bScanCycleFinished = 0;
	gManualMode.bSwitchAllOff = 0;
	gExternalControlAdr = 0;
	gFrameworkAcessIdent = 0;
	
	FinishStep.No = STEP_WAIT_FINISH;
	OldFinishStep.No = FinishStep.No;
	
	/********************************************************************************************/
	/* Initialisierung fuer Retain-Variablen des Frameworks, darf nur im Init aufgerufen werden */
	/********************************************************************************************/
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"TestContro:TestIndex");
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"TestContro:ActRepeatCnt");
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"TestContro:bRebootByFrameWork");
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"gRebootTime.DT_Restart");
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"gRebootTime.PowerfailCorrValue_ms");	
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"gRebootTime.RebootType");	
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"TestContro:bStartedAsMulti");
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"CpuState:UdpAliveData.Test.Setup");
	
	/************************************************************************************************************************/
	/* Infostruktur fuellen fuers LogFile																					*/
	/************************************************************************************************************************/
	/* Stylesheet Name */
	brsstrcpy( (UDINT)&gInfoStruct.XSL_FileName, (UDINT)"Testcase.xsl");
	/* CPU-Typ ermitteln */
	GetCpuType( (UDINT)&gInfoStruct.CPU_Type);
	/* Tester*/
	brsstrcpy( (UDINT)&gInfoStruct.Tester, (UDINT)&gBuildInfo.GPI_AS_H_Win_User);
	/* Windows Version */
	brsstrcpy( (UDINT)&gInfoStruct.WindowsVersion, (UDINT)&gBuildInfo.GPI_AS_H_WinVersion);
	/* AS Version */
	brsstrcpy( (UDINT)&gInfoStruct.AS_Version, (UDINT)&gBuildInfo.GPI_AS_H_Version);
	/* AS Working Version */
	brsstrcpy( (UDINT)&gInfoStruct.AS_WorkingVersion, (UDINT)&gBuildInfo.GPI_AS_H_WorkingVersion);
	/* Windows Sprache */
	brsstrcpy( (UDINT)&gInfoStruct.WindowsLanguage, (UDINT)&gBuildInfo.GPI_AS_H_WinLanguage);

	/* Runtime Version ermitteln */
	GetRuntimeVersion( (UDINT)&gInfoStruct.Version);	
}

/****************************************************************************************/
/* ZYKLISCHER TEIL																		*/
/* ZYKLISCHER TEIL																		*/
/****************************************************************************************/
void _CYCLIC ProgramCyclic(void)
{
	/************************************************************************************/
	/* nur weiter, wenn alle Adressen vorhanden sind									*/
	/************************************************************************************/
	if( gUdpAliveDataAdr == 0 )
		return;
		
	/* Pointer auf die Daten legen */
	pUdpAliveData = (UdpAliveData_V4_typ*)gUdpAliveDataAdr;

	/* aktuelle Zeit ermittlen */
	DTGetTime_0.enable = 1;
	DTGetTime(&DTGetTime_0);
	
	/************************************************************************************/
	/* aktuelle Daten an MasterCPU senden 												*/
	/************************************************************************************/
	/* aktueller Schrittketten Position */
	brsstrcpy( (UDINT)&pUdpAliveData->Test.ControlStep, (UDINT)&Step.Text);	
	/* Aktueller Durchlauf */
	pUdpAliveData->Cpu.ActCnt = ActRepeatCnt;
	
	/************************************************************************************/
	/* es ist ein Abbruchkommando abgesetzt worden 										*/
	/************************************************************************************/
	if( (gCmdFromMaster.Data.Cmd == CANCEL) && (gCmdFromMaster.Status.ActCmd != CANCEL) )
	{
		/* falls kein Testabschluss aktiv ist -> aktuellen Test abbrechen */
		if( Step.No < STEP_FINISH_OPEN_XML_LOG )
		{
			/* Kommando als Status zurueckgeben */
			gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
			/*Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
			gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;			
			/* Test starten */
			gCmdFromMaster.Status.bBusy = 1;
			gCmdFromMaster.Status.bReseted = 0;
			gCmdFromMaster.Status.bFinished = 0;			
			/* naechster Schritt */
			Step.No = STEP_TEST_CANCEL;
		}
		/* falls bereits der Testabschluss aktiv ist -> weiterlaufen lassen */
		else
		{
			/* Kommando als Status zur�ckgeben */
			gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
			/*Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
			gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;			
		}
	}
	
	/************************************************************************************/
	/* es ist nocheinmal das Startkommando gekommen (Aenderung Endlos/Pause)			*/
	/************************************************************************************/
	if( ((gCmdFromMaster.Data.Cmd == START_SINGLE) || (gCmdFromMaster.Data.Cmd == START_MULTI) || (gCmdFromMaster.Data.Cmd == START_DURATION) || (gCmdFromMaster.Data.Cmd == PAUSE)) && 
		((gCmdFromMaster.Status.ActCmd == START_SINGLE) || (gCmdFromMaster.Status.ActCmd == START_MULTI) || (gCmdFromMaster.Status.ActCmd == START_DURATION) || (gCmdFromMaster.Status.ActCmd == PAUSE)) && 
		(gCmdFromMaster.Status.InternalID != gCmdFromMaster.Data.InternalID) )
	{
		/* neues Kommando uebernehemen */
		gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
		/*Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
		gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;				
	}

	/************************************************************************************/
	/* wieviele Testcases sind aktiv?													*/
	/************************************************************************************/
	TON_ActTestCase.IN = 1;
	TON_ActTestCase.PT = 3000;
	TON(&TON_ActTestCase);		
	
	gActiveTestCases = 0;
	bFound = 0;
	for(x=0; x<sizeof(CaseDataAdr)/sizeof(CaseDataAdr[0]); x++)
	{
		if(CaseDataAdr[x] != 0)
		{
			/* Zaehler erh�hen */
			gActiveTestCases++;
		
			/* muss umgeschalten werden */
			if( ((TON_ActTestCase.Q == 1) && (x > LastDisplayedTestCase)) || (LastDisplayedTestCase == -1) )
			{
				/* Timer zuruecksetzen */
				TON_ActTestCase.IN = 0;
				TON(&TON_ActTestCase);		
				
				/* Merker setzen */
				bFound = 1;
				LastDisplayedTestCase = x;
			
				/* Steuerstruktur des Testcases(Task) holen */	
				pTestControl = (TestSeqTestCase_typ*)CaseDataAdr[x];	
				
				/* aktuellen Testcase zurueckgeben */
				pUdpAliveData->Test.ActiveSetupIdx = pTestControl->CmdData.SetupIdx;
				brsstrcpy( (UDINT)&pUdpAliveData->Test.Setup.ActTestCase, (UDINT)pTestControl->Settings.Name );
				if(  pTestControl->Status.pActStepText != 0 )
					brsstrcpy( (UDINT)&pUdpAliveData->Test.ActTestCaseStep, (UDINT)pTestControl->Status.pActStepText );
	
				/* aktuelle Wiederholungen zurueckgeben */								
	//			pUdpAliveData->Test.ActCnt = pTestControl->Status.ActCntRepeat;	
				pUdpAliveData->Test.Setup.ActTestCaseCnt = pTestControl->Intern.Var1;	
				if( pTestControl->CmdData.CntRepeat != 0 )
					pUdpAliveData->Test.Setup.SetTestCaseCnt = pTestControl->CmdData.CntRepeat;
				else
					pUdpAliveData->Test.Setup.SetTestCaseCnt = 1;
			}
		}	
	}
	/* keine Index gefunden -> Merker reset */		
	if( (bFound == 0) && (TON_ActTestCase.Q == 1) )
		LastDisplayedTestCase = -1;
	
	/* Merker und Ausgabe zuruecksetzen */		
	if( gActiveTestCases == 0 )
	{
		LastDisplayedTestCase = -1;
		/* aktuellen Testcase loeschen */
		brsstrcpy( (UDINT)&pUdpAliveData->Test.Setup.ActTestCase, (UDINT)"" );
		brsstrcpy( (UDINT)&pUdpAliveData->Test.ActTestCaseStep, (UDINT)"" );
	}
		
	/************************************************************************************/
	/* Schrittkette 																	*/
	/************************************************************************************/
	switch( Step.No)
	{
		/****************************************************************/
		/* Ueberpruefung der Initialisierung 							*/
		/****************************************************************/
		case STEP_INIT:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT");
			/* TestStatus setzen */	
			pUdpAliveData->Test.TestState = INIT;

			/* hat das Init funktioniert? */
			if( (gGPI_TestSequenceIdent != 0) &&
				(gRetainVar.Ident != 0) )
			{
				/* LogFile Daten an den TestSequencer weitergeben */
				GPI_SeqSetLogFileData_0.Enable = 1;
				GPI_SeqSetLogFileData_0.Ident = gGPI_TestSequenceIdent;
				brsstrcpy( (UDINT)&GPI_SeqSetLogFileData_0.Data.Name, (UDINT)&gLogFileName );
				brsstrcpy( (UDINT)&GPI_SeqSetLogFileData_0.Data.DeviceName, (UDINT)&gTestConfig.FileDeviceName); 
				GPI_SeqSetLogFileData_0.Data.LogIdent = gLogIdent;
				GPI_SeqSetLogFileData(&GPI_SeqSetLogFileData_0);
				
				if( GPI_SeqSetLogFileData_0.Status == 0 )
				{
					/* naechster Schritt */
					Step.No = STEP_READ_RETAIN;
				}
				else
				{
					/* naechster Schritt */
					Step.No = STEP_ERROR;
				}				
			}
			else
			{
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}
			break;
		
		/****************************************************************/
		/* Retain Variablen auslesen									*/
		/****************************************************************/
		case STEP_READ_RETAIN:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_READ_RETAIN");	
		
			/* Vorhandenes File Auslesen */
			GPI_ReadRetainVar_0.bEnable = 1;
			GPI_ReadRetainVar_0.pIdent = gRetainVar.Ident;
			GPI_ReadRetainVar_0.pFileName = (UDINT)&gRetainVar.FileName;
			GPI_ReadRetainVar_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			GPI_ReadRetainVar(&GPI_ReadRetainVar_0);
		
			if( (GPI_ReadRetainVar_0.status == 0) || (GPI_ReadRetainVar_0.status == fiERR_FILE_NOT_FOUND) )	
			{
				if(GPI_ReadRetainVar_0.status == fiERR_FILE_NOT_FOUND)
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_ReadRetainVar - File not found (initial transfer?)" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_ReadRetainVar_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				}
				/* naechster Schritt */
				Step.No = STEP_WAIT;
			}
			else if( GPI_ReadRetainVar_0.status == 14710 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_ReadRetainVar - Variable not found" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_ReadRetainVar_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);				
				/* naechster Schritt */
//				Step.No = STEP_ERROR;
				Step.No = STEP_WAIT;
			}			
			else if( GPI_ReadRetainVar_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_ReadRetainVar - Status=" );
				brsitoa(GPI_ReadRetainVar_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);				
				/* naechster Schritt */
//				Step.No = STEP_ERROR;
				Step.No = STEP_WAIT;
			}
			break;
						
		/****************************************************************/
		/* Warten auf das Startkommando									*/
		/****************************************************************/
		case STEP_WAIT:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT");			
			
			/* TestStatus setzen */
			pUdpAliveData->Test.TestState = WAIT;
			
			/* Soll der Test gestartet werden ? */
			if( (gCmdFromMaster.Data.Cmd == START_SINGLE) || (gCmdFromMaster.Data.Cmd == START_MULTI) || (gCmdFromMaster.Data.Cmd == START_DURATION) )
			{		
				/* hat das auslesen des Retain-Files ein Problem gemacht? */
				if( (gTestConfig.bIgnoreRetainError == 1) ||
					(GPI_ReadRetainVar_0.status == 0) || 
					(GPI_ReadRetainVar_0.status == fiERR_FILE_NOT_FOUND) )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"START test" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);				
					/* Kommando als Status zur�ckgeben */
					gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
					/* aktiven Setupindex zurueckgeben */
					pUdpAliveData->Test.ActiveSetupIdx = gCmdFromMaster.Data.CmdData[1];
					/* Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
					gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;				
					/* Test starten */
					gCmdFromMaster.Status.bBusy = 1;
					gCmdFromMaster.Status.bReseted = 0;
					gCmdFromMaster.Status.bFinished = 0;
					/* TestStatus setzen */
					pUdpAliveData->Test.TestState = TEST_IN_PROGRESS;
					/* Teststartzeit merken */
					DT_TestStart = DTGetTime_0.DT1;
					/* naechster Schritt */
					Step.No = STEP_READ_TEST_SEQ_FILE;
				}
				else
				{
					/* Naechster Schritt */
					Step.No = STEP_ERROR;				
				}
			}
			/* Test komplett zuruecksetzen */
			else if( (gCmdFromMaster.Data.Cmd == RESET) || (gCmdFromMaster.Data.Cmd == RESET_WITHOUT_CON_CHECK) )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg,(UDINT) "RESET testcases" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
				/* Index zuruecksetzen */
				TestIndex = 0;
				/* Listenwiederholungszuehler zuruecksetzen */
				ActRepeatCnt = 0;
				
				/* TestStatus setzen */
				pUdpAliveData->Test.TestState = SETUP;
				pUdpAliveData->Test.ActiveSetupIdx = 255;
				pUdpAliveData->Test.Setup.ActTestCaseCnt = 0;
				pUdpAliveData->Test.Setup.ActTestSystemCnt = 0;
				pUdpAliveData->Test.Setup.bTestFailed = 0;
				pUdpAliveData->Test.Setup.bFinished = 0;

				/* Kommando als Status zurueckgeben */
				gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
				/* aktiven Setupindex zurueckgeben */
				pUdpAliveData->Test.ActiveSetupIdx = gCmdFromMaster.Data.CmdData[1];
				
				/*Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
				gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;
				/* Test initialisieren */
				gCmdFromMaster.Status.bBusy = 1;
				gCmdFromMaster.Status.bReseted = 0;
				gCmdFromMaster.Status.bFinished = 0;
							
				/* beim Reset-Cmd faehrt das Framework einen Restart aus */
				if( bRebootByFrameWork == 0 )
				{
					/* naechster Schritt*/
					Step.No = STEP_INIT_DELETE_AR_LOG;
				}
				else
				{
					/* Merker zuruecksetzen */
					bRebootByFrameWork = 0;
					/* naechster Schritt */
					Step.No = STEP_INIT_SAVE_RETAIN;
				}
			}
			/* Test ist pausiert */
			else if( gCmdFromMaster.Data.Cmd == PAUSE)
			{
				/* Kommando als Status zurueckgeben */
				gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
				/*Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
				gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;
				/* aktiven Setupindex zurueckgeben */
				pUdpAliveData->Test.ActiveSetupIdx = gCmdFromMaster.Data.CmdData[1];

				/* Test initialisieren */
				gCmdFromMaster.Status.bBusy = 0;
				gCmdFromMaster.Status.bReseted = 0;
				gCmdFromMaster.Status.bFinished = 0;
			}
			/* Ergebnisse umkopieren */
			else if( gCmdFromMaster.Data.Cmd == COPY_RESULT )
			{
				/* Kommando als Status zurueckgeben */
				gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;
				/*Interne ID mitgeben, damit bekannt ist, das dieses Kommando angekommen ist */
				gCmdFromMaster.Status.InternalID = gCmdFromMaster.Data.InternalID;
				/* aktiven Setupindex zurueckgeben */
				pUdpAliveData->Test.ActiveSetupIdx = gCmdFromMaster.Data.CmdData[1];
				/* Test initialisieren */
				gCmdFromMaster.Status.bBusy = 1;
				gCmdFromMaster.Status.bReseted = 0;
				gCmdFromMaster.Status.bFinished = 0;
				/* naechster Schritt*/
				Step.No = STEP_COMPLETE_RESULTS;
				
			}			
			break;
		
		/****************************************************************/
		/* Xml-File fuer den Testablauf einlesen						*/
		/****************************************************************/
		case STEP_READ_TEST_SEQ_FILE:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_READ_TEST_SEQ_FILE");			
			
			GPI_SeqReadFile_0.Enable = 1;
			GPI_SeqReadFile_0.Ident = gGPI_TestSequenceIdent;
			GPI_SeqReadFile_0.pFileName = (UDINT)"MappTest.xml";
			GPI_SeqReadFile_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			GPI_SeqReadFile(&GPI_SeqReadFile_0);
			
			/* kein Fehler -> naechster Schritt */
			if( GPI_SeqReadFile_0.Status == 0 ) 
			{
				bNoSequenceFile = 0;
				/* Naechster Schritt */
				Step.No = STEP_GET_TESTCASE;
			}
			/* kein File gefunden */
			else if( GPI_SeqReadFile_0.Status == fiERR_FILE_NOT_FOUND )
			{
				bNoSequenceFile = 1;
				/* Naechster Schritt */
				Step.No = STEP_GET_TESTCASE;
			
			}
			/* Fehler ist auf getreten */
			else if( GPI_SeqReadFile_0.Status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SeqReadFile - Status=" );
				brsitoa(GPI_SeqReadFile_0.Status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
				/* Naechster Schritt */
				Step.No = STEP_ERROR;			
			}
			break;
				
		/****************************************************************/
		/* Testcase holen												*/
		/****************************************************************/
		case STEP_GET_TESTCASE:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_GET_TESTCASE");			
			
			/* wurde Pause gewaehlt */
			if( gCmdFromMaster.Data.Cmd == PAUSE )
			{
				/* TestStatus setzen */
				pUdpAliveData->Test.TestState = TEST_IN_PAUSE;
				break;
			}
				
			GPI_SeqGetTestCase_0.Enable = 1;
			GPI_SeqGetTestCase_0.Ident = gGPI_TestSequenceIdent;
			GPI_SeqGetTestCase_0.Index = TestIndex;
			GPI_SeqGetTestCase_0.pData = (UDINT)&TestCaseData;
			GPI_SeqGetTestCase_0.len = sizeof(TestCaseData);
			GPI_SeqGetTestCase(&GPI_SeqGetTestCase_0);			
			
			/* kein Fehler */
			if( GPI_SeqGetTestCase_0.Status == 0 )
			{
				/* Steuerstruktur des Testcases(Task) holen */	
				pTestControl = (TestSeqTestCase_typ*)GPI_SeqGetTestCase_0.pCaseData;	
				/* ist der gefundene Testcase nicht als parallel Konfiguriert und es laeuft schon ein Testcase */
				if( (pTestControl->Settings.bParallelUsePossible == 0) && (gActiveTestCases != 0) )
				{					
					/* Testindex wieder zuruecksetzen auf den letzten aktiven Test */
					TestIndex--;	
					/* Naechster Schritt */
					Step.No = STEP_MULTI_WAIT_FOR_FINISH;
				}
				else
				{
					/* naechster Schritt */
					Step.No = STEP_SAVE_RETAIN;
				}
			}
			/* keine weiteren Tests vorhanden */
			else if(GPI_SeqGetTestCase_0.Status == errGPI_TEST_SEQ_WRONG_INDEX )
			{
				/* sind noch Tests aktiv? */
				if( gActiveTestCases != 0 )
				{					
					/* Naechster Schritt */
					Step.No = STEP_MULTI_WAIT_FOR_FINISH;
				}
				else
				{
				
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcases finished - Repeat = " );
					brsitoa(ActRepeatCnt+1, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0,(UDINT)"TestControl", (UDINT)&LogMsg, 0);	
				
					/* Index wieder auf Null setzen */
					TestIndex = 0;
									
					/* sind Wiederholungen gewuenscht? */
					if( (gCmdFromMaster.Data.Cmd == START_MULTI ) || (gCmdFromMaster.Data.Cmd == START_DURATION) ||
						((gCmdFromMaster.Data.Cmd == START_SINGLE) && (bStartedAsMulti == 1)) )
					{
						/* Merker zur�cksetzen */
						bStartedAsMulti = 0;
						/* Zaehler erh�hen */
						ActRepeatCnt++;
						pUdpAliveData->Test.Setup.ActTestSystemCnt++;

						/* sind alle Wiederholungen abgearbeitet -> Test beenden */
						if( (ActRepeatCnt >= gCmdFromMaster.Data.CmdData[0]-1) && (gCmdFromMaster.Data.Cmd == START_MULTI) )
						{				
							/* Naechster Schritt */
							Step.No = STEP_FINISH_START_CMD;
						}
					}	
					/* Test beenden */
					else 
					{				
						/* Zaehler erhoehen */
						ActRepeatCnt++;
						pUdpAliveData->Test.Setup.ActTestSystemCnt++;
						/* Naechster Schritt */
						Step.No = STEP_FINISH_START_CMD;
					}
				}
			}
			/* keine Tests vorhanden */
			else if(GPI_SeqGetTestCase_0.Status == errGPI_TEST_SEQ_NO_DATA )
			{
				/* Naechster Schritt */
				Step.No = STEP_FINISH_START_CMD;			
			}	
			/* Fehler ist auf getreten */
			else if( GPI_SeqGetTestCase_0.Status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SeqGetTestCase - Status=" );
				brsitoa(GPI_SeqGetTestCase_0.Status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
				/* Naechster Schritt */
				Step.No = STEP_ERROR;			
			}
			break;			

		/**********************************************************************/
		/* Retainvariablen speichern										  */
		/**********************************************************************/
		case STEP_SAVE_RETAIN:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SAVE_RETAIN");
				
			GPI_SaveRetainVarEx_0.bEnable = 1;
			GPI_SaveRetainVarEx_0.pIdent = gRetainVar.Ident;
			GPI_SaveRetainVarEx_0.pFileName = (UDINT)&gRetainVar.FileName;
			GPI_SaveRetainVarEx_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
//			brsstrcpy( (UDINT)&GPI_SaveRetainVarEx_0.PvNameVarList, (UDINT)"gRetainVar.VarName");
			GPI_SaveRetainVarEx_0.Option = GPI_RETAIN_SAVETYPE_MEMORY;
			GPI_SaveRetainVarEx(&GPI_SaveRetainVarEx_0);			
			
			if( GPI_SaveRetainVarEx_0.status != 65535)
			{
				if( GPI_SaveRetainVarEx_0.status != 0 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SaveRetainVarEx - Status=" );
					brsitoa(GPI_SaveRetainVarEx_0.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0,(UDINT)"TestControl", (UDINT)&LogMsg, 0);	
					ERRxwarning(GPI_SaveRetainVarEx_0.status,0,"GPI_RetainVarEx: Fehler beim Erstellen");	// Ersetzen, FUB f�llt mit AS6.0 weg
				}
				
				/* beim ersten Testcase verfuegbaren Speicherplatz ueberpruefen */
				if( TestIndex == 0 )
				{
					if( gTestConfig.MemCheck.MinMemSize == 0 )
					{
						/* naechster Schritt */
						Step.No = STEP_MULTI_START_TESTCASE;
					}
					else
					{
						/* naechster Schritt */
						Step.No = STEP_CHECK_MEMSIZE;
					}
				}
				else
				{
					/* Kommando senden */
					Step.No = STEP_MULTI_START_TESTCASE;
				}
			}
			break;						

		/**********************************************************************/
		/* Verfuegbaren Speicherplatz ueberpruefen							  */
		/**********************************************************************/
		case STEP_CHECK_MEMSIZE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CHECK_MEMSIZE");

			DevMemInfo_0.enable = 1;
			DevMemInfo_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			DevMemInfo(&DevMemInfo_0);
			
			if( DevMemInfo_0.status == 0 )
			{				
				/* ist noch genuegend Speicher vorhanden bzw keine Grenze festgelegt */
				if( (DevMemInfo_0.freemem >= gTestConfig.MemCheck.MinMemSize) || (gTestConfig.MemCheck.MinMemSize == 0) )
				{
					/* naechster Schritt */
					Step.No = STEP_MULTI_START_TESTCASE;
				}
				else
				{
					/* Speicher ist zu klein -> Test Abbruch */
					TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"Memcheck", 0, TASK_CLASS_4);
					TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" to less free memory on the target -> test aborted", 0, TASK_CLASS_4);				
					/* Text fuer Logbucheintrag erstellen ( Status mitausgeben)*/
					brsstrcpy( (UDINT)&TestDescription, (UDINT)" configured minimal free memory: ");
					brsitoa(  gTestConfig.MemCheck.MinMemSize, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&TestDescription, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&TestDescription, (UDINT)"Bytes, actual free memory:");
					brsitoa( DevMemInfo_0.freemem, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&TestDescription, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&TestDescription, (UDINT)"Bytes");
					/* Eintrag erstellen */
					Status = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&TestDescription, 0, TASK_CLASS_4);
					TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);				
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"memcheck fail, free memory[Byte]:" );
					brsitoa(DevMemInfo_0.freemem, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);						
					/* naechster Schritt */
					Step.No = STEP_FINISH_START_CMD;
				}
			}	
			else if( DevMemInfo_0.status == fiERR_SYSTEM )
			{
				/* Speicher kann nicht ueberprueft werden  -> trotzdem weitermachen */
				TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"Memcheck", 0, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)" DevMemInfo_0.status = ");
				brsitoa( DevMemInfo_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)", FileIoGetSysError() = ");
				brsitoa( FileIoGetSysError(), (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				/* Eintrag erstellen */
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevMemInfo_0.status, (UDINT)"TestControl", (UDINT)&Description, 0);
				TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);				
				
				/* naechster Schritt */
				Step.No = STEP_MULTI_START_TESTCASE;
			}							
			else if( DevMemInfo_0.status != 65535 )
			{
				/* Speicher kann nicht ueberprueft werden -> trotzdem weitermachen */
				TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"Memcheck", 0, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)" DevMemInfo_0.status = ");
				brsitoa( DevMemInfo_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				/* Eintrag erstellen */
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevMemInfo_0.status, (UDINT)"TestControl", (UDINT)&Description, 0);
				TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);				
				/* Naechster Schritt */
				Step.No = STEP_MULTI_START_TESTCASE;
			}
			break;
											
		/****************************************************************/
		/* Testcase Starten												*/
		/****************************************************************/
		case STEP_MULTI_START_TESTCASE:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_MULTI_START_TESTCASE");			
			
			/* TestStatus setzen */
			pUdpAliveData->Test.TestState = TEST_IN_PROGRESS;
			
			/* wurden Testdaten gefunden */
			if( GPI_SeqGetTestCase_0.pCaseData != 0 )
			{
				/* Steuerstruktur des Testcases(Task) holen */	
				pTestControl = (TestSeqTestCase_typ*)GPI_SeqGetTestCase_0.pCaseData;	
				
				/* Daten merken, einen freien Platz in der Liste finden */
				for(j=0;j<sizeof(CaseDataAdr)/sizeof(CaseDataAdr[0]);j++)
				{
					/* ist der Platz frei? */
					if( CaseDataAdr[j] == 0)
					{
						/* Adresse eintragen */
						CaseDataAdr[j] = GPI_SeqGetTestCase_0.pCaseData;
						break;
					}
				}
			
				/* Endlos? */
				/* sind Wiederholungen gewuenscht? */
				if( (gCmdFromMaster.Data.Cmd == START_MULTI ) || (gCmdFromMaster.Data.Cmd == START_DURATION) || (bStartedAsMulti == 1) )
				{
					pTestControl->CmdData.bEndless = 1;
					/* Merker setzen */
					bStartedAsMulti = 1;	
				}
				else
				{
					pTestControl->CmdData.bEndless = 0;			
				}
				
				/* Setup-ID uebergeben */
				pTestControl->CmdData.SetupIdx = gCmdFromMaster.Data.CmdData[1];
						
				/* Wiederholungen uebergeben */
				pTestControl->CmdData.CntRepeat = TestCaseData.RepeatCnt;
				/* internen Zaehler zuruecksetzen */
				pTestControl->Intern.Var1 = 1;
				/* Test starten */
				pTestControl->Cmd.bStart = 1;

				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcase *" );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&pTestControl->Settings.Name);
				brsstrcat( (UDINT)&LogMsg, (UDINT)"* started" );
				if( pTestControl->CmdData.bEndless == 1 )
					brsstrcat( (UDINT)&LogMsg, (UDINT)" (with EndlessMode - " );
				else	
					brsstrcat( (UDINT)&LogMsg, (UDINT)" (without EndlessMode - " );
				
				brsitoa( pTestControl->Status.ActCntRepeat, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
			
				/* darf zum aktuellen Test noch weiterer gestartet werden? */
				if( (pTestControl->Settings.bParallelUsePossible == 1) && (gTestConfig.TestCase.bParallelRun == 1) )
				{
					brsstrcat( (UDINT)&LogMsg, (UDINT)" - parallel start possible)" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
					/* naechsten Testcase holen */
					TestIndex++;	
					/* Naechster Schritt */
					Step.No = STEP_GET_TESTCASE;			
				}
				else
				{
					brsstrcat( (UDINT)&LogMsg, (UDINT)" - parallel start not possible, because " );
					
					if( gTestConfig.TestCase.bParallelRun == 0 )
						brsstrcat( (UDINT)&LogMsg, (UDINT)" gTestConfig.TestCase.bParallelRun = 0)" );
					else
						brsstrcat( (UDINT)&LogMsg, (UDINT)" TestControl.Settings.bParallelUsePossible = 0)" );
						
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0,(UDINT)"TestControl", (UDINT)&LogMsg, 0);
					/* Naechster Schritt */
					Step.No = STEP_MULTI_WAIT_FOR_FINISH;
				}
			}
			else
			{
				/* Naechster Schritt */
				Step.No = STEP_ERROR;			
			}
			break;				
													
		/****************************************************************/
		/* warten, bis Testcase beendet									*/
		/****************************************************************/
		case STEP_MULTI_WAIT_FOR_FINISH:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_MULTI_WAIT_FOR_FINISH");			

			/* Merker zuruecksetzen */
			bAllStartedTestsFinished = 1;
					
			/* Testgesamtstatus ermitteln */
			ResultState = GetTestResult(gLogIdent);
			
			if( ResultState == TEST_STATE_PASSED )
			{
				/* Testergebnis an MasterCPU uebergeben */
				pUdpAliveData->Test.Setup.bTestFailed = 0;
			}
			else
			{
				/* Testergebnis an MasterCPU uebergeben */
				pUdpAliveData->Test.Setup.bTestFailed = 1;
			}	
									
			/* alle aktive Tests durchgehen */
			for(j=0;j<sizeof(CaseDataAdr)/sizeof(CaseDataAdr[0]);j++)
			{
				/* Testdaten vorhanden? */
				if( CaseDataAdr[j] != 0)
				{
					/* Merker setzen */
					bAllStartedTestsFinished = 0;
				
					/* Steuerstruktur des Testcases(Task) holen */	
					pTestControl = (TestSeqTestCase_typ*)CaseDataAdr[j];	
					
					/* wurde Pause gewuehlt */	
					if( gCmdFromMaster.Data.Cmd == PAUSE )
						pTestControl->Cmd.bPause = 1;
					else
						pTestControl->Cmd.bPause = 0;				
					
					/* MIT TestSequenceFile: sind die Wiederholungen abgearbeitete und der aktuelle Testlauf ist fertig */
					if( (bNoSequenceFile == 0 ) && 
						(pTestControl->Cmd.bStart == 0) && 
						(pTestControl->Status.bFinished == 1) )
					{					
						/* soll der Endlosmodus beendet werden? */
						if( pTestControl->Status.bFatalError == 1 )
						{
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcase *" );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&pTestControl->Settings.Name);
							brsstrcat( (UDINT)&LogMsg, (UDINT)"* -> FATAL ERROR" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
							/* Naechster Schritt */
							Step.No = STEP_ERROR;
						}		
					
						/* alle Testdurchaeufe beendet?*/
						if( pTestControl->Intern.Var1 >= TestCaseData.RepeatCnt ) 						
						{			
							/* Test aus der Liste entfernen */
							CaseDataAdr[j] = 0;	
						}
						else
						{
							/* Zaehler erhoehen */
							pTestControl->Intern.Var1++;
							/* Test nochmal starten */
							pTestControl->Cmd.bStart = 1;
						}		
					}
					/* OHNE TestSequenceFile: ist der Testcase fertig */
					else if( (bNoSequenceFile == 1 ) && 
						(pTestControl->Cmd.bStart == 0) && 
						(pTestControl->Status.bFinished == 1) )
					{
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcase *" );
						brsstrcat( (UDINT)&LogMsg, (UDINT)&pTestControl->Settings.Name);
						brsstrcat( (UDINT)&LogMsg, (UDINT)"* finished - " );
						brsitoa( pTestControl->Status.ActCntRepeat, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);						
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);					
						
						/* soll der Endlosmodus beendet werden? */
						if( pTestControl->Status.bFatalError == 1 )
						{
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcase *" );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&pTestControl->Settings.Name);
							brsstrcat( (UDINT)&LogMsg, (UDINT)"* -> FATAL ERROR" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
							/* Naechster Schritt */
							Step.No = STEP_ERROR_FATAL_LOG_FINISH;
						}
						/* Test aus der Liste entfernen */
						CaseDataAdr[j] = 0;			
					}
				}
			}
			
			/* sind alle gestarteten Tests fertig und alle Eintraege sind ins xml-File abgesetzt */
			if( (bAllStartedTestsFinished == 1) && (IsBufferEmpty( gLogIdent ) == ERR_LOG_BUFFER_EMPTY) )
			{
				/* naechsten Testcase holen */
				TestIndex++;	
				/* Naechster Schritt */
				Step.No = STEP_GET_TESTCASE;			
			}		
			break;
								
		/****************************************************************/
		/* Test abbrechen												*/
		/****************************************************************/
		case STEP_TEST_CANCEL:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_TEST_CANCEL");	

			/* TestStatus setzen */
			pUdpAliveData->Test.TestState = CANCELED;
						
			/* alle aktive Tests durchgehen */
			for(j=0;j<sizeof(CaseDataAdr)/sizeof(CaseDataAdr[0]);j++)
			{
				/* ist eine Test aktiv? */
				if(CaseDataAdr[j] != 0 )			
				{
					/* Steuerstruktur des Testcases(Task) holen */	
					pTestControl = (TestSeqTestCase_typ*)CaseDataAdr[j];	
					
					/* Stop-Kommando an den Test */
					pTestControl->Cmd.bStop = 1;
					/* Anderer Kommandos abbrechen */
					pTestControl->Cmd.bStart = 0;		
					pTestControl->Cmd.bReset = 0;		
					pTestControl->Cmd.bPause = 0;	
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcase *" );
					brsstrcat( (UDINT)&LogMsg, (UDINT)&pTestControl->Settings.Name);
					brsstrcat( (UDINT)&LogMsg, (UDINT)"* -> Cmd CANCEL set" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				}			
			}
			/* Naechster Schritt */
			Step.No = STEP_WAIT_CANCEL;					
				
			break;
			
		/****************************************************************/
		/* warten, bis der Test gestoppt wurde							*/
		/****************************************************************/
		case STEP_WAIT_CANCEL:
			/* Steptext eintragen */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_CANCEL");	

			/* Merker setzen */
			bAllStartedTestsFinished = 1;
			
			/* alle aktive Tests durchgehen */
			for(j=0;j<sizeof(CaseDataAdr)/sizeof(CaseDataAdr[0]);j++)
			{
				/* ist eine Test aktiv? */
				if(CaseDataAdr[j] != 0 )			
				{

					/* Merker setzen */
					bAllStartedTestsFinished = 0;

					/* Steuerstruktur des Testcases(Task) holen */	
					pTestControl = (TestSeqTestCase_typ*)CaseDataAdr[j];	
		
					/* ist der Test beendet/gestoppt */			
					if( pTestControl->Status.bFinished == 1 )
					{
						brsstrcpy( (UDINT)&LogMsg, (UDINT)"Testcase *" );
						brsstrcat( (UDINT)&LogMsg, (UDINT)&pTestControl->Settings.Name);
						brsstrcat( (UDINT)&LogMsg, (UDINT)"* -> Cmd CANCEL finished" );
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
						/* Test ist gestoppt */
						CaseDataAdr[j] = 0;
					}
				}			
			}
			
			/* sind alle gestarteten Tests fertig? */
			if( bAllStartedTestsFinished == 1)			
			{
				/* naechster Schritt */
				Step.No = STEP_FINISH_START_CMD;			
			}												
			break;
			
		/***********************************************/
		/* START-Kommando beenden					   */
		/***********************************************/
		case STEP_FINISH_START_CMD:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_FINISH_START_CMD");

			/* Status setzen und Schrittkette zur�cksetzen */
			gCmdFromMaster.Status.bBusy = 0;	
			gCmdFromMaster.Status.bFinished = 1;	
			gCmdFromMaster.Status.bTimeOut = 0;
			/* Kommando zur�cksetzen */
			gCmdFromMaster.Data.Cmd = 0;											
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"Test FINISHED", 0);
			/* naechster Schritt */
			Step.No = STEP_WAIT;			
														
			break;		
			
		/************************************************/
		/* Testabschluss starten und warten bis beendet */
		/************************************************/
		case STEP_COMPLETE_RESULTS:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_COMPLETE_RESULTS");
			
			if( FinishStep.No == STEP_WAIT_FINISH )
			{
				/* Kommando setzen */
				bTestCompleteFiles = 1;
				/* naechster Schritt */
				Step.No = STEP_WAIT_COMPLETE_RESULTS;			
			}	
			break;

		/************************************************/
		/* Testabschluss starten und warten bis beendet */
		/************************************************/
		case STEP_WAIT_COMPLETE_RESULTS:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_COMPLETE_RESULTS");			
			
			if( bTestCompleteFiles == 0 )
			{		
				/* Status setzen und Schrittkette zuruecksetzen */
				gCmdFromMaster.Status.bBusy = 0;	
				gCmdFromMaster.Status.bFinished = 1;	
				gCmdFromMaster.Status.bTimeOut = 0;
				/* Kommando zuruecksetzen */
				gCmdFromMaster.Data.Cmd = 0;											
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"Results COMPLETED and TRANFERED", 0);
				/* naechster Schritt */
				Step.No = STEP_WAIT;				
			}
			break;
					
					
/****************************************************************/
/* TEST INITIALISIERUNG ANFANG									*/
/****************************************************************/

		/****************************************/
		/* aktuelle AR-Logbuecher loeschen		*/
		/****************************************/
		case STEP_INIT_DELETE_AR_LOG:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_DELETE_AR_LOG"); 				
			
			DeleteArLog_0.enable = 1;
			DeleteArLog_0.ArLogAccessSecurity = 1;
			DeleteArLog_0.ArLogConnectivity = 1;
			DeleteArLog_0.ArLogFieldbus = 1;
			DeleteArLog_0.ArLogFirewall = 1;
			DeleteArLog_0.ArLogGmc = 1;
			DeleteArLog_0.ArLogMapp = 1;
			DeleteArLog_0.ArLogMotion = 1;
			DeleteArLog_0.ArLogRedundancy = 1;
			DeleteArLog_0.ArLogSafety = 1;
			DeleteArLog_0.ArLogSystem = 1;
			DeleteArLog_0.ArLogTextSystem = 1;
			DeleteArLog_0.ArLogUser = 1;
			DeleteArLog_0.ArLogUnitSystem = 1;
			DeleteArLog_0.ArLogVisualisation = 1;
			DeleteArLog(&DeleteArLog_0);
			
			/* Status auswerten */
			if( DeleteArLog_0.status != 65535 )
			{	
				bRebootByFrameWork = 1;
				/* nur beim ersten Reset alle Retain l�schen */
				if( gCmdFromMaster.Data.CmdData[1] == 255 )
				{
					/* alle Retainvariablen nullen */
					brsmemset( (UDINT)gRetainVar.VarName,0, sizeof(gRetainVar.VarName));
					/* nur Rebootflag merken */
					brsstrcpy( (UDINT)&gRetainVar.VarName[0], (UDINT)"TestContro:bRebootByFrameWork");
				}
				/* naechster Schritt */
				Step.No = STEP_INIT_SAVE_RETAIN;					
			}				
			break;

		/**********************************************************************/
		/* Retainvariablen speichern										  */
		/**********************************************************************/
		case STEP_INIT_SAVE_RETAIN:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_SAVE_RETAIN");

			GPI_SaveRetainVarEx_0.bEnable = 1;
			GPI_SaveRetainVarEx_0.pIdent = gRetainVar.Ident;
			GPI_SaveRetainVarEx_0.pFileName = (UDINT)&gRetainVar.FileName;
			GPI_SaveRetainVarEx_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;				
//			brsstrcpy( (UDINT)&GPI_SaveRetainVarEx_0.PvNameVarList, (UDINT)"gRetainVar.VarName");
			GPI_SaveRetainVarEx_0.Option = GPI_RETAIN_SAVETYPE_MEMORY;
			GPI_SaveRetainVarEx(&GPI_SaveRetainVarEx_0);
			
			if( GPI_SaveRetainVarEx_0.status == 0 )
			{
				if( bRebootByFrameWork == 1 )
				{
					if( gCmdFromMaster.Data.Cmd == RESET_WITHOUT_CON_CHECK )
					{
						SYSreset(1,2);	
						Step.No = 99;	// SYSreset nur einmal ausf�hren			
					}
					else
					{
						/* Kaltstart ausf�hren */
						gCmdToMaster.Data.Cmd = COLDRESTART_CPU;
						gCmdToMaster.bSend = 1;
					}
					/* naechster Schritt */		
					Step.No = STEP_INIT_WAIT_COLDRESTART;
				}
				else
				{
					/* naechster Schritt */		
					Step.No = STEP_INIT_RESET_ALL_TESTCASES;
				}
			}
			else if( GPI_SaveRetainVarEx_0.status != 65535)
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SaveRetainVarEx(TestReset) - Status=" );
				brsitoa(GPI_SaveRetainVarEx_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
									
				ERRxwarning(GPI_SaveRetainVarEx_0.status,0, "GPI_RetainVar:Fehler beim Erstellen");	// Ersetzen, FUB f�llt mit AS6.0 weg
				Step.No = STEP_ERROR;								
			}
			break;	
								
		/**********************************************************************/
		/* Auf Kaltstart warten 											  */
		/**********************************************************************/
		case STEP_INIT_WAIT_COLDRESTART:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_WAIT_COLDRESTART");
			
			/* Warten auf Reboot */
			break;	
	
		/************************************************************/
		/* alle Testcases resetten 									*/
		/************************************************************/
		case STEP_INIT_RESET_ALL_TESTCASES:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_RESET_ALL_TESTCASES"); 		

			/* TestStatus setzen */
			pUdpAliveData->Test.TestState = SETUP;
			
			GPI_SeqResetTestCase_0.Enable = 1;
			GPI_SeqResetTestCase_0.Ident = gGPI_TestSequenceIdent;
			GPI_SeqResetTestCase(&GPI_SeqResetTestCase_0);	

			/* Status asuwerten */
			if( GPI_SeqResetTestCase_0.Status == 0 )
			{
				/* naechster Schritt */
				Step.No = STEP_INIT_DELETE_DIR;						
			}
			else if( GPI_SeqResetTestCase_0.Status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SeqResetTestCase - Status=" );
				brsitoa(GPI_SeqResetTestCase_0.Status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			break;
			
		/************************************************************/
		/* Verzeichnis loeschen, damit alle Logfiles geloescht sind	*/
		/************************************************************/
		case STEP_INIT_DELETE_DIR:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_DELETE_DIR"); 		
	
			DirDeleteEx_0.enable = 1;
			DirDeleteEx_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			DirDeleteEx_0.pName = (UDINT)&gTestConfig.LogDir;
			DirDeleteEx(&DirDeleteEx_0);
			
			/* Status asuwerten */
			if( (DirDeleteEx_0.status == 0) || (DirDeleteEx_0.status == fiERR_DIR_NOT_EXIST) )
			{
				/* naechster Schritt */
				Step.No = STEP_INIT_CREATE_DIR;						
			}
			else if( DirDeleteEx_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirDeleteEx - Status=" );
				brsitoa(DirDeleteEx_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirDeleteEx_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			break;
			
		/****************************************/
		/* Verzeichnis erstellen 				*/
		/****************************************/
		case STEP_INIT_CREATE_DIR:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_CREATE_DIR"); 		
			
			DirCreate_0.enable = 1;
			DirCreate_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			DirCreate_0.pName = (UDINT)&gTestConfig.LogDir;
			DirCreate(&DirCreate_0);
			
			if( DirCreate_0.status == 0 )
			{
				/* naechster Schritt */
				Step.No = STEP_INIT_CREATE_LOG_FILE;
			}
			else if( DirCreate_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirCreate - Status=" );
				brsitoa(DirCreate_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirCreate_0.status, (UDINT)"TestControl",  (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			break;					
							
		/****************************************/
		/* Logbuch erzeugen  					*/
		/****************************************/
		case STEP_INIT_CREATE_LOG_FILE:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_CREATE_LOG_FILE"); 	
			
			/* Logfile neu erstellen */
			 TestLogNewFileStatus = TestLogNewFile( (UDINT)&gLogFileName, (UDINT)&gTestConfig.FileDeviceName, (UDINT)&gInfoStruct, LOG_OPTION_OW_FILE, gLogIdent);
			
			/* kein Fehler */
			if( TestLogNewFileStatus == 0 )
			{
				/* naechster Schritt */
				Step.No = STEP_INIT_SAVE_BUILD_INFO;	
			}
			else if( TestLogNewFileStatus != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"TestLogNewFile - Status=" );
				brsitoa(TestLogNewFileStatus, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}
			break;				

		/****************************************/
		/* Build Informationen eintragen		*/
		/****************************************/
		case STEP_INIT_SAVE_BUILD_INFO:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_INIT_SAVE_BUILD_INFO"); 					
			
			/* Build-Information zusammenstellen und ins XML-LogFile eintragen */
			TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"BuildInformation", 0, TASK_CLASS_4);

			/* Informationen ueber die Variable einholen */
			/* die hier gesuchte Variable muss vom Typ "GPI_type" sein */
			/* der Typ "GPI_type" wird automatisch von einem Script erstellt und enthaelt wichtige Build-Daten */
			Status = PV_ninfo("gBuildInfo", &DataTyp, &DataLen, &ItemCnt);
			
			/* kein Fehler und der Datentyp passt */
			if( (Status == 0) && (DataTyp == 0) )
			{
				/* Schleife ueber alle */
				for( Index=0; Index < ItemCnt; Index++)	
				{
					/* ein Element der Struktur ermitteln */
					Status = PV_item("gBuildInfo", Index, (char*)&ItemName);
					
					/* kein Fehler */
					if( Status == 0 )
					{
						/* Header Variablen nicht eintragen , gekennzeichnet mit "GPI_AS_H_..." als Variablenname */
						if( brsmemcmp( (UDINT)&ItemName, (UDINT)"GPI_AS_H_", 8) != 0 ) 
						{
							/* Strukturvariable zusammensetzen */
							brsstrcpy( (UDINT)&PvName, (UDINT)"gBuildInfo.");
							brsstrcat( (UDINT)&PvName, (UDINT)&ItemName);
							
							Status = PV_xgetadr( (char*)&PvName, &PvAdr, &DataLen);
							/* kein Fehler */
							if( Status ==  0 )
							{
								/* Information �ber Variable einholen */
								Status = PV_ninfo((char*)&PvName, &DataTyp, &DataLen, &ItemCnt2 );
								
								/* kein Fehler, der Datentyp passt (STRING) und der Strings passt noch in die andere Variable */
								if( (Status ==  0) && (DataTyp == 9) && ( (sizeof(Description)-brsstrlen((UDINT)&Description)) > brsstrlen((UDINT)PvAdr) ) )
								{
									brsstrcpy( (UDINT)&Description, (UDINT)&ItemName);
									brsstrcat( (UDINT)&Description, (UDINT)": ");
									brsstrcat( (UDINT)&Description, (UDINT)PvAdr);
									TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
									
								}
								else
								{
									/* Fehler beim Umkopieren */
									TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" Fehler beim Umkopieren", 0, TASK_CLASS_4);
									break;									
								}
							}
							else
							{
								/* Fehler bei PV_xgetadr */
								TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" Fehler bei PV_xgetadr", 0, TASK_CLASS_4);
								break;
							}
						}
					}
					else
					{
						/* Fehler beim PV_item */
						TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" Fehler bei PV_item", 0, TASK_CLASS_4);
						break;
					}
				}
			}
			else
			{
				/* Fehler beim PV_ninfo */
				TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" Fehler bei PV_ninfo", 0, TASK_CLASS_4);
				break;
			}				
			/* Framework-Version eintragen */
			brsstrcpy( (UDINT)&Description, (UDINT)"GPI_Framework: ");
			brsstrcat( (UDINT)&Description, (UDINT)gFW_Version);
			TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
	
				
			TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);				

			/* Kommando fertig abgearbeitet */
			gCmdFromMaster.Status.bBusy = 0;
			gCmdFromMaster.Status.bFinished = 1;
			gCmdFromMaster.Status.bReseted = 1;
			/* Kommando zuruecksetzen */
			gCmdFromMaster.Data.Cmd = 0;
			
			/* naechster Schritt */
			Step.No = STEP_WAIT;									

			break;

		/****************************************************************/
		/* Fehler														*/
		/****************************************************************/
		case STEP_ERROR_FATAL_LOG_FINISH:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR_FATAL_LOG_FINISH"); 					
			
			if( FinishStep.No == STEP_WAIT_FINISH )
			{
				/* Kommando setzen */
				bTestCompleteFiles = 1;
				/* naechster Schritt */
				Step.No = STEP_ERROR_FATAL_WAIT_COMPLETE_RESULTS;			
			}	
			break;

		/************************************************/
		/* Testabschluss starten und warten bis beendet */
		/************************************************/
		case STEP_ERROR_FATAL_WAIT_COMPLETE_RESULTS:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR_FATAL_WAIT_COMPLETE_RESULTS");			
			
			if( bTestCompleteFiles == 0 )
			{		
				/* Status setzen und Schrittkette zuruecksetzen */
				gCmdFromMaster.Status.bBusy = 0;	
				gCmdFromMaster.Status.bFinished = 1;	
				gCmdFromMaster.Status.bTimeOut = 0;
				/* Kommando zuruecksetzen */
				gCmdFromMaster.Data.Cmd = 0;											
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"Results COMPLETED and TRANFERED", 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			break;			
					
		/****************************************************************/
		/* Fehler														*/
		/****************************************************************/
		case STEP_ERROR:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR"); 					
		
			if(	gCmdFromMaster.Status.bError == 0 )
			{			
				/* Steptext eintragen */
				brsstrcpy( (UDINT)&ErrorStep.Text, (UDINT)&Step.Text);			
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR");
				/* Loggereintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"Fatal Error in Step " );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&ErrorStep.Text);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);					
			}
			/* TestStatus setzen */
			pUdpAliveData->Test.TestState = ERROR;	
			
			pUdpAliveData->Test.Setup.bTestFailed = 1;
			pUdpAliveData->Test.Setup.bFinished = 1;

			/* etwaige Kommandos als ERROR bestaetigen */
			gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;								
			gCmdFromMaster.Status.bFinished = 1;
			gCmdFromMaster.Status.bError = 1;
			
			break;				
	}
	
/****************************************************************/
/* TEST INITIALISIERUNG ENDE									*/
/****************************************************************/			

/****************************************************************/
/* TEST ABSCHLUSS START											*/
/****************************************************************/
	switch(FinishStep.No)
	{
		/*********************************************/
		/* Warten auf Kommando zum Logfiles-abschlu� */
		/*********************************************/
		case STEP_WAIT_FINISH:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_WAIT_FINISH"); 

			if( bTestCompleteFiles == 1	)
			{
				/* TestStatus setzen */
				pUdpAliveData->Test.TestState = COMPLETE_TEST;
				/* Status zuruecksetzen */
				bTestCompleteFilesFinished = 0;
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_OPEN_XML_LOG;
			}
			break;
			
		/******************************************/
		/* Test starten, Logbucheintrag erstellen */
		/******************************************/
		case STEP_FINISH_OPEN_XML_LOG:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_OPEN_XML_LOG"); 

							
			/* XML-File �ffnen */
			OpenStatus = TestLogOpenFile( (UDINT)&gLogFileName, (UDINT)&gTestConfig.FileDeviceName, 0, gLogIdent);
			
			/* kein Fehler aufgetreten */
			if( (OpenStatus == 0) || (OpenStatus == ERR_LOG_FILE_ALREADY_OPEN) || (OpenStatus == ERR_LOG_CLOSE_MARK_NOT_FOUND) )
			{
				/* falls keine Testcases vorhanden sind, hier in den Logger eintragen */
				if( GPI_SeqGetTestCase_0.Status == errGPI_TEST_SEQ_NO_DATA )
				{
					TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"NoTestCases", 0, TASK_CLASS_4);
					TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" !!!no testcasedata found!!!", 0, TASK_CLASS_4);
					TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)"REASON 1: mabye testcasese not mapped in the software-configuraton", 0, TASK_CLASS_4);
					TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)"REASON 2: testcase-configurationfile is empty", 0, TASK_CLASS_4);
					TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);	
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"no testcases found" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				}
				
				/*"Testcase" starten */
				TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"TestFinish", 0, TASK_CLASS_4);
				
				i=0;					
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_GET_SYSTEMDUMP;
			}
			else if( OpenStatus != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"TestLogOpenFile - Status=" );
				brsitoa(OpenStatus, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_DEV_LINK_MASTER;		
			}
			break;
			
		/********************************************/
		/* Systemdump erstellen						*/
		/********************************************/
		case STEP_FINISH_GET_SYSTEMDUMP:	
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_GET_SYSTEMDUMP");
			
			brsstrcpy( (UDINT)&SdmFileName, (UDINT)&gTestConfig.LogDir);
			brsstrcat( (UDINT)&SdmFileName, (UDINT)"\\SdmDump");
			
			SdmSystemDump_0.enable = 1;
			SdmSystemDump_0.configuration = sdm_SYSTEMDUMP_DATA;
			SdmSystemDump_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			SdmSystemDump_0.pFile = (UDINT)&SdmFileName;
			SdmSystemDump_0.pParam = (UDINT)"system_general,system_memory,system_timing,system_cpu_usage,software,hardware,motion,logger,profiler" ;
			SdmSystemDump(&SdmSystemDump_0);				
			
			if( SdmSystemDump_0.status == 0 )
			{							
				/* Text f�r Logbucheintrag erstellen ( Status mitausgeben)*/
				brsstrcpy( (UDINT)&TestDescription, (UDINT)"SdmSystemDump() -> PASS");
				/* Eintrag erstellen */
				Status = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&TestDescription, 0, TASK_CLASS_4);
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"create systemdump ok" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_XML_LOG_END;
			}
			else if(SdmSystemDump_0.status != 65535) 			
			{
				/* Text f�r Logbucheintrag erstellen ( Status mitausgeben)*/
				brsstrcpy( (UDINT)&TestDescription, (UDINT)"SdmSystemDump(): error while creating systemdump (Status = ");
				brsitoa( SdmSystemDump_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&TestDescription, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&TestDescription, (UDINT)" ) -> FAILED");
				/* Eintrag erstellen */
				Status = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&TestDescription, 0, TASK_CLASS_4);
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"SdmSystemDump, Status=" );
				brsitoa(SdmSystemDump_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_XML_LOG_END;							
			}
			break;		
					
		/************************************************************/
		/* Logbuch abschliessen										*/
		/************************************************************/
		case STEP_FINISH_XML_LOG_END:				
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_XML_LOG_END"); 

			Status = TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);				
			Status = TestLogEntry( gLogIdent, LOG_TYPE_TEST_END, (UDINT)"", 0, TASK_CLASS_4);				
			
			/* naechster Schritt */
			FinishStep.No = STEP_FINISH_WAIT_LOG_EMPTY;	
			break;							
						
		/************************************************************/
		/* Warten bis Logbuch-Buffer leer ist						*/
		/************************************************************/
		case STEP_FINISH_WAIT_LOG_EMPTY:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_WAIT_LOG_EMPTY"); 
			
			BufferStatus = IsBufferEmpty(gLogIdent);
			
			if( BufferStatus != ERR_LOG_BUFFER_NOT_EMPTY )
			{
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_LOG_FILE_CLOSE;
			}
			break;

		/**********************************************************************/
		/* einen FileClose mit dem Log-File machen (sonst Problem mit AR010)  */
		/**********************************************************************/
		case STEP_FINISH_LOG_FILE_CLOSE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_LOG_FILE_CLOSE"); 

			FileCloseStatus = TestLogFileClose( gLogIdent );
			
			if( FileCloseStatus != 65535 )
			{
				/* Zaehler zuruecksetzen */
				AttachCnt = 0;
				
				/* Testgesamtstatus ermitteln */
				ResultState = GetTestResult(gLogIdent);

				if( ResultState == TEST_STATE_PASSED )
				{
					brsstrcpy( (UDINT)&MailSubject, (UDINT)"PASS - ");
					/* Testergebnis an MasterCPU uebergeben */
					pUdpAliveData->Test.Setup.bTestFailed = 0;
				}
				else
				{
					brsstrcpy( (UDINT)&MailSubject, (UDINT)"FAILED - ");			
					/* Testergebnis an MasterCPU uebergeben */
					pUdpAliveData->Test.Setup.bTestFailed = 1;
				}					
					
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_DEV_LINK_MASTER;
			}
			break;	

		/*********************************************************************/
		/* Devlink zur MasterCPU 											 */
		/*********************************************************************/
		case STEP_FINISH_DEV_LINK_MASTER:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_DEV_LINK_MASTER"); 
					
			brsstrcpy( (UDINT)&DestinationDevice, (UDINT)"MasterCPU");
			
			if( gTestConfig.Simulation.bEnable == 0 )
			{
				brsstrcpy( (UDINT)&DevParameter, (UDINT)"/SIP=");
				brsstrcat( (UDINT)&DevParameter, (UDINT)&gTestConfig.MasterIP);
				brsstrcat( (UDINT)&DevParameter, (UDINT)" /PROTOCOL=ftp /USER=Results /PASSWORD=Results");
			}
			else
			{
				brsstrcpy( (UDINT)&DevParameter, (UDINT)"/DEVICE=C:\\_GPI_FRW_Simulation\\Master\\Results");
			}			
			
			DevLink_0.enable = 1;
			DevLink_0.pDevice = (UDINT)&DestinationDevice;
			DevLink_0.pParam = (UDINT)&DevParameter;
			DevLink(&DevLink_0);
			
			/* keine Fehler */
			if( (DevLink_0.status == 0) || (DevLink_0.status == fiERR_DEVICE_ALREADY_EXIST) )
			{
				brsstrcpy( (UDINT)&DestinationFolder, (UDINT)&gTestConfig.CpuName );
				brsstrcat( (UDINT)&DestinationFolder, (UDINT)"_");
				brsitoa( gCmdFromMaster.Data.CmdData[1], (UDINT)&TempString);
				brsstrcat( (UDINT)&DestinationFolder, (UDINT)&TempString );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"FTP-connection to masterCPU established", 0);
				
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_COPY_DIR;
			}
			else if( DevLink_0.status == fiERR_SYSTEM )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DevLink - Status=fiERR_SYSTEM, FileIoGetSysError=" );
				brsitoa(FileIoGetSysError(), (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);			
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevLink_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* im gleichen Schritt bleiben und weiter versuchen */
			}
			else if( DevLink_0.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DevLink - Status=" );
				brsitoa(DevLink_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevLink_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_ERROR_FINISH;
			}
			break;	
	
		/********************************************************************/
		/* Ordner auf MasterCPU umkopieren									*/
		/********************************************************************/
		case STEP_FINISH_COPY_DIR:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_COPY_DIR"); 
			
			DirCopy_0.enable = 1;
			DirCopy_0.pSrcDev = (UDINT)&gTestConfig.FileDeviceName;
			DirCopy_0.pSrcDir = (UDINT)&gTestConfig.LogDir;
			DirCopy_0.pDestDev = (UDINT)&DestinationDevice;
			DirCopy_0.pDestDir = (UDINT)&DestinationFolder;
			DirCopy_0.option = fiOVERWRITE;
			DirCopy(&DirCopy_0);
			
			/* keine Fehler */
			if( DirCopy_0.status == 0 ) 
			{										
				/* Loggereintrag */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"Files transfered to master, DesinationFolder '" );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&DestinationFolder);			
				brsstrcat( (UDINT)&LogMsg, (UDINT)"'");			
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_DEV_UNLINK_MASTER;
			}
			else if( DirCopy_0.status == fiERR_SYSTEM )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirCopy - Status=fiERR_SYSTEM, FileIoGetSysError=" );
				brsitoa(FileIoGetSysError(), (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);			
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirCopy_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* im gleichen Schritt bleiben und weiter versuchen */
			}
			else if( DirCopy_0.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirCopy - Status=" );
				brsitoa(DirCopy_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirCopy_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_ERROR_FINISH;
			}
			break;				
	
		/****************************************/
		/* FTP-Verbindung trennen				*/
		/****************************************/
		case STEP_FINISH_DEV_UNLINK_MASTER:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_DEV_UNLINK_MASTER"); 
			
			DevUnlink_0.enable = 1;
			DevUnlink_0.handle = DevLink_0.handle;
			DevUnlink(&DevUnlink_0);			
			
			/* kein Fehler aufgetreten */
			if( DevUnlink_0.status == 0 )
			{						
				/* Test ist beendet und Ergebnisfiles sind auf der MasterCPU */
				pUdpAliveData->Test.Setup.bFinished = 1;
				
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"FTP-connection unlink ok", 0);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"Test FINISHED", 0);
				/* Kommando loeschen */
				bTestCompleteFiles = 0;
				/* naechster Schritt */					
				FinishStep.No = STEP_WAIT_FINISH;				
			}
			else if( DevUnlink_0.status == fiERR_SYSTEM )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DevUnlink - Status=fiERR_SYSTEM, FileIoGetSysError=" );
				brsitoa(FileIoGetSysError(), (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);			
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevUnlink_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_ERROR_FINISH;				
			}				
			/* Fehler aufgetreten*/
			else if( DevUnlink_0.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DevUnlink - Status=" );
				brsitoa(DevUnlink_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevUnlink_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_ERROR_FINISH;				
			}
			break;
								
		/****************************************************************/
		/* Fehler														*/
		/****************************************************************/
		case STEP_ERROR_FINISH:
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_ERROR_FINISH"); 				
		
			if(	gCmdFromMaster.Status.bError == 0 )
			{			
				/* Steptext eintragen */
				brsstrcpy( (UDINT)&ErrorStep.Text, (UDINT)&FinishStep.Text);			
				brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_ERROR_FINISH");
				/* Loggereintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"Fatal Error in Step " );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&ErrorStep.Text);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);					
			}
			/* TestStatus setzen */
			pUdpAliveData->Test.TestState = ERROR;	
			
			pUdpAliveData->Test.Setup.bTestFailed = 1;
			
			/* etwaige Kommandos als ERROR bestaetigen */
			gCmdFromMaster.Status.ActCmd = gCmdFromMaster.Data.Cmd;								
			gCmdFromMaster.Status.bFinished = 1;
			gCmdFromMaster.Status.bError = 1;
			
			break;					
	}
	
	/************************************************/
	/* Schrittketten �berwachung f�r FINISH_STEP	*/
	/************************************************/	
	if( FinishStep.No != OldFinishStep.No )
	{
		TON_FinishStepMonitor.IN = 0;
	}
	else
	{
		TON_FinishStepMonitor.IN = 1;
	}
	/* aktuellen Wert merken */
	OldFinishStep.No = FinishStep.No;
	
	/* FUB bearbeiten */
	TON_FinishStepMonitor.PT = 600000;
	TON(&TON_FinishStepMonitor);
	
	
	/* es ist der aktuelle Schritt schon zu lange aktiv */
	if( TON_FinishStepMonitor.Q == 1 )
	{
		switch( FinishStep.No )
		{
			case STEP_WAIT_FINISH:
				break;
				
			case STEP_FINISH_OPEN_XML_LOG:
			case STEP_FINISH_GET_SYSTEMDUMP:
			case STEP_FINISH_XML_LOG_END:
			case STEP_FINISH_WAIT_LOG_EMPTY:
			case STEP_FINISH_LOG_FILE_CLOSE:
			case STEP_FINISH_DEV_LINK_MASTER:
			case STEP_FINISH_COPY_DIR:
			case STEP_FINISH_DEV_UNLINK_MASTER:
				/* Loggereintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"TimeOut in STEP ");
				brsstrcat( (UDINT)&LogMsg, (UDINT)&FinishStep.Text);
				brsstrcat( (UDINT)&LogMsg, (UDINT)" automatic change to next step");
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);					
				/* naechster Schritt */
				FinishStep.No++;
				break;
				
			case STEP_ERROR_FINISH:
			default:
				
				/* Test ist beendet */
				pUdpAliveData->Test.Setup.bTestFailed = 1;
				pUdpAliveData->Test.Setup.bFinished = 1;
				
				/* Loggereintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"TimeOut in STEP < ");
				brsitoa(FinishStep.No, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)"> automatically finish test");
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);					
			
				/* zur�ckspringen zu STEP_WAIT_FINISH */
				FinishStep.No = STEP_WAIT_FINISH;
				break;		
		}
	}
}


void _EXIT ProgramExit(void)
{

}
