
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_FIRST_RUN = 0,
	STEP_DRAW_CONTENT,
};

void DrawboxMainPage(void);
void DrawboxManualIOPage(void);
void DrawboxNetworkPage(void);



void VC_DataHandling(void)
{
	
	/********************************************************/
	/* Frames bei Teststart sperren 						*/
 	/********************************************************/
	if(( gTestControl.Cmd.bStart == 1) || (gVisualisation.bExternalControlActivated == 1) )
	{
		Visu.StatusDataPointLockFrameStartRun = 2;	
	}
	else
	{
		Visu.StatusDataPointLockFrameStartRun = 0;	
	}
	/********************************************************/
	/* Externe Kontrolle ist aktiv -> Steuerelemente sperren*/
 	/********************************************************/
	if( gVisualisation.bExternalControlActivated == 1 )
	{
		Visu.StatusDataPointExternalControl = 0;
	}
	else
	{
		Visu.StatusDataPointExternalControl = 1;
	}
	
	
	/********************************************************/
	/* Auf Visu zugreifen 									*/
 	/********************************************************/
   if( bVcReady == 0 )
    {
        VcHandle = VA_Setup(1 , (char*)&gMasterConfig.Visu.VisuName);
        if( VcHandle != 0 )
        {
		    bVcReady = 1;
		}
    }
	
	/********************************************************/
	/* Hilfe einblenden 									*/
	/********************************************************/	
	if( bShowHelp == 1 )
	{
		Visu.StatusDataPointShowHelp = 0;
	}
	else
	{
		Visu.StatusDataPointShowHelp = 1;
	}
	
	/********************************************************/
	/* Visualisierung (ent)sperren 							*/
	/********************************************************/
	/* Automatisches Sperren der Visu aktiviert? */
	if( Visu.LockLayer.bEnable == 1)
	{
		/* kann auf die Visu zugegriffen werden? */
		if( bVcReady == 1 )
		{
			Status = VA_Saccess(1,VcHandle);
	        if( Status == 0 )
	        {
				Status = VA_GetTouchAction( 1, VcHandle, 1, (UDINT)&Touch);
				
				/* Visu-Zugriff wieder freigeben */
	            VA_Srelease(1,VcHandle);	
			}
		}

		/* wurde der Touch gedrückt */
		if( (Touch.x != OldTouch.x) || (Touch.y != OldTouch.y))
		{
			/* */
			if( Visu.LockLayer.Login.bClose == 1 )
			{
				/* Login ausblenden */
				Visu.LockLayer.Login.StatusDatapoint = 1;
				/* flag zurücksetzen */
				Visu.LockLayer.Login.bClose = 0;
			}
			/* ist die Visu bereits gesperrt? */
			else if( TON_LockVisu.Q == 1 ) 
			{
				/* Login anzeigen */
				Visu.LockLayer.Login.StatusDatapoint = 0;
				
				/* wurde eine Passwort eingegeben */
				if( Visu.LockLayer.Login.bPasswordEntered == 1 )
				{
					/* Flag zurücksetzen */
					Visu.LockLayer.Login.bPasswordEntered = 0;
					
					/* ist das richtige Passwort eingegeben worden? */
					if( brsstrcmp( (UDINT)&Visu.LockLayer.Login.Password, (UDINT)&gMasterConfig.Visu.Lock.Password ) == 0)
					{
						/* eingegebenes Passwort zurücksetzen */
						brsmemset( (UDINT)&Visu.LockLayer.Login.Password, 0, sizeof(Visu.LockLayer.Login.Password) );
					
						/* Layer ausblenden */
						Visu.LockLayer.Login.StatusDatapoint = 1;
						Visu.LockLayer.StatusDatapoint = 1;
						/* Timer zurücksetzen */
						TON_LockVisu.IN = 0;
						TON(&TON_LockVisu);						
					}
				}
			}
			else
			{
				/* Datenpunkt sicherheitshalber noch mal setzen */
				Visu.LockLayer.StatusDatapoint = 1;

				/*Visu war noch nicht gesperrt -> Timer zurücksetzen */
				TON_LockVisu.IN = 0;
			}
		}
		else
		{
			/* Timer starten */
			TON_LockVisu.IN = 1;
		}
		/* Timer behandeln */
		TON_LockVisu.PT = Visu.LockLayer.LockTime_ms;
		TON(&TON_LockVisu);
		
		/* muss die Visu gesperrt werden */
		if(TON_LockVisu.Q == 1 )
		{
			Visu.LockLayer.StatusDatapoint = 0;
			/* Onlinehilfe ebenfalls ausblenden */ 
			Visu.StatusDataPointShowHelp = 1;		
		}
	}
	else
	{
		/* Layer ausblenden */
		Visu.LockLayer.Login.StatusDatapoint = 1;
		Visu.LockLayer.StatusDatapoint = 1;
		/* Timer zurücksetzen */
		TON_LockVisu.IN = 0;
		TON(&TON_LockVisu);		
	}
	/* nach einem neuen Tag wieder auf Defaultwerte zurücksetzen */
	if( ActDTStructure.day != OldDay )
	{
		Visu.LockLayer.bEnable = gMasterConfig.Visu.Lock.bEnable;
		Visu.LockLayer.LockTime_ms = gMasterConfig.Visu.Lock.LockTime_ms;
	}
	
	/* Variablen zurücksetzen */
	if( gVisualisation.ActPage != PAGE_MANUAL_IO_DYNAMIC)
	{
		DrawBoxIOPage.Intern.Idx = 0;
		DrawBoxIOPage.Intern.Step.No = STEP_FIRST_RUN;
	}
	if( gVisualisation.ActPage != PAGE_NETWORK_OVERVIEW)
	{
		DrawBoxNetworkOverview.Intern.Idx = 0;
		DrawBoxNetworkOverview.Intern.Step.No = STEP_FIRST_RUN;
	}	
	if( gVisualisation.ActPage != PAGE_MAIN_DYNAMIC)
	{
		DrawBoxMainPage.Intern.StartCpuIdx = 0;
		if( Visu.MainPage.bHideUnselectedCpuSetup == 1 )
			Visu.MainPage.bOldHideUnselectedCpuSetup = 0;
		else
			Visu.MainPage.bOldHideUnselectedCpuSetup = 1;
		
		DrawBoxMainPage.Intern.Step.No = STEP_FIRST_RUN;
	}	
	
	/* GENERAL: Parallelmodus ausgewählt? */
	if( gMasterConfig.ParallelRun.bEnable == 0 )
	{
		/* TestSystem-Mode ausblenden */
		Visu.ConfigPage.TestSystem.DropdownStatusDataPoint = 1;
		/* TestCPU-Mode einblenden */
		Visu.ConfigPage.TestCpu.DropdownStatusDataPoint = 0;

		/* andere Layer ausblenden */
		Visu.ConfigPage.TestSystemFrame[ SINGLE ].StatusDatapoint = 1;
		Visu.ConfigPage.TestSystemFrame[ MULTI ].StatusDatapoint = 1;
		Visu.ConfigPage.TestSystemFrame[ ENDLESS ].StatusDatapoint = 1;
		Visu.ConfigPage.TestSystemFrame[ DURATION ].StatusDatapoint = 1;
	
		/* TEST SYSTEM: Ausgewählter Modus */	
		switch( gVisualisation.TestSettings.TestCpu.Mode )
		{
			/* keine Wiederholungen */
			case OneCycle:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestCpuFrame[ OneCycle ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestCpuFrame[ MultiCycle ].StatusDatapoint = 1;
				Visu.ConfigPage.TestCpuFrame[ Duration ].StatusDatapoint = 1;
				break;

			/* mehrere Wiederholungen */
			case MultiCycle:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestCpuFrame[ MultiCycle ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestCpuFrame[ OneCycle ].StatusDatapoint = 1;
				Visu.ConfigPage.TestCpuFrame[ Duration ].StatusDatapoint = 1;
				break;

			/* Testdauer */
			case Duration:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestCpuFrame[ Duration ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestCpuFrame[ OneCycle ].StatusDatapoint = 1;
				Visu.ConfigPage.TestCpuFrame[ MultiCycle ].StatusDatapoint = 1;
				break;
		}
	}
	else
	{
		/* TestSystem-Mode einblenden */
		Visu.ConfigPage.TestSystem.DropdownStatusDataPoint = 0;
		/* TestCPU-Mode ausblenden */
		Visu.ConfigPage.TestCpu.DropdownStatusDataPoint = 1;
		/* andere Layer ausblenden */
		Visu.ConfigPage.TestCpuFrame[ OneCycle ].StatusDatapoint = 1;
		Visu.ConfigPage.TestCpuFrame[ MultiCycle ].StatusDatapoint = 1;
		Visu.ConfigPage.TestCpuFrame[ Duration ].StatusDatapoint = 1;
			
		/* TEST SYSTEM: Ausgewählter Modus */	
		switch( gVisualisation.TestSettings.TestSystem.Mode )
		{
			/* keine Wiederholungen */
			case SINGLE:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestSystemFrame[ SINGLE ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestSystemFrame[ MULTI ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ ENDLESS ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ DURATION ].StatusDatapoint = 1;
				break;

			/* mehrere Wiederholungen */
			case MULTI:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestSystemFrame[ MULTI ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestSystemFrame[ SINGLE ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ ENDLESS ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ DURATION ].StatusDatapoint = 1;
				break;

			/* endlose Wiederholungen */
			case ENDLESS:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestSystemFrame[ ENDLESS ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestSystemFrame[ SINGLE ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ MULTI ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ DURATION ].StatusDatapoint = 1;
				break;

			/* Testdauer */
			case DURATION:
				/* richtigen Layer einblenden */
				Visu.ConfigPage.TestSystemFrame[ DURATION ].StatusDatapoint = 0;
				/* andere Layer ausblenden */
				Visu.ConfigPage.TestSystemFrame[ SINGLE ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ MULTI ].StatusDatapoint = 1;
				Visu.ConfigPage.TestSystemFrame[ ENDLESS ].StatusDatapoint = 1;
				break;
		}
	}
	
	
	
	/****************************************************************/
	/* Inhalte nach der angezeigten Seite anzeigen 					*/
	/****************************************************************/
	switch(gVisualisation.ActPage)
	{	
		/****************************************************************/
		/*	Start-Page													*/
		/****************************************************************/
		case PAGE_START:
		
			if(	gVisualisation.ChangePage != PAGE_MAIN_DYNAMIC )
			{
				/* einige Sekunden warten, damit die Variablen bzw. Seite richtig aufgebaut werden können */
				TON_StartPage.IN = 1;
				TON_StartPage.PT = 5000;
				TON(&TON_StartPage);
			
				StartPageTimePercent = TON_StartPage.ET;
				StartPageTimePercent = StartPageTimePercent / TON_StartPage.PT;
				StartPageTimePercent = StartPageTimePercent  * 100;
				
				if( TON_StartPage.Q == 1)
				{
					/* Timer zurücksetzen */
					TON_StartPage.IN = 0;
					TON(&TON_StartPage);	
					/* Seite umschalten */			
					gVisualisation.ChangePage = PAGE_MAIN_DYNAMIC;
				}
			}
			break;
				
		/****************************************************************/
		/*	MAIN-Page													*/
		/****************************************************************/
		case PAGE_MAIN_DYNAMIC:	
			/* Drawbox Behandlung */
			DrawboxMainPage();
			
			// keine break!!!
			// break;

		/****************************************************************/
		/*	MAIN-Page													*/
		/****************************************************************/
		case PAGE_MAIN:											
	
			/************************************************************/
			/*	Visuelemente sperren/ausblenden bei aktiven Testlauf 	*/
			/************************************************************/
			if( (gTestControl.Cmd.bStart == 1) && (gTestControl.Cmd.bCancel == 0) )
			{
				Visu.MainPage.Button.Start = 1;	
				Visu.MainPage.Button.Pause = 0;	
				
				if( gMasterConfig.ParallelRun.bEnable == 1 ) 
				{
					 if( ((gVisualisation.TestSettings.TestSystem.Mode == ENDLESS) && (gTestControl.Setting.bEndless == 1) ) ||
					  	 ((gVisualisation.TestSettings.TestSystem.Mode == MULTI) && (gTestControl.Setting.RepeatCnt != 0) ) ||
					  	 ((gVisualisation.TestSettings.TestSystem.Mode == DURATION) && (gTestControl.Setting.Duration_h != 0) ) )		
					{
						/* Cancel ausblenden */
						Visu.MainPage.Button.Cancel = 1;
						/* Stop Multi einblenden */
						Visu.MainPage.Button.Stop = 0;	
					}
					else
					{
						/* Cancel einblenden */
						Visu.MainPage.Button.Cancel = 0;
						/* Stop Multi ausblenden */
						Visu.MainPage.Button.Stop = 1;	
					}
				}
				else
				{
					if( (gVisualisation.TestSettings.TestCpu.Mode == Duration) || (gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) )	
					{
						/* Cancel einblenden */
						Visu.MainPage.Button.Cancel = 0;
						/* Stop Multi einblenden */
						Visu.MainPage.Button.Stop = 1;	// temporär immer ausgeblendet
					}
					else
					{
						/* Cancel einblenden */
						Visu.MainPage.Button.Cancel = 0;
						/* Stop Multi ausblenden */
						Visu.MainPage.Button.Stop = 1;	
					}
				}
			}
			else if( (gTestControl.Cmd.bStart == 1) && (gTestControl.Cmd.bCancel == 1) )
			{
				Visu.MainPage.Button.Start = 1;	
				Visu.MainPage.Button.Pause = 1;	
				Visu.MainPage.Button.Cancel = 0;
				Visu.MainPage.Button.Stop = 1;		
			}
			else
			{
				Visu.MainPage.Button.Start = 0;	
				Visu.MainPage.Button.Stop = 1;	
				Visu.MainPage.Button.Pause = 1;	
				Visu.MainPage.Button.Cancel = 1;	
			}
			
			/****************************************/
			/* Detail-Dialog						*/
			/****************************************/			
			/* Dialog wird nicht angezeigt */
			if( Visu.MainPage.DetailFrame.StatusDatapoint == 1 )
			{
				for( i=0; i<sizeof(Visu.MainPage.CpuFrame)/sizeof(Visu.MainPage.CpuFrame[0]); i++ )
				{			
					/* soll die Detail Seite angezeigt werden? -> Startzustand setzen */
					if( Visu.MainPage.CpuFrame[i].bDetail == 1 )
					{
						/* CPU-Index merken */
						ActDetailIndex = i;
						/* Detailseite einblenden */
						Visu.MainPage.DetailFrame.StatusDatapoint = 0;
						/* SDM ausblenden */
						Visu.MainPage.DetailFrame.Sdm.StatusDatapoint = 1;
						Visu.MainPage.DetailFrame.Sdm.bShow = 0;
						/* Index zurücksetzen */
						OldActDetailIndex = 255;
						/* Next Button anzeigen? */
						if( (i<MAX_IDX_TEST_CPU) && (brsstrlen( (UDINT)&gMasterConfig.Cpu[i+1].CpuName) != 0) )
							Visu.MainPage.DetailFrame.NextButtonStatusDatapoint = 0;
						else
							Visu.MainPage.DetailFrame.NextButtonStatusDatapoint = 1;
					
						/* previous Button anzeigen? */
						if( i >= 1 )
							Visu.MainPage.DetailFrame.PreviousButtonStatusDatapoint = 0;
						else
							Visu.MainPage.DetailFrame.PreviousButtonStatusDatapoint = 1;
							
						/* Kommando zurücksetzen */
						Visu.MainPage.CpuFrame[i].bDetail = 0;
						
						break;
					}
				}
			}
			/* Dialog wird angezeigt */
			else
			{			
				/* Pointer auf die richtige CPU legen */
				pCpuDetail = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*ActDetailIndex);
				pMasterConfigDetail = &gMasterConfig.Cpu[ ActDetailIndex ];

				/* bei CPU-Wechsel Daten neu auslesen */
				if( ActDetailIndex != OldActDetailIndex )
				{
					/* Daten zurücksetzen */
					Visu.MainPage.DetailFrame.InitInstall.InitInstallStatusDatapoint = 1;
					Visu.MainPage.DetailFrame.InitInstall.InstallButtonStatusDatapoint = 1;
					brsmemset( (UDINT)&Visu.MainPage.DetailFrame.SetupDropDown.SetupNameList, 0, sizeof(Visu.MainPage.DetailFrame.SetupDropDown.SetupNameList) );
					/* alle Setups durchsuchen */
					for(j=0; j<sizeof(pCpuDetail->TestSettings.Setup)/sizeof(pCpuDetail->TestSettings.Setup[0]); j++)
					{
						/* wird das Setup verwendet */
						if( pMasterConfigDetail->Setup[j].bEnable == 1 )
						{
							/* Name eintragen */
							brsstrcpy( (UDINT)&Visu.MainPage.DetailFrame.SetupDropDown.SetupNameList[j], (UDINT)&pMasterConfigDetail->Setup[j].Name);
							
							if( pMasterConfigDetail->Setup[j].InitInstall.Mode != UndefinedMode)
							{
								Visu.MainPage.DetailFrame.InitInstall.InitInstallStatusDatapoint = 0;
							}
						}
						else
							break;	
							
					}
				}
				/* Index merken */
				OldActDetailIndex = ActDetailIndex;
				
				/* ist InitInstall überhaupt möglich? */
				if( (pMasterConfigDetail->Setup[ pCpuDetail->ManualMode.InitInstall.SelectedSetup ].InitInstall.Mode != UndefinedMode) &&
					(gTestControl.Cmd.bStart == 0) )
					Visu.MainPage.DetailFrame.InitInstall.InstallButtonStatusDatapoint = 0;
				else
					Visu.MainPage.DetailFrame.InitInstall.InstallButtonStatusDatapoint = 1;
				
				
				/* falls InitInstall aktiv ist, Eingabe beim DropDown sperren */
				Visu.MainPage.DetailFrame.SetupDropDown.SetupStatusDatapoint = Visu.MainPage.DetailFrame.InitInstall.InitInstallStatusDatapoint;
				if( pCpuDetail->ManualMode.InitInstall.bStart == 1 )
				{
					Visu.MainPage.DetailFrame.SetupDropDown.SetupStatusDatapoint |= 2;
				}
					
				/* Next Button anzeigen? */
				if( (ActDetailIndex<MAX_IDX_TEST_CPU) && (brsstrlen( (UDINT)&gMasterConfig.Cpu[ActDetailIndex+1].CpuName) != 0) )
					Visu.MainPage.DetailFrame.NextButtonStatusDatapoint = 0;
				else
					Visu.MainPage.DetailFrame.NextButtonStatusDatapoint = 1;		

				/* Previous Button anzeigen? */
				if( ActDetailIndex >= 1 )
					Visu.MainPage.DetailFrame.PreviousButtonStatusDatapoint = 0;
				else
					Visu.MainPage.DetailFrame.PreviousButtonStatusDatapoint = 1;
																			 
				/* Dialog wieder ausblenden */ 
				if( Visu.MainPage.DetailFrame.bBack == 1 ) 
				{
					/* Dialog ausblenden */
					Visu.MainPage.DetailFrame.StatusDatapoint = 1;
					/* URL des SDM zurücksetzen */
					brsstrcpy( (UDINT)&Visu.MainPage.DetailFrame.Sdm.Change_URL, (UDINT)"");
					/* Kommando zurücksetzen */
					Visu.MainPage.DetailFrame.bBack = 0;
				}	
				/* Dialog vorherige CPU */ 
				if( Visu.MainPage.DetailFrame.bPrevious == 1 ) 
				{
					if( ActDetailIndex != 0 )
						ActDetailIndex--;
						
					/* Kommando zurücksetzen */
					Visu.MainPage.DetailFrame.bPrevious = 0;
				}
				/* Dialog nächste CPU */ 
				if( Visu.MainPage.DetailFrame.bNext == 1 ) 
				{
					if( (ActDetailIndex < MAX_IDX_TEST_CPU) && (brsstrlen( (UDINT)&gMasterConfig.Cpu[ActDetailIndex+1].CpuName) != 0) )
						ActDetailIndex++;

					/* Kommando zurücksetzen */
					Visu.MainPage.DetailFrame.bNext = 0;
				}				

				/* */
				if( pCpuDetail->Status.OnlineState == RUN )
					Visu.MainPage.DetailFrame.CopyResults.ButtonStatusDatapoint = 0;
				else
					Visu.MainPage.DetailFrame.CopyResults.ButtonStatusDatapoint = 1;

											
				/* "show SDM"-Button nur einblenden, wenn die CPU erreichbar ist */
				if( (pCpuDetail->Status.OnlineState == PING) || (pCpuDetail->Status.OnlineState == RUN) || (Visu.MainPage.DetailFrame.Sdm.bShow == 1) )
				{
					/* Button anzeigen */
					Visu.MainPage.DetailFrame.Sdm.ButtonStatusDatapoint = 0;
				}
				else				
				{
					/* Button ausblenden */
					Visu.MainPage.DetailFrame.Sdm.ButtonStatusDatapoint = 1;
				}
				
				/* soll der SDM eingeblendet werden? */
				if(  Visu.MainPage.DetailFrame.Sdm.bShow == 1)
				{
					Visu.MainPage.DetailFrame.Sdm.StatusDatapoint = 0;
					brsstrcpy( (UDINT)&Visu.MainPage.DetailFrame.Sdm.Change_URL, (UDINT)"http://");
					brsstrcat( (UDINT)&Visu.MainPage.DetailFrame.Sdm.Change_URL, (UDINT)&pCpuDetail->IpAddr);
					brsstrcat( (UDINT)&Visu.MainPage.DetailFrame.Sdm.Change_URL, (UDINT)"/sdm-vga/vga.cgi");
				}
				else
				{
					Visu.MainPage.DetailFrame.Sdm.StatusDatapoint = 1;
					brsstrcpy( (UDINT)&Visu.MainPage.DetailFrame.Sdm.Change_URL, (UDINT)"");
				}		 
			}
			/****************************************************/
			/* Testsystem konfigurations-Anzeige 				*/
			/****************************************************/
			if( gMasterConfig.ParallelRun.bEnable == 1 )
			{
				/* Multi-Modus */
				if( gVisualisation.TestSettings.TestSystem.Mode == MULTI) 
				{
					/* Daten einblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointSetValue = 0;
					/* Daten ausblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointActValue = 1;
				}
				else
				{
					/* Daten ausblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointSetValue = 1;
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointActValue = 1;
				}
				
				/* TestCPU Daten ausblenden */
				Visu.MainPage.TestSettingsOverview.TestCpu.StatusDataPoint = 1;
			}
			/* Serieller Modus */
			else
			{
				/* Sinlge-Modus */
				if( gVisualisation.TestSettings.TestSystem.Mode == SINGLE ) 
				{
					/* Daten ausblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointActValue = 1;
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointSetValue = 1;
				}
				else if( gVisualisation.TestSettings.TestSystem.Mode == MULTI )
				{
					/* Daten einblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointActValue = 0;
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointSetValue = 0;
				}
				else if( gVisualisation.TestSettings.TestSystem.Mode == ENDLESS )
				{
					/* Daten einblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointActValue = 0;
					/* Daten ausblenden */
					Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointSetValue = 1;
				}		
					
				if( gVisualisation.TestSettings.TestCpu.Mode == MultiCycle) 
				{
					/* Daten einblenden */
					Visu.MainPage.TestSettingsOverview.TestCpu.StatusDataPoint = 0;
				}
				else
				{
					/* Daten ausblenden */
					Visu.MainPage.TestSettingsOverview.TestCpu.StatusDataPoint = 1;
				}			
			}
			break;

		/****************************************************************/
		/*	MANUAL-Page													*/
		/****************************************************************/
		case PAGE_MANUAL_IO_DYNAMIC:
			/* Drawbox Behandlung */
			DrawboxManualIOPage();
		    
			break;

		/****************************************************************/
		/*	Netzwerk Übersicht-Page										*/
		/****************************************************************/
		case PAGE_NETWORK_OVERVIEW:
			/* Drawbox Behandlung */
			DrawboxNetworkPage();
		    
			break;
		
		/****************************************************************/
		/*	CONFIG-Page													*/
		/****************************************************************/
		case PAGE_TEST_CONFIG:
			
	
			break;
			
		case PAGE_MANUAL_IO:
		case PAGE_SDM:
		case PAGE_SYSTEM:
			/* nichts tun */
			break;
						
	}
	
	
	/* alte Touchposition merken */
	OldTouch.status = Touch.status;
	OldTouch.x 		= Touch.x;
	OldTouch.y 		= Touch.y;		
	

























}
