
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_FIRST_RUN = 0,
	STEP_CLEAR_CONTENT,
	STEP_DRAW_CONTENT,
	
	
	
	
};


void mappViewDataHandling(void)
{	

	/* Tabellenconfiguration zusammensetzen */
	UsintArray[0] = '"';
	UsintArray[1] = 0;

	brsstrcpy( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"{"); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"specRows");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)": [");
	
	/* nicht ausgewählte CPUs ausblenden */
	if( mappViewData.OverViewContent.HideUnselected == 1)
	{
		// Schleife über alle Listeneinträge
		for( Counter = 0; Counter < MAX_IDX_MAPPVIEW_OVERVIEW_LIST-1; Counter++)
		{
			if(Counter != 0)
				brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)",");
		
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"{");
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"index");
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)":");
			brsitoa( Counter, (UDINT)&TmpString); // Zähler
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&TmpString); 
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)",");
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"visible");
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)":");	
			
			// CPU ohne Setups -> Wert der CPU übernehmen
			if( (mappViewData.OverViewContent.RowType[Counter] == CPU) && (mappViewData.OverViewContent.RowType[Counter+1] == CPU) )
			{
				if( mappViewData.OverViewContent.Enable[Counter] == 1 ) 
					brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"true");
				else
					brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"false");
			}
			// CPU mit nachfolgenden Setups -> Setups kontrollieren 			
			else if( (mappViewData.OverViewContent.RowType[Counter] == CPU) && (mappViewData.OverViewContent.RowType[Counter+1] == Setup) )
			{
				bTmpEnable = 0;
				for( i=1; i<MAX_IDX_MAPPVIEW_OVERVIEW_LIST-Counter;i++)
				{
					if( mappViewData.OverViewContent.RowType[Counter+i] == Setup )
					{
						if( mappViewData.OverViewContent.Enable[Counter+i] == 1 )
							bTmpEnable = 1;
					}
					else
						break;
				
				}
			
				if( bTmpEnable == 1 ) 
					brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"true");
				else
					brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"false");			
			}
			// Setup -> Wert übernehmen 
			else if( mappViewData.OverViewContent.RowType[Counter] == Setup )
			{
				if( mappViewData.OverViewContent.Enable[Counter] == 1 )
					brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"true");
				else
					brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"false");			
			}
				
			brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"}");
			
			if( Counter >= mappViewData.OverViewContent.RowCounter)
				break;
		}
		brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)",");
	}
	// alle leeren Zeilen als Block ausblenden 	
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"{");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"from");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)":");
	brsitoa(mappViewData.OverViewContent.RowCounter, (UDINT)&TmpString);
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&TmpString); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)", ");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"to");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)":");
	brsitoa(MAX_IDX_MAPPVIEW_OVERVIEW_LIST, (UDINT)&TmpString);
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&TmpString); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)", ");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"visible");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)": false}] }");
		
	/* Wenn die Retain-Variablen fertig eingelesen wurde, MappView-Daten aktualisieren */
	if( (gRetainVar.Status.bReadOk == 1) && (bInitmappViewData == 0 ) )
	{
		if( gMasterConfig.ParallelRun.bEnable == 1)
		{
			mappViewData.TestConfig_Content.Mode = gVisualisation.TestSettings.TestSystem.Mode;
			
			if(gVisualisation.TestSettings.TestSystem.Mode == DURATION)
				mappViewData.TestConfig_Content.Repeats = gVisualisation.TestSettings.TestSystem.Duration_h;
			else if(gVisualisation.TestSettings.TestSystem.Mode == MULTI)
				mappViewData.TestConfig_Content.Repeats = gVisualisation.TestSettings.TestSystem.Repeats;
		}
		else
		{
			mappViewData.TestConfig_Content.Mode = gVisualisation.TestSettings.TestCpu.Mode;
			
			if(gVisualisation.TestSettings.TestCpu.Mode == Duration)
				mappViewData.TestConfig_Content.Repeats = gVisualisation.TestSettings.TestCpu.Duration_h;
			else if(gVisualisation.TestSettings.TestCpu.Mode == MultiCycle)
				mappViewData.TestConfig_Content.Repeats = gVisualisation.TestSettings.TestCpu.Repeats;
		}

		bInitmappViewData = 1;
	}

	
	
	/* Tabellenconfiguration zusammensetzen */
	brsstrcpy( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"{"); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"specRows");
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)": [");
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"{");
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"index");
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)":0, ");
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"visible");
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)": false }");
	
	if ( mappViewData.NetworkOverView.HideUnpingable == 1 )
	{
		bAreaOpen = 0;
		
		/* Zeilen und Bereiche ausblenden */
		for( i=1; i<sizeof(gNetworkOverview.Station)/sizeof(gNetworkOverview.Station[0]); i++ )
		{
			if( gNetworkOverview.Station[i].OnlineState == OFFLINE )
			{
				/* Bereich oder Zeile */
				if( (gNetworkOverview.Station[i].OnlineState == OFFLINE) && (bAreaOpen == 0) )
				{
					/* Bereich öffnen */
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)", {");
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"from");
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)":");	
					brsitoa( i, (UDINT)&TmpString);
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&TmpString); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)", ");
					
					bAreaOpen = 1;
				}
//				else
//				{
				if( (bAreaOpen == 1) && (gNetworkOverview.Station[i+1].OnlineState != OFFLINE) )
				{
					/* Bereich schließen */
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"to");
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)":");	
					brsitoa( i, (UDINT)&TmpString);
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&TmpString); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)", ");
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"visible");
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
					brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)": false }");
					
					bAreaOpen = 0;
				}
//					else if( bAreaOpen == 0 )
//					{
//						/* Zeile */
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)", {");
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"index");
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)":");	
//						brsitoa( i, (UDINT)&TmpString);
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&TmpString); 
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)", ");
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"visible");
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
//						brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)": false }");
//					}
//				}
			}
		}
	}	

	if( bAreaOpen == 1 )
	{
		/* Bereich schließen */
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"to");
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)":");	
		brsitoa( i, (UDINT)&TmpString);
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&TmpString); 
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)", ");
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)"visible");
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)": false }");
		
		bAreaOpen = 0;
	}	
		
	brsstrcat( (UDINT)&mappViewData.NetworkOverView.TableConfig, (UDINT)" ] }");	
	
	//{ "specRows": [ {"index":0,"visible": false}, {"index":2,"visible": false}, {"index":4,"visible": true} ], "specColumns": [ {"index":0, "visible": false}, {"index":1, "visible": true}, {"index":2,"visible": true} ] }'
	//'{"specRows": [ {"from":0, "to":10, "disable":true}, {"from":12, "to":12, "visible":false}, {"index":14, "visible":false}, {"from":25, "to":30, "visible":false, "disable":true}]}' 
			
	/* Zähler zurücksetzen */
	mappViewData.Users.Active = 0;
	mappViewData.Users.Detail[0].Cnt = 0;
	mappViewData.Users.Detail[1].Cnt = 0;

	mappViewData.StatusBar.bLoginEnabled = 1;
	
	/* ist bereits ein Benutzer eingeloggt? */
	for( i=0; i<sizeof(mappViewData.StatusBar.ClientInfo)/sizeof(mappViewData.StatusBar.ClientInfo[0] ); i++ )
	{
		/* sind die Daten noch gültig */
		if(mappViewData.StatusBar.ClientInfo[i].isValid == 1)
		{
			/* aktive User( = offene Visualisierung) */
			mappViewData.Users.Active++;
			
			/* Anonymous */
			if(brwcscmp( (UINT*)&mappViewData.StatusBar.ClientInfo[i].userId, (UINT*)&mappViewData.Users.Detail[0].Name ) == 0)
			{
				mappViewData.Users.Detail[0].Cnt++;
			}
			/* TestUser */
			else if(brwcscmp( (UINT*)&mappViewData.StatusBar.ClientInfo[i].userId, (UINT*)&mappViewData.Users.Detail[1].Name ) == 0)
			{
				mappViewData.Users.Detail[1].Cnt++;			
				/* bereits eine Benutzer online , weiteren Login unterbinden */
				mappViewData.StatusBar.bLoginEnabled = 0;
			}
			else
			{
				/* bereits eine Benutzer online , weiteren Login unterbinden */
//				mappViewData.StatusBar.bLoginEnabled = 0;
			}
		}
	}
	
	/* nach einem neuen Tag wieder auf Defaultwerte zurücksetzen */
	if( ActDTStructure.day != OldDay )
	{
		mappViewData.StatusBar.bAutoLogoutEnabled = gMasterConfig.Visu.Lock.bEnable;
		mappViewData.StatusBar.bEnableExpertLogin = 0;
	}	

	/* Kontrollbuttons sichtbar/unsichtbar */
	if( gTestControl.Cmd.bStart == 1 )
	{
		mappViewData.StatusBar.StartButtonVisible = 0;
		mappViewData.StatusBar.StopButtonVisible = 1;
		mappViewData.StatusBar.PauseButtonVisble = 1;	
		
		/* wurde das Startkommando gerade gegeben? */
		if( bOldCmdStart == 0 )
		{
			/* alte Anzeigen löschen */
			brsmemset( (UDINT)&mappViewData.OverViewContent.ActState, 		0, sizeof(mappViewData.OverViewContent.ActState)  );
			brsmemset( (UDINT)&mappViewData.OverViewContent.ActTestCase, 	0, sizeof(mappViewData.OverViewContent.ActTestCase)  );
			brsmemset( (UDINT)&mappViewData.OverViewContent.ControlStep, 	0, sizeof(mappViewData.OverViewContent.ControlStep)  );
			brsmemset( (UDINT)&mappViewData.OverViewContent.Recount, 		0, sizeof(mappViewData.OverViewContent.Recount)  );
			brsmemset( (UDINT)&mappViewData.OverViewContent.TestCounter, 	0, sizeof(mappViewData.OverViewContent.TestCounter)  );
			
			/* TestModus ermitteln */
			if( gMasterConfig.ParallelRun.bEnable == 1 ) 
			{						
				switch( gVisualisation.TestSettings.TestSystem.Mode )
				{
					case DURATION:	brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"Duration - " );
						brsitoa(gVisualisation.TestSettings.TestSystem.Duration_h, (UDINT)&TmpString);
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)&TmpString ); 
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)" h" );
						break;	
							
					case ENDLESS:
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"Endless - until test canceled" ); 
						break;
						
					case MULTI:		
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"several repeats - " ); 
						brsitoa(gVisualisation.TestSettings.TestSystem.Repeats, (UDINT)&TmpString);
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)&TmpString ); 
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)" repeats each CPU" );
						break;	
						
					case SINGLE:	
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"single run" );
						break;
				}
			}
			else
			{
				switch( gVisualisation.TestSettings.TestCpu.Mode )
				{
					case Duration:		
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"Duration - " ); 
						brsitoa(gVisualisation.TestSettings.TestCpu.Duration_h, (UDINT)&TmpString);
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)&TmpString ); 
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)" h / CPU" ); 					
						break;
						
					case MultiCycle:	
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"Several Cycles - " ); 
						brsitoa( gVisualisation.TestSettings.TestCpu.Repeats , (UDINT)&TmpString);
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)&TmpString ); 
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)" Cycles / CPU" ); 
						break;
						
					case OneCycle:
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.TestModeText, (UDINT)"One Cycle" );
						break;
				}
			}
		}		
	}
	else
	{
		if(gMasterConfig.bEnablePowerManager == 0)
		{
			mappViewData.StatusBar.StartButtonVisible = 1;
			mappViewData.NavBar.TestConfigButtonVisible = 1;
			
		}
		else
		{
			mappViewData.StatusBar.StartButtonVisible = 0;
			mappViewData.NavBar.TestConfigButtonVisible = 0;
			
		}
		
		mappViewData.StatusBar.StopButtonVisible = 0;
		mappViewData.StatusBar.PauseButtonVisble = 0;	
	}

	/* aktuellen Wert merken */
	bOldCmdStart = gTestControl.Cmd.bStart;
	
	
		
	/* Zeitgeber für die Textumschaltung bei Various Infomations */
	TON_VariousInfoMappView.IN = 1;
	TON_VariousInfoMappView.PT = 5000;
	TON(&TON_VariousInfoMappView);
	
	/************************************************/
	/* Daten für MappView OverView aktualisieren	*/
	/************************************************/
	for( i=0; i<sizeof(mappViewData.OverViewContent.CpuNames)/sizeof(mappViewData.OverViewContent.CpuNames[0]); i++ )
	{		
		if( brsstrlen((UDINT)&mappViewData.OverViewContent.CpuNames[i]) != 0)
		{
			/* Pointer auf die richtige CPU legen */
			pCpuDetail = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)* mappViewData.OverViewContent.CpuIdx[i]);
			
			if( mappViewData.OverViewContent.RowType[i] == CPU )
			{
				/* ist die CPU stromversorgt */
				mappViewData.OverViewContent.Do[i] = gMasterConfig.Cpu[ mappViewData.OverViewContent.CpuIdx[i] ].bDo;
				/* Aktueller Verbindungsstatus*/
				mappViewData.OverViewContent.OnlineState[i] = pCpuDetail->Status.OnlineState;
				/* ist die CPU für den Test ausgewählt (nur wenn nicht ausgeblendet) */
				if( mappViewData.OverViewContent.Enable[i] != 2 )
				{
					mappViewData.OverViewContent.Enable[i] =  pCpuDetail->TestSettings.Setup[0].bEnable;
				}
				
				/* Informationen AS/AR durchlaufen lassen */				
				if( TON_VariousInfoMappView.Q == 1 )
				{
					switch( VariousInfoCnt )
					{
						case 0: 
							brsstrcpy( (UDINT)&mappViewData.OverViewContent.VariousInfoHeader, (UDINT)"AS"); 
							brsstrcpy( (UDINT)&mappViewData.OverViewContent.VariousInfo[i], (UDINT)&pCpuDetail->Status.AsVersion); 
							brsstrcpy( (UDINT)&mappViewData.IO_Content.Cpu.VariousInfo[ mappViewData.OverViewContent.CpuIdx[i] ], (UDINT)&pCpuDetail->Status.AsVersion); 
							break;
						
						case 1: 
							brsstrcpy( (UDINT)&mappViewData.OverViewContent.VariousInfoHeader, (UDINT)"AR"); 
							brsstrcpy( (UDINT)&mappViewData.OverViewContent.VariousInfo[i], (UDINT)&pCpuDetail->Status.ArVersion); 
							brsstrcpy( (UDINT)&mappViewData.IO_Content.Cpu.VariousInfo[ mappViewData.OverViewContent.CpuIdx[i] ], (UDINT)&pCpuDetail->Status.ArVersion); 
							break;
						
						default: VariousInfoCnt = 0; break;
					}
					/* wenn die nächste Zeile eine Setup ist */
					if( mappViewData.OverViewContent.RowType[i+1] == Setup )
					{
			 			/* Status ausblenden */
						mappViewData.OverViewContent.ActState[i] = 5;
					}
				}				
				/* weitere Daten nur aktualisieren, wenn die CPU online ist */
				if( pCpuDetail->Status.OnlineState == RUN )
				{				
					/* wenn die nächste Zeile keine Setup ist */
					if( mappViewData.OverViewContent.RowType[i+1] == CPU )
					{
						/* die Diversen Texte durchschalten */
						switch( pCpuDetail->Status.Test.TestState )
						{
							case CANCELED:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"test cancel"); break;
							case COMPLETE_TEST:		brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"completing test..."); break;
							case CONNECTION_TIMEOUT:brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"connection timeout..."); break;
							case ERROR:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"error"); break;
							case FINISH:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"finish"); break;
							case SETUP:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"resetting..."); break;
							case TEST_IN_PAUSE:		brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"pause"); break;
							case TEST_IN_PROGRESS:	brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"test in progress..."); break;
							case WAIT:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"wait"); break;
							case INSTALL:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"installation..."); break;
							
							default:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)""); break;	
						}

						/* aktueller Testcase */
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.ActTestCase[i], (UDINT)&pCpuDetail->Status.Test.Setup[0].ActTestCase);
						/* aktuelle Testlauf-Wiederholung */
						brsitoa( pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].ActTestSystemCnt, (UDINT)&mappViewData.OverViewContent.Recount[i] );
						/* aktuelle Testcase-Wiederholung */
						brsitoa( pCpuDetail->Status.Test.Setup[0].ActTestCaseCnt, (UDINT)&mappViewData.OverViewContent.TestCounter[i] );
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestCounter[i], (UDINT)"/");
						brsitoa( pCpuDetail->Status.Test.Setup[0].SetTestCaseCnt, (UDINT)&TmpString );
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestCounter[i], (UDINT)&TmpString);
					}
					/* nächste Zeile ist ein Setup */	
					else
					{
						//
					}
									
					/* ActState ist nicht ausgeblendet */
					if( mappViewData.OverViewContent.ActState[i] != 5 )
					{
						/* Test ist fertig */
						if( pCpuDetail->Status.Test.Setup[0].bFinished == 1 )
						{
							/* Test ist fertig und FAILED */
							if( pCpuDetail->Status.Test.Setup[0].bTestFailed == 1 )
								mappViewData.OverViewContent.ActState[i] = 4;
							/* Test ist fertig und PASSED */
							else
								mappViewData.OverViewContent.ActState[i] = 3;
						}
						/* Test läuft */
						else if( pCpuDetail->Status.bTestStarted == 1 )
						{
							/* Test läuft und ist bereits FAILED */
							if( pCpuDetail->Status.Test.Setup[0].bTestFailed == 1 )
								mappViewData.OverViewContent.ActState[i] = 2;
							/* Test läuft und ist noch PASSED */
							else
								mappViewData.OverViewContent.ActState[i] = 1;
						}	
						/* Test wurde noch nicht gestartet */
						else				
							mappViewData.OverViewContent.ActState[i] = 0;
					}
				}
			}	
			else if( mappViewData.OverViewContent.RowType[i] == Setup )
			{
				/* ist diese Setup für den Test ausgewählt */
				if( mappViewData.OverViewContent.Enable[i] != 2 )
					mappViewData.OverViewContent.Enable[i] = pCpuDetail->TestSettings.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].bEnable;
				
				/* weitere Daten nur aktualisieren, wenn die CPU online ist */
				if( pCpuDetail->Status.OnlineState == RUN )
				{
					/* nur aktives Setup bearbeiten */
					if(pCpuDetail->Status.Test.ActiveSetupIdx ==  mappViewData.OverViewContent.SetupIdx[i] )
					{
						brsstrcpy( (UDINT)&mappViewData.OverViewContent.ActTestCase[i], (UDINT)&pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].ActTestCase);
						/* aktuelle Testlauf-Wiederholung */
						brsitoa( pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].ActTestSystemCnt, (UDINT)&mappViewData.OverViewContent.Recount[i] );
						/* aktuelle Testcase-Wiederholung */
						brsitoa( pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].ActTestCaseCnt, (UDINT)&mappViewData.OverViewContent.TestCounter[i] );
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestCounter[i], (UDINT)"/");
						brsitoa( pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].SetTestCaseCnt, (UDINT)&TmpString );
						brsstrcat( (UDINT)&mappViewData.OverViewContent.TestCounter[i], (UDINT)&TmpString);							
								
						/* die Diversen Texte durchschalten */
						switch( pCpuDetail->Status.Test.TestState )
						{
							case CANCELED:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"test cancel"); break;
							case COMPLETE_TEST:		brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"completing test..."); break;
							case CONNECTION_TIMEOUT:brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"connection timeout..."); break;
							case ERROR:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"error"); break;
							case FINISH:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"finish"); break;
							case SETUP:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"resetting..."); break;
							case TEST_IN_PAUSE:		brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"pause"); break;
							case TEST_IN_PROGRESS:	brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"test in progress..."); break;
							case WAIT:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"wait"); break;
							case INSTALL:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)"installation..."); break;
							
							default:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.ControlStep[i], (UDINT)""); break;	
						}
					
						/* ActState ist nicht ausgeblendet */
						if( mappViewData.OverViewContent.ActState[i] != 5 )
						{
							/* Test ist fertig */
							if( (pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].bFinished == 1) && (pCpuDetail->Status.Test.ActiveSetupIdx == mappViewData.OverViewContent.SetupIdx[i]) )
							{
								/* Test ist fertig und FAILED */
								if( pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].bTestFailed == 1 )
									mappViewData.OverViewContent.ActState[i] = 4;
								/* Test ist fertig und PASSED */
								else
									mappViewData.OverViewContent.ActState[i] = 3;
							}
							/* Test läuft */
							else if( (pCpuDetail->Status.bTestStarted == 1) && (pCpuDetail->Status.Test.ActiveSetupIdx == mappViewData.OverViewContent.SetupIdx[i]) )
							{
								/* Test läuft und ist bereits FAILED */
								if( pCpuDetail->Status.Test.Setup[ mappViewData.OverViewContent.SetupIdx[i] ].bTestFailed == 1 )
									mappViewData.OverViewContent.ActState[i] = 2;
								/* Test läuft und ist noch PASSED */
								else
									mappViewData.OverViewContent.ActState[i] = 1;
							}	
							/* Test wurde noch nicht gestartet */
							else				
								mappViewData.OverViewContent.ActState[i] = 0;
						}
					}
				}
			}			
		}
	}
	
	/* Timer abgelaufen? */
	if( TON_VariousInfoMappView.Q == 1)
	{	
		/* nächste Info anzeigen */
		VariousInfoCnt++;
		/* derzeit nur 2 Informationen */
		if( VariousInfoCnt == 2)
			VariousInfoCnt = 0;
			
		/* Timer zurücksetzen */
		TON_VariousInfoMappView.IN = 0;
		TON(&TON_VariousInfoMappView);
	}	
	
	/* wurde auf der Übersichtsseite in die Enable-Spalte geklickt? */
	if( mappViewData.OverViewContent.ClickEnable == 1 )
	{
		/* ist die CPU für den Test ausgewählt (nur wenn nicht ausgeblendet) */
		if( mappViewData.OverViewContent.Enable[ mappViewData.OverViewContent.SelectedRow] != 2 )
		{		
			/* Pointer auf die richtige CPU legen */
			pCpuDetail = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)* mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.SelectedRow ]);

			if( mappViewData.OverViewContent.RowType[ mappViewData.OverViewContent.SelectedRow ] == CPU )
			{
				/* Enable toggeln */
				pCpuDetail->TestSettings.Setup[0].bEnable = !pCpuDetail->TestSettings.Setup[0].bEnable;
			}
			else if( mappViewData.OverViewContent.RowType[ mappViewData.OverViewContent.SelectedRow ] == Setup )
			{
				/* ist diese Setup für den Test ausgewählt */
				pCpuDetail->TestSettings.Setup[ mappViewData.OverViewContent.SetupIdx[ mappViewData.OverViewContent.SelectedRow ] ].bEnable = !pCpuDetail->TestSettings.Setup[ mappViewData.OverViewContent.SetupIdx[ mappViewData.OverViewContent.SelectedRow ] ].bEnable;
			}
		}
		/* Flag zurücksetzen */
		mappViewData.OverViewContent.ClickEnable = 0;
	}
	
	/* wurde auf der Übersichtsseite in die CPU_Do-Spalte geklickt? */
	if( mappViewData.OverViewContent.ClickOnOff == 1 )
	{
		/* ist die CPU für den Test ausgewählt (nur wenn nicht ausgeblendet) */
		if( mappViewData.OverViewContent.Do[ mappViewData.OverViewContent.SelectedRow] != 2 )
		{		
			if( mappViewData.OverViewContent.RowType[ mappViewData.OverViewContent.SelectedRow ] == CPU )
			{
				/* DO toggeln */
				gMasterConfig.Cpu[ mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.SelectedRow ] ].bDo = !gMasterConfig.Cpu[ mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.SelectedRow ] ].bDo;
			}
		}
		/* Flag zurücksetzen */
		mappViewData.OverViewContent.ClickOnOff = 0;
	}

	/************************************************/
	/* Overview -> DetailDialog						*/
	/************************************************/
	/* wurde auf der Übersichtsseite in die CPU Spalte geklickt? */
	if( mappViewData.OverViewContent.ClickDetails == 1 )
	{
		/* Pointer auf die richtige CPU legen */
		pCpuDetailDialog = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)* mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.SelectedRow ]);
	
		pMasterConfigDetail = &gMasterConfig.Cpu[ mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.SelectedRow ] ];

		/* die Diversen Texte durchschalten */
		switch( pCpuDetailDialog->Status.Test.TestState )
		{
			case CANCELED:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"test cancel"); break;
			case COMPLETE_TEST:		brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"completing test..."); break;
			case CONNECTION_TIMEOUT:brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"connection timeout..."); break;
			case ERROR:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"error"); break;
			case FINISH:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"finish"); break;
			case SETUP:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"resetting..."); break;
			case TEST_IN_PAUSE:		brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"pause"); break;
			case TEST_IN_PROGRESS:	brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"test in progress..."); break;
			case WAIT:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"wait"); break;
			case INSTALL:			brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)"installation..."); break;
			
			default:				brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkState, (UDINT)""); break;	
		}	
		/* aktueller Testcase */
		if( pCpuDetailDialog->Status.Test.ActiveSetupIdx != 255 )
		{
			brsstrcpy( (UDINT)&mappViewData.OverViewContent.DetailDialog.FrameworkStateActTestcase, (UDINT)&pCpuDetailDialog->Status.Test.Setup[ pCpuDetailDialog->Status.Test.ActiveSetupIdx ].ActTestCase);
	
			mappViewData.OverViewContent.DetailDialog.ActTestCaseCnt = pCpuDetailDialog->Status.Test.Setup[ pCpuDetailDialog->Status.Test.ActiveSetupIdx ].ActTestCaseCnt;
			mappViewData.OverViewContent.DetailDialog.SetTestCaseCnt = pCpuDetailDialog->Status.Test.Setup[ pCpuDetailDialog->Status.Test.ActiveSetupIdx ].SetTestCaseCnt;
		}
		
		/* "SDM"-Button nur einblenden, wenn die CPU erreichbar ist */
		if( (pCpuDetail->Status.OnlineState == PING) || (pCpuDetail->Status.OnlineState == RUN) )
		{
			/* Button freigeben */
			mappViewData.OverViewContent.DetailDialog.bSdmButtonEnable = 1;
		}
		else
		{
			/* Button sperren */
			mappViewData.OverViewContent.DetailDialog.bSdmButtonEnable = 0;
		}		
			
		/* Flag zurücksetzen, wird über mappView Event gemacht */
		//mappViewData.OverViewContent.ClickDetails = 0;
	}	
	
	/************************************************/
	/* Daten für MappView IO-Seite aktualisieren	*/
	/************************************************/
	for( i=0; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++ )
	{		
		/* IO ist enabled */
		if( gMasterConfig.IO[i].bEnable == 1 )
		{
			/* DO off */
			if( gMasterConfig.IO[i].bDo == 0 )
			{
				if( gMasterConfig.IO[i].bDi == 0 )
					/* DI off */
					mappViewData.IO_Content.DIO.Do[i] = 0; 
				else
					/* DI on */
					mappViewData.IO_Content.DIO.Do[i] = 2;			
			}
			/* DO on */
			else
			{
				if( gMasterConfig.IO[i].bDi == 0 )
					/* DI off */
					mappViewData.IO_Content.DIO.Do[i] = 1;
				else
					/* DI on */
					mappViewData.IO_Content.DIO.Do[i] = 3;			
			}
		}
	}
	for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
	{		

		/* DO off */
		if( gMasterConfig.Cpu[i].bDo == 0 )
		{
			mappViewData.IO_Content.Cpu.Do[i] = 0; 
		}
		/* DO on */
		else
		{
			mappViewData.IO_Content.Cpu.Do[i] = 1;
		}
	}
				
	/* wurde auf der IO-Seite in die IO_Do-Spalte geklickt? */
	if( mappViewData.IO_Content.DIO.ClickOnOff == 1 )
	{
		/* DO toggeln */
		gMasterConfig.IO[ mappViewData.IO_Content.DIO.SelectedRow ].bDo = !gMasterConfig.IO[ mappViewData.IO_Content.DIO.SelectedRow ].bDo;
		/* Flag zurücksetzen */
		mappViewData.IO_Content.DIO.ClickOnOff = 0;
	}	
	/* wurde auf der IO-Seite in die CPU_Do-Spalte geklickt? */
	if( mappViewData.IO_Content.Cpu.ClickOnOff == 1 )
	{
		/* DO toggeln */
		gMasterConfig.Cpu[ mappViewData.IO_Content.Cpu.SelectedRow ].bDo = !gMasterConfig.Cpu[ mappViewData.IO_Content.Cpu.SelectedRow ].bDo;
		/* Flag zurücksetzen */
		mappViewData.IO_Content.Cpu.ClickOnOff = 0;
	}		
	
	/********************************************************/
	/* Daten für MappView TestConfig-Seite aktualisieren	*/
	/*******************************************************/	
	/* richtiges Bild anzeigen */
	if( gMasterConfig.ParallelRun.bEnable == 1 ) 
	{
		mappViewData.TestConfig_Content.ImageIdx = mappViewData.TestConfig_Content.Mode;
		
		if( mappViewData.TestConfig_Content.Mode != 0 )
			mappViewData.TestConfig_Content.ReapatsVisible = 1;
		else
			mappViewData.TestConfig_Content.ReapatsVisible = 0;
		
	}
	else
	{
		mappViewData.TestConfig_Content.ImageIdx = mappViewData.TestConfig_Content.Mode + 4;
		
		if( mappViewData.TestConfig_Content.Mode != 0 )
		{
			mappViewData.TestConfig_Content.ReapatsVisible = 1;
			/* Welche "Einheit" ist der Repeat? */
			if( mappViewData.TestConfig_Content.Mode == MultiCycle )
				brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.RepeatsUnitText, (UDINT)"Repeats per CPU");
			else if( mappViewData.TestConfig_Content.Mode == Duration )
				brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.RepeatsUnitText, (UDINT)"hours per CPU");
				
		}	
		else
		{
			mappViewData.TestConfig_Content.ReapatsVisible = 0;
		}
	}
	
	/* Test starten / eingegebene Werte umkopieren */
	if( mappViewData.TestConfig_Content.bTestStart == 1 )
	{
		if( gMasterConfig.ParallelRun.bEnable == 1 )
		{
			gVisualisation.TestSettings.TestSystem.Mode = mappViewData.TestConfig_Content.Mode;
			gVisualisation.TestSettings.TestSystem.Duration_h =	gVisualisation.TestSettings.TestSystem.Repeats = mappViewData.TestConfig_Content.Repeats;
		}
		else
		{
			gVisualisation.TestSettings.TestCpu.Mode = 	mappViewData.TestConfig_Content.Mode;
			gVisualisation.TestSettings.TestCpu.Duration_h = gVisualisation.TestSettings.TestCpu.Repeats = mappViewData.TestConfig_Content.Repeats;
		}
		
		/* Flag zurücksetzen */
		mappViewData.TestConfig_Content.bTestStart = 0;
		
		/* Test starten*/
		gTestControl.Cmd.bStart = 1;
		
	} 			
}
