/********************************************************************
 * COPYRIGHT -- Bernecker + Rainer
 ********************************************************************
 * Programm: Testcase04
 * Datei: Testcase04.c
 * Autor: B&R
 * Erstellt: 09.02.2017
 ********************************************************************
 * Versionshistory:
 * ------------------------------------------------------------------
 * 1.00.0 	| kreilg		| erste Version
 * ------------------------------------------------------------------
 * 1.00.1	| friedlm		| Neuauflage des Tests
 * ------------------------------------------------------------------
 * 1.00.2	| danningerd	| Hinzufügen neuer Widgets
 *			|				|
 * 			|				|
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

enum{
	STEP_CHECK_INIT = 0,
	STEP_WAIT,
	STEP_OPEN_XML_LOG,
	STEP_PREPARE_LOGGING,
	
	STEP_PLK_HUB_ON,
	STEP_WAIT_PLK_HUB_ON,
	STEP_PLK_IOS_ON,
	STEP_WAIT_PLK_IOS_ON,
	
	STEP_CHECK_STRESS_LEVEL,
	STEP_SET_STRESS_LEVEL,
	STEP_WAIT_STRESS_LEVEL_SET,			// 10

	STEP_CHECK_CLIENT,
	STEP_CLIENT_ON,
	STEP_WAIT_CLIENT_ON,
	STEP_CHECK_CLIENT_CONNECTED,
	STEP_UDP_OPEN,

	STEP_CHECK_PAGE,
	STEP_SEND_X,
	STEP_RECEIVE_X_ACK,
	STEP_SEND_Y_CLICK,
	STEP_RECEIVE_CLICK_ACK,				// 20
	
	STEP_WAIT_BLACK,
	STEP_WAIT_WHITE,
	STEP_EVALUATE,
	STEP_WAIT_TIME,
	
	STEP_NEXT_PAGE_CYCLE,
	STEP_NEXT_PAGE,
	STEP_NEXT_CLIENT,
	STEP_NEXT_STRESS_LEVEL,
	
	STEP_CSV_INIT,
	STEP_CSV_FILE,						// 30
	STEP_CSV_ENTRY_WRITE,
	
	STEP_UDP_CLOSE,
	STEP_CLIENT_OFF,
	STEP_WAIT_CLIENT_OFF,	
	STEP_ALL_IOS_OFF,
	STEP_WAIT_ALL_IOS_OFF,
	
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
	brsstrcpy( (UDINT)&TestControl.Settings.Name, (UDINT)"T_PageChange" );					// MANUAL CONFIGURATION
	/* Test darf Parallel gestartet werden */
	TestControl.Settings.bParallelUsePossible = 0;									// MANUAL CONFIGURATION
	/* aktuellen Schritttext der Schrittkette übergeben */
	// TestControl.Status.pActStepText = (UDINT)&Step.Text;							// STEP-TEXT
	/********************************************************/

	// IP-Adresse der Arduinos einstellen
	brsstrcpy((UDINT)&arduinoIp, (UDINT)"172.19.30.22");										// MANUAL CONFIGURATION

	
	// Einstellung, wie oft auf eine Seite gewechselt werden soll,
	// bevor die Durchschnitts-Dauer berechnet wird [Empfohlen: Langer Test: mind. 10, kurzer Test: 3]
	
	PAGE_CYCLES = gmpvPerfTest.T_PageChangeNew.PAGE_CYCLES; // [MAX: 20]			// MANUAL CONFIGURATION


	// Einstellung, welche Stresslevel getestet werden sollen						// MANUAL CONFIGURATION
	stressLevel[0].level = gmpvPerfTest.T_PageChangeNew.stresslevel[0].level;
	stressLevel[0].testMe = gmpvPerfTest.T_PageChangeNew.stresslevel[0].testMe;
	stressLevel[1].level = gmpvPerfTest.T_PageChangeNew.stresslevel[1].level;
	stressLevel[1].testMe = gmpvPerfTest.T_PageChangeNew.stresslevel[1].testMe;
	stressLevel[2].level = gmpvPerfTest.T_PageChangeNew.stresslevel[2].level;
	stressLevel[2].testMe = gmpvPerfTest.T_PageChangeNew.stresslevel[2].testMe;
	
	
	// Welche mappView-Clients sollen getestet werden?
	for(i=0; i<(sizeof(stressLevel)/sizeof(stressLevel[0])); i++)
	{
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[0].name, (UDINT)"PPT30" ); 				// MANUAL CONFIGURATION
		stressLevel[i].mpvClient[0].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[0];
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[1].name, (UDINT)"PPC2100" ); 				// MANUAL CONFIGURATION
		stressLevel[i].mpvClient[1].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[1];
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[2].name, (UDINT)"PPT50" ); 				// MANUAL CONFIGURATION
		stressLevel[i].mpvClient[2].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[2];
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[3].name, (UDINT)"MP7150" ); 				// MANUAL CONFIGURATION
		stressLevel[i].mpvClient[3].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[3];
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[4].name, (UDINT)"MP7151" ); 				// MANUAL CONFIGURATION
		stressLevel[i].mpvClient[4].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[4];
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[5].name, (UDINT)"PPC2100win" ); 			// MANUAL CONFIGURATION
		stressLevel[i].mpvClient[5].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[5];
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[6].name, (UDINT)"PPC910win" ); 			// MANUAL CONFIGURATION //
		stressLevel[i].mpvClient[6].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[6];	
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[7].name, (UDINT)"PPC50" ); 				// MANUAL CONFIGURATION //C50-Panel
		stressLevel[i].mpvClient[7].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[7];	
		
		brsstrcpy( (UDINT)&stressLevel[i].mpvClient[8].name, (UDINT)"PPC80" ); 				// MANUAL CONFIGURATION //C80-Panel
		stressLevel[i].mpvClient[8].testMe = gmpvPerfTest.T_PageChangeNew.Client_testMe[8];	
	}
	
	
	// Versionsstände für den Test
	brsstrcpy( (UDINT)&testInfo.Project_TFS_Changeset , (UDINT)"300763" );					// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.Testcase_Version , (UDINT)"1.00.1" );							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.T30_Image_Version , (UDINT)"1.1.2" );							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.T50_Image_Version , (UDINT)"1.0.1" );							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.MP7150_Image_Version , (UDINT)"1.2.1" );						// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.MP7151_Image_Version , (UDINT)"BIOS 01.02" );					// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.PPC_Windows_Version , (UDINT)"Win Emb Std SP1" );				// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&testInfo.PPC_Chrome_Version , (UDINT)"61.0.3163.100" );				// MANUAL CONFIGURATION
	
	brsstrcpy( (UDINT)&testInfo.AS_Version, (UDINT)&gBuildInfo.GPI_AS_H_Version );
	brsstrcpy( (UDINT)&testInfo.AR_Version, (UDINT)&gBuildInfo.GPI_AS_Conf_ARVer );
	brsstrcpy( (UDINT)&testInfo.MappView_Version , (UDINT)&gBuildInfo.GPI_AS_Prj_mappView );
	

	// Ausschließen von StressLevel bei bestimmtem Server
	if( brsstrcmp( (UDINT)&gTestConfig.CpuName, (UDINT)"CP2_CP1382") == 0 )
	{
		// Schleife für StressLevel
		for(i=0; i<(sizeof(stressLevel)/sizeof(stressLevel[0])); i++)
		{
			if( stressLevel[i].level >= 21 )
			{
				stressLevel[i].testMe = 0;
			}
		}
	}
	
	
	// Ausschließen von anderen Clients bei ARwin-Servern und umgekehrt
	if( brsstrcmp( (UDINT)&gTestConfig.CpuName, (UDINT)"CP7_PPC2100win") == 0 )
	{
		// Schleife für StressLevel
		for(i=0; i<(sizeof(stressLevel)/sizeof(stressLevel[0])); i++)
		{
			// Schleife für Clients
			for(j=0; j<(sizeof(stressLevel[i].mpvClient)/sizeof(stressLevel[i].mpvClient[0])); j++)
			{
				if( brsstrcmp( (UDINT)&stressLevel[i].mpvClient[j].name, (UDINT)"PPC2100win") != 0 )
				{
					stressLevel[i].mpvClient[j].testMe = 0;
				}
			}
		}
	}
	
	else if( brsstrcmp( (UDINT)&gTestConfig.CpuName, (UDINT)"CP8_PPC910win") == 0 )
	{
		// Schleife für StressLevel
		for(i=0; i<(sizeof(stressLevel)/sizeof(stressLevel[0])); i++)
		{
			// Schleife für Clients
			for(j=0; j<(sizeof(stressLevel[i].mpvClient)/sizeof(stressLevel[i].mpvClient[0])); j++)
			{
				if( brsstrcmp( (UDINT)&stressLevel[i].mpvClient[j].name, (UDINT)"PPC910win") != 0 )
				{
					stressLevel[i].mpvClient[j].testMe = 0;
				}
			}
		}
	}
	
	else
	{
		// Schleife für StressLevel
		for(i=0; i<(sizeof(stressLevel)/sizeof(stressLevel[0])); i++)
		{
			// Schleife für Clients
			for(j=0; j<(sizeof(stressLevel[i].mpvClient)/sizeof(stressLevel[i].mpvClient[0])); j++)
			{
				if( (brsstrcmp( (UDINT)&stressLevel[i].mpvClient[j].name, (UDINT)"PPC2100win") == 0) || (brsstrcmp( (UDINT)&stressLevel[i].mpvClient[j].name, (UDINT)"PPC910win") == 0) )
				{
					stressLevel[i].mpvClient[j].testMe = 0;
				}
			}
		}
	}		
	
	
	// Schleife zum Einfügen der Seiten-Namen und -Klassen
	for(j=0; j<(sizeof(stressLevel)/sizeof(stressLevel[0])); j++)
	{
		for(i=0; i<(sizeof(stressLevel[j].mpvClient)/sizeof(stressLevel[j].mpvClient[0])); i++)
		{
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[0].name, (UDINT)"MainPage");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[1].name, (UDINT)"StressPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[1].class, (UDINT)"A");
					
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[2].name, (UDINT)"PdfSmallNativePage");		
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[2].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[3].name, (UDINT)"PdfSmallPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[3].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[4].name, (UDINT)"PdfBigPage");// !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[4].class, (UDINT)"C");//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[5].name, (UDINT)"ButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[5].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[6].name, (UDINT)"CheckboxPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[6].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[7].name, (UDINT)"DateTimeInputPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[7].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[8].name, (UDINT)"DateTimeOutputPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[8].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[9].name, (UDINT)"EllipsePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[9].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[10].name, (UDINT)"ImagePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[10].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[11].name, (UDINT)"ImageListPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[11].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[12].name, (UDINT)"LabelPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[12].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[13].name, (UDINT)"LanguageSelectorPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[13].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[14].name, (UDINT)"LinePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[14].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[15].name, (UDINT)"LoginPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[15].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[16].name, (UDINT)"LoginButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[16].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[17].name, (UDINT)"LoginInfoPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[17].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[18].name, (UDINT)"LogoutButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[18].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[19].name, (UDINT)"MeasurementSystemPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[19].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[20].name, (UDINT)"MomentaryPushButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[20].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[21].name, (UDINT)"NavigationPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[21].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[22].name, (UDINT)"NavigationBarPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[22].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[23].name, (UDINT)"NumericInputPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[23].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[24].name, (UDINT)"NumericOutputPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[24].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[25].name, (UDINT)"ProgressBarPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[25].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[26].name, (UDINT)"PushButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[26].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[27].name, (UDINT)"RectanglePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[27].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[28].name, (UDINT)"TextInputPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[28].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[29].name, (UDINT)"TextOutputPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[29].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[30].name, (UDINT)"ToggleButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[30].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[31].name, (UDINT)"BarChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[31].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[32].name, (UDINT)"BarChartItemPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[32].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[33].name, (UDINT)"BasicSliderPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[33].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[34].name, (UDINT)"ButtonBarPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[34].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[35].name, (UDINT)"DropDownBoxPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[35].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[36].name, (UDINT)"GroupBoxPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[36].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[37].name, (UDINT)"LinearGaugePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[37].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[38].name, (UDINT)"ListBoxPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[38].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[39].name, (UDINT)"PasswordPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[39].class, (UDINT)"A");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[40].name, (UDINT)"RadialGaugePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[40].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[41].name, (UDINT)"RadioButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[41].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[42].name, (UDINT)"RadioButtonGroupPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[42].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[43].name, (UDINT)"TabControlPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[43].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[44].name, (UDINT)"TabItemPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[44].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[45].name, (UDINT)"TablePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[45].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[46].name, (UDINT)"TableItemPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[46].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[47].name, (UDINT)"ToggleSwitchPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[47].class, (UDINT)"B");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[48].name, (UDINT)"FavoriteWatchPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[48].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[49].name, (UDINT)"FlyOutPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[49].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[50].name, (UDINT)"LineChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[50].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[51].name, (UDINT)"OnlineChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[51].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[52].name, (UDINT)"TimelinePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[52].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[53].name, (UDINT)"VideoPlayerPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[53].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[54].name, (UDINT)"WebViewerPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[54].class, (UDINT)"C");
	
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[55].name, (UDINT)"PerfNumOutPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[55].class, (UDINT)"A");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[56].name, (UDINT)"AlarmListPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[56].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[57].name, (UDINT)"FlexBoxPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[57].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[58].name, (UDINT)"LadderEditorPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[58].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[59].name, (UDINT)"PaperPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[59].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[60].name, (UDINT)"PieChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[60].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[61].name, (UDINT)"ProfileGeneratorPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[61].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[62].name, (UDINT)"RadialSliderPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[62].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[63].name, (UDINT)"SequencerPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[63].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[64].name, (UDINT)"TableItemImageListPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[64].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[65].name, (UDINT)"VncViewerPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[65].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[66].name, (UDINT)"AlarmHistoryPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[66].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[67].name, (UDINT)"AuditListPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[67].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[68].name, (UDINT)"TextPickerPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[68].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[69].name, (UDINT)"RadialButtonBarPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[69].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[70].name, (UDINT)"BarChartThresholdPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[70].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[71].name, (UDINT)"StackedBarChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[71].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[72].name, (UDINT)"ContentControlPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[72].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[73].name, (UDINT)"ContentCarouselPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[73].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[74].name, (UDINT)"HoverButtonPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[74].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[75].name, (UDINT)"MotionPadPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[75].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[76].name, (UDINT)"XYJoystickPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[76].class, (UDINT)"C");	
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[77].name, (UDINT)"DonutChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[77].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[78].name, (UDINT)"RangeSliderPage"); 
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[78].class, (UDINT)"B");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[79].name, (UDINT)"TextPadPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[79].class, (UDINT)"C"); 
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[80].name, (UDINT)"GridLinePage"); 
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[80].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[81].name, (UDINT)"AlarmLinePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[81].class, (UDINT)"B"); 
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[82].name, (UDINT)"InfoBannerPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[82].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[83].name, (UDINT)"MainPage2");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[84].name, (UDINT)"SkylinePage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[84].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[85].name, (UDINT)"XYChartPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[85].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[86].name, (UDINT)"JoystickPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[86].class, (UDINT)"C");
			
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[87].name, (UDINT)"UserListPage");
			brsstrcpy((UDINT)&stressLevel[j].mpvClient[i].page[87].class, (UDINT)"C");
		}
	}


	// Schleife zum Einschalten aller Seiten-Tests für eingeschaltene Clients
	for(k=0; k<(sizeof(stressLevel)/sizeof(stressLevel[0])); k++)
	{
		for(i=0; i<(sizeof(stressLevel[k].mpvClient)/sizeof(stressLevel[k].mpvClient[0])); i++)
		{
			// Schleife für Seiten
			for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
			{
				// Seite existiert und ist nicht MainPage?
				if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"") != 0 )
					stressLevel[k].mpvClient[i].page[j].testMe = 1;
			}
		}
	}
	
	
	// Ausschließen von B- & C-Widgets bei PPT30
	for(k=0; k<(sizeof(stressLevel)/sizeof(stressLevel[0])); k++)
	{
		for(i=0; i<(sizeof(stressLevel[k].mpvClient)/sizeof(stressLevel[k].mpvClient[0])); i++)
		{
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPT30") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					// B- oder C-Widget?
					if( (brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].class, (UDINT)"B") == 0) || (brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].class, (UDINT)"C") == 0) )
					{
						stressLevel[k].mpvClient[i].page[j].testMe = 0;
					}
				}
			}
		}
	}


	// Ausschließen von C-Widgets bei PPT50, PPC50 und MP7150
	for(k=0; k<(sizeof(stressLevel)/sizeof(stressLevel[0])); k++)
	{
		for(i=0; i<(sizeof(stressLevel[k].mpvClient)/sizeof(stressLevel[k].mpvClient[0])); i++)
		{
			if( (brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPT50") == 0) || (brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"MP7150") == 0 ) || (brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPC50") == 0 ) )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					// C-Widget?
					if( (brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].class, (UDINT)"C") == 0) )
					{
						stressLevel[k].mpvClient[i].page[j].testMe = 0;
					}
				}
			}
			else if(brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"MP7151") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					// C-Widget?
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						stressLevel[k].mpvClient[i].page[j].testMe = 0;
					}
				}
			}
		}
	}

	
	// Ausschließen von gewissen Seiten bei allen Clients
	for(k=0; k<(sizeof(stressLevel)/sizeof(stressLevel[0])); k++)
	{
		for(i=0; i<(sizeof(stressLevel[k].mpvClient)/sizeof(stressLevel[k].mpvClient[0])); i++)
		{
			// Schleife für Seiten
			for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
			{
				if(( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 ) || ( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 ) || ( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 ) || ( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 ))
				{
					stressLevel[k].mpvClient[i].page[j].testMe = 0;
				}
				
				//				if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 ) // Weil bei mappView 5.1 das zurück gehen nicht funktioniert
				//				{
				//					stressLevel[k].mpvClient[i].page[j].testMe = 0;
				//				}
			}
		}
	}
	

	// Schleife zum Einfügen der Button-Koordinaten
	for(k=0; k<(sizeof(stressLevel)/sizeof(stressLevel[0])); k++)
	{
		for(i=0; i<(sizeof(stressLevel[k].mpvClient)/sizeof(stressLevel[k].mpvClient[0])); i++)
		{
			// PPT30
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPT30") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"490");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"530");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"490");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"530");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"200");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"490");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"530");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"310");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"490");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"530");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"460");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"490");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"530");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"590");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					
						
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"330");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"370");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"850");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"410");
					}
						
						//Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"90");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"130");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"70");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
				}			
			}

			// PPC2100
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPC2100") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"415");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"575");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"740");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"905");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1140");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
				}			
			}

			// PPT50
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPT50") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
				}			
			}

			// MP7150(MP-Linux)
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"MP7150") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"550");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"600");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"650");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"700");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"550");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"600");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"650");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"240");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"700");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"550");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"600");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"650");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"400");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"700");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"550");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"600");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"650");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"560");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"700");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"550");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"600");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"650");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"720");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"700");
					}
					
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"880");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"350");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"400");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"450");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1040");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"500");
					}
						
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"200");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"250");
					}
				}			
			}
			
			// MP7151(MP-Win)
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"MP7151") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"110");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"410");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"570");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"555");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"605");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"655");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"730");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"705");
					}
					
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"110");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"900");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"110");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"305");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"355");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"405");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"455");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1070");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"505");
					}
						
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"110");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"155");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"205");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"80");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"255");
					}
				}			
			}

			// PPC2100-ARwin
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPC2100win") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"620");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"670");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"720");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"620");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"670");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"720");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"620");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"670");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"720");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"620");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"670");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"580");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"720");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"570");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"620");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"670");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"750");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"720");
					}
					
					
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"920");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"310");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"360");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"415");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"465");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1090");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
						
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"105");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"160");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"90");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"260");
					}
				}			
			}

			// PPC910-ARwin
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPC910win") == 0 )//!PPC2200
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"800");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"870");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"940");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"1010");//1020
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"800");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"870");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"940");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"360");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"1010");//1020
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"800");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"870");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"940");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"600");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"1010");//1020
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"800");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"870");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"940");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"830");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"1010");//1020
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"800");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"870");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"940");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1060");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"1010");//1020
					}
					
						// Spalte 6	(NEU)
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1300");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"440");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"515");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"590");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"660");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"1540");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"730");
					}
						
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"150");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"225");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"375");
					}
				}		
			}
			
			// PPC2200
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPC2200") == 0 )//!PPC2200
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"242");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"266");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"314");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"338");//1020
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"242");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"266");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"314");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"120");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"338");//1020
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"242");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"266");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"314");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"195");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"338");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"242");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"266");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"314");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"270");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"338");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"242");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"266");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"290");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"314");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"345");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"338");//1020
					}
					
						// Spalte 6	(NEU)
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"420");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"242");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"146");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"170");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"194");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"495");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"218");
					}
					
					//Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"50");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"74");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"98");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"45");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"122");
					}
				}		
			}
			
			// PPC50
			if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].name, (UDINT)"PPC50") == 0 )
			{
				// Schleife für Seiten
				for(j=0; j<(sizeof(stressLevel[k].mpvClient[i].page)/sizeof(stressLevel[k].mpvClient[i].page[0])); j++)
				{
					if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"10");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"10");
					}
					
						// Spalte 1
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StressPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallNativePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfSmallPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PdfBigPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"CheckboxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DateTimeOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"EllipsePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImagePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LabelPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LanguageSelectorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LoginInfoPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LogoutButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MeasurementSystemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MomentaryPushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NavigationBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"NumericOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProgressBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PushButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"85");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 3
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RectanglePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextInputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextOutputPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BasicSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DropDownBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GroupBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LinearGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ListBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PasswordPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"145");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 4
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialGaugePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadioButtonGroupPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TabItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TablePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ToggleSwitchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FavoriteWatchPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlyOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"OnlineChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TimelinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"250");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 5
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VideoPlayerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"WebViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PerfNumOutPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"FlexBoxPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"LadderEditorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PaperPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"PieChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ProfileGeneratorPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"240");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SequencerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"270");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TableItemImageListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"300");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"VncViewerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"340");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"335");
					}
					
						// Spalte 6
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmHistoryPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AuditListPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPickerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RadialButtonBarPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"BarChartThresholdPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"StackedBarChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentControlPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"ContentCarouselPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"HoverButtonPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"450");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					
					
						//Spalte 7	
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MotionPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYJoystickPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"DonutChartPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"RangeSliderPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"TextPadPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"100");
					}
					
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"GridLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"125");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"AlarmLinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"145");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"InfoBannerPage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"165");
					}
						
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"MainPage2") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"550");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"210");
					}
					
						// Spalte 1, Seite 2
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"SkylinePage") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"40");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"XYChart") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"55");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"Joystick") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"70");
					}
					else if( brsstrcmp( (UDINT)&stressLevel[k].mpvClient[i].page[j].name, (UDINT)"UserList") == 0 )
					{
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[0], (UDINT)"30");
						brsstrcpy((UDINT)&stressLevel[k].mpvClient[i].page[j].buttonCoords[1], (UDINT)"85");
					}
				}			
			}
		}
	}
	
	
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
	/* Initialisierung für Retain-Variablen, darf nur im Init aufgerufen werden */
	/****************************************************************************/
	for(i=0; i<(sizeof(gRetainVar.VarName)/sizeof(gRetainVar.VarName[0])); i++)
	{
		if(brsstrlen((UDINT)&gRetainVar.VarName[i]) == 0) 
			break;
	
		if( i >= ((sizeof(gRetainVar.VarName)/sizeof(gRetainVar.VarName[0])) - 1) ) 
			ERRxfatal(10101, i, "GPI-Framework-RetainVar: Out of gRetainVar.VarName");
	}
	brsstrcpy( (UDINT)&gRetainVar.VarName[i], (UDINT)"PageChange:TestControl.Status.ActCntRepeat");   	// MANUAL CONFIGURATION -> Taskname:
	i++;
	brsstrcpy( (UDINT)&gRetainVar.VarName[i], (UDINT)"PageChange:stressLevelindex");   					// MANUAL CONFIGURATION -> Taskname:
}

/********************************************************************************/
/* Zyklischer Teil																*/
/********************************************************************************/
void _CYCLIC Program_Cyclic( void )
{
	// Aktuelle Zeit abfragen
	DTGetTime_0.enable = 1;
	DTGetTime(&DTGetTime_0);

	//	// UDP-Port öffnen, falls noch keiner geöffnet ist
	//	if( udpIdent == 0 )
	//	{
	//		UdpOpen_0.pIfAddr = 0;
	//		UdpOpen_0.port = UDP_PORT;			
	//		UdpOpen_0.enable = 1;
	//		UdpOpen(&UdpOpen_0);
	//		
	//		if( UdpOpen_0.status == ERR_OK )
	//		{
	//			udpIdent = UdpOpen_0.ident;
	//		}
	//	}

	systemTime1000 = systemTime / 1000;

	
	// Schritt-Text erstellen
	brsstrcpy( (UDINT)&Step.Text, (UDINT)"StressLevel ");
	brsitoa( (stressLevelindex+1), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)"/");
	brsitoa( (STRESS_LEVELS_MAX+1), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
		
	brsstrcat( (UDINT)&Step.Text, (UDINT)", Client ");
	brsitoa( (clientIndex+1), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)"/");
	brsitoa( (CLIENTS_MAX+1), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	
	brsstrcat( (UDINT)&Step.Text, (UDINT)", Page ");
	brsitoa( (pageIndex+1), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)"/");
	brsitoa( (PAGES_MAX+1), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	
	brsstrcat( (UDINT)&Step.Text, (UDINT)", PageCycle ");
	brsitoa( pageCycle, (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)"/");
	brsitoa( (PAGE_CYCLES), (UDINT)&itoaString2);
	brsstrcat( (UDINT)&Step.Text, (UDINT)&itoaString2);
	
	brsstrcat( (UDINT)&Step.Text, (UDINT)", Step ");
	brsstrcat( (UDINT)&Step.Text, (UDINT)&stepText);
		
	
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
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CHECK_INIT"); 		
		
			/****************************************/
			/* hat die Registrierung funktioniert?	*/
			/****************************************/
			if( ( (GPI_SeqRegTestCase_0.Status != 0 ) && (GPI_SeqRegTestCase_0.Status != warnGPI_TEST_SEQ_TEST_REPLACED ) ) || 
				( (GPI_SeqRegTestCase_0.Status == warnGPI_TEST_SEQ_TEST_REPLACED) && (gTestConfig.TestCase.bOverWriteExisting == 0) ) )
			{
				/* Fehlerflag setzen */
				TestControl.Status.bError = 1;
				
				errorNumber = GPI_SeqRegTestCase_0.Status;
				/* nächster Schritt */
				errorStepNo = STEP_TEST_COMPLETE_LOGFILE;
				retryStepNo = STEP_CHECK_INIT;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;			
			}
			else
			{
				/* nächster Schritt */
				Step.No = STEP_WAIT;			
			}
			break;
					
		/****************************************/
		/* auf Kommando warten		  			*/
		/****************************************/
		case STEP_WAIT:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT"); 			
			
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
				/* Nur Startkommando zurücksetzen */
				TestControl.Cmd.bStart = 0;
				/* nächster Schritt */
				Step.No = STEP_OPEN_XML_LOG;
			}
				/* Test zurücksetzen */
			else if( TestControl.Cmd.bReset == 1)
			{
				/* Merker zurücksetzen */
				TestControl.Status.ActCntRepeat = 0;
				bTestReboot = 0;
				/* Kommando zurücksetzen */
				TestControl.Cmd.bReset = 0;	
			}
			break;
			
		/****************************************/
		/* XML-Log File öffnen					*/
		/****************************************/
		case STEP_OPEN_XML_LOG:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_OPEN_XML_LOG"); 
			
			Status = TestLogOpenFile( (UDINT)&gLogFileName, (UDINT)&gTestConfig.FileDeviceName, 0, gLogIdent);
			
			/* Status auswerten */
			if( (Status == 0) || 									// keine Fehler
				(Status == ERR_LOG_FILE_ALREADY_OPEN) || 			// File ist bereits offen
				(Status == ERR_LOG_CLOSE_MARK_NOT_FOUND) )			// interner Fehler -> trotzdem weitermachen
			{
				/* nächster Schritt */
				Step.No = STEP_PREPARE_LOGGING;
			}
			else if( Status != 65535 )
			{
				errorNumber = Status;
				errorStepNo = STEP_TEST_COMPLETE_LOGFILE;
				retryStepNo = STEP_OPEN_XML_LOG;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;			
			}				
			break;
				
		/****************************************/
		/* Loggging vorbereiten					*/
		/****************************************/
		case STEP_PREPARE_LOGGING:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_PREPARE_LOGGING"); 

			/* Test soll gestoppt werden */
			if( TestControl.Cmd.bStop == 1)
			{
				/* Kommando zurücksetzen */
				TestControl.Cmd.bStop = 0;
				/* Logeintrag erstellen */
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)"Test stopped by user", DTGetTime_0.DT1, TASK_CLASS_4);
				/* nächster Schritt */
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
				else
				{
					if( stressLevelindex == 0 )
					{
						/* Testcase starten */
						TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&TestControl.Settings.Name, DTGetTime_0.DT1, TASK_CLASS_4);
					}
				}
								
				/* nächster Schritt */
				Step.No = STEP_PLK_HUB_ON;
			}
			break;

			
		/****************************************/
		// PLK-Hub einschalten
		/****************************************/
		case STEP_PLK_HUB_ON:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_PLK_HUB_ON"); 
			
			// Start-Meldung mit Versionen erstellen
			if( stressLevelindex == 0 )
			{
				brsstrcpy( (UDINT)&Description, (UDINT)"Test mit folgenden Versionsständen gestartet:");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"AS-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.AS_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"AR-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.AR_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"MappView-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.MappView_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"Projekt-TFS-Changeset: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.Project_TFS_Changeset );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"Testcase-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.Testcase_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"T30-Image-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.T30_Image_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"T50-Image-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.T50_Image_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"MP7150-Image-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.MP7150_Image_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"MP7151-Image-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.MP7151_Image_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"PPC-Windows-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.PPC_Windows_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				brsstrcpy( (UDINT)&Description, (UDINT)"PPC-Chrome-Version: " );
				brsstrcat( (UDINT)&Description, (UDINT)&testInfo.PPC_Chrome_Version );
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
			}

			gCmdToMaster.Data.CmdData[0] = 28;
			gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_ON;			
			gCmdToMaster.bSend = 1;
			
			startTime = systemTime1000;
			Step.No = STEP_WAIT_PLK_HUB_ON;

			break;
			
			
		/****************************************/
		// Warten, dass PLK-Hub eingeschalten ist
		/****************************************/
		case STEP_WAIT_PLK_HUB_ON:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_PLK_HUB_ON"); 

			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 )
			{
				TON_0.IN = 0;
				errorCounter = 0;
				Step.No = STEP_PLK_IOS_ON;
			}
			
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = gCmdToMaster.Status.bFinished;
				errorStepNo = STEP_ALL_IOS_OFF;
				retryStepNo = STEP_PLK_HUB_ON;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;
			}
			
			TON(&TON_0);
			break;

			
		/****************************************/
		// PLK-IOs einschalten
		/****************************************/
		case STEP_PLK_IOS_ON:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_PLK_IOS_ON"); 
			
			gCmdToMaster.Data.CmdData[0] = 29;
			gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_ON;			
			gCmdToMaster.bSend = 1;
			
			startTime = systemTime1000;
			Step.No = STEP_WAIT_PLK_IOS_ON;
			
			break;
			
			
		/****************************************/
		// Warten, dass PLK-IOs eingeschalten sind
		/****************************************/
		case STEP_WAIT_PLK_IOS_ON:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_PLK_IOS_ON"); 

			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 && plkIosOk == 1 )
			{
				TON_0.IN = 0;
				errorCounter = 0;
				Step.No = STEP_SET_STRESS_LEVEL;
			}
			
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				if( gCmdToMaster.Status.bFinished != 1 ) 
					errorNumber = 1;
				else if( plkIosOk != 1 )
					errorNumber = 2;
				errorStepNo = STEP_ALL_IOS_OFF;
				retryStepNo = STEP_PLK_IOS_ON;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;
			}
			
			TON(&TON_0);
			break;

			
		/****************************************/
		/* CPU-Auslastung setzen				*/
		/****************************************/
		case STEP_SET_STRESS_LEVEL:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_SET_STRESS_LEVEL"); 
		
			if( stressLevel[stressLevelindex].testMe == 1 )
			{
				gCPULoad.set_load = stressLevel[stressLevelindex].level;
				gCPULoad.start = 1;
				
				Step.No = STEP_WAIT_STRESS_LEVEL_SET;
			}
			
			else
			{
				Step.No = STEP_NEXT_STRESS_LEVEL;
			}
			
			break;

			
		/****************************************/
		/* Warten bis CPU-Auslastung auf gewünschten Wert gebracht wurde */
		/****************************************/
		case STEP_WAIT_STRESS_LEVEL_SET:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_STRESS_LEVEL_SET");
		
			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( gCPULoad.run == 1 ) 
			{
				TON_0.IN = 0;
				errorCounter = 0;
				Step.No = STEP_CLIENT_ON;
			}
			
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				gCPULoad.start = 0;
				
				errorNumber = gCPULoad.set_load;
				errorStepNo = STEP_NEXT_STRESS_LEVEL;
				retryStepNo = STEP_SET_STRESS_LEVEL;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;

			}
			TON(&TON_0);
			break;
									
			
		/****************************************/
		// Client einschalten
		/****************************************/
		case STEP_CLIENT_ON:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CLIENT_ON"); 

			if( stressLevel[stressLevelindex].mpvClient[clientIndex].testMe == 1 )
			{
				gCmdToMaster.Data.CmdData[0] = clientIndex;
				gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_ON;			// richtigen Client einschalten			
				gCmdToMaster.bSend = 1;
		
				startTime = systemTime1000;
				Step.No = STEP_WAIT_CLIENT_ON;
			}
			
			else
			{
				Step.No = STEP_NEXT_CLIENT;
			}
			
			break;
			
			
		/****************************************/
		// Warten, bis Client eingeschalten ist
		/****************************************/
		case STEP_WAIT_CLIENT_ON:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_CLIENT_ON"); 
			
			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 && mpvClient[clientIndex].sensor <= 30000 )
			{
				TON_0.IN = 0;
				startTime = systemTime1000;
				Step.No = STEP_CHECK_CLIENT_CONNECTED;
			}
			
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = mpvClient[clientIndex].sensor;
				errorStepNo = STEP_NEXT_CLIENT;
				retryStepNo = STEP_CLIENT_ON;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text);
				Step.No = STEP_ERROR;
			}
			TON(&TON_0);
			break;

			
		/****************************************/
		// Prüfen, ob Client verbunden ist
		/****************************************/
		case STEP_CHECK_CLIENT_CONNECTED:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CHECK_CLIENT_CONNECTED"); 
			
			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( checkCounter == 0 )
			{
				visibleRec = 1;
				checkCounter++;
			}

			else if( checkCounter >= 10 )
			{
				TON_0.IN = 0;
				visibleRec = 0;
				checkCounter = 0;
				errorCounter = 0;
				startTime = systemTime1000;
				Step.No = STEP_UDP_OPEN;
			}

			else if( visibleRec == 1 && stressLevel[stressLevelindex].mpvClient[clientIndex].sensor >= 34500 )
			{
				visibleRec = 0;
			}

			else if( visibleRec == 0 && stressLevel[stressLevelindex].mpvClient[clientIndex].sensor <= 30000 )
			{
				visibleRec = 1;
				checkCounter++;
			}

			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = stressLevel[stressLevelindex].mpvClient[clientIndex].sensor;
				errorStepNo = STEP_CLIENT_OFF;
				retryStepNo = STEP_CLIENT_ON;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text);
				Step.No = STEP_ERROR;
			}
			TON(&TON_0);
			break;


		/****************************************/
		// UDP-Kanal zu Arduino öffnen
		/****************************************/
		case STEP_UDP_OPEN:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_UDP_OPEN"); 

			UdpOpen_0.pIfAddr = 0;
			UdpOpen_0.port = UDP_PORT;			
			UdpOpen_0.enable = 1;
			UdpOpen(&UdpOpen_0);
			
			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( UdpOpen_0.status == ERR_OK )
			{
				TON_0.IN = 0;
				udpIdent = UdpOpen_0.ident;
				Step.No = STEP_CHECK_PAGE;
			}
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = UdpOpen_0.status;
				errorStepNo = STEP_CLIENT_OFF;
				retryStepNo = STEP_CLIENT_ON;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;			
			}
			TON(&TON_0);
			break;
			
						
		/****************************************/
		/* Aktuelle Seite überprüfen, ob sie getestet werden soll */
		/****************************************/
		case STEP_CHECK_PAGE:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CHECK_PAGE");
			
			if( stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].testMe == 1 )
			{
				goToMain = 1;
				Step.No = STEP_SEND_X;
			}
			
			else
			{
				Step.No = STEP_NEXT_PAGE;
			}
							
			break;		
			
			
		/****************************************/
		/* X-Koordinaten der Seite per UDP an Arduino schicken	*/
		/****************************************/
		case STEP_SEND_X:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_SEND_X");

			if( goToMain == 1 )
			{
				UdpSend_0.pData = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[0].buttonCoords[0];
				UdpSend_0.datalen = sizeof(stressLevel[stressLevelindex].mpvClient[clientIndex].page[0].buttonCoords[0]);			
			}
			else if( goToMain == 2 )
			{
				UdpSend_0.pData = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[83].buttonCoords[0];
				UdpSend_0.datalen = sizeof(stressLevel[stressLevelindex].mpvClient[clientIndex].page[83].buttonCoords[0]);			
			}
			else
			{
				UdpSend_0.pData = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].buttonCoords[0];
				UdpSend_0.datalen = sizeof(stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].buttonCoords[0]);
			}	
						
			UdpSend_0.ident = udpIdent;
			UdpSend_0.pHost = (UDINT)&arduinoIp;
			UdpSend_0.port = UDP_PORT;
			UdpSend_0.enable = 1;
			UdpSend(&UdpSend_0);

			if( UdpSend_0.status == ERR_OK )
			{
				startTime = systemTime1000;
				Step.No = STEP_RECEIVE_X_ACK;
			}
			else if( UdpSend_0.status != ERR_FUB_BUSY )
			{
				errorNumber = UdpSend_0.status;
				errorStepNo = STEP_UDP_CLOSE;
				retryStepNo = STEP_SEND_X;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;	
			}
			
			break;

			
		/****************************************/
		/* X-Koordinaten Bestätigung des Arduino abwarten	*/
		/****************************************/
		case STEP_RECEIVE_X_ACK:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_RECEIVE_X_ACK");
						
			UdpRecv_0.ident = udpIdent;
			UdpRecv_0.pData = (UDINT)&udpString;
			UdpRecv_0.datamax = sizeof(udpString);
			UdpRecv_0.enable = 1;
			UdpRecv(&UdpRecv_0);
		
			TON_0.IN = 1;
			TON_0.PT = 30000;
			
			if( UdpRecv_0.status == ERR_OK )
			{
				if( brsstrcmp((UDINT)&udpString, (UDINT)"receive") == 0 )
				{
					TON_0.IN = 0;
					Step.No = STEP_SEND_Y_CLICK;
				}
			}
			else if( (UdpRecv_0.status != ERR_FUB_BUSY && UdpRecv_0.status != udpERR_NO_DATA) || TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = UdpRecv_0.status;
				errorStepNo = STEP_UDP_CLOSE;
				retryStepNo = STEP_SEND_X;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;					
			}
			TON(&TON_0);
			brsstrcpy( (UDINT)&udpString, (UDINT)"");
			break;

			
		/****************************************/
		/* Y-Koordinaten der Seite per UDP an Arduino schicken und klicken	*/
		/****************************************/
		case STEP_SEND_Y_CLICK:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_SEND_Y_CLICK");
			
			if( goToMain == 1 )
			{
				UdpSend_0.pData = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[0].buttonCoords[1];
				UdpSend_0.datalen = sizeof(stressLevel[stressLevelindex].mpvClient[clientIndex].page[0].buttonCoords[1]);			
			}
			else if( goToMain == 2 )
			{
				UdpSend_0.pData = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[83].buttonCoords[1];
				UdpSend_0.datalen = sizeof(stressLevel[stressLevelindex].mpvClient[clientIndex].page[83].buttonCoords[1]);			
			}
			else
			{
				UdpSend_0.pData = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].buttonCoords[1];
				UdpSend_0.datalen = sizeof(stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].buttonCoords[1]);
			}	

			UdpSend_0.ident = udpIdent;
			UdpSend_0.pHost = (UDINT)&arduinoIp;
			UdpSend_0.port = UDP_PORT;
			UdpSend_0.enable = 1;
			UdpSend(&UdpSend_0);

			if( UdpSend_0.status == ERR_OK )
			{
				startTime = systemTime1000;
				Step.No = STEP_RECEIVE_CLICK_ACK;
			}
			else if( UdpSend_0.status != ERR_FUB_BUSY )
			{
				errorNumber = UdpSend_0.status;
				errorStepNo = STEP_UDP_CLOSE;
				retryStepNo = STEP_SEND_Y_CLICK;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;	
			}
			
			break;

			
		/****************************************/
		/*Klick Bestätigung des Arduino abwarten	*/
		/****************************************/
		case STEP_RECEIVE_CLICK_ACK:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_RECEIVE_CLICK_ACK");
									
			UdpRecv_0.ident = udpIdent;
			UdpRecv_0.pData = (UDINT)&udpString;
			UdpRecv_0.datamax = sizeof(udpString);
			UdpRecv_0.enable = 1;
			UdpRecv(&UdpRecv_0);
		
			TON_0.IN = 1;
			TON_0.PT = 30000;
			
			if( UdpRecv_0.status == ERR_OK )
			{
				if( brsstrcmp((UDINT)&udpString, (UDINT)"clicked") == 0 )
				{
					TON_0.IN = 0;
					startTime = systemTime1000;
					Step.No = STEP_WAIT_BLACK;
				}
			}
			else if( (UdpRecv_0.status != ERR_FUB_BUSY && UdpRecv_0.status != udpERR_NO_DATA) || TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = UdpRecv_0.status;
				errorStepNo = STEP_UDP_CLOSE;
				retryStepNo = STEP_SEND_Y_CLICK;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;	
			}
			TON(&TON_0);
			brsstrcpy( (UDINT)&udpString, (UDINT)"");			
			break;

			
		/****************************************/
		/* Warten, dass Rechteck sichtbar wird	*/
		/****************************************/
		case STEP_WAIT_BLACK:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_BLACK");

			visibleRec = 1;	// Rechteck sichtbar schalten

			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( stressLevel[stressLevelindex].mpvClient[clientIndex].sensor >= 34500 )	// Rechteck wird sichtbar
			{
				TON_0.IN = 0;
				Step.No = STEP_WAIT_WHITE;
			}			

			else if( TON_0.Q == 1 )	// Zeitlimit überschritten
			{
				TON_0.IN = 0;
				visibleRec = 0;	// Rechteck unsichtbar schalten
			
				failedPages++;
				
				errorNumber = stressLevel[stressLevelindex].mpvClient[clientIndex].sensor;
				if( goToMain == 1 )
					errorStepNo = STEP_UDP_CLOSE;
				else
					errorStepNo = STEP_NEXT_PAGE;					
				goToMain = 1;
				retryStepNo = STEP_SEND_X;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;										
			}
			
			else if( (systemTime1000 < 0) && (startTime > 0) )
			{
				TON_0.IN = 0;
				goToMain = 1;
				Step.No = STEP_SEND_X;
			}										
			TON(&TON_0);
			break;
			

		/****************************************/
		/* Warten, dass Rechteck unsichtbar wird	*/
		/****************************************/
		case STEP_WAIT_WHITE:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_WHITE");

			visibleRec = 0;	// Rechteck unsichtbar schalten

			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( (goToMain == 0) && ( (brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"PdfSmallNativePage") == 0) || (brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"PdfSmallPage") == 0) || (brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"PdfBigPage") == 0) ) )
			{
				TON_0.IN = 0;
				Step.No = STEP_EVALUATE;
			}

			else if( stressLevel[stressLevelindex].mpvClient[clientIndex].sensor <= 30000 )	// Rechteck wird sichtbar
			{
				TON_0.IN = 0;
				if( (( goToMain == 1 ) && ( pageIndex < 83 )) || ( goToMain == 2 ))
				{
					goToMain = 0;
					Step.No = STEP_SEND_X;
				}
				else if(( goToMain == 1 ) && ( pageIndex >= 83 ))
				{
					goToMain = 2;
					Step.No = STEP_SEND_X;
				}
				else
					Step.No = STEP_EVALUATE;
			}			

			else if( TON_0.Q == 1 )	// Zeitlimit überschritten
			{
				TON_0.IN = 0;
				errorNumber = stressLevel[stressLevelindex].mpvClient[clientIndex].sensor;
				if( goToMain == 1 )
					errorStepNo = STEP_UDP_CLOSE;
				else
					errorStepNo = STEP_NEXT_PAGE;					
				goToMain = 1;
				retryStepNo = STEP_SEND_X;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;										
			}

			else if( (systemTime1000 < 0) && (startTime > 0) )
			{
				TON_0.IN = 0;
				goToMain = 1;
				Step.No = STEP_SEND_X;
			}										
			TON(&TON_0);			
			break;

			
		/****************************************/
		/* Messergebnis in Struktur speichern und auf Plausibilität prüfen	*/
		/****************************************/
		case STEP_EVALUATE:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_EVALUATE");
			
			stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[pageCycle] = (systemTime1000 - startTime);
			
			if( stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[pageCycle] <= 0 || stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[pageCycle] >= 200000 )
			{
				errorNumber = stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[pageCycle];
				stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[pageCycle] = 0;
				errorStepNo = STEP_NEXT_PAGE;
				retryStepNo = STEP_SEND_X;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;					
			}
			
			else
			{
				errorCounter = 0;
				
				if( ( (brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"PdfSmallNativePage") == 0) || (brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"PdfSmallPage") == 0) || (brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"PdfBigPage") == 0) ) )
				{
					retryStepNo = STEP_NEXT_PAGE_CYCLE;
					Step.No = STEP_WAIT_TIME;
					startTime = systemTime1000;
				}
				else
					Step.No = STEP_NEXT_PAGE_CYCLE;
			}
			
			break;		

			
		/****************************************/
		/* 30 Sekunden Zeit warten	*/
		/****************************************/
		case STEP_WAIT_TIME:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_TIME");
			
			TON_0.IN = 1;
			TON_0.PT = 30000;
			
			if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				Step.No = retryStepNo;
			}
			else if( (systemTime1000 < 0) && (startTime > 0) )
				startTime = systemTime1000;
			
			TON(&TON_0);
			break;
			
			
		/****************************************/
		/* PageCycle erhöhen					*/
		/****************************************/
		case STEP_NEXT_PAGE_CYCLE:					
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_NEXT_PAGE_CYCLE");

			pageCycle++;
			
			if( pageCycle > PAGE_CYCLES )
			{
				// Mittelwert-Berechnung
				for( i=1; i <= PAGE_CYCLES; i++ )
				{
					stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.averageValue = stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.averageValue + stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[i];
				}
				stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.averageValue = stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.averageValue / PAGE_CYCLES;
				
				pageCycle = 0;
				
				if( CSVisOpen == 0 )
				{
					Step.No = STEP_CSV_INIT;
				}
				else
				{
					Step.No = STEP_CSV_ENTRY_WRITE;
				}
			}
			
			else
			{
				goToMain = 1;
				Step.No = STEP_SEND_X;
			}
			break;
				
			
		/****************************************/
		// Page Index erhöhen
		/****************************************/
		case STEP_NEXT_PAGE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_NEXT_PAGE"); 
			
			pageIndex++;
			
			if( pageIndex > PAGES_MAX )
			{
				pageIndex = 0;
				Step.No = STEP_UDP_CLOSE;
			}
			
			else if( (failedPages/3) > 3 )
			{
				errorNumber = failedPages;
				errorStepNo = STEP_UDP_CLOSE;
				retryStepNo = STEP_UDP_CLOSE;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 				
				Step.No = STEP_ERROR;					
			}
			
			else
			{
				Step.No = STEP_CHECK_PAGE;
			}
			
			break;									
			

		/****************************************/
		// Client Index erhöhen
		/****************************************/
		case STEP_NEXT_CLIENT:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_NEXT_CLIENT"); 
			
			clientIndex++;
			pageCycle = 0;
			pageIndex = 0;
			
			if( clientIndex > CLIENTS_MAX )
			{
				clientIndex = 0;
				Step.No = STEP_NEXT_STRESS_LEVEL;
			}
			
			else
			{
				Step.No = STEP_CLIENT_ON;
			}
			
			break;					
						

		/****************************************/
		// StressLevel erhöhen
		/****************************************/
		case STEP_NEXT_STRESS_LEVEL:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_NEXT_STRESS_LEVEL"); 
			
			stressLevelindex ++;
			
			if( stressLevelindex > STRESS_LEVELS_MAX )
			{
				Step.No = STEP_ALL_IOS_OFF;
			}
			else
			{
				if( gmpvPerfTest.T_PageChangeNew.ServerIsClient == 1 )
				{
					gCmdToMaster.Data.Cmd = POWERFAIL_CPU;
					gCmdToMaster.Data.CmdData[0] = 0;
					gCmdToMaster.Data.CmdData[1] = 0;
					gCmdToMaster.bSend = 1;
					Step.No = STEP_TEST_WAIT_REBOOT;
				}
				else
				{
					Step.No = STEP_SET_STRESS_LEVEL;
				}
			}
			break;

			
		/****************************************/
		/* CSV-Generierung initialisieren		*/
		/****************************************/
		case STEP_CSV_INIT:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CSV_INIT"); 

			CSV_Init.bEnable = 1;
			CSV_Init.BufferSize = 1000;
			GPI_ValueLogInit(&CSV_Init);							// Aufruf
								
			if(CSV_Init.Status == 0) 
				Step.No = STEP_CSV_FILE;

			else if(CSV_Init.Status != 65535) 
			{
				errorStepNo = STEP_ALL_IOS_OFF;
				retryStepNo = STEP_CSV_INIT;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;				
			}
		
			break;

		
		/****************************************/
		/* CSV-File erstellen					*/
		/****************************************/
		case STEP_CSV_FILE:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CSV_FILE"); 

			brsstrcpy( (UDINT)&Description, (UDINT)&gTestConfig.CpuName);
			brsstrcat( (UDINT)&Description, (UDINT)"_Seitenumschaltzeiten.csv" );
			
			brsstrcpy( (UDINT)&csvDir, (UDINT)&gTestConfig.LogDir );
			brsstrcat( (UDINT)&csvDir, (UDINT)"/" );
			brsstrcat( (UDINT)&csvDir, (UDINT)&Description );
			
			// File-Tools
			CSV_File.bEnable = 1;
			CSV_File.pFileName = (UDINT)&csvDir;
			CSV_File.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			CSV_File.bOverWriteExistingFile = 0;
			CSV_File.FileFormat =  CSV_FORMAT;
			CSV_File.pHeader = 0;
			CSV_File.Ident = CSV_Init.Ident;
			GPI_ValueLogFile(&CSV_File);							// Aufruf
			
			if((CSV_File.Status == 0) || (CSV_File.Status == 20705))
			{
				Step.No = STEP_CSV_ENTRY_WRITE;
				CSVisOpen = 1;
			}
			else if(CSV_File.Status != 65535) 
			{
				errorStepNo = STEP_ALL_IOS_OFF;
				retryStepNo = STEP_CSV_INIT;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;				
			}
							
			break;
		
		/****************************************/
		/* CSV-File Eintrag schreiben			*/
		/****************************************/
		case STEP_CSV_ENTRY_WRITE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CSV_ENTRY_WRITE");
			
			CSV_Entry.bEnable = 1;
			CSV_Entry.pData = (UDINT)&CSV_Vallog_Data;
			CSV_Entry.pDataSize = sizeof(CSV_Vallog_Data);
			CSV_Entry.Ident = CSV_Init.Ident;

			if( brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name, (UDINT)"" ) != 0 && brsstrcmp( (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].name, (UDINT)"" ) != 0 )
			{		
				CSV_Vallog_Data[0].bEnable = 1;	// StressLevel
				CSV_Vallog_Data[0].DataTyp = DATATYP_DINT;
				CSV_Vallog_Data[0].DintValue = stressLevel[stressLevelindex].level;
				CSV_Vallog_Data[1].bEnable = 1;	// mpvClient
				CSV_Vallog_Data[1].DataTyp = DATATYP_STRING;
				CSV_Vallog_Data[1].pString = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].name;
				CSV_Vallog_Data[2].bEnable = 1;	// Page
				CSV_Vallog_Data[2].DataTyp = DATATYP_STRING;
				CSV_Vallog_Data[2].pString = (UDINT)&stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].name;
				CSV_Vallog_Data[3].bEnable = 1;	// Durchschnittswert
				CSV_Vallog_Data[3].DataTyp = DATATYP_DINT;
				CSV_Vallog_Data[3].DintValue = stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.averageValue;
				CSV_Vallog_Data[4].bEnable = 1;	// Erstmessung
				CSV_Vallog_Data[4].DataTyp = DATATYP_DINT;
				CSV_Vallog_Data[4].DintValue = stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[0];
			
				brsstrcpy( (UDINT)&measureString, (UDINT)"");
							
				for(i=1;i<=PAGE_CYCLES;i++)
				{
					brsitoa(stressLevel[stressLevelindex].mpvClient[clientIndex].page[pageIndex].result.measureValue[i], (UDINT)&valString);
					brsstrcat((UDINT)&measureString, (UDINT)&valString);
					brsstrcat((UDINT)&measureString, (UDINT)", (UDINT)");
				}
	
				CSV_Vallog_Data[5].bEnable = 1;	// Einzelmesswerte
				CSV_Vallog_Data[5].DataTyp = DATATYP_STRING;
				CSV_Vallog_Data[5].pString = (UDINT)&measureString;
	
	
				GPI_ValueLogEntry(&CSV_Entry);							// Aufruf
			}

			if(CSV_Entry.Status == 0) 
			{
				Step.No = STEP_NEXT_PAGE;
			}	

			else if(CSV_Entry.Status != 65535) 
			{
				errorStepNo = STEP_ALL_IOS_OFF;
				retryStepNo = STEP_CSV_INIT;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;				
			}									
			break;	
						
			
		/****************************************/
		// Alle IOs ausschalten
		/****************************************/
		case STEP_ALL_IOS_OFF:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_ALL_IOS_OFF"); 
			
			gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_ALL_OFF;			
			gCmdToMaster.bSend = 1;
			
			startTime = systemTime1000;
			Step.No = STEP_WAIT_ALL_IOS_OFF;
			
			break;

			
		/****************************************/
		// Warten, dass alle IOs ausgeschalten sind
		/****************************************/
		case STEP_WAIT_ALL_IOS_OFF:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_ALL_IOS_OFF"); 

			// UDP-Port schließen
			UdpClose_0.ident = udpIdent;
			UdpClose_0.enable = 1;
			UdpClose(&UdpClose_0);

			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 )
			{
				TON_0.IN = 0;
				errorCounter = 0;
				Step.No = STEP_TEST_COMPLETE_LOGFILE;
			}
			
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				brsstrcpy( (UDINT)&Description, (UDINT)"Fehler beim Ausschalten aller IOs");
				TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);

				TestControl.Status.bError = 1;
				Step.No = STEP_TEST_COMPLETE_LOGFILE;
			}
			TON(&TON_0);
			break;
						
																														
		/***************************************************/
		/* Auf Reboot warten 							   */
		/***************************************************/	
		case STEP_TEST_WAIT_REBOOT:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_TEST_WAIT_REBOOT"); 		
						
			
			break;
			
		/***************************************************/
		/* Testdurchlauf ist beendet, Logeintrag erstellen */
		/***************************************************/	
		case STEP_TEST_COMPLETE_LOGFILE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_TEST_COMPLETE_LOGFILE"); 
			
			/* Zusammenfassung ins XML-Logfile eintragen */
			if( (TestControl.CmdData.bEndless == 0) && (TestControl.CmdData.CntRepeat <= TestControl.Status.ActCntRepeat) )
			{
			
				brsstrcpy( (UDINT)&Description, (UDINT)"Count testrun: ");
				brsitoa( TestControl.Status.ActCntRepeat, (UDINT)&TmpValue);
				brsstrcat( (UDINT)&Description, (UDINT)&TmpValue);
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			
				brsstrcpy( (UDINT)&Description, (UDINT)"Test finished ");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
			}
			
			if( IsTestcaseOpen(gLogIdent) == 1 )
			{
				/* Testcase abschließen */				
				TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);
			}			
			/* Status setzen */
			TestControl.Status.bRunning = 0;
			TestControl.Status.bFinished = 1;
			/* Schrittkette wieder auf Start stellen */
			Step.No = STEP_WAIT;
			break;			

			
		/****************************************/
		// Client ausschalten
		/****************************************/
		case STEP_UDP_CLOSE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_UDP_CLOSE"); 			

			// UDP-Port schließen
			UdpClose_0.ident = udpIdent;
			UdpClose_0.enable = 1;
			UdpClose(&UdpClose_0);
			
			if( UdpClose_0.status == ERR_OK )
			{
				if( gmpvPerfTest.T_PageChangeNew.ServerIsClient == 1 )
				{
					Step.No = STEP_NEXT_CLIENT;
				}
				else
				{
					Step.No = STEP_CLIENT_OFF;
				}
			}
			
			break;
						
			
		/****************************************/
		// Client ausschalten
		/****************************************/
		case STEP_CLIENT_OFF:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_CLIENT_OFF"); 			
									
			gCmdToMaster.Data.CmdData[0] = clientIndex;
			gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_OFF;	// richtigen Client ausschalten			
			gCmdToMaster.bSend = 1;
			
			startTime = systemTime1000;
			Step.No = STEP_WAIT_CLIENT_OFF;
			
			break;

									
		/****************************************/
		// Warten, bis Client ausgeschalten ist
		/****************************************/
		case STEP_WAIT_CLIENT_OFF:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_WAIT_CLIENT_OFF"); 
			
			TON_0.IN = 1;
			TON_0.PT = 180000;
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 && stressLevel[stressLevelindex].mpvClient[clientIndex].sensor >= 34500 )
			{
				TON_0.IN = 0;
				Step.No = STEP_NEXT_CLIENT;
			}
			
			else if( TON_0.Q == 1 )
			{
				TON_0.IN = 0;
				errorNumber = stressLevel[stressLevelindex].mpvClient[clientIndex].sensor;
				errorStepNo = STEP_NEXT_CLIENT;
				retryStepNo = STEP_CLIENT_OFF;
				lastStepNo = Step.No;
				brsstrcpy( (UDINT)&lastStepText,(UDINT)&Step.Text); 
				Step.No = STEP_ERROR;
			}
			TON(&TON_0);	
			break;			
			
				
		/**********************************************************************/
		/* FEHLERBEHANDLUNG													  */
		/**********************************************************************/
		case STEP_ERROR:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&stepText, (UDINT)"STEP_ERROR");
			
			errorCounter ++;
			
			if( errorCounter >= 3 )
			{
				errorCounter = 0;

				brsstrcpy( (UDINT)&Description, (UDINT)&Step.Text );
				brsstrcat( (UDINT)&Description, (UDINT)": Fehler ");
				brsitoa( errorNumber, (UDINT)&itoaString);
				brsstrcat( (UDINT)&Description, (UDINT)&itoaString);
				
				TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);

				TestControl.Status.bError = 1;
				Step.No = errorStepNo;
			}
			
			else
			{
				Step.No = retryStepNo;
			}					



			//			/* Status setzen */
			//			TestControl.Status.bRunning = 0;
			//			TestControl.Status.bError = 1;
			//			TestControl.Status.bFinished = 1;
			
			break;				

	}		
}

void _EXIT TestControlExit(void)
{
	UdpClose_0.ident = udpIdent;
	UdpClose_0.enable = 1;
	UdpClose(&UdpClose_0);
}
