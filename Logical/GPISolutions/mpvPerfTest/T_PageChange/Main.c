
// Testprogramm Version 1.0.0 !
// Erste offizielle Version.
// Bei Änderungen -> Version erhöhen!


#include <bur/plctypes.h>
#include "string.h"

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_CHECK_INIT = 0,
	STEP_WAIT,
	STEP_OPEN_XML_LOG,
	STEP_PREPARE_LOGGING,	
	STEP_INIT_TEST,
	STEP_CHECK_CLIENT,
	STEP_WAIT_CLIENT_ON,
	STEP_SET_STRESS_LEVEL,
	STEP_WAIT_LOAD_SET,
	STEP_CHECK_PAGE,	
	
	STEP_NAVIGATE,	// = 10
	STEP_CLICK,


	STEP_WAIT_PAGE_CHANGED_WHITE,
	STEP_WAIT_PAGE_CHANGED_BLACK,
	STEP_CHECK_BLACK_TIME,
	STEP_EVALUATE,
	STEP_CSV_INIT,
	STEP_CSV_FILE,
	STEP_CSV_ENTRY,
	STEP_CSV_ENTRY_WRITE,
	STEP_WAIT_IO_OFF,
	STEP_WAIT_BC_ON,
	
	STEP_WAIT_TIME,
	STEP_TEST_COMPLETE_LOGFILE,				
	STEP_ERROR = 250,

};

void _INIT ProgramInit(void)
{
	/********************************************************/
	/* Testeinstellungen									*/
	/********************************************************/
	/* Name des Tests */
	strcpy( (char*)&TestControl.Settings.Name, "T_PageChange" );			// MANUAL CONFIGURATION
	/* Test darf Parallel gestartet werden */
	TestControl.Settings.bParallelUsePossible = 0;						// MANUAL CONFIGURATION
	/* aktuellen Schritttext der Schrittkette übergeben */
	TestControl.Status.pActStepText = (UDINT)&Step.Text;						
	/********************************************************/

	// Einstellung, wieviele Testzyklen pro Client durchlaufen werden sollen 
	// (CPU-Auslaustung variiert 10 - 40 - 70 %) [Empfohlen: ganzes Mehrfaches von 3]
	TEST_CYCLES = 3; // [MAX: 10]													// MANUAL CONFIGURATION	
	HELP_TEST = TEST_CYCLES - 1;
	
	// Einstellung, wie oft auf eine Seite gewechselt werden soll, 
	// bevor die Durchschnitts-Dauer berechnet wird [Empfohlen: Langer Test: mind. 10, kurzer Test: 3]
	PAGE_CYCLES = 3; // [MAX: 20]													// MANUAL CONFIGURATION

	// Welche mappView Clients sollen getestet werden? 
	gMpvPerfTest.T_PageChange.mpVclient[0].testMe = 0;	// PPT30 256 MB RAM			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].testMe = 0;	// PPC2100					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].testMe = 0;	// PPT50					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].testMe = 0;	// MP_Linux					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].testMe = 0;	// MP_Win					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].testMe = 1;	// PPC2100_Win				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].testMe = 0;	// PPC910_Win				MANUAL CONFIGURATION


	
	// Welche Clients sollen mit welchen Seiten auf diesem Server getestet werden?
	// Komfort-Funktionen im Anschluss
	// Client: T30
	gMpvPerfTest.T_PageChange.mpVclient[0].page[1].testMe = 1;		// mappView Seite StressPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[3].testMe = 1;		// mappView Seite PdfPageSmall					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[4].testMe = 1;		// mappView Seite PdfPageBig					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[5].testMe = 1;		// mappView Seite A ButtonPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[6].testMe = 1;		// mappView Seite A CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[7].testMe = 1;		// mappView Seite A DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[8].testMe = 1;		// mappView Seite A DateTimeOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[9].testMe = 1;		// mappView Seite A EllipsePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[10].testMe = 1;		// mappView Seite A ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[11].testMe = 1;		// mappView Seite A ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[12].testMe = 1;		// mappView Seite A LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[13].testMe = 1;		// mappView Seite A LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[0].page[14].testMe = 1;		// mappView Seite A LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[15].testMe = 1;		// mappView Seite A LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[16].testMe = 1;		// mappView Seite A LoginButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[17].testMe = 1;		// mappView Seite A LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[18].testMe = 1;		// mappView Seite A LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[19].testMe = 1;		// mappView Seite A MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[20].testMe = 1;		// mappView Seite A MomentaryPushButtonPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[21].testMe = 1;		// mappView Seite A NavigationPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[22].testMe = 1;		// mappView Seite A NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[23].testMe = 1;		// mappView Seite A NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[24].testMe = 1;		// mappView Seite A NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[25].testMe = 0;		// mappView Seite B ProgressBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[26].testMe = 1;		// mappView Seite A PushButtonPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[0].page[27].testMe = 1;		// mappView Seite A RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[28].testMe = 1;		// mappView Seite A TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[29].testMe = 1;		// mappView Seite A TextOutputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[30].testMe = 1;		// mappView Seite A ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[31].testMe = 0;		// mappView Seite C BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[32].testMe = 0;		// mappView Seite C BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[33].testMe = 0;		// mappView Seite B BasicSliderPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[34].testMe = 0;		// mappView Seite B ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[35].testMe = 0;		// mappView Seite B DropDownBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[36].testMe = 0;		// mappView Seite B GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[37].testMe = 0;		// mappView Seite B LinearGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[38].testMe = 0;		// mappView Seite B ListBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[39].testMe = 1;		// mappView Seite A PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[0].page[40].testMe = 0;		// mappView Seite B RadialGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[41].testMe = 0;		// mappView Seite B RadioButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[42].testMe = 0;		// mappView Seite B RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[43].testMe = 0;		// mappView Seite C TabControlPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[44].testMe = 0;		// mappView Seite C TabItemPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[45].testMe = 0;		// mappView Seite C TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[46].testMe = 0;		// mappView Seite C TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[47].testMe = 0;		// mappView Seite B ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[48].testMe = 0;		// mappView Seite C FavoriteWatchPage			MANUAL CONFIGURATION	
	gMpvPerfTest.T_PageChange.mpVclient[0].page[49].testMe = 0;		// mappView Seite C FlyOutPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[50].testMe = 0;		// mappView Seite C LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[51].testMe = 0;		// mappView Seite C OnlineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[52].testMe = 0;		// mappView Seite C TimelinePage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[0].page[53].testMe = 0;		// mappView Seite C VideoPlayerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[54].testMe = 0;		// mappView Seite C WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[55].testMe = 1;		// mappView Seite Performance Output			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[56].testMe = 0;		// mappView Seite B AlarmlistPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[57].testMe = 0;		// mappView Seite B FlexBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[58].testMe = 0;		// mappView Seite C LadderEditor				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[59].testMe = 0;		// mappView Seite C Paper						MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[60].testMe = 0;		// mappView Seite B Pie Chart					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[61].testMe = 0;		// mappView Seite C ProfileGenerator			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[62].testMe = 0;		// mappView Seite B RadialSlider				MANUAL CONFIGURATION	
	gMpvPerfTest.T_PageChange.mpVclient[0].page[63].testMe = 0;		// mappView Seite C Sequencer					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[64].testMe = 0;		// mappView Seite B TableItemImageList			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[0].page[65].testMe = 0;		// mappView Seite C VNC Viewer					MANUAL CONFIGURATION

	
	
	// Client: PPC2100
	gMpvPerfTest.T_PageChange.mpVclient[1].page[1].testMe = 1;		// mappView Seite StressPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[3].testMe = 1;		// mappView Seite PdfPageSmall				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[4].testMe = 1;		// mappView Seite PdfPageBig				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[5].testMe = 1;		// mappView Seite ButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[6].testMe = 1;		// mappView Seite CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[7].testMe = 1;		// mappView Seite DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[8].testMe = 1;		// mappView Seite DateTimeOutputPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[9].testMe = 1;		// mappView Seite EllipsePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[10].testMe = 1;		// mappView Seite ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[11].testMe = 1;		// mappView Seite ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[12].testMe = 1;		// mappView Seite LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[13].testMe = 1;		// mappView Seite LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[1].page[14].testMe = 1;		// mappView Seite LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[15].testMe = 1;		// mappView Seite LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[16].testMe = 1;		// mappView Seite LoginButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[17].testMe = 1;		// mappView Seite LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[18].testMe = 1;		// mappView Seite LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[19].testMe = 1;		// mappView Seite MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[20].testMe = 1;		// mappView Seite MomentaryPushButtonPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[21].testMe = 1;		// mappView Seite NavigationPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[22].testMe = 1;		// mappView Seite NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[23].testMe = 1;		// mappView Seite NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[24].testMe = 1;		// mappView Seite NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[25].testMe = 1;		// mappView Seite ProgressBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[26].testMe = 1;		// mappView Seite PushButtonPage			MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[1].page[27].testMe = 1;		// mappView Seite RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[28].testMe = 1;		// mappView Seite TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[29].testMe = 1;		// mappView Seite TextOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[30].testMe = 1;		// mappView Seite ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[31].testMe = 1;		// mappView Seite BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[32].testMe = 1;		// mappView Seite BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[33].testMe = 1;		// mappView Seite BasicSliderPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[34].testMe = 1;		// mappView Seite ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[35].testMe = 1;		// mappView Seite DropDownBoxPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[36].testMe = 1;		// mappView Seite GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[37].testMe = 1;		// mappView Seite LinearGaugePage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[38].testMe = 1;		// mappView Seite ListBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[39].testMe = 1;		// mappView Seite PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[1].page[40].testMe = 1;		// mappView Seite RadialGaugePage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[41].testMe = 1;		// mappView Seite RadioButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[42].testMe = 1;		// mappView Seite RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[43].testMe = 1;		// mappView Seite TabControlPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[44].testMe = 1;		// mappView Seite TabItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[45].testMe = 1;		// mappView Seite TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[46].testMe = 1;		// mappView Seite TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[47].testMe = 1;		// mappView Seite ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[48].testMe = 1;		// mappView Seite FavoriteWatchPage			MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[1].page[49].testMe = 0;		// mappView Seite FavoriteWatchItemOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[50].testMe = 0;		// mappView Seite FavoriteWatchItemInOutPageMANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[51].testMe = 1;		// mappView Seite FlyOutPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[52].testMe = 1;		// mappView Seite LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[53].testMe = 1;		// mappView Seite OnlineChartPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[54].testMe = 1;		// mappView Seite TimelinePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[55].testMe = 1;		// mappView Seite VideoPlayerPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[56].testMe = 1;		// mappView Seite WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[1].page[57].testMe = 1;		// mappView Seite Performance Output		MANUAL CONFIGURATION

	
	
	// Client: T50
	gMpvPerfTest.T_PageChange.mpVclient[2].page[1].testMe = 1;		// mappView Seite StressPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[3].testMe = 1;		// mappView Seite PdfPageSmall					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[4].testMe = 1;		// mappView Seite PdfPageBig					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[5].testMe = 1;		// mappView Seite A ButtonPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[6].testMe = 1;		// mappView Seite A CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[7].testMe = 1;		// mappView Seite A DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[8].testMe = 1;		// mappView Seite A DateTimeOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[9].testMe = 1;		// mappView Seite A EllipsePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[10].testMe = 1;		// mappView Seite A ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[11].testMe = 1;		// mappView Seite A ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[12].testMe = 1;		// mappView Seite A LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[13].testMe = 1;		// mappView Seite A LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[2].page[14].testMe = 1;		// mappView Seite A LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[15].testMe = 1;		// mappView Seite A LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[16].testMe = 1;		// mappView Seite A LoginButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[17].testMe = 1;		// mappView Seite A LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[18].testMe = 1;		// mappView Seite A LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[19].testMe = 1;		// mappView Seite A MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[20].testMe = 1;		// mappView Seite A MomentaryPushButtonPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[21].testMe = 1;		// mappView Seite A NavigationPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[22].testMe = 1;		// mappView Seite A NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[23].testMe = 1;		// mappView Seite A NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[24].testMe = 1;		// mappView Seite A NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[25].testMe = 1;		// mappView Seite B ProgressBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[26].testMe = 1;		// mappView Seite A PushButtonPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[2].page[27].testMe = 1;		// mappView Seite A RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[28].testMe = 1;		// mappView Seite A TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[29].testMe = 1;		// mappView Seite A TextOutputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[30].testMe = 1;		// mappView Seite A ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[31].testMe = 1;		// mappView Seite C BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[32].testMe = 1;		// mappView Seite C BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[33].testMe = 1;		// mappView Seite B BasicSliderPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[34].testMe = 1;		// mappView Seite B ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[35].testMe = 1;		// mappView Seite B DropDownBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[36].testMe = 1;		// mappView Seite B GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[37].testMe = 1;		// mappView Seite B LinearGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[38].testMe = 1;		// mappView Seite B ListBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[39].testMe = 1;		// mappView Seite A PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[2].page[40].testMe = 1;		// mappView Seite B RadialGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[41].testMe = 1;		// mappView Seite B RadioButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[42].testMe = 1;		// mappView Seite B RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[43].testMe = 1;		// mappView Seite C TabControlPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[44].testMe = 1;		// mappView Seite C TabItemPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[45].testMe = 1;		// mappView Seite C TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[46].testMe = 1;		// mappView Seite C TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[47].testMe = 1;		// mappView Seite B ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[48].testMe = 1;		// mappView Seite C FavoriteWatchPage			MANUAL CONFIGURATION	
	gMpvPerfTest.T_PageChange.mpVclient[2].page[49].testMe = 1;		// mappView Seite C FlyOutPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[50].testMe = 1;		// mappView Seite C LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[51].testMe = 1;		// mappView Seite C OnlineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[52].testMe = 1;		// mappView Seite C TimelinePage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[2].page[53].testMe = 1;		// mappView Seite C VideoPlayerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[54].testMe = 1;		// mappView Seite C WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[55].testMe = 1;		// mappView Seite Performance Output			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[56].testMe = 1;		// mappView Seite B AlarmlistPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[57].testMe = 1;		// mappView Seite B FlexBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[58].testMe = 1;		// mappView Seite C LadderEditor				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[59].testMe = 1;		// mappView Seite C Paper						MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[60].testMe = 1;		// mappView Seite B Pie Chart					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[61].testMe = 1;		// mappView Seite C ProfileGenerator			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[62].testMe = 1;		// mappView Seite B RadialSlider				MANUAL CONFIGURATION	
	gMpvPerfTest.T_PageChange.mpVclient[2].page[63].testMe = 1;		// mappView Seite C Sequencer					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[64].testMe = 1;		// mappView Seite B TableItemImageList			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[2].page[65].testMe = 1;		// mappView Seite C VNC Viewer					MANUAL CONFIGURATION

	
	
	// Client: MP_Linux
	gMpvPerfTest.T_PageChange.mpVclient[3].page[1].testMe = 1;		// mappView Seite StressPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[3].testMe = 1;		// mappView Seite PdfPageSmall					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[4].testMe = 1;		// mappView Seite PdfPageBig					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[5].testMe = 1;		// mappView Seite A ButtonPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[6].testMe = 1;		// mappView Seite A CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[7].testMe = 1;		// mappView Seite A DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[8].testMe = 1;		// mappView Seite A DateTimeOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[9].testMe = 1;		// mappView Seite A EllipsePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[10].testMe = 1;		// mappView Seite A ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[11].testMe = 1;		// mappView Seite A ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[12].testMe = 1;		// mappView Seite A LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[13].testMe = 1;		// mappView Seite A LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[3].page[14].testMe = 1;		// mappView Seite A LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[15].testMe = 1;		// mappView Seite A LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[16].testMe = 1;		// mappView Seite A LoginButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[17].testMe = 1;		// mappView Seite A LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[18].testMe = 1;		// mappView Seite A LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[19].testMe = 1;		// mappView Seite A MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[20].testMe = 1;		// mappView Seite A MomentaryPushButtonPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[21].testMe = 1;		// mappView Seite A NavigationPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[22].testMe = 1;		// mappView Seite A NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[23].testMe = 1;		// mappView Seite A NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[24].testMe = 1;		// mappView Seite A NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[25].testMe = 1;		// mappView Seite B ProgressBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[26].testMe = 1;		// mappView Seite A PushButtonPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[3].page[27].testMe = 1;		// mappView Seite A RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[28].testMe = 1;		// mappView Seite A TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[29].testMe = 1;		// mappView Seite A TextOutputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[30].testMe = 1;		// mappView Seite A ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[31].testMe = 0;		// mappView Seite C BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[32].testMe = 0;		// mappView Seite C BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[33].testMe = 1;		// mappView Seite B BasicSliderPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[34].testMe = 1;		// mappView Seite B ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[35].testMe = 1;		// mappView Seite B DropDownBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[36].testMe = 1;		// mappView Seite B GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[37].testMe = 1;		// mappView Seite B LinearGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[38].testMe = 1;		// mappView Seite B ListBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[39].testMe = 1;		// mappView Seite A PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[3].page[40].testMe = 1;		// mappView Seite B RadialGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[41].testMe = 1;		// mappView Seite B RadioButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[42].testMe = 1;		// mappView Seite B RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[43].testMe = 0;		// mappView Seite C TabControlPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[44].testMe = 0;		// mappView Seite C TabItemPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[45].testMe = 0;		// mappView Seite C TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[46].testMe = 0;		// mappView Seite C TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[47].testMe = 1;		// mappView Seite B ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[48].testMe = 0;		// mappView Seite C FavoriteWatchPage			MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[3].page[49].testMe = 0;		// mappView Seite C FavoriteWatchItemOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[50].testMe = 0;		// mappView Seite C FavoriteWatchItemInOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[51].testMe = 0;		// mappView Seite C FlyOutPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[52].testMe = 0;		// mappView Seite C LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[53].testMe = 0;		// mappView Seite C OnlineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[54].testMe = 0;		// mappView Seite C TimelinePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[55].testMe = 0;		// mappView Seite C VideoPlayerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[56].testMe = 0;		// mappView Seite C WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[3].page[57].testMe = 1;		// mappView Seite Performance Output			MANUAL CONFIGURATION
	
	
	// Client: MP_Win 
	gMpvPerfTest.T_PageChange.mpVclient[4].page[1].testMe = 1;		// mappView Seite StressPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[3].testMe = 1;		// mappView Seite PdfPageSmall					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[4].testMe = 1;		// mappView Seite PdfPageBig					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[5].testMe = 1;		// mappView Seite A ButtonPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[6].testMe = 1;		// mappView Seite A CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[7].testMe = 1;		// mappView Seite A DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[8].testMe = 1;		// mappView Seite A DateTimeOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[9].testMe = 1;		// mappView Seite A EllipsePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[10].testMe = 1;		// mappView Seite A ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[11].testMe = 1;		// mappView Seite A ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[12].testMe = 1;		// mappView Seite A LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[13].testMe = 1;		// mappView Seite A LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[4].page[14].testMe = 1;		// mappView Seite A LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[15].testMe = 1;		// mappView Seite A LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[16].testMe = 1;		// mappView Seite A LoginButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[17].testMe = 1;		// mappView Seite A LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[18].testMe = 1;		// mappView Seite A LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[19].testMe = 1;		// mappView Seite A MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[20].testMe = 1;		// mappView Seite A MomentaryPushButtonPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[21].testMe = 1;		// mappView Seite A NavigationPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[22].testMe = 1;		// mappView Seite A NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[23].testMe = 1;		// mappView Seite A NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[24].testMe = 1;		// mappView Seite A NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[25].testMe = 1;		// mappView Seite B ProgressBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[26].testMe = 1;		// mappView Seite A PushButtonPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[4].page[27].testMe = 1;		// mappView Seite A RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[28].testMe = 1;		// mappView Seite A TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[29].testMe = 1;		// mappView Seite A TextOutputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[30].testMe = 1;		// mappView Seite A ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[31].testMe = 1;		// mappView Seite C BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[32].testMe = 1;		// mappView Seite C BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[33].testMe = 1;		// mappView Seite B BasicSliderPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[34].testMe = 1;		// mappView Seite B ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[35].testMe = 1;		// mappView Seite B DropDownBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[36].testMe = 1;		// mappView Seite B GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[37].testMe = 1;		// mappView Seite B LinearGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[38].testMe = 1;		// mappView Seite B ListBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[39].testMe = 1;		// mappView Seite A PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[4].page[40].testMe = 1;		// mappView Seite B RadialGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[41].testMe = 1;		// mappView Seite B RadioButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[42].testMe = 1;		// mappView Seite B RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[43].testMe = 1;		// mappView Seite C TabControlPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[44].testMe = 1;		// mappView Seite C TabItemPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[45].testMe = 1;		// mappView Seite C TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[46].testMe = 1;		// mappView Seite C TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[47].testMe = 1;		// mappView Seite B ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[48].testMe = 1;		// mappView Seite C FavoriteWatchPage			MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[4].page[49].testMe = 1;		// mappView Seite C FavoriteWatchItemOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[50].testMe = 1;		// mappView Seite C FavoriteWatchItemInOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[51].testMe = 1;		// mappView Seite C FlyOutPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[52].testMe = 1;		// mappView Seite C LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[53].testMe = 1;		// mappView Seite C OnlineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[54].testMe = 1;		// mappView Seite C TimelinePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[55].testMe = 1;		// mappView Seite C VideoPlayerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[56].testMe = 1;		// mappView Seite C WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[4].page[57].testMe = 1;		// mappView Seite Performance Output			MANUAL CONFIGURATION
	
	// Client: PPC2100_Win
	gMpvPerfTest.T_PageChange.mpVclient[5].page[1].testMe = 1;		// mappView Seite StressPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[3].testMe = 1;		// mappView Seite PdfPageSmall					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[4].testMe = 1;		// mappView Seite PdfPageBig					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[5].testMe = 1;		// mappView Seite A ButtonPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[6].testMe = 1;		// mappView Seite A CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[7].testMe = 1;		// mappView Seite A DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[8].testMe = 1;		// mappView Seite A DateTimeOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[9].testMe = 1;		// mappView Seite A EllipsePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[10].testMe = 1;		// mappView Seite A ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[11].testMe = 1;		// mappView Seite A ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[12].testMe = 1;		// mappView Seite A LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[13].testMe = 1;		// mappView Seite A LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[5].page[14].testMe = 1;		// mappView Seite A LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[15].testMe = 1;		// mappView Seite A LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[16].testMe = 1;		// mappView Seite A LoginButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[17].testMe = 1;		// mappView Seite A LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[18].testMe = 1;		// mappView Seite A LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[19].testMe = 1;		// mappView Seite A MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[20].testMe = 1;		// mappView Seite A MomentaryPushButtonPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[21].testMe = 1;		// mappView Seite A NavigationPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[22].testMe = 1;		// mappView Seite A NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[23].testMe = 1;		// mappView Seite A NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[24].testMe = 1;		// mappView Seite A NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[25].testMe = 1;		// mappView Seite B ProgressBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[26].testMe = 1;		// mappView Seite A PushButtonPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[5].page[27].testMe = 1;		// mappView Seite A RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[28].testMe = 1;		// mappView Seite A TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[29].testMe = 1;		// mappView Seite A TextOutputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[30].testMe = 1;		// mappView Seite A ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[31].testMe = 1;		// mappView Seite C BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[32].testMe = 1;		// mappView Seite C BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[33].testMe = 1;		// mappView Seite B BasicSliderPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[34].testMe = 1;		// mappView Seite B ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[35].testMe = 1;		// mappView Seite B DropDownBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[36].testMe = 1;		// mappView Seite B GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[37].testMe = 1;		// mappView Seite B LinearGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[38].testMe = 1;		// mappView Seite B ListBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[39].testMe = 1;		// mappView Seite A PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[5].page[40].testMe = 1;		// mappView Seite B RadialGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[41].testMe = 1;		// mappView Seite B RadioButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[42].testMe = 1;		// mappView Seite B RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[43].testMe = 1;		// mappView Seite C TabControlPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[44].testMe = 1;		// mappView Seite C TabItemPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[45].testMe = 1;		// mappView Seite C TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[46].testMe = 1;		// mappView Seite C TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[47].testMe = 1;		// mappView Seite B ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[48].testMe = 1;		// mappView Seite C FavoriteWatchPage			MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[5].page[49].testMe = 1;		// mappView Seite C FavoriteWatchItemOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[50].testMe = 1;		// mappView Seite C FavoriteWatchItemInOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[51].testMe = 1;		// mappView Seite C FlyOutPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[52].testMe = 1;		// mappView Seite C LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[53].testMe = 1;		// mappView Seite C OnlineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[54].testMe = 1;		// mappView Seite C TimelinePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[55].testMe = 1;		// mappView Seite C VideoPlayerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[56].testMe = 1;		// mappView Seite C WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[5].page[57].testMe = 1;		// mappView Seite Performance Output			MANUAL CONFIGURATION

	// Client: PPC910_Win
	gMpvPerfTest.T_PageChange.mpVclient[6].page[1].testMe = 1;		// mappView Seite StressPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[2].testMe = 1;		// mappView Seite PdfPageSmallNative			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[3].testMe = 1;		// mappView Seite PdfPageSmall					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[4].testMe = 1;		// mappView Seite PdfPageBig					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[5].testMe = 1;		// mappView Seite A ButtonPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[6].testMe = 1;		// mappView Seite A CheckboxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[7].testMe = 1;		// mappView Seite A DateTimeInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[8].testMe = 1;		// mappView Seite A DateTimeOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[9].testMe = 1;		// mappView Seite A EllipsePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[10].testMe = 1;		// mappView Seite A ImagePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[11].testMe = 1;		// mappView Seite A ImageListPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[12].testMe = 1;		// mappView Seite A LabelPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[13].testMe = 1;		// mappView Seite A LanguageSelectorPage		MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[6].page[14].testMe = 1;		// mappView Seite A LinePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[15].testMe = 1;		// mappView Seite A LoginPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[16].testMe = 1;		// mappView Seite A LoginButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[17].testMe = 1;		// mappView Seite A LoginInfoPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[18].testMe = 1;		// mappView Seite A LogoutButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[19].testMe = 1;		// mappView Seite A MeasurementSystemPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[20].testMe = 1;		// mappView Seite A MomentaryPushButtonPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[21].testMe = 1;		// mappView Seite A NavigationPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[22].testMe = 1;		// mappView Seite A NavigationBarPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[23].testMe = 1;		// mappView Seite A NumericInputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[24].testMe = 1;		// mappView Seite A NumericOutputPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[25].testMe = 1;		// mappView Seite B ProgressBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[26].testMe = 1;		// mappView Seite A PushButtonPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[6].page[27].testMe = 1;		// mappView Seite A RectanglePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[28].testMe = 1;		// mappView Seite A TextInputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[29].testMe = 1;		// mappView Seite A TextOutputPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[30].testMe = 1;		// mappView Seite A ToggleButtonPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[31].testMe = 1;		// mappView Seite C BarChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[32].testMe = 1;		// mappView Seite C BarChartItemPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[33].testMe = 1;		// mappView Seite B BasicSliderPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[34].testMe = 1;		// mappView Seite B ButtonBarPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[35].testMe = 1;		// mappView Seite B DropDownBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[36].testMe = 1;		// mappView Seite B GroupBoxPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[37].testMe = 1;		// mappView Seite B LinearGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[38].testMe = 1;		// mappView Seite B ListBoxPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[39].testMe = 1;		// mappView Seite A PasswordPage				MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[6].page[40].testMe = 1;		// mappView Seite B RadialGaugePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[41].testMe = 1;		// mappView Seite B RadioButtonPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[42].testMe = 1;		// mappView Seite B RadioButtonGroupPage		MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[43].testMe = 1;		// mappView Seite C TabControlPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[44].testMe = 1;		// mappView Seite C TabItemPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[45].testMe = 1;		// mappView Seite C TablePage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[46].testMe = 1;		// mappView Seite C TableItemPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[47].testMe = 1;		// mappView Seite B ToggleSwitchPage			MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[48].testMe = 1;		// mappView Seite C FavoriteWatchPage			MANUAL CONFIGURATION
	
	gMpvPerfTest.T_PageChange.mpVclient[6].page[49].testMe = 1;		// mappView Seite C FavoriteWatchItemOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[50].testMe = 1;		// mappView Seite C FavoriteWatchItemInOutPage	MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[51].testMe = 1;		// mappView Seite C FlyOutPage					MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[52].testMe = 1;		// mappView Seite C LineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[53].testMe = 1;		// mappView Seite C OnlineChartPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[54].testMe = 1;		// mappView Seite C TimelinePage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[55].testMe = 1;		// mappView Seite C VideoPlayerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[56].testMe = 1;		// mappView Seite C WebViewerPage				MANUAL CONFIGURATION
	gMpvPerfTest.T_PageChange.mpVclient[6].page[57].testMe = 1;		// mappView Seite Performance Output			MANUAL CONFIGURATION

	
	// Komfort Funktion: Eine Seite komplett auslassen -> PdFPageBig
	int j;
	for( j = 0; j < (sizeof(gMpvPerfTest.T_PageChange.mpVclient)/sizeof(gMpvPerfTest.T_PageChange.mpVclient[0])); j++)
	{
		gMpvPerfTest.T_PageChange.mpVclient[j].page[2].testMe = 0;
		gMpvPerfTest.T_PageChange.mpVclient[j].page[3].testMe = 0;
		
		gMpvPerfTest.T_PageChange.mpVclient[j].page[4].testMe = 0;
		gMpvPerfTest.T_PageChange.mpVclient[j].page[13].testMe = 0;
		gMpvPerfTest.T_PageChange.mpVclient[j].page[15].testMe = 0;
		gMpvPerfTest.T_PageChange.mpVclient[j].page[19].testMe = 0;
		gMpvPerfTest.T_PageChange.mpVclient[j].page[21].testMe = 0;
		gMpvPerfTest.T_PageChange.mpVclient[j].page[45].testMe = 0;		// TimeOuts anpassen, da sehr lange dauert
		gMpvPerfTest.T_PageChange.mpVclient[j].page[46].testMe = 0;		// TimeOuts anpassen, da sehr lange dauert
		
		gMpvPerfTest.T_PageChange.mpVclient[j].page[49].testMe = 0;		// Seite ist leer, muss ersetzt werden
		gMpvPerfTest.T_PageChange.mpVclient[j].page[50].testMe = 0;		// Seite ist leer, muss ersetzt werden
		gMpvPerfTest.T_PageChange.mpVclient[j].page[55].testMe = 0;		// C++ Exceptions auf Server
		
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
}

void _CYCLIC ProgramCyclic(void)
{	
//	visibleRec = 1;	// setting variable for rectangle for page change detection
	
	DTGetTime_0.enable = 1;
	DTGetTime(&DTGetTime_0);

	if( (sensor[0] >= _tempSensValOld + 1000) || (sensor[0] <= _tempSensValOld - 1000) )
	{
		_tempSensValOld = sensor[0];
		_tempSensVals[_tempSensValsIdx] = sensor[0];
		_tempSensValsIdx++;
		if( _tempSensValsIdx >= 500 )
			_tempSensValsIdx = 0;
	}

	
	// Schritt-Text 
	strcpy( (char*)&cycleString, "Client #");
	itoa((gMpvPerfTest.T_PageChange.clientIndex + 1), (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	
	strcat( (char*)&cycleString, "; Testcycle ");			
	itoa((testCycle+1), (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	strcat( (char*)&cycleString, "/");			
	itoa(TEST_CYCLES, (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	
	strcat( (char*)&cycleString, "; Page ");			
	itoa((testedPage), (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	strcat( (char*)&cycleString, "/");			
	itoa((PAGE_AMOUNT+1), (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	
	strcat( (char*)&cycleString, "; PageCycle ");
	itoa((pageCycle), (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	strcat( (char*)&cycleString, "/");			
	itoa(PAGE_CYCLES, (UDINT)&itoaString);
	strcat( (char*)&cycleString, (char*)&itoaString);
	
	strcat( (char*)&cycleString, "; ");			

	strcpy( (char*)&Step.Text,(char*)&cycleString); 
	strcat( (char*)&Step.Text,(char*)&StepText);
	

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
			strcpy( (char*)&StepText,"STEP_CHECK_INIT"); 		
		
			/****************************************/
			/* hat die Registrierung funktioniert?	*/
			/****************************************/
			if( ( (GPI_SeqRegTestCase_0.Status != 0 ) && (GPI_SeqRegTestCase_0.Status != warnGPI_TEST_SEQ_TEST_REPLACED ) ) || 
				( (GPI_SeqRegTestCase_0.Status == warnGPI_TEST_SEQ_TEST_REPLACED) && (gTestConfig.TestCase.bOverWriteExisting == 0) ) )
			{
				/* Fehlerflag setzen */
				TestControl.Status.bError = 1;
				/* nächster Schritt */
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
			strcpy( (char*)&StepText,"STEP_WAIT"); 			
			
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

				/* Kommando zurücksetzen */
				TestControl.Cmd.bReset = 0;	
			}
			break;

		
		/****************************************/
		/* XML-Log File öffnen					*/
		/****************************************/
		case STEP_OPEN_XML_LOG:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_OPEN_XML_LOG"); 
			
			Status = TestLogOpenFile( (UDINT)&gLogFileName, (UDINT)&gTestConfig.FileDeviceName, 0, gLogIdent);
			
			/* Status auswerten */
			if( (Status == 0) || 							// keine Fehler
				(Status == ERR_LOG_FILE_ALREADY_OPEN) || 	// File ist bereits offen
				(Status == ERR_LOG_CLOSE_MARK_NOT_FOUND) )	// interner Fehler->trotzdem weitermachen
			{
				/*  XML-File öffnen und Header eintragen */
				/* nächster Schritt */
				Step.No = STEP_PREPARE_LOGGING;
			}
			else if( Status != 65535 )
			{
				/* nächster Schritt */
				Step.No = STEP_ERROR;
			}				
			break;

		
		/****************************************/
		/* Logging vorbereiten					*/
		/****************************************/
		case STEP_PREPARE_LOGGING:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_PREPARE_LOGGING"); 

			/* Testcase starten */
			TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, (UDINT)&TestControl.Settings.Name, DTGetTime_0.DT1, TASK_CLASS_4);
				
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
				gMpvPerfTest.T_PageChange.clientIndex = 0;

				/* nächster Schritt */
				Step.No = STEP_INIT_TEST;
			}
			break;
		

		/****************************************/
		/* Test-Parameter initialisieren		*/
		/****************************************/
		case STEP_INIT_TEST:	
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_INIT_TEST"); 

			// Alle Parameter rücksetzen
			testCycle = 0;
			testCycle_old = 0;
			pageCycle = 0;
			startTime = 0;

			int i, j, k;
			for(i=0;i<=MAX_TEST_CYCLES;i++)	// Schleife für Test Cycles
			{
				for(j=0;j<=PAGE_AMOUNT;j++)	// Schleife für einzelne Seiten
				{
					result[i][j].averageValue = 0;	// Durchschnittswert löschen
					strcpy((char*)&result[i][j].description, ""); // Seiten-Name löschen
					
					for(k=0;k<=MAX_PAGE_CYCLES;k++)	// Schleife für Page Cycles
					{
						result[i][j].measureValue[k] = 0;	// Mess-Ergebnis des Page Cycles löschen
					}
				}
			}

			Step.No = STEP_CHECK_CLIENT;
			break;

		
		/****************************************/
		// Client überprüfen und einschalten
		/****************************************/
		case STEP_CHECK_CLIENT:
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CHECK_CLIENT"); 

			if( gMpvPerfTest.T_PageChange.clientIndex >= (sizeof(gMpvPerfTest.T_PageChange.mpVclient)/sizeof(gMpvPerfTest.T_PageChange.mpVclient[0])) ) // Alles Clients durchlaufen?
				Step.No = STEP_TEST_COMPLETE_LOGFILE;			
			else if( gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].testMe == 1 )	// Client mit diesem Index soll getestet werden?
			{			
				gCmdToMaster.Data.CmdData[0] = gMpvPerfTest.T_PageChange.clientIndex;
				gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_ON;	// richtigen Client einschalten			
				gCmdToMaster.bSend = 1;

				testedPage = STRESS_PAGE;	// first tested page is StressPage 
				Step.No = STEP_WAIT_CLIENT_ON;				
			}
			else
				gMpvPerfTest.T_PageChange.clientIndex ++;
							
			break;		

			
		/****************************************/
		// Warten, ob Client einschalten funktioniert hat
		/****************************************/
		case STEP_WAIT_CLIENT_ON:
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_WAIT_CLIENT_ON"); 
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 )
			{
				/* Logeintrag erstellen */
				strcpy( (char*)&Description, (char*)&gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].name);
				strcat( (char*)&Description, ": Client-Test gestartet. pageCycles = ");
				itoa(PAGE_CYCLES, (UDINT)&itoaString);
				strcat( (char*)&Description, (char*)&itoaString);
				strcat( (char*)&Description, ", testCycles = ");
				itoa(TEST_CYCLES, (UDINT)&itoaString);
				strcat( (char*)&Description, (char*)&itoaString);
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);

				nextStep.No = STEP_SET_STRESS_LEVEL;
				
				// Client-abhängige Wartezeiten, bis dieser gebootet hat
				if( gMpvPerfTest.T_PageChange.clientIndex == 0 )	// PPT30 256 MB RAM einschalten
					waitTime = 60000;
				else if( gMpvPerfTest.T_PageChange.clientIndex == 1 ) // PPC2100 einschalten
					waitTime = 120000;
				else if( gMpvPerfTest.T_PageChange.clientIndex == 2 ) // PPT50 einschalten
					waitTime = 30000;
				else if( gMpvPerfTest.T_PageChange.clientIndex == 3 ) // MP_Linux einschalten
					waitTime = 90000;
				else if( gMpvPerfTest.T_PageChange.clientIndex == 4 ) // MP_Win einschalten
					waitTime = 90000;
				else if( gMpvPerfTest.T_PageChange.clientIndex == 5 ) // PPC2100_Win einschalten
					waitTime = 120000;
				else if( gMpvPerfTest.T_PageChange.clientIndex == 6 ) // PPC9100_Win einschalten
					waitTime = 120000;
				else
					waitTime = 30000;

				

				Step.No = STEP_WAIT_TIME;
			}
			break;
		
			
		/****************************************/
		/* CPU-Auslastung setzen				*/
		/****************************************/
		case STEP_SET_STRESS_LEVEL:			
		
			if(testCycle == 0)	// Erster Durchlauf
			{
				if( gCPULoad.set_load != 10 )
				{				
					gCPULoad.set_load = 10;
					
					/* Logeintrag erstellen */
					strcpy( (char*)&Description, "Durchlauf mit CPU-Auslastung = ");
					itoa(gCPULoad.set_load, (UDINT)&itoaString);
					strcat( (char*)&Description, (char*)&itoaString);
					strcat( (char*)&Description, "% gestartet");			
					TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				}
			}
			else if(testCycle > testCycle_old)	// Neuer Test-Durchlauf?
			{
//				if(gCPULoad.set_load == 10)	// Vorherige Auslastung war 10 %
//				{
//					if( strcmp( &gTestConfig.CpuName, "S03_CP1381" ) == 0 ) // Sonderregelung für CP1381, da zu wenig Leistung für 40% 
//						gCPULoad.set_load = 10;
//					else
//						gCPULoad.set_load = 40;
//				}
//				else if(gCPULoad.set_load == 40)	// Vorherige Auslastung war 40%
//				{
//					if( strcmp( &gTestConfig.CpuName, "S03_CP1381" ) == 0 ) // Sonderregelung für CP1381, da zu wenig Leistung für 70% 
//						gCPULoad.set_load = 10;
//					else
//						gCPULoad.set_load = 70;
//				}
//				else if(gCPULoad.set_load == 70)	// Vorherige Auslastung war 70%
//					gCPULoad.set_load = 10;

				
				gCPULoad.set_load = gCPULoad.set_load + 30;	// Auslastung erhöhen
				if(gCPULoad.set_load>=71)					// Wenn letzter Durchlauf war 70% -> Jetzt wieder 10%
					gCPULoad.set_load = 10;
				else if( strcmp( &gTestConfig.CpuName, "CP3_CP1381" ) == 0 )	// Wenn CP1381 -> immer 10%
					gCPULoad.set_load = 10;


				/* Logeintrag erstellen */
				strcpy( (char*)&Description, "Durchlauf mit CPU-Auslastung = ");
				itoa(gCPULoad.set_load, (UDINT)&itoaString);
				strcat( (char*)&Description, (char*)&itoaString);
				strcat( (char*)&Description, "% gestartet");			
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);			
			}
			
			gCPULoad.start = 1;
			testCycle_old = testCycle;
			
			gMpvPerfTest.T_PageChange.moveToPage = NO_PAGE; // Erster Klick auf Client
			gMpvPerfTest.T_PageChange.moveToCmd = 1;

			Step.No = STEP_WAIT_LOAD_SET;			
			break;
		
		
		/****************************************/
		/* Warten bis CPU-Auslastung auf gewünschten Wert gebracht wurde */
		/****************************************/
		case STEP_WAIT_LOAD_SET:					
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_WAIT_LOAD_SET");
		
			if( gCPULoad.run == 1 ) 
			{
				Step.No = STEP_CHECK_PAGE;
			}
			
			break;


		/****************************************/
		/* Aktuelle Seite überprüfen, ob sie getestet werden soll */
		/****************************************/
		case STEP_CHECK_PAGE:					
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CHECK_PAGE");

			strcpy((char*)&result[testCycle][testedPage-1].description,(char*)&PAGE_ARRAY[testedPage]);	// add Page description to value
			
			if(testedPage >= (PAGE_AMOUNT + 2))	// tested page was last page?	--> next test cycle
			{
				gCPULoad.start = 0;
				
				strcpy( (char*)&Description, "Durchlauf mit eingestellter CPU-Auslastung beendet");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);

				testCycle++;	// increase of test cycle
				if(testCycle >= TEST_CYCLES)	// maximum of test cycles reached?
				{
					Step.No = STEP_CSV_INIT;	// end of test		
				}
				else
				{
					gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_OFF;	// Client ausschalten			
					gCmdToMaster.bSend = 1;

					testedPage = STRESS_PAGE;	// begin of next test cycle
//					nextStep.No = STEP_SET_STRESS_LEVEL;
//					gMpvPerfTest.T_PageChange.moveToPage = MAIN_PAGE;	// back to main page
					nextStep.No = STEP_CHECK_CLIENT;
					Step.No = STEP_WAIT_IO_OFF;
				}
			}

			else if( gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].page[testedPage].testMe == 1 )	// Aktuelle Seite soll auf aktuellem Client getestet werden?
			{
				gMpvPerfTest.T_PageChange.moveToPage = testedPage;	// set navigation				
				Step.No = STEP_NAVIGATE;
			}

			else
			{
				testedPage ++;	// Nächste Seite

				// TODO: ev. Logging der nicht getesteten Seite!! done unten?
			}

			break;
		

		/****************************************/
		/* Zu Navigations-Button gehen und klicken			*/
		/****************************************/
		case STEP_NAVIGATE:					
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_NAVIGATE");

			gMpvPerfTest.T_PageChange.moveToCmd = 1;	// Navigation starten
			Step.No = STEP_CLICK;
			
			break;

		
		/****************************************/
		/* Abwarten, bis Click-Befehl ausgeführt wurde					*/
		/****************************************/
		case STEP_CLICK:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CLICK");


			
			timeLimit = 10000; // 20 Sekunden Zeitlimit
			
			if( gMpvPerfTest.T_PageChange.moveToClicked == 1 )	// Click Befehl wurde ausgeführt
			{
				waitCounter = 0;			
				Step.No = STEP_WAIT_PAGE_CHANGED_BLACK;	// nächster Schritt
			}
			
			else if( waitCounter >= timeLimit )	// Zeit-Limit für Rückmeldung abgelaufen
			{
				waitCounter = 0;
				clicksFailed = clicksFailed + 1;	// Fehlerzähler erhöhen
			
				gMpvPerfTest.T_PageChange.moveToPage = MAIN_PAGE;	// Zur MainPage zurück gehen
				gMpvPerfTest.T_PageChange.moveToCmd = 1;
				waitTime = 15000;				
				nextStep.No = STEP_CHECK_PAGE;	// Neuer Versuch des Klickens auf Navigations-Seite
				Step.No = STEP_WAIT_TIME;
			}
		
			else
				waitCounter = waitCounter + 1;	// Auf Rückmeldung warten
			
			break;
		
			
		/****************************************/
		/* Auf Beginn des Seitenwechsel warten	*/
		/****************************************/
		case STEP_WAIT_PAGE_CHANGED_BLACK:				
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_WAIT_PAGE_CHANGED_BLACK");

			visibleRec = 1;	// Rechteck sichtbar schalten

			timeLimit = 60000; // 2 Minuten Zeitlimit

			if( gMpvPerfTest.T_PageChange.moveToPage != MAIN_PAGE )
				measureTime = measureTime + 1;

			if(sensor[gMpvPerfTest.T_PageChange.clientIndex] >= 34500)	// Rechteck wird sichtbar
			{
//				if( gMpvPerfTest.T_PageChange.moveToPage == MAIN_PAGE )	// Es wird zurück auf Main Page gegangen -> keine Messung
//				{
//					led = 0;
//					measureTime = 0;
//					Step.No = nextStep.No;
//				}
//				else
//				{
//					blackTime = gMpvPerfTest.T_PageChange.gSysTime; // Zeit des Schwarz-Umschlags merken, für alte mpV Versionen

				if( testedPage == PDF_PAGE_SMALL_NATIVE || testedPage == PDF_PAGE_SMALL || testedPage == PDF_PAGE_BIG )
				{
					result[testCycle][testedPage-1].measureValue[pageCycle] = (measureTime * 2);
					visibleRec = 0;	// Rechteck unsichtbar schalten

					if( testedPage == PDF_PAGE_SMALL ) // Wartezeit nötig, weil im Hintergrund weiter geladen wird
					{
						waitTime = 30000;
						nextStep.No = STEP_EVALUATE;
						Step.No = STEP_WAIT_TIME;	
					}
					else
						Step.No = STEP_EVALUATE;
				}
				else
					Step.No = STEP_WAIT_PAGE_CHANGED_WHITE; // STEP_CHECK_BLACK_TIME;

//				}
			}			

			else if( measureTime >= timeLimit )	// Zeitlimit überschritten
			{
				visibleRec = 0;	// Rechteck unsichtbar schalten
				measureTime = 0;
				hangCounter = hangCounter + 1;	// Fehler Counter erhöhen
			
				gMpvPerfTest.T_PageChange.moveToPage = MAIN_PAGE;	// Zurück zur Mainpage ohne schwarz weiss überprüfung
				gMpvPerfTest.T_PageChange.moveToCmd = 1;
				waitTime = 15000;				
				nextStep.No = STEP_SET_STRESS_LEVEL;
				Step.No = STEP_WAIT_TIME;
			}
			
			break;
		

		/****************************************/
		/* Auf Ende des Seitenwechsels warten	*/
		/****************************************/
		case STEP_WAIT_PAGE_CHANGED_WHITE:										
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_WAIT_PAGE_CHANGED_WHITE");

			visibleRec = 0;	// Rechteck unsichtbar schalten
				
			timeLimit = 60000;
			
//			measureTime = measureTime + 1;

			if( gMpvPerfTest.T_PageChange.moveToPage != MAIN_PAGE )
			{
				measureTime = measureTime + 1;
			}
			
			if(sensor[gMpvPerfTest.T_PageChange.clientIndex] <= 30000)	// Feld wurde weiß
			{
				if( gMpvPerfTest.T_PageChange.moveToPage == MAIN_PAGE )	// Es wird gerade auf MainPage zurück gegangen
					Step.No = nextStep.No;

				else
				{					
					result[testCycle][testedPage-1].measureValue[pageCycle] = (measureTime * 2);
				
//					if( testedPage == PDF_PAGE_SMALL ) // Wartezeit nötig, weil im Hintergrund weiter geladen wird
//					{
//						waitTime = 30000;
//						nextStep.No = STEP_EVALUATE;
//						Step.No = STEP_WAIT_TIME;	
//					}
//					else
						Step.No = STEP_EVALUATE;
				}
			}
			
			else if( measureTime >= timeLimit )	// Zeit-Limit überschritten --> Klick hat nicht funktioniert
			{
				measureTime = 0;				
				hangCounter = hangCounter + 1; // Fehler Zähler erhöhen
			
				gMpvPerfTest.T_PageChange.moveToPage = MAIN_PAGE;	// Auf MainPage zurückgehen, ohne weiß-schwarz Überprüfung, sondern mit einfachem Warten
				gMpvPerfTest.T_PageChange.moveToCmd = 1;
				waitTime = 15000;				
				nextStep.No = STEP_CHECK_PAGE;	// Neuer Versuch des Klickens
				Step.No = STEP_WAIT_TIME;
			}
			
			break;
		
	
		
		/****************************************/
		/* Auf stabiles Visible des Blocks prüfen */
		/****************************************/		
		case STEP_CHECK_BLACK_TIME:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CHECK_BLACK_TIME");

			if( strcmp(&gBuildInfo.GPI_AS_Prj_MAPPViewVer, "1.1.0") == 0 ) // alte mappView Version -> Togglen abwarten
			{			
				measureTime = measureTime + 1;
			
				if(sensor[gMpvPerfTest.T_PageChange.clientIndex] <= 30000)	// Block wurde nochmals weiß --> zurück
				{
					blackTime = 0;
					Step.No = STEP_WAIT_PAGE_CHANGED_BLACK;
				}
				
				else if( gMpvPerfTest.T_PageChange.gSysTime >= (blackTime + 4000000) )	// Block 4 Sekunden lang stabil schwarz
				{
					blackTime = 0;				
					result[testCycle][testedPage-1].measureValue[pageCycle] = (measureTime * 2);
					Step.No = STEP_EVALUATE;
				}
			}
			
			else
			{
				blackTime = 0;
				result[testCycle][testedPage-1].measureValue[pageCycle] = (measureTime * 2);
			
				if( testedPage == PDF_PAGE_SMALL )
				{
					waitTime = 30000;
					nextStep.No = STEP_EVALUATE;
					Step.No = STEP_WAIT_TIME;	
				}
				else
					Step.No = STEP_EVALUATE;
			}
				
			break;
		
		
		/****************************************/
		/* Seite & Testzyklus erhöhen und Evaluierung	*/
		/****************************************/
		case STEP_EVALUATE:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_EVALUATE");
			
			led = 1;

			measureTime = 0;
			
			pageCycle++;	// increase of page cycles

			if(pageCycle > PAGE_CYCLES)	// maximum of page cycles reached?
			{
				pageCycle = 0;	// reset page cycles
			
				int i;
				for(i=1;i<=PAGE_CYCLES;i++)
					result[testCycle][testedPage-1].averageValue = result[testCycle][testedPage-1].averageValue + result[testCycle][testedPage-1].measureValue[i];	// Durchschnitt errechnen
			
				result[testCycle][testedPage-1].averageValue = (result[testCycle][testedPage-1].averageValue) / PAGE_CYCLES;	// calculate average time
//				strcpy((char*)&result[testCycle][testedPage-1].description,(char*)&PAGE_ARRAY[testedPage]);	// add Page description to value
				result[testCycle][testedPage-1].cpuLoadSet = gCPULoad.set_load;	// add set CPU load to value
				result[testCycle][testedPage-1].cpuLoadCurrent = gCPULoad.set_load;	// add current CPU load to value (zur Zeit = gesetzter Wert)

				testedPage++;	// begin of next page 
				nextStep.No = STEP_CHECK_PAGE;
			}
			else
				nextStep.No = STEP_CHECK_PAGE; // next page cycle
			
			gMpvPerfTest.T_PageChange.moveToPage = MAIN_PAGE;	// back to main page
			Step.No = STEP_NAVIGATE;
			break;
		
		
		/****************************************/
		/* CSV-Generierung initialisieren		*/
		/****************************************/
		case STEP_CSV_INIT:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CSV_INIT"); 

			CSV_Init.bEnable = 1;
			CSV_Init.BufferSize = 1000;
			GPI_ValueLogInit(&CSV_Init);							// Aufruf
								
			if(CSV_Init.Status == 0) 
				Step.No = STEP_CSV_FILE;
		
			break;

		
		/****************************************/
		/* CSV-File erstellen					*/
		/****************************************/
		case STEP_CSV_FILE:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CSV_FILE"); 

			strcpy( (char*)&Description, (char*)&gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].name);
			strcat( (char*)&Description, "_Seitenumschaltzeiten.csv" );
			
			strcpy( (char*)&csvDir, (char*)&gTestConfig.LogDir );
			strcat( (char*)&csvDir, "/" );
			strcat( (char*)&csvDir, (char*)&Description );
			
			// File-Tools
			CSV_File.bEnable = 1;
			CSV_File.pFileName = (UDINT)&csvDir;
			CSV_File.pDevice = (UDINT)&gTestConfig.FileDeviceName;
			CSV_File.bOverWriteExistingFile = 1;
			CSV_File.FileFormat =  CSV_FORMAT;
			CSV_File.pHeader = 0;
			CSV_File.Ident = CSV_Init.Ident;
			GPI_ValueLogFile(&CSV_File);							// Aufruf
			
			if(CSV_File.Status == 0) 
				Step.No = STEP_CSV_ENTRY;
			
			break;

		
		/****************************************/
		/* CSV-File Eintrag erstellen			*/
		/****************************************/
		case STEP_CSV_ENTRY:			
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CSV_ENTRY"); 

			CSV_Entry.bEnable = 1;
			CSV_Entry.pData = (UDINT)&CSV_Vallog_Data;
			CSV_Entry.pDataSize = sizeof(CSV_Vallog_Data);
			CSV_Entry.Ident = CSV_Init.Ident;
			tst_cycl = 0;
			page_am = 0;

			gCmdToMaster.Data.CmdData[0] = gMpvPerfTest.T_PageChange.clientIndex;
			gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_OFF;
			gCmdToMaster.bSend = 1;
			
			nextStep.No = STEP_CSV_ENTRY_WRITE;
			Step.No = STEP_WAIT_IO_OFF;

			break;
			
		case STEP_WAIT_IO_OFF:
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 )
			{
				Step.No = nextStep.No;
			}
			break;

		
		/****************************************/
		/* CSV-File Eintrag schreiben			*/
		/****************************************/
		case STEP_CSV_ENTRY_WRITE:
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_CSV_ENTRY_WRITE");
		
			CSV_Vallog_Data[0].bEnable = 1;	// Seitenname
			CSV_Vallog_Data[0].DataTyp = DATATYP_STRING;
			CSV_Vallog_Data[0].pString = (UDINT)&result[tst_cycl][page_am].description;
			CSV_Vallog_Data[1].bEnable = 1;	// Durchschnittswert ab 2. Messung
			CSV_Vallog_Data[1].DataTyp = DATATYP_DINT;
			CSV_Vallog_Data[1].DintValue = result[tst_cycl][page_am].averageValue;
			CSV_Vallog_Data[2].bEnable = 1;	// Eingestellte Auslastung
			CSV_Vallog_Data[2].DataTyp = DATATYP_DINT;
			CSV_Vallog_Data[2].DintValue = result[tst_cycl][page_am].cpuLoadSet;
			CSV_Vallog_Data[3].bEnable = 1;	// Aktuelle Auslastung
			CSV_Vallog_Data[3].DataTyp = DATATYP_DINT;
			CSV_Vallog_Data[3].DintValue = result[tst_cycl][page_am].cpuLoadCurrent;
			
			for(i=1;i<=PAGE_CYCLES;i++)
			{
				itoa(result[tst_cycl][page_am].measureValue[i],&valString);
				strcat(&measureString, &valString);
				strcat(&measureString, ", ");
			}

			CSV_Vallog_Data[4].bEnable = 1;	// Einzelmesswerte
			CSV_Vallog_Data[4].DataTyp = DATATYP_STRING;
			CSV_Vallog_Data[4].pString = (UDINT)&measureString;

			CSV_Vallog_Data[5].bEnable = 1;	// Erstmesswert
			CSV_Vallog_Data[5].DataTyp = DATATYP_DINT;
			CSV_Vallog_Data[5].DintValue = result[tst_cycl][page_am].measureValue[0];		

			GPI_ValueLogEntry(&CSV_Entry);							// Aufruf

			if(CSV_Entry.Status == 0) 
			{
				strcpy(&measureString,"");
				page_am++;
				if(page_am > PAGE_AMOUNT)
				{	
					tst_cycl++;
					page_am = 0;
					if( tst_cycl > TEST_CYCLES-1)
					{
						gCmdToMaster.Data.CmdData[0] = 29;
						gCmdToMaster.Data.Cmd = GLOBAL_IO_SW_SINGLE_ON;			
						gCmdToMaster.bSend = 1;
						
						Step.No = STEP_WAIT_BC_ON;
					}	
				}	
			}					
			break;	
		
		
		/****************************************/
		/* BC-Client einschalten				*/
		/****************************************/		
		case STEP_WAIT_BC_ON:
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_WAIT_BC_ON");
			
			if( gCmdToMaster.Status.bFinished == 1 && gCmdToMaster.bSend == 0 )
			{
				strcpy( (char*)&Description, "Client-Test abgeschlossen");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
				strcpy( (char*)&Description, "");
				TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, 0, TASK_CLASS_4);
						
				gMpvPerfTest.T_PageChange.clientIndex ++;
				nextStep.No = STEP_INIT_TEST;
				waitTime = 5000;
				Step.No = STEP_WAIT_TIME;
			}
			break;
		

		/****************************************/
		/* Eine gewisse Zeit abwarten			*/
		/****************************************/
		case STEP_WAIT_TIME:			

			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_WAIT_TIME");

			waiter = waiter + 1;

			if( (waiter * 2) >= waitTime )
			{
				waiter = 0;
				waitTime = 0;
				Step = nextStep;
			}
			break;


		/***************************************************/
		/* Testdurchlauf ist beendet, Logeintrag erstellen */
		/***************************************************/
		case STEP_TEST_COMPLETE_LOGFILE:
			/* Schritt-Text */
			strcpy( (char*)&StepText,"STEP_TEST_COMPLETE_LOGFILE");

			/* Testcase abschließen */
			TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, (UDINT)"", 0, TASK_CLASS_4);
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
			strcpy( (char*)&StepText,"STEP_ERROR");

			/* Status setzen */
			TestControl.Status.bRunning = 0;
			TestControl.Status.bError = 1;
			TestControl.Status.bFinished = 1;

			break;
	}
}

void _EXIT ProgramExit(void)
{
	// Insert code here 

}

