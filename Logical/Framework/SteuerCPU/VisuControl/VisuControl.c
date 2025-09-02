/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: VisuControl
 * File: VisuControl.c
 * Author: GPI
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void VC_DataHandling(void);
void mappViewDataHandling(void);


void _INIT VisuControlInit(void)
{
	/****************************************************************************/
	/* Konfiguration der dynamischen Haupt-Seite								*/
	/****************************************************************************/
	brsstrcpy( (UDINT)&DrawBoxMainPage.General.Path, (UDINT)"p10_MainDynamic/FrameLayer/DrawBox_1"); // Drawbox-Name
	DrawBoxMainPage.General.x_StartPosition = 24;			// Drawbox Position x-Position
	DrawBoxMainPage.General.y_StartPosition = 124;			// Drawbox Position y-Position
//	DrawBoxMainPage.General.Width = 0;						// Drawbox Breite -> wird dynamisch ausgelesen
//	DrawBoxMainPage.General.Height = 0;						// Drawbox Hoehe -> wird dynamisch ausgelesen
	DrawBoxMainPage.General.RowHeight = 28;					// Zeilenhoehe
//	DrawBoxMainPage.General.RowWidth = 0;					// Zeilenbreite -> wird berechnet
	DrawBoxMainPage.General.LineColor = 7;					// Linienfarbe
	DrawBoxMainPage.General.BackColor1 = 250;				// Hintergrundfarbe 1
	DrawBoxMainPage.General.BackColor2 = 15;				// Hintergrundfarbe 2
		
	DrawBoxMainPage.FrameHeader.LeftBitmapIndex = 491;
	DrawBoxMainPage.FrameHeader.LeftBitmapHeight = 24;
	DrawBoxMainPage.FrameHeader.LeftBitmapWidth = 90;
	DrawBoxMainPage.FrameHeader.RightBitmapIndex = 493;
	DrawBoxMainPage.FrameHeader.RightBitmapHeight = 24;
	DrawBoxMainPage.FrameHeader.RightBitmapWidth = 82;
	
	DrawBoxMainPage.TestEnable.BitmapHeight = 24;
	DrawBoxMainPage.TestEnable.BitmapWidth = 24;
	DrawBoxMainPage.TestEnable.DisabledBitmapIndex = 442;
	DrawBoxMainPage.TestEnable.EnabledBitmapIndex = 443;
	DrawBoxMainPage.TestEnable.BitmapGap = 5;	
	
	DrawBoxMainPage.DoState.BitmapHeight = 24;
	DrawBoxMainPage.DoState.BitmapWidth = 24;
	DrawBoxMainPage.DoState.OnBitmapIndex = 61;
	DrawBoxMainPage.DoState.OffBitmapIndex = 60;
	DrawBoxMainPage.DoState.BitmapGap = 5;	
	
	DrawBoxMainPage.CpuState.BitmapHeight = 17;
	DrawBoxMainPage.CpuState.BitmapWidth = 40;
	DrawBoxMainPage.CpuState.OfflineBitmapIndex = 72;
	DrawBoxMainPage.CpuState.PingBitmapIndex = 71;
	DrawBoxMainPage.CpuState.RunBitmapIndex = 70;
	DrawBoxMainPage.CpuState.VersionErrorBitmapIndex = 74;
	DrawBoxMainPage.CpuState.ReconnErrorBitmapIndex = 73;
	DrawBoxMainPage.CpuState.InstallBitmapIndex = 76;
	DrawBoxMainPage.CpuState.BitmapGap = 5;	
	
	DrawBoxMainPage.TestState.BitmapHeight = 24;
	DrawBoxMainPage.TestState.BitmapWidth = 24;
	DrawBoxMainPage.TestState.FinishPassBitmapIndex = 47;
	DrawBoxMainPage.TestState.FinishFailBitmapIndex = 46;
	DrawBoxMainPage.TestState.BusyPassBitmapIndex = 50;
	DrawBoxMainPage.TestState.BusyFailBitmapIndex = 49;
	DrawBoxMainPage.TestState.WaitBitmapIndex = 51;
	DrawBoxMainPage.TestState.BitmapGap = 5;	

	DrawBoxMainPage.Text.Gap = 5;
	DrawBoxMainPage.Text.CpuNameLen = 140;
	DrawBoxMainPage.Text.VariousInfoLen = 80;
	DrawBoxMainPage.Text.TestcaseNameLen = 180;
	DrawBoxMainPage.Text.TestcaseCountLen = 80;
	DrawBoxMainPage.Text.TestsystemCountLen = 50;
	DrawBoxMainPage.Text.FrameworkStateLen = 150;
	DrawBoxMainPage.Text.TestCpuControlStepLen = 210;

	DrawBoxMainPage.NextButton.BitmapIdx = 408;
	DrawBoxMainPage.NextButton.BitmapWidth = 32;
	DrawBoxMainPage.NextButton.BitmapHeight = 32;
	
	DrawBoxMainPage.PrevButton.BitmapIdx = 410;
	DrawBoxMainPage.PrevButton.BitmapWidth = 32;
	DrawBoxMainPage.PrevButton.BitmapHeight = 32;

	Visu.MainPage.bOldHideUnselectedCpuSetup = !Visu.MainPage.bHideUnselectedCpuSetup;
			
							
	/****************************************************************************/
	/* Konfiguration der dynamischen ManualIO-Seite								*/
	/****************************************************************************/
	brsstrcpy( (UDINT)&DrawBoxIOPage.General.Path, (UDINT)"p31_ManualModeDynamic/FrameLayer/DrawBox_1"); // Drawbox-Name
	DrawBoxIOPage.General.x_StartPosition = 199;			// Drawbox Position x-Position
	DrawBoxIOPage.General.y_StartPosition = 50;			// Drawbox Position y-Position
//	DrawBoxIOPage.General.Width = 0;						// Drawbox Breite -> wird dynamisch ausgelesen
//	DrawBoxIOPage.General.Height = 0;					// Drawbox Hoehe -> wird dynamisch ausgelesen
	DrawBoxIOPage.General.RowHeight = 28;				// Zeilenhoehe
//	DrawBoxIOPage.General.RowWidth = 0;					// Zeilenbreite -> wird berechnet
	DrawBoxIOPage.General.LineColor = 7;					// Linienfarbe
	DrawBoxIOPage.General.BackColor1 = 250;				// Hintergrundfarbe 1
	DrawBoxIOPage.General.BackColor2 = 15;				// Hintergrundfarbe 2	
	
	DrawBoxIOPage.FrameHeader.LeftBitmapIndex = 491;
	DrawBoxIOPage.FrameHeader.LeftBitmapHeight = 24;
	DrawBoxIOPage.FrameHeader.LeftBitmapWidth = 90;
	DrawBoxIOPage.FrameHeader.RightBitmapIndex = 493;
	DrawBoxIOPage.FrameHeader.RightBitmapHeight = 24;
	DrawBoxIOPage.FrameHeader.RightBitmapWidth = 82;	
		
	DrawBoxIOPage.DoState.BitmapHeight = 24;
	DrawBoxIOPage.DoState.BitmapWidth = 22;
	DrawBoxIOPage.DoState.OnBitmapIndex = 61;
	DrawBoxIOPage.DoState.OffBitmapIndex = 60;
	DrawBoxIOPage.DoState.OnPlusDiBitmapIndex = 64;
	DrawBoxIOPage.DoState.OffPlusDiBitmapIndex = 63;
	DrawBoxIOPage.DoState.BitmapGap = 5;
	
	DrawBoxIOPage.Text.Gap = 5;
	DrawBoxIOPage.Text.IoDescriptionLen = 130;
	DrawBoxIOPage.Text.IoType = 140;
	DrawBoxIOPage.Text.IoIndex = 25;
			
	DrawBoxIOPage.NextButton.BitmapIdx = 408;
	DrawBoxIOPage.NextButton.BitmapWidth = 32;
	DrawBoxIOPage.NextButton.BitmapHeight = 32;
	
	DrawBoxIOPage.PrevButton.BitmapIdx = 410;
	DrawBoxIOPage.PrevButton.BitmapWidth = 32;
	DrawBoxIOPage.PrevButton.BitmapHeight = 32;

	/* Wieviele IOs  gibt es ?*/
	for( i=0; i< sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++)
	{
		if( gMasterConfig.IO[i].bEnable == 1)
			ConfiguredIOs++;
	}

	/****************************************************************************/
	/* Konfiguration der Netzwerkï¿½bersichts-Seite								*/
	/****************************************************************************/
	brsstrcpy( (UDINT)&DrawBoxNetworkOverview.General.Path, (UDINT)"p40_Network/FrameLayer/DrawBox_1"); // Drawbox-Name
	DrawBoxNetworkOverview.General.x_StartPosition = 278;			// Drawbox Position x-Position
	DrawBoxNetworkOverview.General.y_StartPosition = 48;			// Drawbox Position y-Position
//	DrawBoxNetworkOverview.General.Width = 0;						// Drawbox Breite -> wird dynamisch ausgelesen
//	DrawBoxNetworkOverview.General.Height = 0;						// Drawbox Höhe -> wird dynamisch ausgelesen
	DrawBoxNetworkOverview.General.RowHeight = 28;					// Zeilenhöhe
//	DrawBoxNetworkOverview.General.RowWidth = 0;					// Zeilenbreite -> wird berechnet
	DrawBoxNetworkOverview.General.LineColor = 7;					// Linienfarbe
	DrawBoxNetworkOverview.General.BackColor1 = 250;				// Hintergrundfarbe 1
	DrawBoxNetworkOverview.General.BackColor2 = 15;					// Hintergrundfarbe 2	
	
	DrawBoxNetworkOverview.FrameHeader.LeftBitmapIndex = 491;
	DrawBoxNetworkOverview.FrameHeader.LeftBitmapHeight = 24;
	DrawBoxNetworkOverview.FrameHeader.LeftBitmapWidth = 90;
	DrawBoxNetworkOverview.FrameHeader.RightBitmapIndex = 493;
	DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight = 24;
	DrawBoxNetworkOverview.FrameHeader.RightBitmapWidth = 82;	
		
	DrawBoxNetworkOverview.OnlineState.BitmapHeight = 17;
	DrawBoxNetworkOverview.OnlineState.BitmapWidth = 29;
	DrawBoxNetworkOverview.OnlineState.OnBitmapIndex = 2;
	DrawBoxNetworkOverview.OnlineState.OffBitmapIndex = 3;
	DrawBoxNetworkOverview.OnlineState.BitmapGap = 5;
	
	DrawBoxNetworkOverview.Text.Gap = 5;
	DrawBoxNetworkOverview.Text.DescriptionLen = 140;
	DrawBoxNetworkOverview.Text.IpLen = 100;
	DrawBoxNetworkOverview.Text.OfflineTimeLen = 50;
			
	DrawBoxNetworkOverview.NextButton.BitmapIdx = 408;
	DrawBoxNetworkOverview.NextButton.BitmapWidth = 32;
	DrawBoxNetworkOverview.NextButton.BitmapHeight = 32;
	
	DrawBoxNetworkOverview.PrevButton.BitmapIdx = 410;
	DrawBoxNetworkOverview.PrevButton.BitmapWidth = 32;
	DrawBoxNetworkOverview.PrevButton.BitmapHeight = 32;
	
	/****************************************************************************/
	/*																			*/
	/****************************************************************************/
	/* MainPage-Dialog ausblenden */
	Visu.MainPage.DetailFrame.StatusDatapoint = 1;	
	
	/* Konfigurierte CPU in der Visu sichtbar schalten */
	for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
	{
		if( brsstrlen( (UDINT)&gMasterConfig.Cpu[i].CpuName) != 0 )
		{
			Visu.MainPage.CpuFrame[i].StatusDatapoint = 0;
		}
		else
		{
			Visu.MainPage.CpuFrame[i].StatusDatapoint = 1;
		}		
	}
	
	/* Defaultwerte laden */
	Visu.LockLayer.bEnable = gMasterConfig.Visu.Lock.bEnable;
	Visu.LockLayer.LockTime_ms = gMasterConfig.Visu.Lock.LockTime_ms;

	/* Layer ausblenden */
	Visu.LockLayer.Login.StatusDatapoint = 1;
	Visu.LockLayer.StatusDatapoint = 1;

	Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointActValue = 1;
	Visu.MainPage.TestSettingsOverview.TestSystem.StatusDataPointSetValue = 1;
	Visu.MainPage.TestSettingsOverview.TestCpu.StatusDataPoint = 1;	

	/* Startpage anpassen */
	if( gMasterConfig.Visu.UsedPlatform == Platform_VC )
	{
		Visu.StartPage.StatusDataPointTimePercent = 0;
		Visu.StartPage.StatusDataPointMappViewLink = 1;
	}
	else
	{
		Visu.StartPage.StatusDataPointTimePercent = 1;
		Visu.StartPage.StatusDataPointMappViewLink = 0;
	}		
	/************************************/	

	/********************************************************/	
	/* Daten fuer MappView aufbereiten - OverviewContent	*/
	/********************************************************/
	/* Zaehler zuruecksetzen */
	mappViewData.OverViewContent.RowCounter = 0;
	 	
	for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
	{
		/* es ist eine CPU konfiguriert */
		if( brsstrlen((UDINT)&gMasterConfig.Cpu[i].CpuName) != 0)
		{
			/* CPU Name umkopieren -> Uebersichtsseite */
			brsstrcpy( (UDINT)&mappViewData.OverViewContent.CpuNames[ mappViewData.OverViewContent.RowCounter ], (UDINT)&gMasterConfig.Cpu[i].CpuName);
			/* OnlineState vorbelegen  */
			mappViewData.OverViewContent.OnlineState[ mappViewData.OverViewContent.RowCounter ] = 0;
			/* Zeilentyp merken */
			mappViewData.OverViewContent.RowType[ mappViewData.OverViewContent.RowCounter ] = CPU;
			mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.RowCounter ] = i;
			/* bei PowerManagement Enable ausblenden */
			if( gMasterConfig.bEnablePowerManager == 1 )
			{
				mappViewData.OverViewContent.Enable[ mappViewData.OverViewContent.RowCounter ] = 2;
				mappViewData.OverViewContent.ActState[ mappViewData.OverViewContent.RowCounter ] = 5;
			}
			/* naechste Zeile */
			mappViewData.OverViewContent.RowCounter++;
			
			/* sind Setups vorhanden? */	
			for( j=0; j<sizeof(gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++ )
			{
				if(gMasterConfig.Cpu[i].Setup[j].bEnable == 1 )
				{					
					/* bei der CPU die CheckBox/ActState ausblenden */
					if(	mappViewData.OverViewContent.RowType[ mappViewData.OverViewContent.RowCounter-1 ] == CPU )
					{
						mappViewData.OverViewContent.Enable[ mappViewData.OverViewContent.RowCounter-1 ] = 2;
						mappViewData.OverViewContent.ActState[ mappViewData.OverViewContent.RowCounter-1 ] = 5;
					}
					/* Setup Name umkopieren */
					brsstrcpy( (UDINT)&mappViewData.OverViewContent.CpuNames[ mappViewData.OverViewContent.RowCounter ], (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);
					/* OnlineState vorbelegen  */
					mappViewData.OverViewContent.OnlineState[ mappViewData.OverViewContent.RowCounter ] = 6;
					/* DO-Status vorbelegen  */
					mappViewData.OverViewContent.Do[ mappViewData.OverViewContent.RowCounter ] = 2;
					/* Zeilentyp merken */
					mappViewData.OverViewContent.RowType[ mappViewData.OverViewContent.RowCounter ] = Setup;
					mappViewData.OverViewContent.CpuIdx[ mappViewData.OverViewContent.RowCounter ] = i;
					mappViewData.OverViewContent.SetupIdx[ mappViewData.OverViewContent.RowCounter ] = j;
					/* bei PowerManagement Enable ausblenden */
					if( gMasterConfig.bEnablePowerManager == 1 )
					{
						mappViewData.OverViewContent.Enable[ mappViewData.OverViewContent.RowCounter ] = 2;
						mappViewData.OverViewContent.ActState[ mappViewData.OverViewContent.RowCounter ] = 5;
					}
					/* Zeilencounter erhoehen */
					mappViewData.OverViewContent.RowCounter++;
				}
			}
		}
	}
	/* Tabellenconfiguration zusammensetzen */
	UsintArray[0] = '"';
	UsintArray[1] = 0;

	brsstrcpy( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"{"); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)"specRows");
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.OverViewContent.TableConfig, (UDINT)": [ {");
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

	/* Tabellenkonfiguration für ConfigSeite umkopieren */
	brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.TableConfig, (UDINT)&mappViewData.OverViewContent.TableConfig); 
	
	
	/************************************************/	
	/* Daten fuer MappView aufbereiten - IO Content	*/
	/************************************************/
	/* Zaehler zuruecksetzen */
	mappViewData.IO_Content.DIO.RowCounter = 0;

	for( i=0; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++ )
	{
		/* es ist ein IO konfiguriert */
		if( gMasterConfig.IO[i].bEnable != 0 )
		{
			/* IO Name umkopieren */
			brsstrcpy( (UDINT)&mappViewData.IO_Content.DIO.Names[ mappViewData.IO_Content.DIO.RowCounter ], (UDINT)&gMasterConfig.IO[i].Name);
			/* IO-Type merken */
			if( brsstrlen((UDINT)&gMasterConfig.IO[i].CpuName) != 0 )
				brsstrcpy( (UDINT)&mappViewData.IO_Content.DIO.IOType[ mappViewData.IO_Content.DIO.RowCounter ], (UDINT)&gMasterConfig.IO[i].CpuName);
			else
				brsstrcpy( (UDINT)&mappViewData.IO_Content.DIO.IOType[ mappViewData.IO_Content.DIO.RowCounter ], (UDINT)"global");
			/* Grp Idx merken */
			mappViewData.IO_Content.DIO.GrpIdx[ mappViewData.IO_Content.DIO.RowCounter ] = gMasterConfig.IO[i].AliasIdxFromCpu;
			/* nï¿½chste Zeile */
			mappViewData.IO_Content.DIO.RowCounter++;
		}
	}
	
	/* Tabellenconfiguration zusammensetzen */
	UsintArray[0] = '"';
	UsintArray[1] = 0;

	brsstrcpy( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)"{"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)"specRows");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)": [ {");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)"from");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)":");
	brsitoa(mappViewData.IO_Content.DIO.RowCounter, (UDINT)&TmpString);
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&TmpString); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)", ");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)"to");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)":");
	brsitoa(MAX_IDX_TEST_IO, (UDINT)&TmpString);
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&TmpString); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)", ");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)"visible");
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.TableConfig, (UDINT)": false}] }");	
		
	/* Auswahlliste IO-Types zusammensetzen */
	UsintArray[0] = '"';
	UsintArray[1] = 0;
	
	brsstrcpy( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)"{"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)"value"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)":"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)"global"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)","); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)"text"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)":"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)"global"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[0], (UDINT)"}"); 
	
	/* Zaehler setzen */
	mappViewData.IO_Content.DIO.Manual.RowCounter = 1;
	mappViewData.IO_Content.Cpu.RowCounter = 0;
	 	
	for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
	{
		/* es ist eine CPU konfiguriert */
		if( brsstrlen((UDINT)&gMasterConfig.Cpu[i].CpuName) != 0)
		{
			brsstrcpy( (UDINT)&mappViewData.IO_Content.Cpu.Names[ mappViewData.IO_Content.Cpu.RowCounter ], (UDINT)&gMasterConfig.Cpu[i].CpuName);
			/* OnlineState vorbelegen  */
			mappViewData.IO_Content.Cpu.OnlineState[ mappViewData.IO_Content.Cpu.RowCounter ] = 0;
			/* naechste Zeile */
			mappViewData.IO_Content.Cpu.RowCounter++;


			brsstrcpy( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)"{"); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)"value"); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)":"); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&gMasterConfig.Cpu[i].CpuName); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)","); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)"text"); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)":"); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&gMasterConfig.Cpu[i].CpuName); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)&UsintArray); 
			brsstrcat( (UDINT)&mappViewData.IO_Content.DIO.Manual.IOTypeList[ mappViewData.IO_Content.DIO.Manual.RowCounter ], (UDINT)"}");

			/* naechste Zeile*/
			mappViewData.IO_Content.DIO.Manual.RowCounter++;
		}
	}
	/* Tabellenconfiguration zusammensetzen */
	UsintArray[0] = '"';
	UsintArray[1] = 0;

	brsstrcpy( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)"{"); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)"specRows");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)": [ {");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)"from");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)":");
	brsitoa(mappViewData.IO_Content.Cpu.RowCounter, (UDINT)&TmpString);
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&TmpString); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)", ");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)"to");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)":");
	brsitoa(MAX_IDX_TEST_CPU, (UDINT)&TmpString);
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&TmpString); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)", ");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)"visible");
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)&UsintArray); 
	brsstrcat( (UDINT)&mappViewData.IO_Content.Cpu.TableConfig, (UDINT)": false}] }");			
	
	
	/********************************************************/
	/* Daten fuer MappView aufbereiten - TestConfig Content	*/
	/********************************************************/
	if( gMasterConfig.ParallelRun.bEnable == 1 )
	{	
		// 	[{'value':'0','text':'Single TestRun'},{'value':'1','text':'Multi TestRun'},{'value':'2','text':'Endles TestRun'},{'value':'3','text':'Duration TestRun'}]
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"0");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"Single TestRun");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"}");
		
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"1");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"Multi TestRun");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"}");
		
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"2");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"Endless TestRun");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"}");
		
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)"0");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)"Duration TestRun");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[3], (UDINT)"}");	
	}
	else
	{
		// [{'value':'0','text':'One Cycle'},{'value':'1','text':'Multi Cycles'},{'value':'2','text':'Testduration'}]
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"0");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"One Cycle");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[0], (UDINT)"}");
		
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"1");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"Multi Cycles");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[1], (UDINT)"}");
		
		brsstrcpy( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"{"); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"value");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"2");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)",");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"text");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)":");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"Testduration");
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)&UsintArray); 
		brsstrcat( (UDINT)&mappViewData.TestConfig_Content.ModeText[2], (UDINT)"}");
	}
	
	/* Defaultwerte setzen */
	mappViewData.StatusBar.bAutoLogoutEnabled = gMasterConfig.Visu.Lock.bEnable;	
	
	
	/********************************************************/
	/* Passwort für TestUser setzen							*/
	/********************************************************/	
	ArUserSetPassword_0.Execute = 1;
	brsstrcpy( (UDINT)&ArUserSetPassword_0.UserName, (UDINT)"TestUser");
	brsstrcpy( (UDINT)&ArUserSetPassword_0.Password, (UDINT)&gMasterConfig.Visu.Lock.Password );
	{
		ArUserSetPassword(&ArUserSetPassword_0);
	}
	while( ArUserSetPassword_0.Busy == 1 );

	/* nur bei mappView Logger-Eintraege erstellen */
	if( gMasterConfig.Visu.UsedPlatform == PlatForm_mappView)
	{
		if( ArUserSetPassword_0.Error == 1)
		{
			brsstrcpy( (UDINT)&LogMsg, (UDINT)"ArUserSetPassword: Status=" );
			brsitoa(ArUserSetPassword_0.ErrorID, (UDINT)&TmpStr);
			brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);	
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0,(UDINT)"VisuControl", (UDINT)&LogMsg, 0);
		}
		else
		{
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0,(UDINT)"VisuControl", (UDINT)"ArUserSetPassword: change password successful", 0);
		}
	
	}
	
	/* Pointer vorbesetzen */
	pCpuDetailDialog = (Cpu_typ*)(gCpuDataAdr);
	pMasterConfigDetail = &gMasterConfig.Cpu[0];

	
		
}

void _CYCLIC VisuControlCyclic(void)
{
	
	/********************************************************/
	/* Pointer überprüfen 									*/
	/********************************************************/
	if( gCpuDataAdr == 0)
		return;

	/********************************************************/
	/* aktuelle Zeit ermitteln 								*/
	/********************************************************/
	DTStructureGetTime_0.enable = 1;
	DTStructureGetTime_0.pDTStructure = (UDINT)&ActDTStructure;
	DTStructureGetTime(&DTStructureGetTime_0);
	
	DTGetTime_0.enable = 1;
	DTGetTime(&DTGetTime_0);
	
	
	/********************************************************/
	/* Welche Visualisierung wird verwendet?				*/
 	/********************************************************/	
	if( gMasterConfig.Visu.UsedPlatform == PlatForm_mappView )
	{
		/****************************************************/
		/* mappView Datenaufbreitung						*/
	 	/****************************************************/
		mappViewDataHandling();
	}
	else
	{
		/****************************************************/
		/* Visual Components Datenaufbreitung				*/
	 	/****************************************************/
		VC_DataHandling();
	}

	/* alten Tag merken */
	OldDay = ActDTStructure.day;
}

void _EXIT VisuControlExit(void)
{
	/* TODO: Add code here */
}
