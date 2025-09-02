/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Programm: ExternalControl
 * Datei: ExternalControl.c
 * Autor: GPI
 ********************************************************************/
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif


void ExternalControlHttpRequest(void);

void _INIT ProgramInit(void)
{

	/************************************************************************************/
	/* Framework-ExternalControl-Debug-Logger erstellen			 						*/
	/************************************************************************************/	
	GPI_ArLogCreate_0.enable = 1;
	GPI_ArLogCreate_0.pName = (UDINT)"GPI_ExCtrl";
	GPI_ArLogCreate_0.BufferSizePerTaskClass = 2000;
	GPI_ArLogCreate(&GPI_ArLogCreate_0);
	/* kein Fehler */
	if( GPI_ArLogCreate_0.status == 0)
	{
		gFrameworkLoggerExternCtrlIdent = GPI_ArLogCreate_0.ident;
	}
	else
	{
		ERRxwarning(GPI_ArLogCreate_0.status, 0, "GPI-ExternalControl logger not created");		// Ersetzen, FUB fällt mit AS6.0 weg
	}
	


	/* im INIT-Up werden die Daten einmal eingelesen */
	for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
	{
		/* Name der CPU umkopieren */
		brsstrcpy( (UDINT)&ExternalControl.Cpu[i].Name, (UDINT)&gMasterConfig.Cpu[i].CpuName);
		
		/* Setupnamen umkpoieren */
		for( j=0; j<sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[0]); j++)
		{
			brsstrcpy( (UDINT)&ExternalControl.Cpu[i].Setup[j].Name, (UDINT)gMasterConfig.Cpu[i].Setup[j].Name);
		}
	}

	/*alle IOs durchgehen */
	for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
	{
		/* Name des IO umkopieren */
		brsstrcpy( (UDINT)&ExternalControl.IO[i].Name, (UDINT)&gMasterConfig.IO[i].Name);
	}		

	
}

void _CYCLIC ProgramCyclic(void)
{
	/* Addresse der Struktur veröffentlichen */
	gExternalControlAdr = (UDINT)&ExternalControl;

	
	/* benötigte Pointer vorhanden? */
	if( gCpuDataAdr == 0 )
		return;
		
	/* Interfaceversion */
	ExternalControl.InterfaceVersion = 4;			// Version 1: erste Version
													// Version 2: ExternalControl.Result			... hinzugefügt
													// Version 3: ExternalControl.InstallScript		... hinzugefügt 
													// Version 4: ExternalControl.Status.bInitDone	... hinzugefügt 
	
	/********************************************/
	/* Externe http-Kommandorequests			*/
	/********************************************/
	ExternalControlHttpRequest();
																									
	/********************************************/
	/* ist die externe Kontrolle aktiviert? 	*/
	/********************************************/
	if( ExternalControl.bActivateExternControl == 1)
	{
		/* ist die externe Kontrolle jetzt aktiviert worden? */
		if( bActivateExternControlOld == 0 )
		{
			brsstrcpy( (UDINT)&Description, (UDINT)"EXTERNAL Control activated by user <");
			brsstrcat( (UDINT)&Description, (UDINT)&ExternalControl.UserName );
			brsstrcat( (UDINT)&Description, (UDINT)">");
			/* Logeintrag erstellen */
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)&Description, 0);
			GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)&Description, 0);
		
			/*alle CPUs durchgehen */
			for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
			{
				ExternalControl.Cpu[i].Manual.bDo = gMasterConfig.Cpu[i].bDo;

				/* Pointer auf die richtigen Cpu-Daten legen */
				pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);

				/* Setup durchgehen und aktuelle Einstellungen übernehmen */
				for( j=0; j<sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[0]); j++)
				{	
					 ExternalControl.Cpu[i].Setup[j].bEnable = pCpuData->TestSettings.Setup[j].bEnable;
				}
			}
			/*alle IOs durchgehen */
			for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
			{
				ExternalControl.IO[i].Manual.bDo = gMasterConfig.IO[i].bDo;
			}
		}
		
		/****************************************************************/
		/* CMD: sollen die Default Testeinstellungen geladen werden?	*/
		/****************************************************************/
		if( ExternalControl.Cmd.bLoadDefault == 1 )
		{
			/*alle CPUs durchgehen */
			for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
			{
				/* Pointer auf die richtigen Cpu-Daten legen */
				pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
					
				/* Setup durchgehen */
				for( j=0; j<sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[0]); j++)
				{	
					if( gMasterConfig.Cpu[i].Setup[j].bEnableDefaultValue == 1)
						ExternalControl.Cpu[i].Setup[j].bEnable = 1;
					else
						ExternalControl.Cpu[i].Setup[j].bEnable = 0;
				}
			}	
			/* zurücksetzen */
			ExternalControl.Cmd.bLoadDefault = 0;
		}
		
		/****************************************************************/
		/* CMD: alles IOs/CPUs ausschalten 								*/
		/****************************************************************/
		if( ExternalControl.Cmd.bSwitchAllOff == 1 )
		{
			/*alle CPUs durchgehen */
			for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
			{
				/* CPU ausschalten */
				ExternalControl.Cpu[i].Manual.bDo = 0;
			}
			/*alle IOs durchgehen */
			for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
			{
				/* IOs ausschalten */
				ExternalControl.IO[i].Manual.bDo = 0;
			}
			
			// Loggereintrag
			GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)"CMD SwitchAllOff is executing", 0);
			/* zurücksetzen */
			ExternalControl.Cmd.bSwitchAllOff = 0;
		}		
		
		/****************************************************************/
		/* CMD: Test starten											*/
		/****************************************************************/
		if( (ExternalControl.Cmd.bStart == 1) && (bOldStartCmd == 0) )
		{
			if( gMasterConfig.ParallelRun.bEnable == 1 )
			{
				/* Testeinstellung übergeben */
				if( ExternalControl.GlobalTestConfig.TestSystem.bEndless == 1 )
				{
					gVisualisation.TestSettings.TestSystem.Mode = ENDLESS;
				}
				else if( ExternalControl.GlobalTestConfig.TestSystem.bRepeat == 1)
				{
					gVisualisation.TestSettings.TestSystem.Mode = MULTI;
					gVisualisation.TestSettings.TestSystem.Repeats = ExternalControl.GlobalTestConfig.TestSystem.RepeatCnt;
				}
				else if( ExternalControl.GlobalTestConfig.TestSystem.bDuration == 1)
				{
					gVisualisation.TestSettings.TestSystem.Mode = DURATION;
					gVisualisation.TestSettings.TestSystem.Duration_h = ExternalControl.GlobalTestConfig.TestSystem.Duration_h;
				}
				else
				{
					gVisualisation.TestSettings.TestSystem.Mode = SINGLE;
				}
			}
			else
			{	
				/* Endlos wird als Multi verwendet */
				if( ExternalControl.GlobalTestConfig.TestCpu.bRepeat == 1 )
				{
					gVisualisation.TestSettings.TestCpu.Mode = MultiCycle;
					gVisualisation.TestSettings.TestCpu.Repeats = ExternalControl.GlobalTestConfig.TestCpu.RepeatCnt;
				}
				else if( ExternalControl.GlobalTestConfig.TestCpu.bDuration == 1)
				{
					gVisualisation.TestSettings.TestCpu.Mode = Duration;
					gVisualisation.TestSettings.TestCpu.Duration_h = ExternalControl.GlobalTestConfig.TestCpu.Duration_h;
				}
				else
				{
					gVisualisation.TestSettings.TestCpu.Mode = OneCycle;
				}
			}
							
			/* Daten löschen */
			brsstrcpy( (UDINT)&ExternalControl.Result.Path, (UDINT)"");
			brsstrcpy( (UDINT)&ExternalControl.Result.FileName, (UDINT)"");
	
			/* Kommando übergeben*/	
			gTestControl.Cmd.bStart = 1;
			// Loggereintrag
			GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)"CMD TestStart is executing", 0);
			
		}
		else if( (bOldStartCmd == 1) && (gTestControl.Cmd.bStart == 1) )
		{
			/* Kommando zurücksetzen */
			ExternalControl.Cmd.bStart = 0;
		}
		
		/****************************************************************/
		/* CMD: Test Pausieren											*/
		/****************************************************************/
		if( (ExternalControl.Cmd.bPause == 1) && (gTestControl.Cmd.bPause == 0) )
		{
			gTestControl.Cmd.bPause = 1;
		}
		else if( (ExternalControl.Cmd.bPause == 0) && (gTestControl.Cmd.bPause == 1) )
		{
			gTestControl.Cmd.bPause = 0;
		}

		/****************************************************************/
		/* CMD: Endlos beenden											*/
		/****************************************************************/
		if( ExternalControl.Cmd.bStopEndless == 1 )
		{
			gTestControl.Cmd.bStop = 1;
			ExternalControl.Cmd.bStopEndless = 0;
			// Loggereintrag
			GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)"interrupt endless mode", 0);
		}
		
		/****************************************************************/
		/* CMD: Test abbrechen											*/
		/****************************************************************/
		if( (ExternalControl.Cmd.bCancel == 1) && (gTestControl.Cmd.bCancel == 0) && (ExternalControl.Status.bBusy == 1))
		{
			gTestControl.Cmd.bCancel = 1;
			ExternalControl.Cmd.bPause = 0;
		}
		else if( (ExternalControl.Cmd.bCancel == 1) && (gTestControl.Cmd.bCancel == 0) && (ExternalControl.Status.bBusy == 0))
		{
			ExternalControl.Cmd.bCancel = 0;
		}
				
		/* ist der Test noch nicht gestartet?  */
		if( ExternalControl.Status.bBusy == 0)
		{
			/*alle CPUs durchgehen */
			for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
			{
				/* Pointer auf die richtigen Cpu-Daten legen */
				pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
				
				/* aktuellen DO übergeben */
				gMasterConfig.Cpu[i].bDo = ExternalControl.Cpu[i].Manual.bDo;
									
				/* Setup durchgehen und aktuelle Einstellungen übernehmen */
				for( j=0; j<sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[0]); j++)
				{	
					 pCpuData->TestSettings.Setup[j].bEnable = ExternalControl.Cpu[i].Setup[j].bEnable;
				}
			}
			/*alle IOs durchgehen */
			for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
			{
				/* nur umkopieren, wenn das Motion-testframework NICHT benutzt wird */
				if( ExternalControl.GlobalTestConfig.bMotionFrameWorkIsUsed == 0)
					gMasterConfig.IO[i].bDo = ExternalControl.IO[i].Manual.bDo;
			}											
		}
		else
		{
			/* IO-Ausgangsbild in die Struktur übernehmen */
			/*alle CPUs durchgehen */
			for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
			{
				ExternalControl.Cpu[i].Manual.bDo = gMasterConfig.Cpu[i].bDo;
			}
			/*alle IOs durchgehen */
			for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
			{
				ExternalControl.IO[i].Manual.bDo = gMasterConfig.IO[i].bDo;
			}		
		}

		/*alle CPUs durchgehen */
		for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
		{
			ExternalControl.Cpu[i].Manual.bDoStatus = gMasterConfig.Cpu[i].bDoStatus;
		}
		/*alle IOs durchgehen */
		for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
		{
			ExternalControl.IO[i].Manual.bDoStatus = gMasterConfig.IO[i].bDoStatus;
		}			
	}
	else
	{
		/* gesetzte Kommandos zurücksetzen */
		brsmemset( (UDINT)&ExternalControl.Cmd, 0, sizeof(ExternalControl.Cmd) );
		
		/* wurde External Control gerade eben beendet? */
		if( bActivateExternControlOld == 1)
		{
			/* Logeintrag erstellen */
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)"EXTERNAL Control deactivated", 0);
			// Loggereintrag
			GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)"EXTERNAL Control deactivated", 0);
		}
	}

	/*************************************************************************/
	/* Stati auch bei nicht aktiviertem External-Control aktualisieren		 */		
	/*************************************************************************/
	/* Variablen zurücksetzen */
	ExternalControl.Status.bBusy = 0;
	ExternalControl.Status.bFinish = 1;
	ExternalControl.Status.bError = 0;
	
	/* wenn das Startflag gesetzt ist, läuft der Test */
	ExternalControl.Status.bBusy |= gTestControl.Cmd.bStart;
	/* wenn das Stopflag gesetzt ist, ist er der Test noch nicht fertig abgebrochen */	
	ExternalControl.Status.bBusy |= gTestControl.Cmd.bStop;
	
	ExternalControl.Status.bFinish = !ExternalControl.Status.bBusy;

	/* Status immer bearbeiten */
	for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
	{
		/* Pointer auf die richtigen Cpu-Daten legen */
		pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);

		/* Online Status übernehmen */
		ExternalControl.Cpu[i].OnlineState = pCpuData->Status.OnlineState;

		/* Flag zurücksetzen */
		bEnabled = 0;
		/* Setup durchgehen */
		for( j=0; j<sizeof(gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
		{
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
			{
				ExternalControl.Status.bError |= pCpuData->Status.Test.Setup[j].bTestFailed;
				/* Teststatus übernehmen */
//				ExternalControl.Status.bBusy |= pCpuData->CmdToClient.Status.bBusy;
//				ExternalControl.Status.bFinish &= pCpuData->Status.Test.Setup[j].bFinished;
				bEnabled = 1;
			}
		}
		
		/* ist die CPU zum Test ausgewählt */
		if( bEnabled == 1 )
		{
			/* Teststatus übernehmen */
			ExternalControl.Cpu[i].TestState = pCpuData->Status.Test.TestState;
			
			/* Onlineverbindung auf Fehler überprüfen */
			if( (pCpuData->Status.OnlineState == RECONNECTION_ERROR) || (pCpuData->Status.OnlineState == VERSION_ERROR) )
			{
				/* Fehler setzen */
				ExternalControl.Status.bError |= 1;
				/* Test als Beendet markieren, da keine Verbindung aufgbaut werden konnte*/
				ExternalControl.Status.bBusy |= 0;
				ExternalControl.Status.bFinish &= 1;
			}
		}
	}
	
	/* altes Aktivierungsbit merken */
	bActivateExternControlOld = ExternalControl.bActivateExternControl;
	bOldStartCmd = ExternalControl.Cmd.bStart;
	
	/* Daten an Visu weitergeben */
	gVisualisation.bExternalControlActivated = ExternalControl.bActivateExternControl;

}

void _EXIT ProgramExit(void)
{

}
