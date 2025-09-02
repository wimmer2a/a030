/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: TestControl
 * File: TestControl.c
 * Author: GPI
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_READ_RETAIN = 0,
	STEP_FRAMEWORK_STARTUP_SWITCH_IO_ON,
	STEP_FRAMEWORK_STARTUP_SWITCH_CPU_ON,
	STEP_WAIT,
	STEP_SAVE_RETAIN,
	STEP_DELETE_DIR,
	STEP_CREATE_DIR_RESULTS,
	STEP_CREATE_DIR_CPULOG,
	STEP_CREATE_LOG_FILE,
	STEP_SAVE_BUILD_INFO,
	STEP_CHECK_MEMSIZE,
	STEP_SET_START_STATE_CPU,
	STEP_SET_START_STATE_IO,
	STEP_SWITCH_ON_CPU,
	STEP_WAIT_FOR_NEXT_CPU,
	
	STEP_SEND_CMD = 100,
	STEP_INITIAL_INSTALL,
	STEP_CONFIG_INSTALL,
	STEP_WAIT_RESET_CMD,
	STEP_SEND_RESET_CMD,
	STEP_SEND_START_CMD,
	STEP_SEND_CANCEL_CMD,
	STEP_SEND_COPY_COMMAND,
	STEP_RENAME_SUPPORTCPU_RESULT,
	STEP_RENAME_TESTCPU_RESULT,
	STEP_WAIT_FOR_TEST_FINISH,
	STEP_SAVE_RETAIN_2,
	STEP_WAIT_FOR_STATI,
	STEP_WAIT_POWER_OFF_AFTER_CPU_CHANGE,
	STEP_EXTERNAL_SCRIPT_COPY_LOG,
	STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG_ACCEPTED,
	STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG,
	STEP_COMPLETE_RESULTS,
	STEP_WAIT_COMPLETE_RESULTS,
	
	
	STEP_FINISH_WAIT = 200,
	STEP_FINISH_GET_SYSTEMDUMP,
	STEP_FINISH_LOGFILE,
	STEP_WAIT_LOGBOOK_EMPTY,
	STEP_ZIP_RESULTS,
	STEP_GET_RESULT_STACK_ACCESS,
	STEP_CREATE_MAIL_SUBJECT,
	STEP_CHECK_HOST_BY_NAME,
	STEP_CHECK_HOST_BY_IP,
	STEP_CHECK_PING_IP,
	STEP_DEVLINK_RESULT_STACK,
	STEP_CREATE_FOLDER,
	STEP_FILE_COPY,
	STEP_DEVUNLINK_RESULT_STACK,
	STEP_FILEINFO_ZIP,
	STEP_GET_MAILSERVER_ACCESS,
	STEP_CHECK_DNS_MAILSERVER,
	STEP_SEND_MAIL,
	STEP_WAIT_MAIL_SEND,
	STEP_DELETE_ZIP_FILE,
	STEP_TEST_FINISHED,
	
	STEP_ERROR = 250,
};

UINT ImageInstall( USINT CpuIndex, USINT SetupIndex);
UINT ConfigInstall( USINT CpuIndex, USINT SetupIndex);
UINT GetLinearCurveValue( REAL SetValue, ConfigMasterAddIOAnalog_typ *pAnalogIO );

void _INIT TestControlInit(void)
{
	/************************************************************************************************************************/
	/* Infostruktur fuellen fuers LogFile																					*/
	/************************************************************************************************************************/
	brsstrcpy( (UDINT)&gInfoStruct.XSL_FileName, (UDINT)"Testcase.xsl");							/* Stylesheet Name */	
	GetCpuType( (UDINT)&gInfoStruct.CPU_Type);														/* CPU-Typ ermitteln */
	brsstrcpy( (UDINT)&gInfoStruct.Tester, (UDINT)&gBuildInfo.GPI_AS_H_Win_User);					/* Tester*/	
	brsstrcpy( (UDINT)&gInfoStruct.WindowsVersion, (UDINT)&gBuildInfo.GPI_AS_H_WinVersion);			/* Windows Version */
	brsstrcpy( (UDINT)&gInfoStruct.AS_Version, (UDINT)&gBuildInfo.GPI_AS_H_Version);				/* AS Version */
	brsstrcpy( (UDINT)&gInfoStruct.AS_WorkingVersion, (UDINT)&gBuildInfo.GPI_AS_H_WorkingVersion);	/* AS Working Version */
	brsstrcpy( (UDINT)&gInfoStruct.WindowsLanguage, (UDINT)&gBuildInfo.GPI_AS_H_WinLanguage);		/* Windows Sprache */	
	GetRuntimeVersion( (UDINT)&gInfoStruct.Version);												/* Runtime Version ermitteln */
	/* Beschreibung, nur wenn nichts auf gInfoStruct.Description steht, den Wert von gMasterConfig.TestSystemName umkopieren (Kompatibilitaet) */
	if( brsstrlen((UDINT)&gInfoStruct.Description) == 0 )
	{
		brsstrcpy( (UDINT)&gInfoStruct.Description, (UDINT)&gMasterConfig.TestSystemName);
	}
	
	/************************************************************************************/
	/* Framework-Debug-Logger erstellen			 										*/
	/************************************************************************************/	
	GPI_Access_Init_0.bEnable = 1;
	GPI_Access_Init_0.bCreateLogger = 0;
	GPI_Access_Init(&GPI_Access_Init_0);
	/* kein Fehler */
	if( GPI_Access_Init_0.status == 0)
	{
		gFrameworkAcessIdent = GPI_ArLogCreate_0.ident;
	}
	else
	{
		ERRxwarning(GPI_Access_Init_0.status, 0, "GPI-Access not possible");		// Ersetzen, FUB faellt mit AS6.0 weg
	}		
			
	/************************************************************************************/
	/* Framework-Debug-Logger erstellen			 										*/
	/************************************************************************************/	
	GPI_ArLogCreate_0.enable = 1;
	GPI_ArLogCreate_0.pName = (UDINT)"GPI_FRWM";
	GPI_ArLogCreate_0.BufferSizePerTaskClass = 2000;
	GPI_ArLogCreate(&GPI_ArLogCreate_0);
	/* kein Fehler */
	if( GPI_ArLogCreate_0.status == 0)
	{
		gFrameworkLoggerIdent = GPI_ArLogCreate_0.ident;
	}
	else
	{
		ERRxwarning(GPI_ArLogCreate_0.status, 0, "GPI-Framework logger not created");		// Ersetzen, FUB faellt mit AS6.0 weg
	}	
		
	/********************************************************************************************/
	/* Filedevice anlegen																		*/
	/********************************************************************************************/	
	DevLink_0.enable = 1;
	DevLink_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
	DevLink_0.pParam =  (UDINT)&gMasterConfig.FileDeviceParameter;
	{
		DevLink(&DevLink_0);
	}
	while(DevLink_0.status == 65535);
	
	/********************************************************************************************/
	/* Ordner fuer interne Frameworkdaten erstellen 											*/
	/********************************************************************************************/
	DirCreate_Intern.enable = 1;
	DirCreate_Intern.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
	DirCreate_Intern.pName = (UDINT)&gFrameWorkInternDirName;
	{
		DirCreate(&DirCreate_Intern);
	}
	while(DirCreate_Intern.status == 65535);	
	
	/********************************************************************************************/
	/* damit keine Build-Warnings generiert werden 												*/
	/********************************************************************************************/
	gGPI_TestSequenceIdent = 0;
	dummy = (UDINT)&gFW_Version;
	dummy = MAX_MAIL_TEXT_LEN;
	
	/********************************************************************************************/
	/* damit Testautomatisierung auf die Konstante per Watch zugreifen kann						*/
	/********************************************************************************************/
	dummy = MAX_IDX_TEST_CPU_SETUP;
	dummy = MAX_IDX_TEST_CPU;
	dummy = MAX_IDX_TEST_IO;
	
	/********************************************************************************************/
	/* Initialisierung fuer Retain-Variablen des Frameworks, darf nur im Init aufgerufen werden */
	/********************************************************************************************/
	/* FileName */
	brsstrcpy( (UDINT)&RetainVarFileName, (UDINT)&gFrameWorkInternDirName);
	brsstrcat( (UDINT)&RetainVarFileName, (UDINT)"/RetainVar.rtv");

	RetainInitStatus = GPI_InitRetainVar( (UDINT)"gRetainVar", (UDINT)&gRetainVar.Ident);	

	for( i=0; i<sizeof(CpuData)/sizeof(CpuData[0]);i++)
	{
		brsstrcpy( (UDINT)&TmpStr, (UDINT)"TestContro:CpuData[");
		brsitoa(i, (UDINT)&szIndex);
		brsstrcat( (UDINT)TmpStr, (UDINT)szIndex);
		brsstrcat( (UDINT)&TmpStr, (UDINT)"].TestSettings.Setup");
		Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)&TmpStr);

		brsstrcpy( (UDINT)&TmpStr, (UDINT)"TestContro:FlagStruct[");
		brsitoa(i, (UDINT)&szIndex);
		brsstrcat( (UDINT)&TmpStr, (UDINT)szIndex);
		brsstrcat( (UDINT)&TmpStr, (UDINT)"].bCpuFinished");
		Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)&TmpStr);
		
		brsstrcpy( (UDINT)&TmpStr, (UDINT)"TestContro:FlagStruct[");
		brsitoa(i, (UDINT)&szIndex);
		brsstrcat( (UDINT)&TmpStr, (UDINT)szIndex);
		brsstrcat( (UDINT)&TmpStr, (UDINT)"].bSetupFinished");				
		Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)&TmpStr);
	}		
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"gVisualisation.TestSettings");
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"CpuState:UdpAliveData.Test.Setup");
	
	/********************************************************************************************/
	/* Initialisierung Cmd-Schnittstelle														*/
	/********************************************************************************************/
	/* Schleife ueber alle TestCPUs */
	for(i=0;i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
	{
		/* Pointer auf die richtigen Cpu-Daten legen */
		CpuData[i].CmdToClient.Data.InternalID = 1;	
	}	
	/* Schleife ueber alle SupportCPUs */
	for(i=0;i<sizeof(SupportCpuData)/sizeof(SupportCpuData[0]); i++)
	{
		/* Pointer auf die richtigen Cpu-Daten legen */
		SupportCpuData[i].CmdToClient.Data.InternalID = 1;	
		
	}	
	
	/********************************************************************************************/
	/* Inkompatibilitaeten in der IO Konfiguration beseitigen 									*/
	/********************************************************************************************/
	/* Schleife ueber alle IOs */
	for(i=0;i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++)
	{
		/* 	Variable Name ersetzt Description in der IO Konfiguration. Damit alte Konfig-Files nich abgeaendert werden muessen,
			soll die Description als Name trotzdem gueltig sein 
			-> falls kein Name auf IO[x].Name steht, Inhalt von Description auf den Namen kopieren */
		if( (brsstrlen((UDINT)&gMasterConfig.IO[i].Name) == 0) && (brsstrlen((UDINT)&gMasterConfig.IO[i].Description) != 0) )
			brsstrcpy((UDINT)&gMasterConfig.IO[i].Name, (UDINT)&gMasterConfig.IO[i].Description);
	}
	
	/* Variableninitialisierungen */
	BmpStatus = 1;	
	MappViewBmpStatus = 0;
	VisuStatusDatapointFatalError = 1;	
	OldStep.No = 255;	
	TestEndDT_VisuStatusDatapoint = 1;

		
	FinishStep.No = STEP_FINISH_WAIT;
	
	
	/********************************************************************************************/
	/* Logfilename aufbereiten 																	*/
	/********************************************************************************************/
	/* Logfile der SteuerCPU soll in einen Unterordner verlegt werden, damit aber die Kompatibilitaet erhalten bleibt, 
	   wird der String untersucht, eventuell gekuerzt und neu zusammengesetzt.
	   Somit koennen folgende Zeilen aus dem Config-Task entfallen: 
	  
	  	strcpy( (char*)&gLogFileName, (char*)&gMasterConfig.LogDir );
	   	strcat( (char*)&gLogFileName, "/" );
	   
	   es kann jetzt auch nur mehr der Logfilename verwendet werden z.B
	
		strcat( (char*)&gLogFileName, "FrameworkDevelopment.xml" );		*/		
	    
	i = brsstrlen( (UDINT)&gLogFileName );
	
	bFinished = 0;
	/* wurde ein Name uebergeben */
	if( i > 0 )
	{
		for(;i>0; i--)
		{
			if( (gLogFileName[i] == '/') || (gLogFileName[i] == '\\') )
			{
			
				brsstrcpy( (UDINT)&TmpStr, (UDINT)&gLogFileName[i+1] );
				
				brsstrcpy( (UDINT)&gLogFileName, (UDINT)&gMasterConfig.LogDir );
//				brsstrcat( (UDINT)&gLogFileName, (UDINT)"\\ControlCPU\\" );
				brsstrcat( (UDINT)&gLogFileName, (UDINT)"\\" );
				brsstrcat( (UDINT)&gLogFileName, (UDINT)&TmpStr );	
				bFinished = 1;			
				break;
			}
		}
	
		if(	bFinished == 0)
		{		
			brsstrcpy( (UDINT)&TmpStr, (UDINT)&gLogFileName );
	
			brsstrcpy( (UDINT)&gLogFileName, (UDINT)&gMasterConfig.LogDir );
//			brsstrcat( (UDINT)&gLogFileName, (UDINT)"\\ControlCPU\\" );
			brsstrcat( (UDINT)&gLogFileName, (UDINT)"\\" );
			brsstrcat( (UDINT)&gLogFileName, (UDINT)&TmpStr );	
			
			bFinished = 0;
		}
	}
	else
	{
		/* es wurde kein Name uebergeben -> Default erstellen */
		brsstrcpy( (UDINT)&gLogFileName, (UDINT)&gMasterConfig.LogDir );
//		brsstrcat( (UDINT)&gLogFileName, (UDINT)"\\ControlCPU\\" );
		brsstrcat( (UDINT)&gLogFileName, (UDINT)"\\" );
		brsstrcat( (UDINT)&gLogFileName, (UDINT)&gInfoStruct.Description );	
		brsstrcat( (UDINT)&gLogFileName, (UDINT)".xml" );	
	}	
	
	/* Zugriff auf lokale Daten global anbieten */
	gCpuDataAdr = (UDINT)&CpuData;		
}

/*******************************************************************************************/
/* Zyklischer Teil																		   */
/*******************************************************************************************/
void _CYCLIC TestControlCyclic(void)
{
	/* Zugriff auf lokale Daten global anbieten */
	gCpuDataAdr = (UDINT)&CpuData;
	gSupportCpuDataAdr = (UDINT)&SupportCpuData;
	gTestControlStepAdr = (UDINT)&Step;

	/* aktuelle Zeit ermittlen */
	DTGetTime_0.enable = 1;
	DTGetTime(&DTGetTime_0);
	
	/* Test abbrechen */
	if( (gTestControl.Cmd.bCancel == 1) && (bTestCanceled == 0) )
	{
		/* Logeintrag erstellen */
		brsstrcpy( (UDINT)&LogMsg, (UDINT)"Test CANCEL forced" );
		GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);		
		/* Merken, das der Test abgebrochen wurde */
		bTestCanceled = 1;
		/* Kommandos zuruecksetzen */
		gTestControl.Cmd.bPause = 0;
	}
	else if( bTestCanceled == 1 )
	{
		/* so lange der Test Abgebrochen wird, Kommandoflag auf True setzen */
		gTestControl.Cmd.bCancel = 1;
	}
	/* Endlosschleife abbrechen */
	if( gTestControl.Cmd.bStop == 1 )
	{
		/* Logeintrag erstellen */
		brsstrcpy( (UDINT)&LogMsg, (UDINT)"Test STOP forced" );
		GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
		TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&LogMsg, 0, TASK_CLASS_4);
		
		/* Kommando zuruecksetzen */
		gTestControl.Cmd.bStop = 0;
		
		if( gMasterConfig.ParallelRun.bEnable == 1)
		{
			/* globale Einstellung zuruecksetzen */
			gTestControl.Setting.bEndless = 0;
			gTestControl.Setting.Duration_h = 0;
			gTestControl.Setting.RepeatCnt = 0;
			/* Test-Endzeit auf aktuelle Zeit setzen */
			TestEndDT = DTGetTime_0.DT1;
		}
		else
		{
			/* CPU Einstellung zuruecksetzen */
			for(i=0;i<sizeof(CpuData)/sizeof(CpuData[0]);i++)
			{
				CpuData[i].Intern.EndDT = DTGetTime_0.DT1;
				
				for(j=0;j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]);j++)
				{
					CpuData[i].TestSettings.Setup[j].bEndless = 0;
					CpuData[i].TestSettings.Setup[j].RepeatCnt = 0;
					CpuData[i].TestSettings.Setup[j].Duration_h = 0;
				}
			}
		}
	}
	
	/****************************************************/
	/* IOs waehrend des aktiven Tests					*/
	/****************************************************/
	if( gTestControl.Cmd.bStart == 1 ) 
	{
		/************************************************/
		/* alle Cpu's ueberpruefen 						*/
		/************************************************/
		for( Idx=0; Idx<sizeof(CpuData)/sizeof(CpuData[0]); Idx++ )
		{
			/* ist eine CPU konfiguriert? */
			if( brsstrlen( (UDINT)&gMasterConfig.Cpu[ Idx ].CpuName) != 0 )
			{
				/* CPU nur ueberwachen, wenn DO eingeschalten ist */
				if( gMasterConfig.Cpu[ Idx ].bDo == 1 )
				{
					/* Ausgang der CPU meldet Fehler */
					if( (gMasterConfig.Cpu[ Idx ].bDoStatus == 1) && (FlagStruct[ Idx ].bIoErrorCpu == 0) )
					{
						FlagStruct[ Idx ].bIoErrorCpu = 1;
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)"IO-Error at output  ");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ Idx ].CpuName);
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, 0);						
					}
					/* Der Fehler ist wieder weg */
					else if( (gMasterConfig.Cpu[ Idx ].bDoStatus == 0) && (FlagStruct[ Idx ].bIoErrorCpu == 1) ) 
					{
						FlagStruct[ Idx ].bIoErrorCpu = 0;
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)"IO-Error cleared at output  ");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ Idx ].CpuName);
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, 0);						
					}
				
					/* ist die CPU nicht online, Timer hochzaehlen */
					if( (CpuData[ Idx ].Status.OnlineState != RUN) && 
						(CpuData[ Idx ].Status.OnlineState != VERSION_ERROR) && 
						(CpuData[ Idx ].Intern.CmdStep.No != STEP_INITIAL_INSTALL ) && 
						(CpuData[ Idx ].Intern.CmdStep.No != STEP_CONFIG_INSTALL ) && 
						(CpuData[ Idx ].CheckReconnection.bStart != 1 )) 
					{
						TON_ConnTimeOut[ Idx ].IN = 1;
						TON_ConnTimeOut[ Idx ].PT = gMasterConfig.Connection.TimeOut_ms * 2;
						TON(&TON_ConnTimeOut[Idx]);
						
						/* TimeOut */
						if( TON_ConnTimeOut[Idx].Q == 1 )
						{
							/* alle Setups durchgehen und alle Setups als beendet markieren */
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								if( CpuData[ Idx ].TestSettings.Setup[j].bEnable == 1 )
								{
									FlagStruct[ Idx ].bSetupFinished[j] = 1;
								}
								/* Log - Eintrag */
								if( FlagStruct[ Idx ].bCpuFinished == 0 )
								{
									/* Logbucheintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"connection timeout at CPU - ");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ Idx ].CpuName);
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
								}
								FlagStruct[ Idx ].bCpuFinished = 1;
							}
							/* Status setzen */
							CpuData[Idx].Status.Test.TestState = CONNECTION_TIMEOUT;
						}
					}
					else
					{
						/* Timer zuruecksetzen */
						TON_ConnTimeOut[ Idx ].IN = 0;
						TON(&TON_ConnTimeOut[Idx]);
					}
				}
				else
				{
					/* Timer zuruecksetzen */
					TON_ConnTimeOut[ Idx ].IN = 0;
					TON(&TON_ConnTimeOut[Idx]);
					/* Flag zuruecksetzen */
					FlagStruct[ Idx ].bIoErrorCpu = 0;
				}
			}
		}
		/************************************************/
		/* alle IO's ueberpruefen 						*/
		/************************************************/
		for( Idx=0; Idx<sizeof(CpuData)/sizeof(CpuData[0]); Idx++ )
		{
			/* CPU nur ue�berwachen, wenn DO eingeschalten ist */
			if( gMasterConfig.IO[ Idx ].bDo == 1 )
			{
				/* Ausgang eines IO meldet Fehler */
				if( (gMasterConfig.IO[ Idx ].bDoStatus == 1) && (bIoError[ Idx ] == 0) )
				{
					bIoError[ Idx ] = 1;
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"IO-Error at output  ");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.IO[ Idx ].Description);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, 0);						
				}
				/* Der Fehler ist wieder weg */
				else if( (gMasterConfig.IO[ Idx ].bDoStatus == 0) && (bIoError[ Idx ] == 1) ) 
				{
					bIoError[ Idx ] = 0;
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"IO-Error cleared at output  ");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.IO[ Idx ].Description);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, 0);						
				}		
			}
			else
			{
				bIoError[ Idx ] = 0;
			}
		}
	}	
	
	/************************************************************/
	/* Schrittkette												*/
	/************************************************************/				
	switch( Step.No)
	{
		/************************************************************/
		/* Retain-Variablen auslesen 								*/
		/************************************************************/
		case STEP_READ_RETAIN:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_READ_RETAIN"); 	
		
			GPI_ReadRetainVar_0.bEnable = 1;
			GPI_ReadRetainVar_0.pIdent = gRetainVar.Ident;
			GPI_ReadRetainVar_0.pFileName = (UDINT)&RetainVarFileName;
			GPI_ReadRetainVar_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
			GPI_ReadRetainVar(&GPI_ReadRetainVar_0);

			if( GPI_ReadRetainVar_0.status == 0 )
			{			
				/* Status setzen */
				gRetainVar.Status.bReadOk = 1;
				
				/* Werte zur�cksetzen */
				i=0;
				/* Timer zur�cksetzen */
				TON_SwitchOnDelay.IN = 0;
				TON(&TON_SwitchOnDelay);
								
				/* naechster Schritt */
				Step.No = STEP_FRAMEWORK_STARTUP_SWITCH_IO_ON;				
			}
			else if( GPI_ReadRetainVar_0.status == fiERR_FILE_NOT_FOUND )
			{
				/* Defaultwerte setzen */
				gVisualisation.TestSettings.TestCpu.Mode = gMasterConfig.DefaultTestSettings.TestCpu.Mode;	
				gVisualisation.TestSettings.TestCpu.Duration_h = gMasterConfig.DefaultTestSettings.TestCpu.Duration_h;	
				gVisualisation.TestSettings.TestCpu.Repeats = gMasterConfig.DefaultTestSettings.TestCpu.Repeats;	
				
				gVisualisation.TestSettings.TestSystem.Mode = gMasterConfig.DefaultTestSettings.TestSystem.Mode;	
				gVisualisation.TestSettings.TestSystem.Duration_h = gMasterConfig.DefaultTestSettings.TestSystem.Duration_h;	
				gVisualisation.TestSettings.TestSystem.Repeats = gMasterConfig.DefaultTestSettings.TestSystem.Repeats;	

				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_ReadRetainVar: Status=" );
				brsitoa(GPI_ReadRetainVar_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, GPI_ReadRetainVar_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);

				/* Werte zuruecksetzen */
				i=0;
				/* Timer zuruecksetzen */
				TON_SwitchOnDelay.IN = 0;
				TON(&TON_SwitchOnDelay);
				
				/* naechster Schritt */
				Step.No = STEP_FRAMEWORK_STARTUP_SWITCH_IO_ON;			
			}			
			else if( GPI_ReadRetainVar_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_ReadRetainVar: Status=" );
				brsitoa(GPI_ReadRetainVar_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_ReadRetainVar_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;			
			}
			break;
			
		/********************************************/
		/* Ausgaenge beim Framework Bootup starten	*/
		/********************************************/
		case STEP_FRAMEWORK_STARTUP_SWITCH_IO_ON:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_FRAMEWORK_STARTUP_SWITCH_IO_ON"); 			
	
			/* Einschaltverzoegerung */
			if( TON_SwitchOnDelay.Q == 1 )
			{					
				/* alle anderen Teilnehmer einschalten, falls so konfiguriert */
				for( ; i<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); i++)
				{
					/* ist der Datenpunkt konfiguriert? */
					if( gMasterConfig.IO[i].bEnable == 1 )
					{
						/* soll der Datenpunkt beim Teststart eingeschalten werden? */
						if( (gMasterConfig.IO[i].FrameworkStartUp.bAutoOn == 1)  )
						{
							/* Invertierter Eingang? */
							if( gMasterConfig.IO[i].bInverted == 1 )
							{
								gMasterConfig.IO[i].bDo = 0;
							}
							else
							{
								gMasterConfig.IO[i].bDo = 1;
							}
							/* Logeintrag erstellen */
							if( brsstrlen( (UDINT)&gMasterConfig.IO[i].CpuName) == 0 )
							{
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON at FrameworkStartUp - global IO ->" );
							}
							else
							{
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON At FrameworkStartUp - (CPU:" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
							}
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[i].Description);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0,  (UDINT)"TestControl", (UDINT)&LogMsg, 0);							
							/* Einschaltverzoegerung zuruecksetzen */
							TON_SwitchOnDelay.IN = 0;
							TON(&TON_SwitchOnDelay);
							i++;
							break;							
						}
					}
				}
			}
				
			/* Einschaltverzoegerung der IOs */
			TON_SwitchOnDelay.IN = 1;
			TON_SwitchOnDelay.PT = gMasterConfig.ParallelRun.SwitchOnDelay_ms;
			TON(&TON_SwitchOnDelay);
			
			/* sind alle digitalen Datenpunkte durchsucht? */
			if( i >= sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ) )
			{
				/* Werte zuruecksetzen */
				i=0;
				/* Timer zuruecksetzen */
				TON_SwitchOnDelay.IN = 0;
				TON(&TON_SwitchOnDelay);
				
				/* Logeintrag */
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0,  (UDINT)"TestControl", (UDINT)"IO-FrameworkBootUp is finished", 0);							
				/* naechster Schritt */
				Step.No = STEP_FRAMEWORK_STARTUP_SWITCH_CPU_ON;
			}
			break;
			
		/********************************************/
		/* Ausgaenge beim Framework Bootup starten	*/
		/********************************************/
		case STEP_FRAMEWORK_STARTUP_SWITCH_CPU_ON:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_FRAMEWORK_STARTUP_SWITCH_CPU_ON"); 			
	
			/* Einschaltverzoegerung */
			if( TON_SwitchOnDelay.Q == 1 )
			{					
				/* alle anderen Teilnehmer einschalten, falls so konfiguriert */
				for( ; i<sizeof(gMasterConfig.Cpu )/sizeof(gMasterConfig.Cpu[0] ); i++)
				{
					/* ist der Datenpunkt konfiguriert? */
					if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].CpuName) != 0)
					{
						/* soll der Datenpunkt beim Teststart eingeschalten werden? */
						if( (gMasterConfig.Cpu[i].FrameworkStartUp.bAutoOn == 1)  )
						{
							gMasterConfig.Cpu[i].bDo = 1;
							
							brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON at FrameworkStartUp - CPU -> " );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);							
							/* Einschaltverzoegerung zuruecksetzen */
							TON_SwitchOnDelay.IN = 0;
							TON(&TON_SwitchOnDelay);
							i++;
							break;							
						}
					}
				}
			}
				
			/* Einschaltverzoegerung der IOs */
			TON_SwitchOnDelay.IN = 1;
			TON_SwitchOnDelay.PT = gMasterConfig.ParallelRun.SwitchOnDelay_ms;
			TON(&TON_SwitchOnDelay);
			
			/* sind alle digitalen Datenpunkte durchsucht? */
			if( i >= sizeof(gMasterConfig.Cpu )/sizeof(gMasterConfig.Cpu[0] ) )
			{
				/* Logeintrag */
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"CPU-FrameworkBootUp is finished", 0);							
				/* naechster Schritt */
				Step.No = STEP_WAIT;
			}
			break;			

		/************************************************************/
		/* Retain-Variablen auslesen 								*/
		/************************************************************/
		case STEP_WAIT:
			/* Schritttext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT");
			
			/* Flags zuruecksetzen */
			bTestCanceled = 0;
	
			/* External Control: StatusLag zuruecksetzen */
			if( gExternalControlAdr != 0)
			{
				pExternalControl = (ExternControl_typ*)gExternalControlAdr;
			
				pExternalControl->Status.bInitDone = 0;	
			}
					
			/* Test Starten */
			if( gTestControl.Cmd.bStart == 1 )
			{
				/* Zaehler zuruecksetzen */
				ActRepeatCnt = 0;
				/* StartZeit merken */
				TestStartDT = DTGetTime_0.DT1;
				/* Endzeit zuruecksetzen */
				TestEndDT = 0;
				/* InitInstall */
				bInitInstallUpdSendActive = 0;
								
				if( gMasterConfig.ParallelRun.bEnable == 1)
				{
					/* Einstellungen aus der Visu uebernehmen */
					if( gVisualisation.TestSettings.TestSystem.Mode == ENDLESS )
					{
						gTestControl.Setting.bEndless = 1;
						gTestControl.Setting.Duration_h = 0;
						gTestControl.Setting.RepeatCnt = 0;
	
						/* Einstellungen aus der Visu uebernehmen */
						for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
						{
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								/* keine Parallelrun -> bei MultiCycle Repeats eintragen */
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) )
								{
									CpuData[i].TestSettings.Setup[j].RepeatCnt = gVisualisation.TestSettings.TestCpu.Repeats;						
								}
								/* Repeats loeschen */
								else if( CpuData[i].TestSettings.Setup[j].bEnable == 1 )
								{
									CpuData[i].TestSettings.Setup[j].RepeatCnt = 0;
								}
							}
						}
					}
					else if( gVisualisation.TestSettings.TestSystem.Mode == MULTI )
					{
						gTestControl.Setting.bEndless = 0;
						gTestControl.Setting.Duration_h = 0;
						gTestControl.Setting.RepeatCnt = gVisualisation.TestSettings.TestSystem.Repeats;
	
						/* Einstellungen aus der Visu uebernehmen */
						for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
						{
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (gMasterConfig.ParallelRun.bEnable == 1) )
								{
									CpuData[i].TestSettings.Setup[j].RepeatCnt = gVisualisation.TestSettings.TestSystem.Repeats;
								}
								/* keine Parallelrun -> bei MultiCycle Repeats eintragen */
								else if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) )
								{
									CpuData[i].TestSettings.Setup[j].RepeatCnt = gVisualisation.TestSettings.TestCpu.Repeats;						
								}
								/* Repeats loeschen */
								else if( CpuData[i].TestSettings.Setup[j].bEnable == 1 )
								{
									CpuData[i].TestSettings.Setup[j].RepeatCnt = 0;
								}
							}						
						}					
					}
					else if( gVisualisation.TestSettings.TestSystem.Mode == DURATION )
					{
						gTestControl.Setting.bEndless = 0;
						gTestControl.Setting.RepeatCnt = 0;
						gTestControl.Setting.Duration_h = gVisualisation.TestSettings.TestSystem.Duration_h;
					
						TestEndDT = DTGetTime_0.DT1 + gVisualisation.TestSettings.TestSystem.Duration_h*3600;
					}
					else if( gVisualisation.TestSettings.TestSystem.Mode == SINGLE )
					{
						gTestControl.Setting.bEndless = 0;
						gTestControl.Setting.RepeatCnt = 0;
						gTestControl.Setting.Duration_h = 0;
					}
				}
				else
				{
					/* Einstellungen aus der Visu uebernehmen */
					for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
					{
						for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
						{
							/* keine Parallelrun -> bei MultiCycle Repeats eintragen */
							if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) )
							{
								CpuData[i].TestSettings.Setup[j].RepeatCnt = gVisualisation.TestSettings.TestCpu.Repeats;						
								CpuData[i].TestSettings.Setup[j].Duration_h = 0;
							}
							/* keine Parallelrun -> bei Duration Solldauer eintragen */
							else if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == Duration) )
							{
								CpuData[i].TestSettings.Setup[j].RepeatCnt = 0;						
								CpuData[i].TestSettings.Setup[j].Duration_h = gVisualisation.TestSettings.TestCpu.Duration_h;
							}							
							/* Werte loeschen */
							else if( CpuData[i].TestSettings.Setup[j].bEnable == 1 )
							{
								CpuData[i].TestSettings.Setup[j].RepeatCnt = 0;
								CpuData[i].TestSettings.Setup[j].Duration_h = 0;
							}
						}
					}					
				}
					
				/* neuer Testlauf -> Daten fuer die Visu zuruecksetzen */
				for( i=0; i<sizeof(CpuData)/sizeof(CpuData[0] ); i++)
				{
					CpuData[i].Status.ActTestCnt = 0;
					CpuData[i].Status.OnlineState = OFFLINE;
					CpuData[i].CheckReconnection.bStart = 0;
					CpuData[i].CheckReconnection.Cnt = 0;
					CpuData[i].CheckReconnection.OverAllCnt = 0;
					CpuData[i].CheckReconnection.bReconnectFailed = 0;

					brsmemset( (UDINT)&CpuData[i].Status.Test, 0, sizeof(CpuData[i].Status.Test) );
					FlagStruct[i].bOldCpuFinished = 0;
				
					TON_ConnTimeOut[i].IN = 0;
					TON(&TON_ConnTimeOut[i]);
					
				}
				
				/* Timer zuruecksetzen */
				TON_ExternalScriptTimeOut.IN = 0;
				TON(&TON_ExternalScriptTimeOut);
										
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"START test" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* Flag zuruecksetzen */
				bTestCanceled = 0;
				/* naechster Schritt */
				Step.No = STEP_SAVE_RETAIN;	
			}
			/* Abbruch zuruecksetzen */
			if( gTestControl.Cmd.bCancel == 1 )
			{
				gTestControl.Cmd.bCancel = 0;
			}
			break;
					
		/************************************************************/
		/* Warm/Kaltstartsichere Variablen speichern				*/
		/************************************************************/
		case STEP_SAVE_RETAIN:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SAVE_RETAIN"); 				
			
			GPI_SaveRetainVarEx_0.bEnable = 1;
			GPI_SaveRetainVarEx_0.pIdent = gRetainVar.Ident;
			GPI_SaveRetainVarEx_0.pFileName = (UDINT)&RetainVarFileName;
			GPI_SaveRetainVarEx_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
//			brsstrcpy( (UDINT)&GPI_SaveRetainVarEx_0.PvNameVarList, (UDINT)"gRetainVar.VarName");
			GPI_SaveRetainVarEx_0.Option = GPI_RETAIN_SAVETYPE_MEMORY;
			GPI_SaveRetainVarEx(&GPI_SaveRetainVarEx_0);			
			
			if(GPI_SaveRetainVarEx_0.status == 0)
			{
				/* naechster Schritt */
				Step.No = STEP_DELETE_DIR;						
			
			}
			else if(GPI_SaveRetainVarEx_0.status != 65535)
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SaveRetainVarEx: Status=" );
				brsitoa(GPI_SaveRetainVarEx_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}			
			break;
						
		/****************************************************************/
		/* Verzeichnis loeschen, damit alle Logfiles gel�scht sind	*/
		/****************************************************************/
		case STEP_DELETE_DIR:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_DELETE_DIR"); 		
	
			DirDeleteEx_0.enable = 1;
			DirDeleteEx_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
			DirDeleteEx_0.pName = (UDINT)&gMasterConfig.LogDir;
			DirDeleteEx(&DirDeleteEx_0);
			
			/* Status asuwerten */
			if( (DirDeleteEx_0.status == 0) || (DirDeleteEx_0.status == fiERR_DIR_NOT_EXIST) )
			{
				/* naechster Schritt */
				Step.No = STEP_CREATE_DIR_RESULTS;						
			}
			else if( DirDeleteEx_0.status == fiERR_SYSTEM )
			{
				brsstrcpy( (UDINT)&Description, (UDINT)" DirDeleteEx_0.status =  ");
				brsitoa( DirDeleteEx_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)", FileIoGetSysError() = ");
				brsitoa( FileIoGetSysError(), (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				/* Eintrag erstellen */
				TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirDeleteEx_0.status, (UDINT)"TestControl", (UDINT)&Description, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			else if( DirDeleteEx_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirDeleteEx: Status=" );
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
		case STEP_CREATE_DIR_RESULTS:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CREATE_DIR_RESULTS"); 		
			
			DirCreate_0.enable = 1;
			DirCreate_0.pDevice = (UDINT)"root";
			DirCreate_0.pName = (UDINT)&gMasterConfig.LogDir;
			DirCreate(&DirCreate_0);
			
			if( DirCreate_0.status == 0 )
			{
				brsstrcpy( (UDINT)&LogDirFolder, (UDINT)&gMasterConfig.LogDir );
				brsstrcat( (UDINT)&LogDirFolder, (UDINT)"\\ControlCPU" );
				
				/* naechster Schritt */
				Step.No = STEP_CREATE_DIR_CPULOG;
			}
			else if( DirCreate_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirCreate: Status=" );
				brsitoa(DirCreate_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirCreate_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			break;								

		/****************************************/
		/* Verzeichnis erstellen 				*/
		/****************************************/
		case STEP_CREATE_DIR_CPULOG:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CREATE_DIR"); 		
			
			DirCreate_0.enable = 1;
			DirCreate_0.pDevice = (UDINT)"root";
			DirCreate_0.pName = (UDINT)&LogDirFolder;
			DirCreate(&DirCreate_0);
			
			if( DirCreate_0.status == 0 )
			{
				/* External Control: StatusFlag setzen */
				if( gExternalControlAdr != 0)
				{
					pExternalControl = (ExternControl_typ*)gExternalControlAdr;
					
					pExternalControl->Status.bInitDone = 1;	
				}
				
				/* naechster Schritt */
				Step.No = STEP_CREATE_LOG_FILE;
			}
			else if( DirCreate_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirCreate: Status=" );
				brsitoa(DirCreate_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirCreate_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}
			break;			
			
		/****************************************/
		/* Logbuch erzeugen 					*/
		/****************************************/
		case STEP_CREATE_LOG_FILE:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CREATE_LOG_FILE"); 	
			
			 TestLogNewFileStatus = TestLogNewFile( (UDINT)&gLogFileName, (UDINT)&gMasterConfig.FileDeviceName, (UDINT)&gInfoStruct, LOG_OPTION_OW_FILE, gLogIdent);
			
			/* kein Fehler */
			if( TestLogNewFileStatus == 0 )
			{
				/* naechster Schritt */
				Step.No = STEP_SAVE_BUILD_INFO;

			}
			else if( TestLogNewFileStatus != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"TestLogNewFile: Status=" );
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
		case STEP_SAVE_BUILD_INFO:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SAVE_BUILD_INFO"); 					
			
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
			/* Logeintrag */
			EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)"TestStart", DTGetTime_0.DT1, TASK_CLASS_4);
			/* Testeinstellungen eintragen */
			if( gMasterConfig.ParallelRun.bEnable == 1 )
			{
				brsstrcpy( (UDINT)&Description, (UDINT)"ParallelRun: ON");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			
				brsstrcpy( (UDINT)&Description, (UDINT)"Testsystem Mode:");
				switch( gVisualisation.TestSettings.TestSystem.Mode )
				{
					case SINGLE:
						brsstrcat( (UDINT)&Description, (UDINT)" SINGLE RUN");
						break;
	
					case MULTI:
						brsstrcat( (UDINT)&Description, (UDINT)" MULTI RUN, ");
						brsitoa(gVisualisation.TestSettings.TestSystem.Repeats, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" Repeats");
						break;
				
					case DURATION:
						brsstrcat( (UDINT)&Description, (UDINT)" MULTI RUN, Testduration ");
						brsitoa(gVisualisation.TestSettings.TestSystem.Duration_h, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" hour(s)");
						break;
					
					case ENDLESS:
						brsstrcat( (UDINT)&Description, (UDINT)" MULTI RUN, endless loop");
						break;		
				}
			}
			else
			{
				brsstrcpy( (UDINT)&Description, (UDINT)"ParallelRun: OFF");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			
				brsstrcpy( (UDINT)&Description, (UDINT)"TestCpu Mode:");
				switch( gVisualisation.TestSettings.TestCpu.Mode )
				{
					case OneCycle:
						brsstrcat( (UDINT)&Description, (UDINT)" SINGLE RUN");
						break;
	
					case MultiCycle:
						brsstrcat( (UDINT)&Description, (UDINT)" MULTI RUN, ");
						brsitoa(gVisualisation.TestSettings.TestCpu.Repeats, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" Repeats");
						break;
				
					case Duration:
						brsstrcat( (UDINT)&Description, (UDINT)" MULTI RUN, Testduration ");
						brsitoa(gVisualisation.TestSettings.TestCpu.Duration_h, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" hour(s) each TestCPU");
						break;
				}
			}
			
			TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			
			/* soll die Speichergroesse ueberprueft werden? */
			if( gMasterConfig.MemCheck.MinMemSizePerCpu == 0)
			{
				/* naechster Schritt */
				Step.No = STEP_SET_START_STATE_CPU;
			}
			else
			{
				/* naechster Schritt */
				Step.No = STEP_CHECK_MEMSIZE;
			}			
			break;

		/**********************************************************************/
		/* Verf�gbaren Speicherplatz ueberpruefen							  */
		/**********************************************************************/
		case STEP_CHECK_MEMSIZE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CHECK_MEMSIZE");

			DevMemInfo_0.enable = 1;
			DevMemInfo_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
			DevMemInfo(&DevMemInfo_0);
			
			if( DevMemInfo_0.status == 0 )
			{		
				EnableCpuCnt = 0;
				/* wieviele Testlinge sind "enabled"*/
				for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
				{
					for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
					{
						if( CpuData[i].TestSettings.Setup[j].bEnable == 1 )
							EnableCpuCnt++;
					}
				}
				
				/* ist noch genuegend Speicher vorhanden */
				if( DevMemInfo_0.freemem >= gMasterConfig.MemCheck.MinMemSizePerCpu * EnableCpuCnt)
				{
					/* naechster Schritt */
					Step.No = STEP_SET_START_STATE_CPU;
				}
				else
				{
					/* Speicher ist zu klein -> Test Abbruch */
					TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)" to less free memory on the target -> test aborted", 0, TASK_CLASS_4);				
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)"to less free memory on the target -> test aborted", 0);	
					/* Text fuer Logbucheintrag erstellen (Status mitausgeben) */
					brsstrcpy( (UDINT)&Description, (UDINT)" needed minimal free memory: ");
					brsitoa( gMasterConfig.MemCheck.MinMemSizePerCpu * EnableCpuCnt, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&Description, (UDINT)" Bytes, actual free memory:");
					brsitoa( DevMemInfo_0.freemem, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
					brsstrcat( (UDINT)&Description, (UDINT)" Bytes");
					/* Eintrag erstellen */
					TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, 0);	
					
					/* naechster Schritt */
					Step.No = STEP_EXTERNAL_SCRIPT_COPY_LOG;
				}
			}	
			else if( DevMemInfo_0.status == fiERR_SYSTEM )
			{
				/* Speicher kann nicht ueberprueft werden -> trotzdem weitermachen */
				brsstrcpy( (UDINT)&Description, (UDINT)"DevMemInfo_0.status =  ");
				brsitoa( DevMemInfo_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)", FileIoGetSysError() = ");
				brsitoa( FileIoGetSysError(), (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				/* Eintrag erstellen */
				TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevMemInfo_0.status, (UDINT)"TestControl", (UDINT)&Description, 0);
				
				/* naechster Schritt */
				Step.No = STEP_SET_START_STATE_CPU;
			}						
			else if( DevMemInfo_0.status != 65535 )
			{
				/* Speicher kann nicht ueberprueft werden -> trotzdem weitermachen */
				brsstrcpy( (UDINT)&Description, (UDINT)"DevMemInfo_0.status =  ");
				brsitoa( DevMemInfo_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				/* Eintrag erstellen */
				TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevMemInfo_0.status, (UDINT)"TestControl", (UDINT)&Description, 0);
				/* naechster Schritt */
				Step.No = STEP_SET_START_STATE_CPU;
			}
			break;
																
		/****************************************/
		/* definierten Zustand herstellen 		*/
		/****************************************/
		case STEP_SET_START_STATE_CPU:
			/* Schritttext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SET_START_STATE_CPU");
			
			/* Merker zuruecksetzen */
			brsmemset( (UDINT)&FlagStruct[0], 0, sizeof(FlagStruct) );
			bWaitStep = 0;
			
			/* alle Cpus ausschalten */
			for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0] ); i++)
			{	/* CPU ist konfiguriert */
				if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].CpuName) != 0 )
				{
					gMasterConfig.Cpu[i].bDo = 0;
					/* InitIstall konfiguriert ist, sicherheitshalber ausschalten */
					for(j=0; j<sizeof( gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
					{
						if(gMasterConfig.Cpu[i].Setup[j].InitInstall.Mode != UndefinedMode)
						{
							/* USB BootStick sicherheitshalber ausschalten */	
							gMasterConfig.IO[ gMasterConfig.Cpu[i].Setup[j].InitInstall.IoIndex_BootStick ].bDo = 0;
							/* Schrittkette zuruecksetzen */
							CpuData[i].Intern.InitInstall.Step.No = 0;		
						}					
					}
				}
			}
			/* Wartenzeit*/
			TON_0.IN = 1;
			TON_0.PT = 5000;
			TON(&TON_0);
			
			if( TON_0.Q == 1 )
			{
				/* Timer zuruecksetzen */
				TON_0.IN = 0;
				TON(&TON_0);
				/* Counter zuruecksetzen */
				i=0;
				/* AR_logger Eintrag */
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)"all CPUs switched off", 0);	
				/* naechster Schritt */
				Step.No = STEP_SET_START_STATE_IO;
			}
			break;	
					
		/****************************************/
		/* definierten Zustand herstellen 		*/
		/****************************************/
		case STEP_SET_START_STATE_IO:
			/* Schritttext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SET_START_STATE_IO");
	
			/* Test abbrechen */
			if( bTestCanceled == 1 )
			{					
				/* Logfile abschlie�en */
				Step.No = STEP_EXTERNAL_SCRIPT_COPY_LOG;
				break;
			}			
	
			/* Einschaltverzoegerung */
			if( TON_SwitchOnDelay.Q == 1 )
			{					
				/* alle anderen Teilnehmer einschalten, falls so konfiguriert */
				for( ; i<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); i++)
				{
					/* ist der Datenpunkt konfiguriert? */
					if( gMasterConfig.IO[i].bEnable == 1 )
					{
						/* soll der Datenpunkt beim Teststart eingeschalten werden? ( keiner CPU zugewiesen , globale IO-Datenpunkte) */
						if( (gMasterConfig.IO[i].TestStart.bAutoOn == 1) && (brsstrlen( (UDINT)&gMasterConfig.IO[i].CpuName) == 0) )
						{
							/* Invertierter Eingang? */
							if( gMasterConfig.IO[i].bInverted == 1 )
							{
								gMasterConfig.IO[i].bDo = 0;
							}
							else
							{
								gMasterConfig.IO[i].bDo = 1;
							}
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON at TestStart - global IO ->" );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[i].Description);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);							
							/* Einschaltverzoegerung zuruecksetzen */
							TON_SwitchOnDelay.IN = 0;
							TON(&TON_SwitchOnDelay);
							i++;
							break;							
						}
						
						/* soll der Datenpunkt beim Teststart ausgeschalten werden? ( keiner CPU zugewiesen , globale IO-Datenpunkte) */
						if( (gMasterConfig.IO[i].TestStart.bAutoOff == 1) && (brsstrlen( (UDINT)&gMasterConfig.IO[i].CpuName) == 0) )
						{
							/* Invertierter Eingang? */
							if( gMasterConfig.IO[i].bInverted == 1 )
							{
								gMasterConfig.IO[i].bDo = 1;
							}
							else
							{
								gMasterConfig.IO[i].bDo = 0;
							}
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoOFF at TestStart - global IO ->" );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[i].Description);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);							
							/* Einschaltverzoegerung zuruecksetzen */
							TON_SwitchOnDelay.IN = 0;
							TON(&TON_SwitchOnDelay);
							i++;
							break;							
						}						
					}
				}
			}
				
			/* Einschaltverzoegerung der IOs */
			TON_SwitchOnDelay.IN = 1;
			TON_SwitchOnDelay.PT = gMasterConfig.ParallelRun.SwitchOnDelay_ms;
			TON(&TON_SwitchOnDelay);
			/* sind alle digitalen Datenpunkte durchsucht? */
			if( i >= sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ) )
			{
				/* globale Analoge IO durchsuchen */
				for( j=0; j<sizeof(gMasterConfig.AdditionalIO.Analog )/sizeof(gMasterConfig.AdditionalIO.Analog[0] ); j++)
				{
					/* ist der Datenpunkt konfiguriert? */
					if( gMasterConfig.AdditionalIO.Analog[j].bEnable == 1 )
					{
						if( ( gMasterConfig.AdditionalIO.Analog[j].TestStart.bEnable == 1) && (brsstrlen( (UDINT)& gMasterConfig.AdditionalIO.Analog[j].CpuName) == 0) )
						{
							/* Analogwert berechnen */
							Status = GetLinearCurveValue(gMasterConfig.AdditionalIO.Analog[j].TestStart.SetValue, &gMasterConfig.AdditionalIO.Analog[j]);
							
							if(Status == 0)
							{
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"AnalogIO set at TestStart - global IO ->" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" set to " );
								brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStart.SetValue, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" (" );
								brsitoa(gMasterConfig.AdditionalIO.Analog[j].iOutput, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)")" );										
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
							}
							else
							{
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"Error at AnalogIO set at TestStart - global IO ->" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" value not changed to " );
								brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStart.SetValue, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);										
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);									
								EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&LogMsg, DTGetTime_0.DT1, TASK_CLASS_4);			
							}
							
						}
					}						
				}				
				/* Logeintrag */
				EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"IO-StartState is set", DTGetTime_0.DT1, TASK_CLASS_4);			
				/* naechster Schritt */
				Step.No = STEP_SWITCH_ON_CPU;
			}
			break;
				
		/****************************************/
		/* TestCPUs einschalten 				*/	
		/****************************************/
		case STEP_SWITCH_ON_CPU:
			/* Schrittext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SWITCH_ON_CPU");	

			/* Test abbrechen */
			if( bTestCanceled == 1 )
			{					
				/* Logfile abschlie�en */
				Step.No = STEP_EXTERNAL_SCRIPT_COPY_LOG;
				break;
			}			
						
			/* Merker zuruecksetzen */
			bSwitchedOnFlag = bWaitStep;
			
			/* nach enable-ter CPU/Setup suchen */
			for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
			{	
				/* nur konfigurierte CPU behandeln */
				if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0)
					continue;
				
				FlagStruct[i].bCpuFinished = 1;
				FlagStruct[i].bEnable = 0;
				
				/* alle Setups kontrollieren, ob die CPU ein- oder schon ausgeschalten werden kann */
				for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
				{
					if( CpuData[i].TestSettings.Setup[j].bEnable == 1 )
					{
						FlagStruct[i].bEnable = 1;
						
						if( FlagStruct[i].bSetupFinished[j] == 0 )
							FlagStruct[i].bCpuFinished = 0;
					}
				}
				/* bereits fertige Testlinge ausschalten */
				if( (FlagStruct[i].bCpuFinished == 1) && (FlagStruct[i].bOldCpuFinished == 0) && (FlagStruct[i].bEnable == 1) )
				{
					/* CPU ausschalten */
					gMasterConfig.Cpu[i].bDo = 0;
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
					brsstrcat( (UDINT)&LogMsg, (UDINT)": Test Finished -> CPU switched off" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
									
					/* exklusive IO eventuelle wieder ausschalten */
					for( j=0; j<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); j++)
					{
						/* ist der Datenpunkt konfiguriert? */
						if( gMasterConfig.IO[j].bEnable == 1 )
						{
							/* gehoert dieser IO zu dieser CPU?  */
							if(brsstrcmp( (UDINT)&gMasterConfig.IO[j].CpuName, (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0 ) 
							{
								/* soll der Datenpunkt beim Testende ausgeschalten werden? */
								if( gMasterConfig.IO[j].TestEnd.bAutoOff == 1 )
								{
									/* Invertierter Eingang? */
									if( gMasterConfig.IO[j].bInverted == 1 )
									{
										gMasterConfig.IO[j].bDo = 1;
									}
									else
									{
										gMasterConfig.IO[j].bDo = 0;
									}
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoOFF at TestEnd - (CPU:" );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[j].Description);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);										
								}
								/* soll der Datenpunkt beim Testende eingeschalten werden? */
								if( gMasterConfig.IO[j].TestEnd.bAutoOn == 1 )
								{
									/* Invertierter Eingang? */
									if( gMasterConfig.IO[j].bInverted == 1 )
									{
										gMasterConfig.IO[j].bDo = 0;
									}
									else
									{
										gMasterConfig.IO[j].bDo = 1;
									}
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON at TestEnd - (CPU:" );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[j].Description);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);										
								}
							}
						}
					}
					
					/* exklusive IO eventuelle wieder zuruecksetzen */
					for( j=0; j<sizeof(gMasterConfig.AdditionalIO.Analog )/sizeof(gMasterConfig.AdditionalIO.Analog[0] ); j++)
					{
						/* ist der Datenpunkt konfiguriert? */
						if( gMasterConfig.AdditionalIO.Analog[j].bEnable == 1 )
						{
							/* gehoert dieser IO zu dieser CPU?  */
							if(brsstrcmp( (UDINT)&gMasterConfig.AdditionalIO.Analog[j].CpuName, (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0 ) 
							{
								/* soll der Datenpunkt beim Testende ausgeschalten werden? */
								if( gMasterConfig.AdditionalIO.Analog[j].TestStop.bEnable == 1 )
								{
									/* Analogwert berechnen */
									Status = GetLinearCurveValue(gMasterConfig.AdditionalIO.Analog[j].TestStop.SetValue, &gMasterConfig.AdditionalIO.Analog[j]);
									
									if(Status == 0)
									{
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)"AnalogIO set at TestEnd - (CPU:" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
										brsstrcat( (UDINT)&LogMsg, (UDINT)" set to " );
										brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStop.SetValue, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);
										brsstrcat( (UDINT)&LogMsg, (UDINT)" (" );
										brsitoa(gMasterConfig.AdditionalIO.Analog[j].iOutput, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)")" );										
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
									}
									else
									{
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)"Error at AnalogIO set at TestEnd - (CPU:" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
										brsstrcat( (UDINT)&LogMsg, (UDINT)" value not changed to " );
										brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStop.SetValue, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);										
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);									
										EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&LogMsg, DTGetTime_0.DT1, TASK_CLASS_4);			
									}
								}
							}
						}						
					}
					/* Merker setzen */
					FlagStruct[i].bOldCpuFinished = 1;					
				}	
								
				/* ist die CPU fuer den Test enabled, der Test noch nicht fertig */
				if( (FlagStruct[i].bEnable == 1) && (FlagStruct[i].bCpuFinished == 0) )
				{
					/* Merker setzen, das eine CPU eingeschalten wurde */
					bSwitchedOnFlag = 1;
				
					/* CPU ist noch nicht eingesschalten bzw. muss nicht neu initialisiert werden */
					if( (gMasterConfig.Cpu[i].bDo == 0) && (CpuData[i].Intern.CmdStep.No != STEP_INITIAL_INSTALL) )
					{
						bFound = 0;
						/* welches Setup ist ausgewaehlt? */
						for(j=0; j<sizeof( gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
						{
							/* Setup ist fuer Test ausgewaehlt und ist noch nicht fertig */
							if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (FlagStruct[i].bSetupFinished[j] == 0) )
							{
								bFound = 1;
								break;
							}
						}			
										
						/* muss eine OS-Installation durchgefuehrt werden */
						if( (bFound == 1) && (gMasterConfig.Cpu[i].Setup[j].InitInstall.Mode != UndefinedMode) && (DebugOption.bDisableInitInstall == 0 ) )
						{
							/* alles Setups Reseten */
							CpuData[i].Intern.bResetNextSetup = 0;
							/* OnlineStatus fuer die Visu setzen */
							CpuData[i].Status.Test.TestState = INSTALL;
							/* Kommando-Schritt setzen */
							CpuData[i].Intern.CmdStep.No = STEP_INITIAL_INSTALL;
						}
						else
						{
							if( DebugOption.bDisableInitInstall == 1 )
							{
								/* Logbucheintraege erstellen */
								brsstrcpy( (UDINT)&Description, (UDINT)"DEBUG OPTION: InitInstall is deactivate -> FAIL");
								EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);
							}	
													
							/* CPU einschalten */
							gMasterConfig.Cpu[i].bDo = 1;
							
							/* alles Setups Reseten */
							CpuData[i].Intern.bResetNextSetup = 0;
							/* Kommando-Schritt setzen */
							CpuData[i].Intern.CmdStep.No = STEP_WAIT_RESET_CMD;
							
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&Description, (UDINT)"Switch On CPU - ");
							brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
							EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, 0);										
						}
											
						/* muessen noch Testling-Exclusive IOs einschalten werden, falls so konfiguriert */
						for( j=0; j<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); j++)
						{
							/* ist der Datenpunkt konfiguriert? */
							if( gMasterConfig.IO[j].bEnable == 1 )
							{
								/* gehoert dieser IO zu dieser CPU */
								if( brsstrcmp( (UDINT)&gMasterConfig.IO[j].CpuName, (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0 ) 
								{
									/* soll der Datenpunkt beim Teststart eingeschalten werden? */
									if( gMasterConfig.IO[j].TestStart.bAutoOn == 1 )
									{
										/* Invertierter Eingang? */
										if( gMasterConfig.IO[j].bInverted == 1 )
										{
											gMasterConfig.IO[j].bDo = 0;
										}
										else
										{
											gMasterConfig.IO[j].bDo = 1;
										}
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON At TestStart - (CPU:" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[j].Description);
										brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);									
									}
									/* soll der Datenpunkt beim Teststart ausgeschalten werden? */
									if( gMasterConfig.IO[j].TestStart.bAutoOff == 1 )
									{
										/* Invertierter Eingang? */
										if( gMasterConfig.IO[j].bInverted == 1 )
										{
											gMasterConfig.IO[j].bDo = 1;
										}
										else
										{
											gMasterConfig.IO[j].bDo = 0;
										}
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoOFF At TestStart - (CPU:" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
										brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[j].Description);
										brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);									
									}
								}
							}
						}	
						
						/* exklusive IO eventuelle setzen */
						for( j=0; j<sizeof(gMasterConfig.AdditionalIO.Analog )/sizeof(gMasterConfig.AdditionalIO.Analog[0] ); j++)
						{
							/* ist der Datenpunkt konfiguriert? */
							if( gMasterConfig.AdditionalIO.Analog[j].bEnable == 1 )
							{
								/* geh�rt dieser IO zu dieser CPU?  */
								if(brsstrcmp( (UDINT)&gMasterConfig.AdditionalIO.Analog[j].CpuName, (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0 ) 
								{
									/* soll der Datenpunkt beim Testende ausgeschalten werden? */
									if( gMasterConfig.AdditionalIO.Analog[j].TestStart.bEnable == 1 )
									{
										/* Analogwert berechnen */
										Status = GetLinearCurveValue(gMasterConfig.AdditionalIO.Analog[j].TestStart.SetValue, &gMasterConfig.AdditionalIO.Analog[j]);
										
										if(Status == 0)
										{
											/* Logeintrag erstellen */
											brsstrcpy( (UDINT)&LogMsg, (UDINT)"AnalogIO set at TestStart - (CPU:" );
											brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
											brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
											brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
											brsstrcat( (UDINT)&LogMsg, (UDINT)" set to " );
											brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStart.SetValue, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);
											brsstrcat( (UDINT)&LogMsg, (UDINT)" (" );
											brsitoa(gMasterConfig.AdditionalIO.Analog[j].iOutput, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)")" );										
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
										}
										else
										{
											/* Logeintrag erstellen */
											brsstrcpy( (UDINT)&LogMsg, (UDINT)"Error at AnalogIO set at TestStart - (CPU:" );
											brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
											brsstrcat( (UDINT)&LogMsg, (UDINT)") exclusiver IO ->" );
											brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
											brsstrcat( (UDINT)&LogMsg, (UDINT)" value not changed to " );
											brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStart.SetValue, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);										
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);									
											EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&LogMsg, DTGetTime_0.DT1, TASK_CLASS_4);			
										}
									}
								}
							}						
						}
				
						break;
					}
				}
			}	
			/* sind noch Testlinge zum Testen vorhanden */
			if( bSwitchedOnFlag == 1 )
			{
				/* ist der Parallel-Modus aktiviert? */
				if( (gMasterConfig.ParallelRun.bEnable == 1) && (i<sizeof(CpuData)/sizeof(CpuData[0])) )
				{
					bWaitStep = 1;
					/* weitere CPU einschalten, aber erst etwas warten */
					Step.No = STEP_WAIT_FOR_NEXT_CPU;
				}
				else
				{
					bWaitStep = 0;	
					/* Liste der SupportCPUs loeschen */
					brsmemset((UDINT)&SupportCpuData, 0, sizeof(SupportCpuData) );	
					/* n�chster Schritt */
					Step.No = STEP_SEND_CMD;
				}
			}
			else
			{
				/* alle Tests sind beendet */

				/* keine Parallelbetrieb -> Endlosbetrieb */
				if( (gMasterConfig.ParallelRun.bEnable == 0 ) && (gTestControl.Setting.bEndless == 1) )
				{
					/* Zaehler erhoehen */
					ActRepeatCnt++;
					/* wieder von vorne beginnen */
					Step.No = STEP_SET_START_STATE_CPU;					
				}
				/* keine Parallelbetrieb -> bestimmte Anzahl von Wiederholungen -> es sind noch Wiederholungen zu machen? */
				else if( (gMasterConfig.ParallelRun.bEnable == 0 ) && (gVisualisation.TestSettings.TestSystem.Mode == MULTI) && (ActRepeatCnt <= gVisualisation.TestSettings.TestSystem.Repeats) )
				{
					/* Zae�hler erhoehen */
					ActRepeatCnt++;
					/* wieder von vorne beginnen */
					Step.No = STEP_SET_START_STATE_CPU;					
				}
				else
				{
					/* alle Tests sind beendet */
					/* globale IO eventuelle wieder ausschalten */
					for( j=0; j<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); j++)
					{
						/* ist der Datenpunkt konfiguriert? */
						if( gMasterConfig.IO[j].bEnable == 1 )
						{
							/* soll der Datenpunkt beim Testende ausgeschalten werden? ( globale IOs ) */
							if( (gMasterConfig.IO[j].TestEnd.bAutoOff == 1) && (brsstrlen( (UDINT)&gMasterConfig.IO[j].CpuName) == 0) )
							{
								/* Invertierter Eingang? */
								if( gMasterConfig.IO[j].bInverted == 1 )
								{
									gMasterConfig.IO[j].bDo = 1;
								}
								else
								{
									gMasterConfig.IO[j].bDo = 0;
								}
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoOFF At TestEnd - global IO ->" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[j].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);								
							}
							/* soll der Datenpunkt beim Testende ausgeschalten werden? ( globale IOs ) */
							if( (gMasterConfig.IO[j].TestEnd.bAutoOn == 1) && (brsstrlen( (UDINT)&gMasterConfig.IO[j].CpuName) == 0) )
							{
								/* Invertierter Eingang? */
								if( gMasterConfig.IO[j].bInverted == 1 )
								{
									gMasterConfig.IO[j].bDo = 0;
								}
								else
								{
									gMasterConfig.IO[j].bDo = 1;
								}
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"AutoON At TestEnd - global IO ->" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[j].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);								
							}
						}
					}									

				/* globale Analoge IO durchsuchen */
				for( j=0; j<sizeof(gMasterConfig.AdditionalIO.Analog )/sizeof(gMasterConfig.AdditionalIO.Analog[0] ); j++)
				{
					/* ist der Datenpunkt konfiguriert? */
					if( gMasterConfig.AdditionalIO.Analog[j].bEnable == 1 )
					{
						if( ( gMasterConfig.AdditionalIO.Analog[j].TestStop.bEnable == 1) && (brsstrlen( (UDINT)& gMasterConfig.AdditionalIO.Analog[j].CpuName) == 0) )
						{
							/* Analogwert berechnen */
							Status = GetLinearCurveValue(gMasterConfig.AdditionalIO.Analog[j].TestStop.SetValue, &gMasterConfig.AdditionalIO.Analog[j]);
							
							if(Status == 0)
							{
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"AnalogIO set at TestEnd - global IO ->" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" set to " );
								brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStop.SetValue, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" (" );
								brsitoa(gMasterConfig.AdditionalIO.Analog[j].iOutput, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)")" );										
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
							}
							else
							{
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)"Error at AnalogIO set at TestEnd - global IO ->" );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" value not changed to " );
								brsftoa(gMasterConfig.AdditionalIO.Analog[j].TestStop.SetValue, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[j].UnitText);										
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);									
								EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&LogMsg, DTGetTime_0.DT1, TASK_CLASS_4);			
							}
							
						}
					}						
				}									
										
					/* naechster Schritt */
					Step.No = STEP_EXTERNAL_SCRIPT_COPY_LOG;
				}
			}			
			break;

		/*********************************************************/
		/* Einschaltverzoegerung beim Parallelstart				 */	
		/*********************************************************/
		case STEP_WAIT_FOR_NEXT_CPU:			
			/* Schrittext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_FOR_NEXT_CPU");				

			/* Test abbrechen */
			if( bTestCanceled == 1 )
			{					
				/* Schrittkette zur�cksetzen */
				Step.No = STEP_FINISH_LOGFILE;
			}			
						
			TON_SwitchOnDelay.IN = 1;
			TON_SwitchOnDelay.PT = gMasterConfig.ParallelRun.SwitchOnDelay_ms;
			TON(&TON_SwitchOnDelay);
			
			if( TON_SwitchOnDelay.Q == 1 )
			{
				TON_SwitchOnDelay.IN = 0;
				TON(&TON_SwitchOnDelay);
				
				/* naechste CPU einschalten */
				Step.No = STEP_SWITCH_ON_CPU;
			}
			break;		
			
		/********************************************************/
		/* Kommandos schicken 									*/	
		/********************************************************/
		case STEP_SEND_CMD:
			/* Schrittext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SEND_CMD");				
			
			/* allen CPUs die Kommandos schicken */
			for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
			{					

				/* Test nur abbrechen, wenn das Start-Kommando bereits gesendet wurde, 
					RESET darf fertig durchgefuehrt werden, das die Initialisierung zu diesem Zeitpunkt bereits die Daten geloescht hat, 
					STEP_INITIAL_INSTALL wird einfach abgebrochen, TestCPU ist noch nicht lauff�hig */
				if( (bTestCanceled == 1) && (CpuData[i].Intern.CmdStep.No == STEP_SEND_START_CMD ) )
				{					
					/* Schrittkette auf abbruch setzen */
					CpuData[i].Intern.CmdStep.No = STEP_SEND_CANCEL_CMD;
				}
				
				switch( CpuData[i].Intern.CmdStep.No )
				{		
					/*********************************************************/
					/* muessen zusaetzliche */	
					/*********************************************************/
					case STEP_INITIAL_INSTALL:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_INITIAL_INSTALL");				
																					
						/* alle Setups kontrollieren */
						for(j=0; j<sizeof(CpuData[i].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
						{
							/* Setup ist noch nicht fertig */
							if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (FlagStruct[i].bSetupFinished[j] == 0) )
							{
								/* Test abbrechen */
								if( bTestCanceled == 1 )
								{
									/* Schrittkette zuruecksetzen*/
									CpuData[i].Intern.InitInstall.Step.No = 0;
									brsstrcpy( (UDINT)&CpuData[i].Intern.InitInstall.Step.Text, (UDINT)"");
									
									/* OnlineStatus fuer die Visu zuruecksetzen */
									if(	CpuData[i].Status.Test.TestState == INSTALL )
										CpuData[i].Status.Test.TestState = WAIT;

									
									/* Flag setzen */
									FlagStruct[i].bFatalError = 1;
									for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
									{
										if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
										{
											CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
											FlagStruct[i].bSetupFinished[x] = 1;
										}
									}	
									FlagStruct[i].bCpuFinished = 1;		
																		
									/* Logbucheintraege erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"Test canceled during installation of CPU= ");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&Description, (UDINT)", Setup= ");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);
									brsstrcat( (UDINT)&Description, (UDINT)" -> test on this CPU ABORTED");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);												
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;						
								}
								else
								{
									/* Funktion aufrufen */			
									StatusAddOption = ImageInstall( i, j);
									
									/* kein Fehler */
						 			if( StatusAddOption == 0 )
									{	
										/* OnlineStatus fuer die Visu zuruecksetzen */
										if(	CpuData[i].Status.Test.TestState == INSTALL )
										CpuData[i].Status.Test.TestState = WAIT;
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_WAIT_RESET_CMD;
									}
									else if( StatusAddOption != 65535 )
									{
										/* Fataler Fehler */
										for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
										{
											if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
											{
												CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
												FlagStruct[i].bSetupFinished[x] = 1;
												FlagStruct[i].bResultCopied[x] = 1;
											} 
										}
										
										/* OnlineStatus fuer die Visu zuruecksetzen */
										if(	CpuData[i].Status.Test.TestState == INSTALL )
											CpuData[i].Status.Test.TestState = ERROR;
			
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)": error at init-install -> test ABORTED" );
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
																		
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
									}								
								}
								break;								
							}
						}		
						
						break;
						
					/*********************************************************************************/
					/* Konfiguration per externem Tool installieren und danach mit Test weitermachen */	
					/*********************************************************************************/
					case STEP_CONFIG_INSTALL:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_CONFIG_INSTALL");				
	
						/* alle Setups kontrollieren */
						for(j=0; j<sizeof(CpuData[i].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
						{
							/* Setup ist noch nicht fertig */
							if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (FlagStruct[i].bSetupFinished[j] == 0) )
							{
								/* Test abbrechen */
								if( bTestCanceled == 1 )
								{
									/* Schrittkette zuruecksetzen*/
									CpuData[i].Intern.ConfigInstall.Step.No = 0;
									brsstrcpy( (UDINT)&CpuData[i].Intern.ConfigInstall.Step.Text, (UDINT)"");
									
									/* OnlineStatus f�r die Visu zuruecksetzen */
									if(	CpuData[i].Status.Test.TestState == INSTALL )
										CpuData[i].Status.Test.TestState = WAIT;

									
									/* Flag setzen */
									FlagStruct[i].bFatalError = 1;
									for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
									{
										if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
										{
											CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
											FlagStruct[i].bSetupFinished[x] = 1;
										}
									}	
									FlagStruct[i].bCpuFinished = 1;		
																		
									/* Logbucheintraege erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"Test canceled during config install of CPU= ");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&Description, (UDINT)", Setup= ");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);
									brsstrcat( (UDINT)&Description, (UDINT)" -> test on this CPU ABORTED");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);				
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;						
								}
								else
								{
									/* Funktion aufrufen */			
									StatusAddOption = ConfigInstall( i, j);
									
									/* kein Fehler */
						 			if( StatusAddOption == 0 )
									{	
										/* OnlineStatus fuer die Visu zuruecksetzen */
										if(	CpuData[i].Status.Test.TestState == INSTALL )
										CpuData[i].Status.Test.TestState = WAIT;
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_WAIT_RESET_CMD;
									}
									else if( StatusAddOption != 65535 )
									{
										/* Fataler Fehler */
										for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
										{
											if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
											{
												CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
												FlagStruct[i].bSetupFinished[x] = 1;
												FlagStruct[i].bResultCopied[x] = 1;
											} 
										}
										
										/* OnlineStatus fuer die Visu zuruecksetzen */
										if(	CpuData[i].Status.Test.TestState == INSTALL )
											CpuData[i].Status.Test.TestState = ERROR;
			
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)": error at config-install -> test ABORTED" );
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
																		
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
									}								
								}
								break;								
							}
						}		
						break;

					/************************************/
					/* Verzoegerung des Resetkommandos	*/
					/************************************/		
					case STEP_WAIT_RESET_CMD:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_WAIT_RESET_CMD");				
			
						CpuData[i].Intern.TON_RestartDelay.IN = 1;
						CpuData[i].Intern.TON_RestartDelay.PT = 30000;
						TON(&CpuData[i].Intern.TON_RestartDelay);
						
						if( CpuData[i].Intern.TON_RestartDelay.Q == 1 )
						{
								/* Timer zuruecksetzen */
								CpuData[i].Intern.TON_RestartDelay.IN = 0;
								TON(&CpuData[i].Intern.TON_RestartDelay);
								/* naechster Schritt */				
								CpuData[i].Intern.CmdStep.No = STEP_SEND_RESET_CMD;
						}
						break;		
	
					/*********************************************************/
					/* Warten bis CPU online ist und RESET-Kommando schicken */	
					/*********************************************************/
					case STEP_SEND_RESET_CMD:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_SEND_RESET_CMD");				
					
						/* Test ist gestarted */
						CpuData[i].Status.bTestStarted = 1;

						/* Pause wurde nicht gedrueckt */
						if( gTestControl.Cmd.bPause != 1)
						{
							/* alle Setups kontrollieren */
							for(j=0; j<sizeof(CpuData[i].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								/* Setup ist noch nicht fertig */
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && (FlagStruct[i].bSetupFinished[j] == 0) )
									break;
							}
							
							/* aktiver Setup-Idx merken */
							CpuData[i].Status.Test.ActiveSetupIdx = j;
							
							/* online und der Test ist noch nicht am laufen */
							if(	(CpuData[i].Status.OnlineState == RUN) && 			// CPU ist im RUN
								(CpuData[i].CmdToClient.Status.bBusy == 0) &&		// es laeuft noch kein Test
								(CpuData[i].CmdToClient.Status.ActCmd != RESET) &&	// es ist noch kein Resetkommando geschickt worden
								(CpuData[i].CmdToClient.Status.bReseted == 0) &&	// es ist noch nicht resetet
								(CpuData[i].CmdToClient.bSend == 0) )				// es wird derzeit kein Kommando geschickt
							{
								/* Start-Kommando senden */
								CpuData[i].CmdToClient.Data.Cmd = RESET;
								CpuData[i].CmdToClient.bSend = 1;
								/* SetupIndex uebergeben */
								CpuData[i].CmdToClient.Data.CmdData[0] = 0;
								/* beim ersten Mal 255 uebergeben, damit alle Daten zurueckgesetzt werden, ansonsten die Setup-ID */
								if( CpuData[i].Intern.bResetNextSetup == 0 )
									CpuData[i].CmdToClient.Data.CmdData[1] = 255;	
								else
									CpuData[i].CmdToClient.Data.CmdData[1] = j;	
																						
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Send RESET to CPU" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);						
							}
	
							/* es ist ein Fehler aufgetreten */
							if( (CpuData[i].CmdToClient.Status.bError == 1) && 
								( (CpuData[i].Status.OnlineState == RUN) || (CpuData[i].Status.OnlineState == VERSION_ERROR) || (CpuData[i].Status.OnlineState == RECONNECTION_ERROR) ) )
							{
								/* Fehler ist das erste mal aufgetreten */
								if( FlagStruct[i].bFatalError == 0 )
								{
									/* Flag setzen */
									FlagStruct[i].bFatalError = 1;
									for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
									{
										if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
										{
											CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
											FlagStruct[i].bSetupFinished[x] = 1;
										}
									}	
									FlagStruct[i].bCpuFinished = 1;
									CpuData[i].Status.bTestStarted = 0;

									/* Fataler Fehler auf der Test-CPU */
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"Fatal Error on '");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&Description, (UDINT)"' -> Test aborted");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, 0);
									
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
								}															
							}
							
							/* CPU ist reseted */
							if( CpuData[i].CmdToClient.Status.bReseted == 1 )
							{			
								/* bei TestCpuMode = Duration Start und Endzeit berechnen */
								if( (gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == Duration) )
								{
									CpuData[i].Intern.StartDT = DTGetTime_0.DT1;
									CpuData[i].Intern.EndDT = DTGetTime_0.DT1 + gVisualisation.TestSettings.TestCpu.Duration_h*3600;
									/* geschaetzte Testendzeit einblenden */
									TestEndDT = CpuData[i].Intern.EndDT;
									TestEndDT_VisuStatusDatapoint = 0;
									
								
								}
								/* naechster Schritt */				
								CpuData[i].Intern.CmdStep.No = STEP_SEND_START_CMD;
							}						
						}
						/* Pause wurde gedrueckt */
						else
						{
							/* keine Kommando schicken */
						}
						break;							
									
					/***************************************************/
					/* Warten bis CPU online ist und Kommando schicken */
					/***************************************************/
					case STEP_SEND_START_CMD:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_SEND_START_CMD");			
					
						/* Pause wurde nicht gedrueckt */
						if( gTestControl.Cmd.bPause == 0)
						{					
							/* alle Setups kontrollieren */
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								/* ist die CPU fuer den Test enabled und eingeschalten, und es wurde keine Fehler zurueckgeliefert */
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && 
									( (gMasterConfig.Cpu[i].bDo == 1) || ((gMasterConfig.Cpu[i].bDo == 0) && (CpuData[i].CmdFromClient.Data.Cmd != WAIT_NO_CMD)) ) && 
									(CpuData[i].CmdToClient.Status.bError == 0) )	
								{
									/* online und der Test ist noch nicht am laufen */
									if(	(CpuData[i].Status.OnlineState == RUN) && 							// CPU ist im RUN
										(CpuData[i].Status.Test.TestState != INIT) &&						// die Remanenten Daten wurden auf der TestCPU gelesen
										(CpuData[i].CmdToClient.Status.ActCmd != START_SINGLE) && 			// es ist noch kein Startkommando geschickt worden
										(CpuData[i].CmdToClient.Status.ActCmd != START_MULTI) &&
										(CpuData[i].CmdToClient.Status.ActCmd != START_DURATION) &&		
										(CpuData[i].CmdToClient.bSend == 0) &&								// es wird derzeit kein Kommando geschickt
										(FlagStruct[i].bSetupFinished[j] == 0) )							// der Test ist noch nicht fertig
									{
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										
										/* soll die CPU endlos den Test starten */
										if( (gMasterConfig.ParallelRun.bEnable == 1) && 
											(gVisualisation.TestSettings.TestSystem.Mode == ENDLESS) && 
											(gTestControl.Setting.bEndless == 1) )
										{	
											CpuData[i].CmdToClient.Data.Cmd = START_MULTI;
											CpuData[i].CmdToClient.Data.CmdData[0] = ENDLESS_REPEAT;
											brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_MULTI to CPU; DATA=");	
										}
										/* mehrfach durchlaufen */
										else if( ((gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) && (CpuData[i].Status.ActTestCnt < CpuData[i].TestSettings.Setup[j].RepeatCnt-1)) || 
												 ((gMasterConfig.ParallelRun.bEnable == 1) && (gVisualisation.TestSettings.TestSystem.Mode == MULTI) && (CpuData[i].Status.ActTestCnt < CpuData[i].TestSettings.Setup[j].RepeatCnt-1)) )
										{											
											CpuData[i].CmdToClient.Data.Cmd = START_MULTI;
											CpuData[i].CmdToClient.Data.CmdData[0] = CpuData[i].TestSettings.Setup[j].RepeatCnt;
											brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_MULTI to CPU; DATA=");	
										}
										/* mehrfach durchlaufen beenden */
										else if( ((gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) && (CpuData[i].Status.ActTestCnt == CpuData[i].TestSettings.Setup[j].RepeatCnt-1)) || 
												 ((gMasterConfig.ParallelRun.bEnable == 1) && (gVisualisation.TestSettings.TestSystem.Mode == MULTI) && (CpuData[i].Status.ActTestCnt == CpuData[i].TestSettings.Setup[j].RepeatCnt-1)) )
										{											
											CpuData[i].CmdToClient.Data.Cmd = START_SINGLE;
											CpuData[i].CmdToClient.Data.CmdData[0] = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_SINGLE to CPU; DATA=");	
										}
										/* Testdauer Serieller Betrieb */
										else if( (gMasterConfig.ParallelRun.bEnable == 0) && (gVisualisation.TestSettings.TestCpu.Mode == Duration) )
										{
											/* ist die Zeit schon abgelaufen? */
											if( DiffDT( CpuData[i].Intern.EndDT, DTGetTime_0.DT1) != 0xFFFFFFFF )
											{
												CpuData[i].CmdToClient.Data.Cmd = START_DURATION;
												CpuData[i].CmdToClient.Data.CmdData[0] = gVisualisation.TestSettings.TestCpu.Duration_h;
												brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_DURATION to CPU; DATA=");	
											}
											else
											{
												/* Zeit ist abgelaufen */
												CpuData[i].CmdToClient.Data.Cmd = START_SINGLE;
												CpuData[i].CmdToClient.Data.CmdData[0] = 0;
												brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_SINGLE to CPU; DATA=");	
											}
										}
										/* Testdauer Parallelbetrieb */
										else if( (gMasterConfig.ParallelRun.bEnable == 1) && (gVisualisation.TestSettings.TestSystem.Mode == DURATION) )
										{
											/* ist die Zeit schon abgelaufen? */
											if( DiffDT( TestEndDT, DTGetTime_0.DT1) != 0xFFFFFFFF )
											{
												CpuData[i].CmdToClient.Data.Cmd = START_DURATION;
												CpuData[i].CmdToClient.Data.CmdData[0] = gVisualisation.TestSettings.TestSystem.Duration_h;
												brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_DURATION to CPU; DATA=");	
											}
											else
											{
												/* Zeit ist abgelaufen */
												CpuData[i].CmdToClient.Data.Cmd = START_SINGLE;
												CpuData[i].CmdToClient.Data.CmdData[0] = 0;
												brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_SINGLE to CPU; DATA=");	
											}
										}
											
										else
										{
											/* nur einmal starten */
											CpuData[i].CmdToClient.Data.Cmd = START_SINGLE;
											CpuData[i].CmdToClient.Data.CmdData[0] = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_SINGLE to CPU; DATA=");	
										}
										/* welche Konfiguration wird benoetigt */
										CpuData[i].CmdToClient.Data.CmdData[1] = CpuData[i].Status.Test.ActiveSetupIdx = j;	
										/* Start-Kommando senden */											
										CpuData[i].CmdToClient.bSend = 1;
										
										/* Timer zuruecksetzen */
										CpuData[i].Intern.TON_0.IN = 0;
										TON(&CpuData[i].Intern.TON_0);	
																				
										/* Logeintrag erstellen */
										for(x=0; x<sizeof(CpuData[0].CmdToClient.Data.CmdData)/sizeof(CpuData[0].CmdToClient.Data.CmdData[0]);x++)
										{					
											brsitoa(CpuData[i].CmdToClient.Data.CmdData[x], (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)"|");
										}
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
									}
									/* wurde der Endlos-/Multimodus beendet? */
									else if( (CpuData[i].Status.OnlineState == RUN) && 						// CPU ist im RUN
											 (CpuData[i].Status.Test.TestState != INIT) &&					// die Remanenten Daten wurden auf der TestCPU gelesen
//											 (CpuData[i].CmdToClient.Status.bBusy == 1) &&					// es laeuft noch ein Test
											 (CpuData[i].CmdToClient.Data.Cmd == START_MULTI) && 			// es ist ein Startkommando geschickt worden
											 (gTestControl.Setting.bEndless == 0) && 						// es soll der Endlos-Modus beendet werden 
											 ( ((gMasterConfig.ParallelRun.bEnable == 1) && (CpuData[i].Status.ActTestCnt >= gTestControl.Setting.RepeatCnt-1)) ||
											   ((gMasterConfig.ParallelRun.bEnable == 0) && (CpuData[i].Status.ActTestCnt == gVisualisation.TestSettings.TestCpu.Repeats-1)) ) &&						
											 (CpuData[i].CmdToClient.bSend == 0) &&							// es wird derzeit kein Kommando geschickt
											 (FlagStruct[i].bSetupFinished[j] == 0) )						// der Test ist noch nicht fertig
									{
										/* Start-Kommando erneut senden */
										CpuData[i].CmdToClient.Data.Cmd = START_SINGLE;
										/* endlos/multi durch Single ersetzen */
										CpuData[i].CmdToClient.Data.CmdData[0] = 0;
										/* welche Konfiguration wird benoetigt */
										CpuData[i].CmdToClient.Data.CmdData[1] = CpuData[i].Status.Test.ActiveSetupIdx = j;											
																				
										CpuData[i].CmdToClient.bSend = 1;
										
										/* Timer zuruecksetzen */
										CpuData[i].Intern.TON_0.IN = 0;
										TON(&CpuData[i].Intern.TON_0);	
										
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_SINGLE to CPU; DATA=");							
										for(x=0; x<sizeof(CpuData[0].CmdToClient.Data.CmdData)/sizeof(CpuData[0].CmdToClient.Data.CmdData[0]);x++)
										{					
											brsitoa(CpuData[i].CmdToClient.Data.CmdData[x], (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)"|");
										}
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
									}
									/* wurde das Ende der Testdauer erreicht? */
									else if( (CpuData[i].Status.OnlineState == RUN) && 						// CPU ist im RUN
											 (CpuData[i].Status.Test.TestState != INIT) &&					// die Remanenten Daten wurden auf der TestCPU gelesen
											 (CpuData[i].CmdToClient.Status.bBusy == 1) &&					// es laeuft noch ein Test
											 (CpuData[i].CmdToClient.Status.ActCmd == START_DURATION) && 	// es ist ein Startkommando geschickt worden
											 ( ((gMasterConfig.ParallelRun.bEnable == 1) && ( DiffDT( TestEndDT, DTGetTime_0.DT1) == 0xFFFFFFFF )) ||
											   ((gMasterConfig.ParallelRun.bEnable == 0) && ( DiffDT( CpuData[i].Intern.EndDT, DTGetTime_0.DT1) == 0xFFFFFFFF )) ) &&						
											 (CpuData[i].CmdToClient.bSend == 0) &&							// es wird derzeit kein Kommando geschickt
											 (FlagStruct[i].bSetupFinished[j] == 0) )						// der Test ist noch nicht fertig
									{
										/* Start-Kommando erneut senden */
										CpuData[i].CmdToClient.Data.Cmd = START_SINGLE;
										/* endlos/multi durch Single ersetzen */
										CpuData[i].CmdToClient.Data.CmdData[0] = 0;
										/* welche Konfiguration wird benoetigt */
										CpuData[i].CmdToClient.Data.CmdData[1] = CpuData[i].Status.Test.ActiveSetupIdx = j;											
																				
										CpuData[i].CmdToClient.bSend = 1;
										
										/* Timer zuruecksetzen */
										CpuData[i].Intern.TON_0.IN = 0;
										TON(&CpuData[i].Intern.TON_0);	
										
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)": Send START_SINGLE to CPU; DATA=");							
										for(x=0; x<sizeof(CpuData[0].CmdToClient.Data.CmdData)/sizeof(CpuData[0].CmdToClient.Data.CmdData[0]);x++)
										{					
											brsitoa(CpuData[i].CmdToClient.Data.CmdData[x], (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)"|");
										}
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
									}
										/* die Verbindung ist unterbrochen */
									else if( ( (CpuData[i].Status.OnlineState == OFFLINE) || (CpuData[i].Status.OnlineState == PING) ) && 
											 ( (CpuData[i].CmdToClient.Data.Cmd == START_MULTI) || 
											   (CpuData[i].CmdToClient.Data.Cmd == START_DURATION) || 
											   (CpuData[i].CmdToClient.Data.Cmd == START_SINGLE) )&&
											 (CpuData[i].CmdFromClient.Data.Cmd != POWERFAIL_CPU) && 
											 (CpuData[i].CmdFromClient.Data.Cmd != TESTSYSTEM_POWERFAIL) && 
	 										 (CpuData[i].CheckReconnection.bStart == 0) )
									{
										CpuData[i].Intern.TON_0.IN = 1;
										CpuData[i].Intern.TON_0.PT = gMasterConfig.Connection.TimeOut_ms;
										TON(&CpuData[i].Intern.TON_0);
										
										/* Timeout abgelaufen */
										if( CpuData[i].Intern.TON_0.Q == 1)
										{
											/* Verbindungsfehler setzen */
											CpuData[i].CheckReconnection.bReconnectFailed = 1;
											CpuData[i].Status.OnlineState = RECONNECTION_ERROR;	
											/* Flag setzen */
											FlagStruct[i].bFatalError = 1;
											for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
											{
												if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
												{
													CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
													FlagStruct[i].bSetupFinished[x] = 1;
												}
											}	
											FlagStruct[i].bCpuFinished = 1;											
											/* Logbucheintraege erstellen */
											brsstrcpy( (UDINT)&Description, (UDINT)"Connection error during start cmd on CPU=");
											brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
											brsstrcat( (UDINT)&Description, (UDINT)" , Setup=");
											brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[ CpuData[i].Status.Test.ActiveSetupIdx ].Name);
											brsstrcat( (UDINT)&Description, (UDINT)" - RepeatCnt: ");
											brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);												
											EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
											/* Logbucheintraege erstellen */
											brsstrcpy( (UDINT)&Description, (UDINT)"Connection error during start after ");
											brsitoa( CpuData[i].Status.ActTestCnt, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&Description, (UDINT)" recount(s) -> test on this CPU ABORTED");
											EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
											/* naechster Schritt */				
											CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
											/* Setupschleife verlassen */
											break;
										}
									}
								}

								/* ist das richtige Kommando beendet? */
								if( (CpuData[i].CmdToClient.Status.bFinished == 1) && 
									(CpuData[i].CmdToClient.Data.Cmd == START_SINGLE) &&
									(CpuData[i].CmdToClient.Status.ActCmd == START_SINGLE) &&
									(FlagStruct[i].bSetupFinished[j] == 0) && 
									(CpuData[i].TestSettings.Setup[j].bEnable == 1) )
								{
									brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name) != 0)
									{
										brsstrcat( (UDINT)&Description, (UDINT)", Setup:");
										brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);
									}
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.ArVersion);								
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.AsVersion);	
									brsstrcat( (UDINT)&Description, (UDINT)" - RepeatCnt: ");
									brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
									brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);				
									brsstrcat( (UDINT)&Description, (UDINT)" Test finished, Result=");
								
									if( CpuData[i].Status.Test.Setup[j].bTestFailed == 0 )
									{
										/* Test hat keinen Fehler geliefert */
										brsstrcat( (UDINT)&Description, (UDINT)"PASS");	
										EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);						
									}
									else
									{
										/* Test hat einen Fehler geliefert */
										brsstrcat( (UDINT)&Description, (UDINT)"FAIL");	
										EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);						
									}
									
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);						
					
									/* Flag setzen */
									FlagStruct[i].bSetupFinished[j] = 1;	

									/* N�chster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_SEND_COPY_COMMAND;
									break;
								}
								/* Fataler Fehler */
								if( (CpuData[i].CmdToClient.Status.bError == 1) && ( FlagStruct[i].bFatalError == 0) )
								{
									/* Flag setzen */
									FlagStruct[i].bFatalError = 1;
									for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
									{
										if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
										{
											CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
											FlagStruct[i].bSetupFinished[x] = 1;
										}
									}	
									FlagStruct[i].bCpuFinished = 1;									
									/* Fataler Fehler auf der Test-CPU */
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"Fatal Error on '");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Description);
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.ArVersion);								
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.AsVersion);	
									brsstrcat( (UDINT)&Description, (UDINT)" - RepeatCnt: ");
									brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
									brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);												
									brsstrcat( (UDINT)&Description, (UDINT)"' -> manual inspection recommended");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
									
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
									/* Setupschleife verlassen */
									break;
								}
							}
						}
						else
						{
							/* online und der Test ist noch nicht pausiert */
							if(	(CpuData[i].Status.OnlineState == RUN) && 			// CPU ist im RUN
								(CpuData[i].CmdToClient.Status.ActCmd != PAUSE) &&	// es ist noch kein Pausekommando geschickt worden
								(CpuData[i].CmdToClient.bSend == 0) )				// es wird derzeit kein Kommando geschickt
							{
								/* Pause-Kommando senden */
								CpuData[i].CmdToClient.Data.Cmd = PAUSE;						
								CpuData[i].CmdToClient.bSend = 1;
							}			
						}
						break;
						
					/************************************************************/
					/* ABBRUCH: Warten bis CPU online ist und Kommando schicken	*/
					/************************************************************/
					case STEP_SEND_CANCEL_CMD:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_SEND_CANCEL_CMD");			
					
						/* Pause wurde nicht gedrueckt */
						if( gTestControl.Cmd.bPause == 0)
						{					
							/* alle Setups kontrollieren */
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								/* ist die CPU fuer den Test enabled und eingeschalten, und es wurde keine Fehler zurueckgeliefert */
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && 
									( (gMasterConfig.Cpu[i].bDo == 1) || ((gMasterConfig.Cpu[i].bDo == 0) && (CpuData[i].CmdFromClient.Data.Cmd != WAIT_NO_CMD)) ) && 
									(CpuData[i].CmdToClient.Status.bError == 0) )	
								{
									/* online und der Test ist noch nicht am laufen */
									if(	(CpuData[i].Status.OnlineState == RUN) && 					// CPU ist im RUN
										(CpuData[i].CmdToClient.Status.ActCmd != CANCEL) &&			// es ist noch kein Abbruchkommando geschickt worden
										(CpuData[i].CmdToClient.bSend == 0) &&						// es wird derzeit kein Kommando geschickt
										(FlagStruct[i].bSetupFinished[j] == 0) )					// der Test ist noch nicht fertig
									{
										/* Start-Kommando senden */
										CpuData[i].CmdToClient.Data.Cmd = CANCEL;
										/* soll die CPU endlos den Test starten */
										CpuData[i].CmdToClient.Data.CmdData[0] = 0;
										/* welche Konfiguration wird benoetigt */
										CpuData[i].CmdToClient.Data.CmdData[1] = CpuData[i].Status.Test.ActiveSetupIdx = j;	
											
										CpuData[i].CmdToClient.bSend = 1;
										
										/* Timer zuruecksetzen */
										CpuData[i].Intern.TON_0.IN = 0;
										TON(&CpuData[i].Intern.TON_0);	
																				
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)": Send CANCEL to CPU; DATA=");	
										for(x=0; x<sizeof(CpuData[0].CmdToClient.Data.CmdData)/sizeof(CpuData[0].CmdToClient.Data.CmdData[0]);x++)
										{					
											brsitoa(CpuData[i].CmdToClient.Data.CmdData[x], (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)"|");
										}
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
									}
									/* die Verbindung ist unterbrochen */
									else if( ( (CpuData[i].Status.OnlineState == OFFLINE) || (CpuData[i].Status.OnlineState == PING) ) && 
											 (CpuData[i].CmdToClient.Data.Cmd == CANCEL) && 
	 										 (CpuData[i].CheckReconnection.bStart == 0) )
									{
										CpuData[i].Intern.TON_0.IN = 1;
										CpuData[i].Intern.TON_0.PT = gMasterConfig.Connection.TimeOut_ms;
										TON(&CpuData[i].Intern.TON_0);
										
										/* Timeout abgelaufen */
										if( CpuData[i].Intern.TON_0.Q == 1)
										{
											/* Verbindungsfehler setzen */
											CpuData[i].CheckReconnection.bReconnectFailed = 1;
											CpuData[i].Status.OnlineState = RECONNECTION_ERROR;	
											/* Flag setzen */
											FlagStruct[i].bFatalError = 1;
											for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
											{
												if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
												{
													CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
													FlagStruct[i].bSetupFinished[x] = 1;
												}
											}	
											FlagStruct[i].bCpuFinished = 1;											
											/* Logbucheintraege erstellen */
											brsstrcpy( (UDINT)&Description, (UDINT)"Connection error during CANCEL cmd on CPU '");
											brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
											brsstrcat( (UDINT)&Description, (UDINT)" -> test on this CPU ABORTED");
											EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);												
											/* naechster Schritt */				
											CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
											/* Setupschleife verlassen */
											break;
										}
									}
								}
								/* ist das richtige Kommando beendet? */
								if( (CpuData[i].CmdToClient.Status.bFinished == 1) && 
									(CpuData[i].CmdToClient.Status.ActCmd == CANCEL) &&
									(FlagStruct[i].bSetupFinished[j] == 0) && 
									(CpuData[i].TestSettings.Setup[j].bEnable == 1) )
								{
									brsstrcpy( (UDINT)&Description, (UDINT)"Test canceled on '");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name) != 0)
									{
										brsstrcat( (UDINT)&Description, (UDINT)"|");
										brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[j].bEnable);
									}
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.ArVersion);								
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.AsVersion);	
									brsstrcat( (UDINT)&Description, (UDINT)" - RepeatCnt: ");
									brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
									brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
																											
									if( CpuData[i].Status.Test.Setup[j].bTestFailed == 0 )
									{
										/* Test hat keinen Fehler geliefert */
										brsstrcat( (UDINT)&Description, (UDINT)"' :PASS(CANCEL)");	
										EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);						
									}
									else
									{
										/* Test hat einen Fehler geliefert */
										brsstrcat( (UDINT)&Description, (UDINT)" :FAIL(CANCEL)");	
										EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);						
									}
									
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);						
					
									/* Flag setzen */
									FlagStruct[i].bSetupFinished[j] = 1;
																										
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_SEND_COPY_COMMAND;
									break;
								}
								/* Fataler Fehler */
								if( (CpuData[i].CmdToClient.Status.bError == 1) && ( FlagStruct[i].bFatalError == 0) )
								{
									/* Flag setzen */
									FlagStruct[i].bFatalError = 1;
									for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
									{
										if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
										{
											CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
											FlagStruct[i].bSetupFinished[x] = 1;
										}
									}	
									FlagStruct[i].bCpuFinished = 1;									
									/* Fataler Fehler auf der Test-CPU */
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"Fatal Error on '");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Description);
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.ArVersion);								
									brsstrcat( (UDINT)&Description, (UDINT)" / ");
									brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.AsVersion);										
									brsstrcat( (UDINT)&Description, (UDINT)" - RepeatCnt: ");
									brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
									brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
									brsstrcat( (UDINT)&Description, (UDINT)"' -> manual inspection recommended");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
									
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
									/* Setupschleife verlassen */
									break;
								}
							}
						}
						break;

					/****************************************************/
					/* Kommando zum Ergebnisse umkopieren schicken		*/
					/****************************************************/
					case STEP_SEND_COPY_COMMAND:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_SEND_COPY_COMMAND");				
						
						/* Pause wurde nicht gedrueckt */
						if( gTestControl.Cmd.bPause == 0)
						{					
							bCopyResultsPossible = 1;
							
							for(j=0; j<sizeof(FlagStruct)/sizeof(FlagStruct[0]); j++)
							{
								if( FlagStruct[j].bCopyResultActive == 1)
								{
									bCopyResultsPossible = 0;
									break;
								}
							}
							
							/* alle Setups kontrollieren */
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								/* ist die CPU fuer den Test enabled und eingeschalten, und es wurde keine Fehler zurueckgeliefert */
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && 
									( (gMasterConfig.Cpu[i].bDo == 1) || ((gMasterConfig.Cpu[i].bDo == 0) && (CpuData[i].CmdFromClient.Data.Cmd != WAIT_NO_CMD)) ) && 
									(CpuData[i].CmdToClient.Status.bError == 0) )	
								{
									/* online und der Test ist noch nicht am laufen */
									if(	(CpuData[i].Status.OnlineState == RUN) && 					// CPU ist im RUN
										(CpuData[i].CmdToClient.Status.ActCmd != COPY_RESULT) &&	// es ist noch kein Kopierkommando geschickt worden
										(CpuData[i].CmdToClient.bSend == 0) &&						// es wird derzeit kein Kommando geschickt
										( (bCopyResultsPossible == 1) || (FlagStruct[i].bCopyResultActive == 1)) &&					// ist eine Abschluss einer anderen CPU aktiv
										(FlagStruct[i].bResultCopied[j] == 0) &&
										(FlagStruct[i].bSetupFinished[j] == 1) )					// der Test ist noch nicht fertig
									{
										/* Kopier-Kommando senden */
										CpuData[i].CmdToClient.Data.Cmd = COPY_RESULT;
										CpuData[i].CmdToClient.Data.CmdData[0] = 0;
										/* welche Konfiguration wird ben�tigt */
										CpuData[i].CmdToClient.Data.CmdData[1] = CpuData[i].Status.Test.ActiveSetupIdx = j;	
											
										CpuData[i].CmdToClient.bSend = 1;
										
										FlagStruct[i].bCopyResultActive = 1;
										
										/* Timer zuruecksetzen */
										CpuData[i].Intern.TON_0.IN = 0;
										TON(&CpuData[i].Intern.TON_0);	
																				
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
										brsstrcat( (UDINT)&LogMsg, (UDINT)": Send COPY_RESULT to CPU; DATA=");	
										for(x=0; x<sizeof(CpuData[0].CmdToClient.Data.CmdData)/sizeof(CpuData[0].CmdToClient.Data.CmdData[0]);x++)
										{					
											brsitoa(CpuData[i].CmdToClient.Data.CmdData[x], (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)"|");
										}
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
									}
									/* die Verbindung ist unterbrochen */
									else if( ( (CpuData[i].Status.OnlineState == OFFLINE) || (CpuData[i].Status.OnlineState == PING) ) && 
											 (CpuData[i].CmdToClient.Data.Cmd == COPY_RESULT) &&
											 ( (bCopyResultsPossible == 1) || (FlagStruct[i].bCopyResultActive == 1)) &&					// ist eine Abschluss einer anderen CPU aktiv
	 										 (CpuData[i].CheckReconnection.bStart == 0) )
									{
										CpuData[i].Intern.TON_0.IN = 1;
										CpuData[i].Intern.TON_0.PT = gMasterConfig.Connection.TimeOut_ms;
										TON(&CpuData[i].Intern.TON_0);
										
										/* Timeout abgelaufen */
										if( CpuData[i].Intern.TON_0.Q == 1)
										{
											/* Verbindungsfehler setzen */
											CpuData[i].CheckReconnection.bReconnectFailed = 1;
											CpuData[i].Status.OnlineState = RECONNECTION_ERROR;	
											/* Flag setzen */
											FlagStruct[i].bFatalError = 1;
											FlagStruct[i].bCopyResultActive = 0;
											for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
											{
												if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
												{
													CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
													FlagStruct[i].bSetupFinished[x] = 1;
													FlagStruct[i].bResultCopied[x] = 1;
												}
											}	
											/* Logbucheintraege erstellen */
											brsstrcpy( (UDINT)&Description, (UDINT)"Connection error during 'copy result' cmd on CPU '");
											brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
											brsstrcat( (UDINT)&Description, (UDINT)" / ");
											brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.ArVersion);								
											brsstrcat( (UDINT)&Description, (UDINT)" / ");
											brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Status.AsVersion);	
											brsstrcat( (UDINT)&Description, (UDINT)" - RepeatCnt: ");
											brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);	
							
											EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);												
											/* naechster Schritt */				
											CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
											/* Setupschleife verlassen */
											break;
										}
									}
								}
												
								/* ist das richtige Kommando beendet? */
								if( (CpuData[i].CmdToClient.Status.bFinished == 1) && 
									(CpuData[i].CmdToClient.Status.ActCmd == COPY_RESULT) )
								{
									FlagStruct[i].bCopyResultActive = 0;
									
									FlagStruct[i].bResultCopied[ CpuData[i].CmdToClient.Data.CmdData[1] ] = 1;

									
									brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].Setup[ CpuData[i].CmdToClient.Data.CmdData[1] ].Name) != 0)
									{
										brsstrcat( (UDINT)&Description, (UDINT)", Setup:");
										brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[ CpuData[i].CmdToClient.Data.CmdData[1] ].Name);
									}
									brsstrcat( (UDINT)&Description, (UDINT)" results copied");
								
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);						
					
									/* aktuellen Namen zusammensetzen */
									brsstrcpy( (UDINT)&CpuData[i].Intern.SourceName, (UDINT)&gMasterConfig.LogDir );
									brsstrcat( (UDINT)&CpuData[i].Intern.SourceName, (UDINT)"//");
									brsstrcat( (UDINT)&CpuData[i].Intern.SourceName, (UDINT)&gMasterConfig.Cpu[i].CpuName );
									brsstrcat( (UDINT)&CpuData[i].Intern.SourceName, (UDINT)"_");
									brsitoa( CpuData[i].CmdToClient.Data.CmdData[1], (UDINT)TmpStr);
									brsstrcat( (UDINT)&CpuData[i].Intern.SourceName, (UDINT)&TmpStr);						
									
									/* neunen Namen zusammensetzen */
									brsstrcpy( (UDINT)&CpuData[i].Intern.DestinationName, (UDINT)&gMasterConfig.LogDir );
									brsstrcat( (UDINT)&CpuData[i].Intern.DestinationName, (UDINT)"//");
									brsstrcat( (UDINT)&CpuData[i].Intern.DestinationName, (UDINT)&gMasterConfig.Cpu[i].CpuName );
									/* Muss der Ordner mit den Testergebnissen umbenannt werden ? (mehrere Setups bei dieser CPU)*/
									if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].Setup[ CpuData[i].CmdToClient.Data.CmdData[1] ].Name) != 0)
									{
										brsstrcat( (UDINT)&CpuData[i].Intern.DestinationName, (UDINT)"_");
										brsstrcat( (UDINT)&CpuData[i].Intern.DestinationName, (UDINT)&gMasterConfig.Cpu[i].Setup[ CpuData[i].CmdToClient.Data.CmdData[1] ].Name );	
									}
									
									/* eventuelle SupportCPUs bei seriellen Betrieb in den Ergebnis-Ordner der TestCPU umkopieren */
									if( gMasterConfig.ParallelRun.bEnable == 0 ) 
									{
										for(x=0; x<CNT_SUPPORT_CPU; x++)
										{
											if( brsstrlen( (UDINT)&SupportCpuData[x].IpAddr) != 0)
											{
												brsstrcpy( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)&gMasterConfig.LogDir );
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)"//");
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)&gMasterConfig.IO[ SupportCpuData[x].Intern.IoIdx ].Name );
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)"_0");
											
												/* neunen Namen zusammensetzen */
												brsstrcpy( (UDINT)&SupportCpuData[x].Intern.DestinationName, (UDINT)&CpuData[i].Intern.SourceName);
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.DestinationName, (UDINT)"//");
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.DestinationName, (UDINT)&gMasterConfig.IO[ SupportCpuData[x].Intern.IoIdx ].Name );
											}
										}								
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_RENAME_SUPPORTCPU_RESULT;
									}
									/* im parallelen Betrieb bleiben die SupportCPUs im Root-Verzeichnis, also nur '_0' loeschen machen */
									else
									{
										for(x=0; x<CNT_SUPPORT_CPU; x++)
										{
											if( brsstrlen( (UDINT)&SupportCpuData[x].IpAddr) != 0)
											{
												brsstrcpy( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)&gMasterConfig.LogDir );
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)"//");
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)&gMasterConfig.IO[ SupportCpuData[x].Intern.IoIdx ].Name );
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.SourceName, (UDINT)"_0");
											
												/* neunen Namen zusammensetzen */
												brsstrcpy( (UDINT)&SupportCpuData[x].Intern.DestinationName, (UDINT)&gMasterConfig.LogDir );
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.DestinationName, (UDINT)"//");
												brsstrcat( (UDINT)&SupportCpuData[x].Intern.DestinationName, (UDINT)&gMasterConfig.IO[ SupportCpuData[x].Intern.IoIdx ].Name );
											}
										}										
										
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_RENAME_TESTCPU_RESULT;
									}					
									break;
								}
								/* Fataler Fehler */
								if( (CpuData[i].CmdToClient.Status.bError == 1) && ( FlagStruct[i].bFatalError == 0) )
								{
									/* Flag setzen */
									FlagStruct[i].bFatalError = 1;
									FlagStruct[i].bCopyResultActive = 0;
									
									for(x=j;x<sizeof(FlagStruct[i].bSetupFinished)/sizeof(FlagStruct[i].bSetupFinished[0]);x++)
									{
										if( CpuData[i].TestSettings.Setup[x].bEnable == 1 )
										{
											CpuData[i].Status.Test.Setup[x].bTestFailed = 1;
											FlagStruct[i].bSetupFinished[x] = 1;
											FlagStruct[i].bResultCopied[x] = 1;
										}
									}	
									/* Fataler Fehler auf der Test-CPU */
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"Fatal Error during 'copy results' on '");
									brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&Description, (UDINT)"'");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
									
									/* naechster Schritt */				
									CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
									/* Setupschleife verlassen */
									break;
								}
							}
						}
						else
						{
							/* online und der Test ist noch nicht pausiert */
							if(	(CpuData[i].Status.OnlineState == RUN) && 			// CPU ist im RUN
								(CpuData[i].CmdToClient.Status.ActCmd != PAUSE) &&	// es ist noch kein Pausekommando geschickt worden
								(CpuData[i].CmdToClient.bSend == 0) )				// es wird derzeit kein Kommando geschickt
							{
								/* Pause-Kommando senden */
								CpuData[i].CmdToClient.Data.Cmd = PAUSE;						
								CpuData[i].CmdToClient.bSend = 1;
							}			
						}
						break;
														
					/****************************************************/
					/* SupportOrdner umbenennen			 				*/
					/****************************************************/
					case STEP_RENAME_SUPPORTCPU_RESULT:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_RENAME_SUPPORTCPU_RESULT");				
						
						bFinished = 1;
						for(x=0; x<CNT_SUPPORT_CPU; x++ )
						{		
							if( brsstrlen( (UDINT)&SupportCpuData[x].Intern.SourceName) != 0 )
							{
								bFinished = 0;
												
								SupportCpuData[x].Intern.DirRename_0.enable = 1;
								SupportCpuData[x].Intern.DirRename_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
								SupportCpuData[x].Intern.DirRename_0.pName = (UDINT)&SupportCpuData[x].Intern.SourceName;
								SupportCpuData[x].Intern.DirRename_0.pNewName = (UDINT)&SupportCpuData[x].Intern.DestinationName;
								DirRename(&SupportCpuData[x].Intern.DirRename_0);
								
								if( SupportCpuData[x].Intern.DirRename_0.status == 0 )
								{
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"DirRename of '");
									brsstrcat( (UDINT)&Description, (UDINT)&SupportCpuData[x].Intern.SourceName);
									brsstrcat( (UDINT)&Description, (UDINT)"' to ' ");							
									brsstrcat( (UDINT)&Description, (UDINT)&SupportCpuData[x].Intern.DestinationName);
									brsstrcat( (UDINT)&Description, (UDINT)"' successful ");							
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, SupportCpuData[x].Intern.DirRename_0.status,  (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
									/* String loeschen */				
									brsmemset( (UDINT)&SupportCpuData[x].Intern.SourceName, 0, sizeof(SupportCpuData[x].Intern.SourceName));									
								}
								else if( SupportCpuData[x].Intern.DirRename_0.status == fiERR_DIR_NOT_EXIST ) // nichts tun
								{
									/* String loeschen */				
									brsmemset( (UDINT)&SupportCpuData[x].Intern.SourceName, 0, sizeof(SupportCpuData[x].Intern.SourceName));
								}
								else if( SupportCpuData[x].Intern.DirRename_0.status != 65535 )
								{
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&Description, (UDINT)"DirRename of '");
									brsstrcat( (UDINT)&Description, (UDINT)&SupportCpuData[x].Intern.SourceName);
									brsstrcat( (UDINT)&Description, (UDINT)"' failed ");
									EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, SupportCpuData[x].Intern.DirRename_0.status, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
									/* String loeschen */				
									brsmemset( (UDINT)&SupportCpuData[x].Intern.SourceName, 0, sizeof(SupportCpuData[x].Intern.SourceName));
								}
							}
						}
						
						if(bFinished == 1)
						{
							/* naechster Schritt */				
							CpuData[i].Intern.CmdStep.No = STEP_RENAME_TESTCPU_RESULT;
						}	
						break;
																		
					/****************************************************/
					/* Ordner umbenennen				 				*/
					/****************************************************/
					case STEP_RENAME_TESTCPU_RESULT:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_RENAME_TESTCPU_RESULT");				
						
						CpuData[i].Intern.DirRename_0.enable = 1;
						CpuData[i].Intern.DirRename_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
						CpuData[i].Intern.DirRename_0.pName = (UDINT)&CpuData[i].Intern.SourceName;
						CpuData[i].Intern.DirRename_0.pNewName = (UDINT)&CpuData[i].Intern.DestinationName;
						DirRename(&CpuData[i].Intern.DirRename_0);
						
						if( CpuData[i].Intern.DirRename_0.status == 0 )
						{
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&Description, (UDINT)"DirRename of '");
							brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Intern.SourceName);
							brsstrcat( (UDINT)&Description, (UDINT)"' to ' ");							
							brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Intern.DestinationName);
							brsstrcat( (UDINT)&Description, (UDINT)"' successful ");							
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, CpuData[i].Intern.DirRename_0.status, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
							/* naechster Schritt */				
							CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
						}
						else if( CpuData[i].Intern.DirRename_0.status != 65535 )
						{
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&Description, (UDINT)"DirRename of '");
							brsstrcat( (UDINT)&Description, (UDINT)&CpuData[i].Intern.SourceName);
							brsstrcat( (UDINT)&Description, (UDINT)"' failed ");
							EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, CpuData[i].Intern.DirRename_0.status, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
							/* naechster Schritt */				
							CpuData[i].Intern.CmdStep.No = STEP_WAIT_FOR_TEST_FINISH;
						}
						break;
																	
					/****************************************************/
					/* Warten, das Kommando wurde beendet 				*/
					/****************************************************/
					case STEP_WAIT_FOR_TEST_FINISH:
						/* Schrittext */
						brsstrcpy( (UDINT)&CpuData[i].Intern.CmdStep.Text, (UDINT)"STEP_WAIT_FOR_TEST_FINISH");

						/* wurde der Test abgebrochen? */
						if( bTestCanceled == 1 )
						{
							FlagStruct[i].bCpuFinished = 1;
							CpuData[i].Status.bTestStarted = 0;
						}
						/* es ist keine Fehler aufgetreten */
						else if(( FlagStruct[i].bFatalError == 0 ) && (FlagStruct[i].bCpuFinished == 0) )
						{
							FlagStruct[i].bCpuFinished = 1;
							CpuData[i].Status.bTestStarted = 0;
							
							/* sind alle Setups beendet? */
							for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
							{
								/* ist die CPU f�r den Test enabled und eingeschalten, und es wurde keine Fehler zurueckgeliefert */
								if( (CpuData[i].TestSettings.Setup[j].bEnable == 1) && 
									(gMasterConfig.Cpu[i].bDo == 1) &&
									(FlagStruct[i].bSetupFinished[j] == 0) )
								{
									FlagStruct[i].bCpuFinished = 0;
									/* nur die Daten des naechsten Setups reseten */
									CpuData[i].Intern.bResetNextSetup = 1;
									
									/* muss eine OS-Installation durchgefaehrt werden */
									if( (gMasterConfig.Cpu[i].Setup[j].InitInstall.Mode != UndefinedMode) && (DebugOption.bDisableInitInstall == 0) )
									{
										/* OnlineStatus fuer die Visu setzen */
										CpuData[i].Status.Test.TestState = INSTALL;
										/* Kommando-Schritt setzen */
										CpuData[i].Intern.CmdStep.No = STEP_INITIAL_INSTALL;									
									}
									/* es muss vom Script eine neue Konfig installiert werden */
									else if( gMasterConfig.Cpu[i].Setup[j].ConfigInstall.bEnable == 1)
									{
										/* ist die Extene Kontrolle moeglich? */
										if( gExternalControlAdr != 0)
										{
											/* OnlineStatus fuer die Visu setzen */
											CpuData[i].Status.Test.TestState = INSTALL;
											/* naechster Schritt */				
											CpuData[i].Intern.CmdStep.No = STEP_CONFIG_INSTALL;
										}
										else
										{
											/* die TestCPU kann nicht aufgesetzt werden, External control nicht vorhanden ist ist */
											/* -> Test fuer diese CPU abbrechen */
											FlagStruct[i].bCpuFinished = 1;
											CpuData[i].Status.bTestStarted = 0;
										
											/* Logeintrag erstellen */
											brsstrcpy( (UDINT)&Description, (UDINT)"CPU= ");
											brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
											brsstrcat( (UDINT)&Description, (UDINT)", Setup= ");
											brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);
											brsstrcat( (UDINT)&Description, (UDINT)" Setup/Config reinstall necessary, but External Control not installed -> test on this CPU ABORTED");											
											TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, CpuData[i].Intern.DirRename_0.status, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);
										}
									}
									else
									{			
										/* naechster Schritt */				
										CpuData[i].Intern.CmdStep.No = STEP_WAIT_RESET_CMD;
									}
									break;
								}
							}
						}
						/* es ist eine Fehler aufgetreten */
						else if(( FlagStruct[i].bFatalError == 1 ) && (FlagStruct[i].bCpuFinished == 0) )
						{
							FlagStruct[i].bCpuFinished = 1;
							CpuData[i].Status.bTestStarted = 0;
						
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
							brsstrcpy( (UDINT)&Description, (UDINT)": FATAL ERROR");
							TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);				
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, CpuData[i].Intern.DirRename_0.status, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);
						}
						break;		
				}
			}
			
			bFinished = 1;
			/* alle CPUs durchgehen */
			for(i=0; i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
			{
				/* CPU ist eingeschalten und mit dem Test noch nicht fertig */
				if( ( (gMasterConfig.Cpu[i].bDo == 1) ||
					  (CpuData[i].CmdFromClient.Data.Cmd == POWERFAIL_CPU) ||
					  (CpuData[i].CmdFromClient.Data.Cmd == TESTSYSTEM_POWERFAIL) ||
					  (CpuData[i].CmdFromClient.Data.Cmd == WARMRESTART_CPU) ||
					  (CpuData[i].CmdFromClient.Data.Cmd == COLDRESTART_CPU) ||
					  (CpuData[i].Intern.CmdStep.No == STEP_INITIAL_INSTALL) ) && (FlagStruct[i].bCpuFinished == 0) )
					bFinished = 0;
			}
			
			/* sind alle Tests beendet? */
			if( bFinished == 1) 
			{
				/* Variablen zuruecksetzen */
				TestEndDT_VisuStatusDatapoint = 1;

				/* naechster Schritt */					
				Step.No = STEP_SAVE_RETAIN_2;			
			}
			break;	

		/************************************************************/
		/* Warm/Kaltstartsichere Variablen speichern				*/
		/************************************************************/
		case STEP_SAVE_RETAIN_2:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SAVE_RETAIN_2"); 				
			
			GPI_SaveRetainVarEx_0.bEnable = 1;
			GPI_SaveRetainVarEx_0.pIdent = gRetainVar.Ident;
			GPI_SaveRetainVarEx_0.pFileName = (UDINT)&RetainVarFileName;
			GPI_SaveRetainVarEx_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
//			brsstrcpy( (UDINT)&GPI_SaveRetainVarEx_0.PvNameVarList, (UDINT)"gRetainVar.VarName");
			GPI_SaveRetainVarEx_0.Option = GPI_RETAIN_SAVETYPE_MEMORY;
			GPI_SaveRetainVarEx(&GPI_SaveRetainVarEx_0);
						
			if(GPI_SaveRetainVarEx_0.status == 0)
			{
				/* naechster Schritt */
				Step.No = STEP_WAIT_FOR_STATI;						
			
			}
			else if(GPI_SaveRetainVarEx_0.status != 65535)
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SaveRetainVar_2: Status=" );
				brsitoa(GPI_SaveRetainVarEx_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl",(UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}			
			break;		
						
		/********************************************************************************/
		/* mit der Weiteren Schrittkette etwas Warten, damit die aktuellen Stati der 	*/
		/* eingeschalteten CPU noch an die MasterCPU geschickt werden koennen 			*/
		/********************************************************************************/
		case STEP_WAIT_FOR_STATI:
			/* Schrittext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_FOR_STATI");
			
			TON_Stati.IN = 1;
			TON_Stati.PT = 5000;
			TON(&TON_Stati);
			
			/* Zeit abgelaufen */
			if( TON_Stati.Q == 1) 
			{
				TON_Stati.IN = 0;
				TON(&TON_Stati);				

				/* kein Parallelbetrieb */
				if( gMasterConfig.ParallelRun.bEnable == 0 )
				{
					/* Liste der SupportCPU ins XML-File eintragen */
					for(i=0; i<sizeof(SupportCpuData )/sizeof(SupportCpuData[0] ); i++)
					{
						/* sind SupportCPUs vorhanden? */
						if( brsstrlen((UDINT)&SupportCpuData[i].IpAddr) != 0 )
						{
							/* Logbucheintraege erstellen */
							brsstrcpy( (UDINT)&Description, (UDINT)"active SupportCPU: ");
							brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.IO[ SupportCpuData[i].Intern.IoIdx ].Name);
							brsstrcat( (UDINT)&Description, (UDINT)" / AS ");
							brsstrcat( (UDINT)&Description, (UDINT)&SupportCpuData[i].Status.AsVersion);
							brsstrcat( (UDINT)&Description, (UDINT)" / AR ");
							brsstrcat( (UDINT)&Description, (UDINT)&SupportCpuData[i].Status.ArVersion);
							
							EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						}
						else
							break;
					}	
					/* Liste der SupportCPUs loeschen */
					brsmemset((UDINT)&SupportCpuData, 0, sizeof(SupportCpuData) );	
		
					/* naechster Schritt vorbesetzen, eventuell wir dieser aber noch abgeaendert*/					
					Step.No = STEP_SWITCH_ON_CPU;
			
					/* alle IOs, welche im seriellen Betrieb beim TestCpu-Wechsel Rebooten sollen */
					for(i=0; i<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); i++)
					{
						/* nur globale IOs auschalten*/
						if( (gMasterConfig.IO[i].bRebootAfterTestCpuChange == 1) && (brsstrlen((UDINT)&gMasterConfig.IO[i].CpuName) == 0) )
						{
							/* IO ausschalten */
							gMasterConfig.IO[i].bDo = 0;
							/* Loggereintrag */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)"OFF At TestCpu Change - global IO ->" );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[i].Description);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);	
														
							/* es wurde ein IO ausgeschalten -> naechster Schritt von STEP_SWITCH_ON_CPU auf STEP_SET_START_STATE_IO(STEP_WAIT_POWER_OFF_AFTER_CPU_CHANGE) umaendern */					
							Step.No = STEP_WAIT_POWER_OFF_AFTER_CPU_CHANGE;
						}
					}
					/* Counter zuruecksetzen */
					i=0;		
				}
				else
				{
					/* naechster Schritt */					
					Step.No = STEP_SWITCH_ON_CPU;
				}			
			}
			break;						

		/********************************************************************************/
		/* warten, damit die IOs wirklich aus sind (eventuelle Zwischenkreis-Spannungen)*/
		/********************************************************************************/
		case STEP_WAIT_POWER_OFF_AFTER_CPU_CHANGE:
			/* Schrittext */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_POWER_OFF_AFTER_CPU_CHANGE");

			/* Wartenzeit */
			TON_0.IN = 1;
			TON_0.PT = WAIT_TIME_POWER_OFF_CPU_CHANGE;
			TON(&TON_0);
			
			if( TON_0.Q == 1 )
			{
				/* Timer zuruecksetzen */
				TON_0.IN = 0;
				TON(&TON_0);
								
				/* naechster Schritt */					
				Step.No = STEP_SET_START_STATE_IO;
			}
			break;

		/********************************************************************/
		/* External control: 												*/
		/* dem Script die Moeglichkeit geben, weiter Logfiles umzukopieren 	*/
		/********************************************************************/
		case STEP_EXTERNAL_SCRIPT_COPY_LOG:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_EXTERNAL_SCRIPT_COPY_LOG");

			/* ist die Externe Steuerung moeglich? */
			if( gExternalControlAdr != 0)
			{
				pExternalControl = (ExternControl_typ*)gExternalControlAdr;
				
				/* Test wurde extern gestartet */
				if(pExternalControl->bActivateExternControl == 1)
				{
					TON_ExternalScriptTimeOut.IN = 1;
					TON_ExternalScriptTimeOut.PT = 120000;
					TON(&TON_ExternalScriptTimeOut);

					/* kein Kommando aktiv */
					if( (pExternalControl->InstallScript.Status.bBusy == 0) && (pExternalControl->InstallScript.Data.Cmd == SCRIPT_NO_CMD) )
					{					
						/* Timer zuruecksetzen */
						TON_ExternalScriptTimeOut.IN = 0;
						TON(&TON_ExternalScriptTimeOut);
						
						/* Install Script das Kommando geben, das weiter Log-Files auf die MasterCPU kopiert werden koennen */
						brsstrcpy( (UDINT)&pExternalControl->InstallScript.Data.CmdDataString,(UDINT)"");
						pExternalControl->InstallScript.Data.Cmd = COPY_LOGFILES;						
						/* Status zuruecksetzen */
						pExternalControl->InstallScript.Status.bBusy = 0;
						pExternalControl->InstallScript.Status.bFinished = 0;
						pExternalControl->InstallScript.Status.bError = 0;
						brsstrcpy( (UDINT)&pExternalControl->InstallScript.Status.ErrorText, (UDINT)"");
						/* naechster Schritt */					
						Step.No = STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG_ACCEPTED;		
					}
					/* Timeout -> Kommando konnte nicht abgesetzt werden */
					else if( TON_ExternalScriptTimeOut.Q == 1 )
					{
						/* Timer zuruecksetzen */
						TON_ExternalScriptTimeOut.IN = 0;
						TON(&TON_ExternalScriptTimeOut);
						/* Logbucheintraege erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)"Copy-command was not executed by the ExternalScript, because the CommandoInterface wasn't free (no external logfiles available)");
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
						/* naechster Schritt */					
						Step.No = STEP_COMPLETE_RESULTS;
					}
				}
				/* es laeuft kein externes Script -> Schritte ueberspringen */
				else
				{
					/* naechster Schritt */					
					Step.No = STEP_COMPLETE_RESULTS;		
				}
			}
			else
			{
				/* naechster Schritt */					
				Step.No = STEP_COMPLETE_RESULTS;		
			}
			break;	

		/************************************************/
		/* Warten bist Script Kommando �bernommen hat	*/
		/************************************************/
		case STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG_ACCEPTED:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG_ACCEPTED");	
			
			TON_ExternalScriptTimeOut.IN = 1;
			TON_ExternalScriptTimeOut.PT = 120000;
			TON(&TON_ExternalScriptTimeOut);

			/* wurde das Kommando uebernommen? */
			if( (pExternalControl->InstallScript.Data.Cmd == COPY_LOGFILES) && (pExternalControl->InstallScript.Status.bBusy == 1) )
			{
				/* Timer zuruecksetzen */
				TON_ExternalScriptTimeOut.IN = 0;
				TON(&TON_ExternalScriptTimeOut);				
				/* naechster Schritt */					
				Step.No = STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG;			
			}
			/* Timeout -> Kommando konnte nicht abgesetzt werden */
			else if( TON_ExternalScriptTimeOut.Q == 1 )
			{
				/* Timer zuruecksetzen */
				TON_ExternalScriptTimeOut.IN = 0;
				TON(&TON_ExternalScriptTimeOut);
				/* Logbucheintr�ge erstellen */
				brsstrcpy( (UDINT)&Description, (UDINT)"Copy-command wasn't accepted by the ExternalScript (no external logfiles available)");
				EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
				/* naechster Schritt */					
				Step.No = STEP_COMPLETE_RESULTS;
			}
			break;
			
		/************************************************/
		/* Warten bist Script fertig 					*/
		/************************************************/
		case STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_EXTERNAL_SCRIPT_WAIT_COPY_LOG");	
			
			TON_ExternalScriptTimeOut.IN = 1;
			TON_ExternalScriptTimeOut.PT = 120000;
			TON(&TON_ExternalScriptTimeOut);

			/* wurde das Kommando beendet? */
			if( pExternalControl->InstallScript.Status.bFinished == 1 )
			{
				/* Timer zur�cksetzen */
				TON_ExternalScriptTimeOut.IN = 0;
				TON(&TON_ExternalScriptTimeOut);
				
				/* ist ein Fehler aufgetreten */
				if( pExternalControl->InstallScript.Status.bError == 1 )
				{
					/* Logbucheintraege erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"Error during Copy-command by ExternalScript (no external logfiles available), ErrorText = ");
					brsstrcat( (UDINT)&Description, (UDINT)&pExternalControl->InstallScript.Status.ErrorText);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);					
				}
				else
				{
					/* Logbucheintraege erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"Copy-command by ExternalScript finished (external logfiles available)");
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
				}
								
				/* naechster Schritt */					
				Step.No = STEP_COMPLETE_RESULTS;			
			}
			/* Timeout -> Kommando konnte nicht abgesetzt werden */
			else if( TON_ExternalScriptTimeOut.Q == 1 )
			{
				/* Timer zuruecksetzen */
				TON_ExternalScriptTimeOut.IN = 0;
				TON(&TON_ExternalScriptTimeOut);
				/* Logbucheintraege erstellen */
				brsstrcpy( (UDINT)&Description, (UDINT)"TimeOut during Copy-command by ExternalScript (no external logfiles available)");
				EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)&Description, DTGetTime_0.DT1);	
				/* naechster Schritt */					
				Step.No = STEP_COMPLETE_RESULTS;
			}
			break;			
			
		/***********************************************/
		/* Testabschlu� starten und warten bis beendet */
		/***********************************************/
		case STEP_COMPLETE_RESULTS:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_COMPLETE_RESULTS");
			
			if( FinishStep.No == STEP_FINISH_WAIT )
			{
				/* Kommando setzen */
				bTestCompleteFiles = 1;
				/* N�chster Schritt */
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
				/* DebugOption zuruecksetzen */
				DebugOption.bDisableInitInstall = 0;				
				/* naechster Schritt */
				Step.No = STEP_WAIT;				
			}
			break;
							
		/****************************************/
		/* FATAL Error							*/
		/****************************************/
		case STEP_ERROR:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_ERROR");
	
			VisuStatusDatapointFatalError = 0;

			TON_BmpToggle.IN = 1;
			TON_BmpToggle.PT = 500;
			TON(&TON_BmpToggle);
			
			if( TON_BmpToggle.Q == 1 )
			{
				if( BmpStatus == 1)
				{
					BmpStatus = 0;
					MappViewBmpStatus = 0;
				}
				else
				{
					BmpStatus = 1;	
					MappViewBmpStatus = 1;
				}
				TON_BmpToggle.IN = 0;
				TON(&TON_BmpToggle);
			}

			break;	
	}
			
			
	/************************************************************/
	/* Schrittkette												*/
	/************************************************************/			
	switch( FinishStep.No )
	{					
		/****************************************/
		/* warten								*/
		/****************************************/
		case STEP_FINISH_WAIT:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_WAIT");			
			
			if( bTestCompleteFiles == 1	)
			{
				/* Status zuruecksetzen */
				bTestCompleteFilesFinished = 0;
				/* naechster Schritt */												
				FinishStep.No = STEP_FINISH_GET_SYSTEMDUMP;
			}
			break;
			
		/********************************************/
		/* Systemdump erstellen						*/
		/********************************************/
		case STEP_FINISH_GET_SYSTEMDUMP:	
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_GET_SYSTEMDUMP");
			
			brsstrcpy( (UDINT)&SdmFileName, (UDINT)&gMasterConfig.LogDir);
			brsstrcat( (UDINT)&SdmFileName, (UDINT)"\\ControlCPU\\SdmDump");
			
			SdmSystemDump_0.enable = 1;
			SdmSystemDump_0.configuration = sdm_SYSTEMDUMP_DATA;
			SdmSystemDump_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
			SdmSystemDump_0.pFile = (UDINT)&SdmFileName;
			SdmSystemDump_0.pParam = (UDINT)"system_general,system_memory,system_timing,system_cpu_usage,software,hardware,motion,logger,profiler" ;
			SdmSystemDump(&SdmSystemDump_0);				
			
			if( SdmSystemDump_0.status == 0 )
			{							
				/* Text fuer Logbucheintrag erstellen ( Status mitausgeben)*/
				brsstrcpy( (UDINT)&Description, (UDINT)"SdmSystemDump() -> PASS");
				/* Eintrag erstellen */
				Status = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"create systemdump ok" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_LOGFILE;
			}
			else if(SdmSystemDump_0.status != 65535) 			
			{
				/* Text fuer Logbucheintrag erstellen ( Status mitausgeben)*/
				brsstrcpy( (UDINT)&Description, (UDINT)"SdmSystemDump(): error while creating systemdump (Status = ");
				brsitoa( SdmSystemDump_0.status, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpStatus);
				brsstrcat( (UDINT)&Description, (UDINT)" ) -> FAILED");
				/* Eintrag erstellen */
				Status = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"SdmSystemDump, Status=" );
				brsitoa(SdmSystemDump_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FINISH_LOGFILE;							
			}
			break;			
			
		/****************************************/
		/* Logfile abschliessen					*/
		/****************************************/
		case STEP_FINISH_LOGFILE:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FINISH_LOGFILE");
			
			/* LogFile abschliessen */
			EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"Test finished", DTGetTime_0.DT1, TASK_CLASS_4);
			EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", DTGetTime_0.DT1, TASK_CLASS_4);
			EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_TEST_END, (UDINT)"", DTGetTime_0.DT1, TASK_CLASS_4);
			/* naechster Schritt */				
			FinishStep.No = STEP_WAIT_LOGBOOK_EMPTY;				
			
			break;			
			
		/************************************************************/
		/* Warten bis Logbuch-Buffer leer ist, und dann neu starten */
		/************************************************************/
		case STEP_WAIT_LOGBOOK_EMPTY:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_WAIT_LOGBOOK_EMPTY"); 
			
			if( IsBufferEmpty(gLogIdent) != ERR_LOG_BUFFER_NOT_EMPTY )
			{
			
				brsstrcpy( (UDINT)&ZipFileName, (UDINT)&gInfoStruct.Description);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)"_");
			
				/* Zeit in String umwandeln */
				DT_TO_DTStructure(DTGetTime_0.DT1, (UDINT)&DTStruct);
				
				brsitoa(DTStruct.year, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)&TmpStr);
				if( DTStruct.month < 10)
					brsstrcat( (UDINT)&ZipFileName, (UDINT)"0");
				brsitoa(DTStruct.month, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)&TmpStr);
				if( DTStruct.day < 10)
					brsstrcat( (UDINT)&ZipFileName, (UDINT)"0");
				brsitoa(DTStruct.day, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)&TmpStr);
		
				brsstrcat( (UDINT)&ZipFileName, (UDINT)"_");
				
				if( DTStruct.hour < 10)
					brsstrcat( (UDINT)&ZipFileName, (UDINT)"0");
				brsitoa(DTStruct.hour, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)&TmpStr);
				if( DTStruct.minute < 10)
					brsstrcat( (UDINT)&ZipFileName, (UDINT)"0");
				brsitoa(DTStruct.minute, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)&TmpStr);
				if( DTStruct.second < 10)
					brsstrcat( (UDINT)&ZipFileName, (UDINT)"0");
				brsitoa(DTStruct.second, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&ZipFileName, (UDINT)&TmpStr);

				brsstrcat( (UDINT)&ZipFileName,(UDINT) ".tar.gz");
				
				FinishStep.No = STEP_ZIP_RESULTS;
			}
			break;			
															
		/****************************************/
		/* Ergebnis-Files der Testlinge zippen 	*/
		/****************************************/
		case STEP_ZIP_RESULTS:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_ZIP_RESULTS");
						
			zipArchive_0.enable = 1;
			zipArchive_0.pArchiveDevice = (UDINT)&gMasterConfig.FileDeviceName;
			zipArchive_0.pArchiveFile = (UDINT)&ZipFileName;
			zipArchive_0.pSrcDevice = (UDINT)&gMasterConfig.FileDeviceName;
			zipArchive_0.pSrcFile = (UDINT)&gMasterConfig.LogDir;
			zipArchive_0.pOptions = (UDINT)"/COMPRESSION_LEVEL=6";
			zipArchive(&zipArchive_0);
			
			/* kein Fehler */
			if( zipArchive_0.status == 0 )
			{
				brsstrcpy( (UDINT)&PathZipFile, (UDINT)&gMasterConfig.FileDeviceName);
				brsstrcat( (UDINT)&PathZipFile, (UDINT)"://");
				brsstrcat( (UDINT)&PathZipFile, (UDINT)zipArchive_0.pArchiveFile);
				/* gezippte Files an Mail anhaengen */
				AttachCnt = 0;
				Attachment[ AttachCnt ].type = smtpATT_TYPE_FILE;
				Attachment[ AttachCnt ].pData = (UDINT)&PathZipFile;
				AttachCnt++;
				
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"zip results SUCESSFUL", 0);

				if( gMasterConfig.ResultFile.bGetServerCredentials == 1 )
				{
					/* naechster Schritt */
					FinishStep.No = STEP_GET_RESULT_STACK_ACCESS;
				}
				else if( brsstrlen( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter) != 0 )
				{
					bFound = 0;
					/* IP Adresse oder Hostname aus DevLink-Parameter filtern */
					for( i=0; i<brsstrlen( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter); i++)
					{
						if( brsmemcmp( (UDINT)"/SIP=", (UDINT)&gMasterConfig.ResultFile.DevLinkParameter+i, 5) == 0 )
						{
							/* Anfang der IP-Adresse gefunden -> Ende suchen */
							for(j=i+7; j<brsstrlen( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter); j++)
							{
								pUsint = (USINT*)&gMasterConfig.ResultFile.DevLinkParameter;
								pUsint = pUsint+j;
								
								/* ist der Hostname zu Ende? */
								if( (*pUsint == ' ') || (*pUsint == 0) || (*pUsint == '/') )
								{
									TmpAdr = (UDINT)&gMasterConfig.ResultFile.DevLinkParameter;
									TmpAdr = TmpAdr + 5;
									/* gefundene IP umkopieren */
									brsmemcpy( (UDINT)&FoundIp, (UDINT)TmpAdr, j-i-5);
									/* Flag setzen */
									bFound = 1;
									break;
								}					
							}								
							/* naechster Schritt */
							FinishStep.No = STEP_CHECK_PING_IP;	
							break;	
						}
						else if( brsmemcmp( (UDINT)"/SNAME=", (UDINT)&gMasterConfig.ResultFile.DevLinkParameter+i, 7) == 0 )
						{
							/* Anfang den Hostnamen gefunden -> Ende suchen */
							for(j=i+7; j<brsstrlen( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter); j++)
							{
								pUsint = (USINT*)&gMasterConfig.ResultFile.DevLinkParameter;
								pUsint = pUsint+j;
								
								/* ist der Hostname zu Ende? */
								if( (*pUsint == ' ') || (*pUsint == 0) || (*pUsint == '/') )
								{
									TmpAdr = (UDINT)&gMasterConfig.ResultFile.DevLinkParameter;
									TmpAdr = TmpAdr + 7;
									/* gefundener Hostname umkopieren */
									brsmemcpy( (UDINT)&FoundHostName, (UDINT)TmpAdr, j-i-7);
									/* Flag setzen */
									bFound = 1;
									break;
								}						
							}								
							/* naechster Schritt */
							FinishStep.No = STEP_CHECK_HOST_BY_NAME;	
							break;

						}
					}

					TimeOutCnt = 0;
					
					if( bFound == 0 )
					{
						/* naechster Schritt */
						FinishStep.No = STEP_DEVLINK_RESULT_STACK;							
					}
				}
				else
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"network-parameter not configured -> result-file not saved" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);				
					/* naechster Schritt */
					FinishStep.No = STEP_FILEINFO_ZIP;	
				}
			}					
			else if( zipArchive_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"zipArchive - Status=" );
				brsitoa(zipArchive_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, zipArchive_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);				
				/* naechster Schritt */
				FinishStep.No = STEP_CREATE_MAIL_SUBJECT;				
			}
			break;

		/****************************************/
		/* Ablageort Daten ermitteln			*/
		/****************************************/
		case STEP_GET_RESULT_STACK_ACCESS:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_GET_RESULT_STACK_ACCESS");			
			
			GPI_Access_GetCredentials_0.bEnable = 1;
			GPI_Access_GetCredentials_0.ident = GPI_Access_Init_0.ident;
			GPI_Access_GetCredentials_0.pHost = (UDINT)&gMasterConfig.CredentialsServer.Host;
			brsstrcpy( (UDINT)&GPI_Access_GetCredentials_0.Requester, (UDINT)&gInfoStruct.Description);
			brsstrcpy( (UDINT)&GPI_Access_GetCredentials_0.UserType, (UDINT)"GpiResults");
			GPI_Access_GetCredentials(&GPI_Access_GetCredentials_0);
			
			if( GPI_Access_GetCredentials_0.status == 0 )
			{
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)"result-storage access data received", 0);
				
				bHostNameFound = 0;
				DotCount = 0;
				/* wurde Hostname oder IP �bergeben`? */
				for(i=0; i<brsstrlen( (UDINT)&GPI_Access_GetCredentials_0.Par1); i++)
				{
					pUsint = (USINT*)(&GPI_Access_GetCredentials_0.Par1) + i;
					
					if( ((*pUsint >= 'a') && (*pUsint <= 'z')) ||
						((*pUsint >= 'A') && (*pUsint >= 'Z')) ||
						(*pUsint == '_') || (*pUsint == '-') )
					{
						bHostNameFound = 1;
						break;
					}
					else if( *pUsint == '.' )
					{
						DotCount++;
					}
				}
				
							
				if( (bHostNameFound == 1) && (DotCount != 3) )
				{
					// Hostname �berpr�fen
					brsstrcpy( (UDINT)&FoundHostName, (UDINT)&GPI_Access_GetCredentials_0.Par1 );
					// Devlinkparameter zusammensetzen
					brsstrcpy( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)"/SNAME=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.Par1 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)" /PROTOCOL=cifs /SHARE=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.Par2 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)" /USER=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.User );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)" /PASSWORD=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.Password );	
					// Ablageort im Mail angeben
					brsstrcpy( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\\\" );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)&GPI_Access_GetCredentials_0.Par1 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\" );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)&GPI_Access_GetCredentials_0.Par2 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\" );	
					
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"hostname received", 0);
					/* naechster Schritt */
					FinishStep.No = STEP_CHECK_HOST_BY_NAME;	
				}
				/* IP Adresse �bergeben */
				else
				{
					// Hostname �berpr�fen
					brsstrcpy( (UDINT)&FoundIp, (UDINT)&GPI_Access_GetCredentials_0.Par1 );
					// Devlinkparameter zusammensetzen
					brsstrcpy( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)"/SIP=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.Par1 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)" /PROTOCOL=cifs /SHARE=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.Par2 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)" /USER=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.User );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)" /PASSWORD=" );
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)&GPI_Access_GetCredentials_0.Password );	
					// Ablageort im Mail angeben
					brsstrcpy( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\\\" );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)&GPI_Access_GetCredentials_0.Par1 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\" );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)&GPI_Access_GetCredentials_0.Par2 );	
					brsstrcat( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\" );	

					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"IP-address received", 0);
					/* naechster Schritt */
					FinishStep.No = STEP_CHECK_HOST_BY_IP;	
				}
			}
			else if( GPI_Access_GetCredentials_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_Access_GetCredentials - Status=" );
				brsitoa(GPI_Access_GetCredentials_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);				
				brsstrcat( (UDINT)&LogMsg, (UDINT)", httpStatus=" );
				brsitoa(GPI_Access_GetCredentials_0.httpStatus, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_Access_GetCredentials_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_TEST_FINISHED;	
			}			
			break;


		/****************************************/
		/* Hostname �berpr�fen					*/
		/****************************************/
		case STEP_CHECK_HOST_BY_NAME:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_CHECK_HOST_BY_NAME");
							
			HostByName_0.enable = 1;
			HostByName_0.pName = (UDINT)&FoundHostName;
			HostByName(&HostByName_0);
			
			if( HostByName_0.status == 0 )
			{
				/* IP Adresse umwandeln */
				pUsint = (USINT*)&HostByName_0.address;
				brsitoa(*pUsint, (UDINT)&FoundIp);
				brsstrcat( (UDINT)&FoundIp, (UDINT)".");
				pUsint = pUsint+1;
				brsitoa(*pUsint, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&FoundIp, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&FoundIp, (UDINT)".");
				pUsint = pUsint+1;
				brsitoa(*pUsint, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&FoundIp, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&FoundIp, (UDINT)".");
				pUsint = pUsint+1;
				brsitoa(*pUsint, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&FoundIp, (UDINT)&TmpStr);

				brsstrcpy( (UDINT)&LogMsg, (UDINT)"check results devlink -> hostname=<" );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&FoundHostName);
				brsstrcat( (UDINT)&LogMsg, (UDINT)">, ip address found" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, HostByName_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);

				/* naechster Schritt */
				FinishStep.No = STEP_CHECK_PING_IP;
			}
			else if( HostByName_0.status != 65535 )
			{
				/* Fehler -> trotzdem DevLink versuchen */	
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"check results devlink -> hostname=<" );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&FoundHostName);
				brsstrcat( (UDINT)&LogMsg, (UDINT)" >, ip address not available -> DNS configuration invalid?" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, HostByName_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);

				/* naechster Schritt */
				FinishStep.No = STEP_DEVLINK_RESULT_STACK;
			}
			break;
					
		/****************************************/
		/* IP anpingen							*/
		/****************************************/
		case STEP_CHECK_PING_IP:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_CHECK_PING_IP");
			
			IcmpPing_0.enable = 1;
			IcmpPing_0.pHost = (UDINT)&FoundIp;
			IcmpPing(&IcmpPing_0);
			
			if( IcmpPing_0.status == 0 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"check results devlink -> ping IP <" );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&FoundIp);
				brsstrcat( (UDINT)&LogMsg, (UDINT)"> ok" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, IcmpPing_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_DEVLINK_RESULT_STACK;				
			}
			else if( IcmpPing_0.status != 65535 )
			{
				/* Fehler -> trotzdem DevLink versuchen */	
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"check results devlink -> ping IP <" );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&FoundIp);
				brsstrcat( (UDINT)&LogMsg, (UDINT)"> failed" );
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, IcmpPing_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_DEVLINK_RESULT_STACK;
			}
			break;			

		/****************************************/
		/* DevLink zum Testergebnisablage		*/
		/****************************************/
		case STEP_DEVLINK_RESULT_STACK:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_DEVLINK_RESULT_STACK");
				
			DevLink_ResultStack.enable = 1;
			DevLink_ResultStack.pDevice = (UDINT)"ResultStack";
			DevLink_ResultStack.pParam = (UDINT)&gMasterConfig.ResultFile.DevLinkParameter;
			DevLink(&DevLink_ResultStack);
			
			/* keine Fehler */
			if( (DevLink_ResultStack.status == 0) || (DevLink_ResultStack.status == fiERR_DEVICE_ALREADY_EXIST) )
			{
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"connection to File-Server established", 0);
				
				/* naechster Schritt */
				FinishStep.No = STEP_CREATE_FOLDER;
			}
			else if( DevLink_ResultStack.status == fiERR_SYSTEM )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DevLink_ResultStack - Status=fiERR_SYSTEM, FileIoGetSysError=" );
				brsitoa(FileIoGetSysError(), (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);			
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevLink_ResultStack.status,  (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				TimeOutCnt++;
				if( TimeOutCnt < 10 )
				{
					/* im gleichen Schritt bleiben und weiter versuchen */
				
				}
				else
				{
					/* naechster Schritt */
					FinishStep.No = STEP_FILEINFO_ZIP;
				
				}
			}
			else if( DevLink_ResultStack.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DevLink_ResultStack - Status=" );
				brsitoa(DevLink_ResultStack.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevLink_ResultStack.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FILEINFO_ZIP;
			}
			break;				
			
		/****************************************/
		/* Ordner erstellen						*/
		/****************************************/
		case STEP_CREATE_FOLDER:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_CREATE_FOLDER");
			
			DirCreate_ResultStack.enable = 1;
			DirCreate_ResultStack.pDevice = (UDINT)"ResultStack";
			DirCreate_ResultStack.pName = (UDINT)&gInfoStruct.Description;
			DirCreate(&DirCreate_ResultStack);	
			
			/* keine Fehler */
			if( (DirCreate_ResultStack.status == 0) || (DirCreate_ResultStack.status == fiERR_DIR_ALREADY_EXIST) )
			{			
				brsstrcpy( (UDINT)&DestinationFile, (UDINT)&gInfoStruct.Description );
				brsstrcat( (UDINT)&DestinationFile, (UDINT)"\\");
				brsstrcat( (UDINT)&DestinationFile, (UDINT)&ZipFileName);
			
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"Result directory available", 0);
				
				/* naechster Schritt */
				FinishStep.No = STEP_FILE_COPY;
			}
			else if( DirCreate_ResultStack.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"DirCreate_ResultStack - Status=" );
				brsitoa(DirCreate_ResultStack.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevLink_ResultStack.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FILEINFO_ZIP;
			}
			break;					
			
		/****************************************/
		/* Zip-File umkopieren					*/
		/****************************************/
		case STEP_FILE_COPY:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FILE_COPY");	
			
			FileCopy_ResultStack.enable = 1;
			FileCopy_ResultStack.pSrcDev = (UDINT)&gMasterConfig.FileDeviceName;
			FileCopy_ResultStack.pSrc = (UDINT)&ZipFileName;
			FileCopy_ResultStack.pDestDev = (UDINT)"ResultStack";
			FileCopy_ResultStack.pDest = (UDINT)&DestinationFile;
			FileCopy_ResultStack.option = 0;
			FileCopy(&FileCopy_ResultStack);
			
			/* keine Fehler */
			if( FileCopy_ResultStack.status == 0 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"File= " );
				brsstrcat( (UDINT)&LogMsg, (UDINT)&ZipFileName );
				brsstrcat( (UDINT)&LogMsg, (UDINT)" successfully copied");
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				
				/* naechster Schritt */
				FinishStep.No = STEP_DEVUNLINK_RESULT_STACK;
			}
			else if( FileCopy_ResultStack.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"FileCopy_ResultStack - Status=" );
				brsitoa(FileCopy_ResultStack.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, FileCopy_ResultStack.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_FILEINFO_ZIP;
			}
			break;		
			
		/****************************************/
		/* DevLink zum Testergebnisablage		*/
		/****************************************/
		case STEP_DEVUNLINK_RESULT_STACK:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_DEVLINK_RESULT_STACK");
			
			DevUnlink_ResultStack.enable = 1;
			DevUnlink_ResultStack.handle = DevLink_ResultStack.handle;
			DevUnlink(&DevUnlink_ResultStack);	
			
			if( DevUnlink_ResultStack.status != 65535 )
			{
				/* naechster Schritt */
				FinishStep.No = STEP_CREATE_MAIL_SUBJECT;
			}
			break;			

		/****************************************************/
		/* Ablage Fehlgeschlagen -> Dateigroesse ermitteln	*/
		/****************************************************/
		case STEP_FILEINFO_ZIP:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_FILEINFO_ZIP");
			
			FileInfo_0.enable = 1;
			FileInfo_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
			FileInfo_0.pName = (UDINT)&ZipFileName;
			FileInfo_0.pInfo = (UDINT)&ZipFileInfo;
			FileInfo(&FileInfo_0);
						
			if( FileInfo_0.status != 65535 )
			{
				/* naechster Schritt */
				FinishStep.No = STEP_CREATE_MAIL_SUBJECT;
			}
			break;
						
		/****************************************/
		/* Mailbetreff zusammensetzen			*/
		/****************************************/
		case STEP_CREATE_MAIL_SUBJECT:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_CREATE_MAIL_SUBJECT");

			/* Mailempfaenger loeschen */
			brsmemset( (UDINT)&MailReceiver, 0, sizeof(MailReceiver) );
			/* Mail Empfaenger zusammensetzen */
			for( i=0; i<sizeof(gMasterConfig.Mail.Receiver)/sizeof(gMasterConfig.Mail.Receiver[0]); i++ )
			{
				/* ist ein Mailempfaenger vorhanden? */
				if( brsstrlen( (UDINT)&gMasterConfig.Mail.Receiver[i] ) != 0 )
				{
					/* ist eine Name schon eingetragen, dann einen Beistrich setzen */
					if( brsstrlen( (UDINT)&MailReceiver ) != 0 )
						brsstrcat( (UDINT)&MailReceiver, (UDINT)"," );

					/* Mailempfaenger umkopieren */
					brsstrcat( (UDINT)&MailReceiver, (UDINT)&gMasterConfig.Mail.Receiver[i] );
				}
			} 
			/* ist die Extene Kontrolle moeglich? */
			if( gExternalControlAdr != 0)
			{
				pExternalControl = (ExternControl_typ*)gExternalControlAdr;
										
				/* ist die Steuerung aktiviert? */
				if( pExternalControl->bActivateExternControl == 1 )
				{
					for( i=0; i<sizeof(pExternalControl->AdditionalMail.Adress)/sizeof(pExternalControl->AdditionalMail.Adress[0]); i++ )
					{
						/* ist ein Mailempfaenger vorhanden? */
						if( brsstrlen( (UDINT)&pExternalControl->AdditionalMail.Adress[i] ) != 0 )
						{
							/* ist eine Name schon eingetragen, dann einen Beistrich setzen */
							if( brsstrlen( (UDINT)&MailReceiver ) != 0 )
								brsstrcat( (UDINT)&MailReceiver, (UDINT)"," );

							/* Mailempfaenger umkopieren */
							brsstrcat( (UDINT)&MailReceiver, (UDINT)&pExternalControl->AdditionalMail.Adress[i] );
						}
					}
				}
			}
		
			brsstrcpy( (UDINT)&MailSubject, (UDINT)&gInfoStruct.Description);
			brsstrcat( (UDINT)&MailSubject, (UDINT)": ");
			
			/* Mailtext zusammensetzen */
			if( zipArchive_0.status != 0)
			{
				brsstrcpy( (UDINT)&MailText, (UDINT)"ERROR of ZIPARCHIVE -> ErrorNo:" );						
				brsitoa(zipArchive_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)"\n\n no ZIP-file available, results were not written to the drive\n\n" );
			}
			else if( brsstrlen( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter) == 0 )
			{
				brsstrcpy( (UDINT)&MailText, (UDINT)"NO DEVLINKPARAMETER CONFIGURED" );
				brsstrcat( (UDINT)&MailText, (UDINT)"\n\nresults were not written to the drive\n\n" );
				/* kann das File mitgeschickt werden? ( max.25MB)*/
				if( ZipFileInfo.size > 20000000 )
				{
					AttachCnt = 0;
					brsstrcat( (UDINT)&MailText, (UDINT)"\n\nFile too big, no mail attachment possible\n\n" );
				}									
			}
			else if( (DevLink_ResultStack.status != 0) && (DevLink_ResultStack.status != fiERR_DEVICE_ALREADY_EXIST) )		
			{
				brsstrcpy( (UDINT)&MailText, (UDINT)"ERROR of DEV_LINK -> ErrorNo:" );						
				brsitoa(DevLink_ResultStack.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)"\n\nresults were not written to the drive\n\n" );						
				/* kann das File mitgeschickt werden? ( max.25MB)*/
				if( ZipFileInfo.size > 20000000 )
				{
					AttachCnt = 0;
					brsstrcat( (UDINT)&MailText, (UDINT)"\n\nFile too big, no mail attachment possible\n\n" );
				}									
			}
			else if( (DirCreate_ResultStack.status != 0) && (DirCreate_ResultStack.status != fiERR_DIR_ALREADY_EXIST) )		
			{
				brsstrcpy( (UDINT)&MailText, (UDINT)"ERROR of DIR_CREATE -> ErrorNo:" );						
				brsitoa(DirCreate_ResultStack.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)"\n\nresults were not written to the drive\n\n" );						
				/* kann das File mitgeschickt werden? ( max.25MB)*/
				if( ZipFileInfo.size > 20000000 )
				{
					AttachCnt = 0;
					brsstrcat( (UDINT)&MailText, (UDINT)"\n\nFile too big, no mail attachment possible\n\n" );
				}									
			}
			else if( FileCopy_ResultStack.status != 0)
			{
				brsstrcpy( (UDINT)&MailText, (UDINT)"ERROR of FILECOPY -> ErrorNo:" );						
				brsitoa(FileCopy_ResultStack.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailText, (UDINT)"\n\nresults were not written to the drive\n\n" );
				/* kann das File mitgeschickt werden? ( max.25MB)*/
				if( ZipFileInfo.size > 20000000 )
				{
					AttachCnt = 0;
					brsstrcat( (UDINT)&MailText, (UDINT)"\n\nfile too big, no mail attachment possible\n\n" );
				}									
			}	
			else		
			{
				brsstrcpy( (UDINT)&MailText, (UDINT)"for more detailed results see .tar.gz File located at\n\n" );
				brsstrcat( (UDINT)&MailText, (UDINT)&gMasterConfig.ResultFile.MailPath);						
				brsstrcat( (UDINT)&MailText, (UDINT)&DestinationFile);
				brsstrcat( (UDINT)&MailText, (UDINT)"\n\n" );	
				
				/* da das Ergebnis abgelegt wurde, muss das zip-File nicht mitgeschickt werden */
				AttachCnt = 0;
				
				/* ist die Externe Steuerung m�glich? */
				if( gExternalControlAdr != 0)
				{
					pExternalControl = (ExternControl_typ*)gExternalControlAdr;
					
					/* kompletten File-Pfad zusammensetzen (incl.Filename) */
					brsstrcpy( (UDINT)&pExternalControl->Result.Path, (UDINT)&gMasterConfig.ResultFile.MailPath);
					brsstrcat( (UDINT)&pExternalControl->Result.Path, (UDINT)&DestinationFile);
					/* nur der Filename uebergeben */
					brsstrcpy( (UDINT)&pExternalControl->Result.FileName, (UDINT)&ZipFileName);
				}
			}
			
			/* MasterCPU Infos eintragen */
			brsstrcat( (UDINT)&MailText, (UDINT)"ControlCPU / ");
			brsstrcat( (UDINT)&MailText, (UDINT)&gInfoStruct.Version);								
			brsstrcat( (UDINT)&MailText, (UDINT)" / ");
			brsstrcat( (UDINT)&MailText, (UDINT)&gBuildInfo.GPI_AS_H_Version);	
			
			/* der Test wurde abgebrochen */
			if( bTestCanceled == 1 )
			{
				brsstrcat( (UDINT)&MailSubject, (UDINT)"TEST CANCEL - " );
				brsstrcat( (UDINT)&MailText, (UDINT)" -> CANCEL\n");
			} 
			/* der Test ist Fehlgeschlagen */
			else if( GetTestResult( gLogIdent ) == TEST_STATE_FAILED )
			{
				brsstrcat( (UDINT)&MailSubject, (UDINT)"FAIL - " );			
				brsstrcat( (UDINT)&MailText, (UDINT)" -> FAIL\n");
			}
			else
			{
				brsstrcat( (UDINT)&MailSubject, (UDINT)"PASS - " );
				brsstrcat( (UDINT)&MailText, (UDINT)" -> PASS\n");
			}
			brsstrcat( (UDINT)&MailSubject, (UDINT)"Testresult(s) of TestCPU " );
			
			/* Mailtext fuer TestCPU zusammenstellen */
			brsstrcat( (UDINT)&MailText, (UDINT)"\nOverview:\n--------------------------------------\n");
						
			CpuCnt = 0;
			for( i=0;i<sizeof(CpuData)/sizeof(CpuData[0]); i++)
			{

				/*Betreff: alle Setups kontrollieren */
				for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
				{
					/* ist die CPU im Test verwendet worden */
					if(CpuData[i].TestSettings.Setup[j].bEnable == 1 )
					{
						/* nur 5 CPU-Namen in den Betreff eintragen */	
						if( CpuCnt < 5)
						{
							brsstrcat( (UDINT)&MailSubject, (UDINT)"*");
							brsstrcat( (UDINT)&MailSubject, (UDINT)&gMasterConfig.Cpu[i].CpuName);								
							brsstrcat( (UDINT)&MailSubject, (UDINT)"* ");
						}
						CpuCnt++;
						break;
					}
				}
				/* MailText: alle Setups kontrollieren */
				for(j=0; j<sizeof(CpuData[0].TestSettings.Setup)/sizeof(CpuData[0].TestSettings.Setup[0]); j++)
				{
					/* ist die CPU im Test verwendet worden */
					if(CpuData[i].TestSettings.Setup[j].bEnable == 1 )
					{
						/* alle Ergebnisse in das Mail eintragen */
						brsstrcat( (UDINT)&MailText, (UDINT)&gMasterConfig.Cpu[i].CpuName);								
						if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name) != 0)
						{
							brsstrcat( (UDINT)&MailText, (UDINT)": ");
							brsstrcat( (UDINT)&MailText, (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);								
						}
						brsstrcat( (UDINT)&MailText, (UDINT)" / ");
						brsstrcat( (UDINT)&MailText, (UDINT)&CpuData[i].Status.ArVersion);								
						brsstrcat( (UDINT)&MailText, (UDINT)" / ");
						brsstrcat( (UDINT)&MailText, (UDINT)&CpuData[i].Status.AsVersion);	
						brsstrcat( (UDINT)&MailText, (UDINT)" - RepeatCnt: ");
						brsitoa(CpuData[i].Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&MailText, (UDINT)&TmpStr);	
													
						if( (CpuData[i].Status.Test.TestState == CONNECTION_TIMEOUT) && 
							(CpuData[i].Status.Test.Setup[j].bFinished == 0) && 
							(CpuData[i].Status.Test.Setup[j].bTestFailed == 0) )
						{
							brsstrcat( (UDINT)&MailText, (UDINT)" -> CONNECTION TIMEOUT\n");						
							brsmemcpy( (UDINT)&MailSubject, (UDINT)"FAIL", 4 );						
						}
						else if( (CpuData[i].Status.Test.TestState != CONNECTION_TIMEOUT) &&
								 (CpuData[i].Status.Test.Setup[j].bFinished == 0) )
						{
							brsstrcat( (UDINT)&MailText, (UDINT)" -> NOT FINISHED\n");
							brsmemcpy( (UDINT)&MailSubject, (UDINT)"FAIL", 4 );						
						}
						else if( (CpuData[i].Status.Test.Setup[j].bTestFailed == 1) )
							brsstrcat( (UDINT)&MailText, (UDINT)" -> FAIL\n");
						else
							brsstrcat( (UDINT)&MailText, (UDINT)" -> PASS\n");
					}
				}
			}		
			/* es sind mehr als 5 CPUs eingetragen worden */
			if( CpuCnt > 5)
			{
				brsstrcat( (UDINT)&MailSubject, (UDINT)"and ");
				brsitoa(CpuCnt-5, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&MailSubject, (UDINT)&TmpStr);								
				brsstrcat( (UDINT)&MailSubject, (UDINT)" more TestCPU(s)");
			}
			
			/* Zaehler zuruecksetzen */
			MailSendCounter = 0;
						

			if( gMasterConfig.Mail.bGetServerCredentials == 0 )
			{
				/* naechster Schritt */
				FinishStep.No = STEP_SEND_MAIL;
			}
			else
			{
				/* naechster Schritt */
				FinishStep.No = STEP_GET_MAILSERVER_ACCESS;
			}
			break;

		/****************************************/
		/* Mailserver Daten ermitteln			*/
		/****************************************/
		case STEP_GET_MAILSERVER_ACCESS:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_GET_MAILSERVER_ACCESS");			
			
			GPI_Access_GetCredentials_0.bEnable = 1;
			GPI_Access_GetCredentials_0.ident = GPI_Access_Init_0.ident;
			GPI_Access_GetCredentials_0.pHost = (UDINT)&gMasterConfig.CredentialsServer.Host;
			brsstrcpy( (UDINT)&GPI_Access_GetCredentials_0.Requester, (UDINT)&gInfoStruct.Description);
			brsstrcpy( (UDINT)&GPI_Access_GetCredentials_0.UserType, (UDINT)"GpiMailServer");
			GPI_Access_GetCredentials(&GPI_Access_GetCredentials_0);
			
			if( GPI_Access_GetCredentials_0.status == 0 )
			{
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"mailserver access data received", 0);
				
				bHostNameFound = 0;
				DotCount = 0;
				/* wurde Hostname oder IP �bergeben`? */
				for(i=0; i<brsstrlen( (UDINT)&GPI_Access_GetCredentials_0.Par1); i++)
				{
					pUsint = (USINT*)(&GPI_Access_GetCredentials_0.Par1) + i;
					
					if( ((*pUsint >= 'a') && (*pUsint <= 'z')) ||
						((*pUsint >= 'A') && (*pUsint >= 'Z')) ||
						(*pUsint == '_') || (*pUsint == '-') )
					{
						bHostNameFound = 1;
						break;
					}
					else if( *pUsint == '.' )
					{
						DotCount++;
					}
				}
				
				if( (bHostNameFound == 1) && (DotCount != 3) )
				{
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"hostname received", 0);
					/* naechster Schritt */
					FinishStep.No = STEP_CHECK_DNS_MAILSERVER;	
				}
				/* IP Adresse �bergeben -> einfach versuchen */
				else
				{
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"IP-address received", 0);
					/* naechster Schritt */
					FinishStep.No = STEP_SEND_MAIL;	
				}
			}
			else if( GPI_Access_GetCredentials_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_Access_GetCredentials - Status=" );
				brsitoa(GPI_Access_GetCredentials_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);				
				brsstrcat( (UDINT)&LogMsg, (UDINT)", httpStatus=" );
				brsitoa(GPI_Access_GetCredentials_0.httpStatus, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_Access_GetCredentials_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_TEST_FINISHED;	
			}			
			break;

		/****************************************/
		/* Ist der DNS Server aktiviert?		*/
		/****************************************/
		case STEP_CHECK_DNS_MAILSERVER:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_CHECK_DNS_MAILSERVER");
			
			CfgGetDnsMode_0.enable = 1;
			CfgGetDnsMode(&CfgGetDnsMode_0);
			
			if( CfgGetDnsMode_0.status == 0)
			{
				/* DNS nicht aktiviert -> hostname kann nicht aufgel�st werden -> kein Mailschicken versuchen */
				if( CfgGetDnsMode_0.mode == cfgOPTION_DNS_OFF )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"DNS Server not activated, hostname cannot be resolved" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
					/* naechster Schritt */
					FinishStep.No = STEP_TEST_FINISHED;			
				}
				else
				{
					/* naechster Schritt */
					FinishStep.No = STEP_SEND_MAIL;	
				}	
			}
			/* FUB liefert Fehler, Mailsenden trotzdem versuchen */
			else if(CfgGetDnsMode_0.status != 65535 )
			{
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"Check DNS: CfgGetDnsMode_0.status = " );
				brsitoa(CfgGetDnsMode_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);				
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CfgGetDnsMode_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				
				/* naechster Schritt */
				FinishStep.No = STEP_SEND_MAIL;	
			
			}
			break;
						
										
		/****************************************/
		/* Mail verschicken 					*/
		/****************************************/
		case STEP_SEND_MAIL:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_SEND_MAIL");
					
			brsstrcpy( (UDINT)&gMasterConfig.Mail.Sender, (UDINT)&gInfoStruct.Description);
			brsstrcat( (UDINT)&gMasterConfig.Mail.Sender, (UDINT)"@br-automation.com");
			
			SmtpSend_0.enable = 1;

			if(gMasterConfig.Mail.bGetServerCredentials == 0)
			{
				if( brsstrlen( (UDINT)&gMasterConfig.Mail.ServerIP) != 0 )
					SmtpSend_0.pHost = (UDINT)&gMasterConfig.Mail.ServerIP;
				else
					SmtpSend_0.pHost = (UDINT)&gMasterConfig.Mail.ServerHostName;
					
				SmtpSend_0.pUser = 0;
				SmtpSend_0.pPassword = 0;
			}
			else
			{
				SmtpSend_0.pHost = (UDINT)&GPI_Access_GetCredentials_0.Par1;
				SmtpSend_0.pUser = (UDINT)&GPI_Access_GetCredentials_0.User;
				SmtpSend_0.pPassword = (UDINT)GPI_Access_GetCredentials_0.Password;
			}			
												
			SmtpSend_0.pSender = (UDINT)&gMasterConfig.Mail.Sender;
			SmtpSend_0.pReceiver = (UDINT)&MailReceiver;
			SmtpSend_0.pSubject = (UDINT)&MailSubject;
			SmtpSend_0.pText = (UDINT)&MailText;
			SmtpSend_0.pDomain = 0;
			SmtpSend_0.pAttachment = (UDINT)&Attachment[0];
			SmtpSend_0.pSecurity = 0;
			SmtpSend_0.timeout = 0;
			SmtpSend_0.port = 0;
			SmtpSend_0.attcnt = AttachCnt;
			SmtpSend(&SmtpSend_0);
			
			/* kein Fehler */
			if( SmtpSend_0.status == 0 )
			{
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"mail send SUCESSFUL", 0);
				/* naechster Schritt */
				FinishStep.No = STEP_DELETE_ZIP_FILE;			
			}
			else if( SmtpSend_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"SmtpSend - Status=" );
				brsitoa(SmtpSend_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, SmtpSend_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* bei aktiver Simulation -> weitermachen */
				if( gMasterConfig.Simulation.bEnable == 1)
				{
					/* naechster Schritt */
					FinishStep.No = STEP_DELETE_ZIP_FILE;			
				}			
				else if( MailSendCounter < 6)
				{
					MailSendCounter++;
					/* naechster Schritt */
					FinishStep.No = STEP_WAIT_MAIL_SEND;
				}
				else
				{
					/* naechster Schritt */
					FinishStep.No = STEP_TEST_FINISHED;	
				}
			}
			break;
						
		/************************************************/
		/* Warten, bis das Mail wieder gesendet wird	*/
		/************************************************/
		case STEP_WAIT_MAIL_SEND:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_WAIT_MAIL_SEND");			
			
			TON_MailSend.IN = 1;
			TON_MailSend.PT = 300000;	// 5min
			TON(&TON_MailSend);
			
			if(	TON_MailSend.Q == 1 )
			{			
				TON_MailSend.IN = 0;
				TON(&TON_MailSend);
		
				/* naechster Schritt */
				FinishStep.No = STEP_SEND_MAIL;	
			}
			break;
						
		/****************************************/
		/* gesendetes Zip-File loeschen			*/
		/****************************************/
		case STEP_DELETE_ZIP_FILE:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_DELETE_ZIP_FILE");			
			
			FileDelete_0.enable = 1;
			FileDelete_0.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
			FileDelete_0.pName = (UDINT)&ZipFileName;
			FileDelete(&FileDelete_0);	
					
			/* kein Fehler */
			if( FileDelete_0.status == 0 )
			{
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"delete zip-file SUCESSFUL", 0);
				/* naechster Schritt */
				FinishStep.No = STEP_TEST_FINISHED;			
			}
			else if( FileDelete_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"delete zip-file - Status=" );
				brsitoa(FileDelete_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, SmtpSend_0.status, (UDINT)"TestControl", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				FinishStep.No = STEP_TEST_FINISHED;				
			}
			break;	
		
		/****************************************/
		/* Test beenden							*/
		/****************************************/
		case STEP_TEST_FINISHED:
			/* Schrittext */
			brsstrcpy( (UDINT)&FinishStep.Text, (UDINT)"STEP_TEST_FINISHED");
	
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"TestControl", (UDINT)"Test FINISHED", 0);

			/* Flag zuruecksetzen */
			gTestControl.Cmd.bStart = 0;
			gTestControl.Cmd.bCancel = 0;
			
			bTestCompleteFiles = 0;
								
			/* naechster Schritt */
			FinishStep.No = STEP_FINISH_WAIT;
			break;	
			
	}

	/************************************************************/
	/*Debuggen der Schrittkette									*/
	/************************************************************/
	if( Step.No != OldStep.No)
		brsstrcpy( (UDINT)&OldStep.Text, (UDINT)Step.Text);
	
	if( FinishStep.No != OldFinishStep.No)
		brsstrcpy( (UDINT)&OldFinishStep.Text, (UDINT)FinishStep.Text);
	
	OldStep.No = Step.No;
	OldFinishStep.No = Step.No;
		
	/************************************************************/
	/*InitInstall manuell getriggert							*/
	/************************************************************/
	for(Cnt=0;Cnt<sizeof(CpuData)/sizeof(CpuData[0]); Cnt++)
	{
		if( (CpuData[Cnt].ManualMode.InitInstall.bStart == 1) && (gTestControl.Cmd.bStart == 0) )
		{

			/* OnlineStatus fuer die Visu setzen */
			CpuData[Cnt].Status.Test.TestState = INSTALL;

		 	/* Funktion aufrufen */			
			StatusAddOption = ImageInstall( Cnt, CpuData[Cnt].ManualMode.InitInstall.SelectedSetup);
				
			/* kein Fehler */
 			if( StatusAddOption == 0 )
			{	
				/* Kommmando zuruecksetzen */
				CpuData[Cnt].ManualMode.InitInstall.bStart = 0;
			}
			else if( StatusAddOption != 65535 )
			{
				/* Kommmando zuruecksetzen */
				CpuData[Cnt].ManualMode.InitInstall.bStart = 0;								
			}
		}
		else
		{
			/* falls ein Testlauf gestarted wurde -> InitInstall abbrechen */
			/* oder die Installation manuell(Button) abgebrochen wurde */
			if( (CpuData[Cnt].ManualMode.InitInstall.bStart == 1) || 
				( (FlagStruct[Cnt].bOldManualStartImageInstall == 1) && (CpuData[Cnt].ManualMode.InitInstall.bStart == 0)) )
			{
				/* Schrittkette zur�cksetzen */
				CpuData[Cnt].Intern.InitInstall.Step.No = 0;
				/* Flag loeschen */
				CpuData[Cnt].ManualMode.InitInstall.bStart = 0;
				/* OnlineStatus fuer die Visu setzen */
				CpuData[Cnt].Status.Test.TestState = WAIT;
			}
		}
		/* alten Wert merken */
		FlagStruct[Cnt].bOldManualStartImageInstall = CpuData[Cnt].ManualMode.InitInstall.bStart;
	}
	/************************************************************/
	/* andere Funktionen										*/
	/************************************************************/
	/* ist die Extene Kontrolle moeglich? */
	if( gExternalControlAdr != 0)
	{
		pExternalControl = (ExternControl_typ*)gExternalControlAdr;
				
		if( pExternalControl->Cmd.bDeleteRetainVar == 1 )
		{
			bDeleteRetainFile = 1;
			bEnableDeleteRetainFile = 1;
		}
	}
			
	if( (bEnableDeleteRetainFile == 1) && (bDeleteRetainFile == 1) )  
	{
		switch( StepDeleteRetain )
		{
			case 0:
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl", (UDINT)"ATTENTION: Deleting RetainVar by USER incl. Reboot", 0);
				StepDeleteRetain++;
				break;
			
			case 1:	
				FileDelete_1.enable = 1;
				FileDelete_1.pDevice = (UDINT)&gMasterConfig.FileDeviceName;
				FileDelete_1.pName = (UDINT)&RetainVarFileName;
				FileDelete(&FileDelete_1);
				
				if( FileDelete_1.status != 65535)	
				{
					SYSreset(1,1);
				}
				break;
		}
	
	}
	
	if( (bEnableRebootMasterCpu == 1) && (bRebootMasterCpu == 1) )
	{
		SYSreset(1,1);
	}
	
	if( (gMasterConfig.Visu.UsedPlatform == Platform_VC) && (gVisualisation.ActPage != PAGE_SYSTEM) )
	{
		bEnableDeleteRetainFile = 0;
		bDeleteRetainFile = 0;
		bEnableRebootMasterCpu = 0;
		bRebootMasterCpu = 0;
	}
	
	
	
}

void _EXIT TestControlExit(void)
{
	/* TODO: Add code here */
}
