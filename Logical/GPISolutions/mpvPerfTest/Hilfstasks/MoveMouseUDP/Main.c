
#include <bur/plctypes.h>
#include "string.h"

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{	
	// Initialization of 10" PPT30 (FERTIG)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].name, "PPT30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[0].size = 10;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[0][0], "0"); // No Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[1][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[1][1], "85");	// Stress Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[2][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[2][1], "125");	// PDF Page Small
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[3][0], "70");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[3][1], "165");	// PDF Page Small Native
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[4][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[4][1], "205");	// PDF Page Big
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[5][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[5][1], "245");	// Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[6][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[6][1], "285");	// CheckBox Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[7][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[7][1], "325");	// DateTime Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[8][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[8][1], "365");	// DateTIME Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[9][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[9][1], "405");	// Ellipse Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[10][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[10][1], "445");	// Image Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[11][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[11][1], "485");	// ImageList Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[12][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[12][1], "525");	// Label Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[13][0], "70");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[13][1], "565");	// LanguageSelector Page	
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[14][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[14][1], "85");	// Line Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[15][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[15][1], "125");	// Login Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[16][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[16][1], "165");	// LoginButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[17][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[17][1], "205");	// LoginInfo Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[18][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[18][1], "245");	// LogoutButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[19][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[19][1], "285");	// Measurement System Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[20][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[20][1], "325");	// Momentary Push Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[21][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[21][1], "365");	// Navigation Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[22][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[22][1], "405");	// NavigationBar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[23][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[23][1], "445");	// Numeric Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[24][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[24][1], "485");	// Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[25][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[25][1], "525");	// Progress Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[26][0], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[26][1], "565");	// Pushbutton Page

	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[27][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[27][1], "85");	// Rectangle Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[28][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[28][1], "125");	// Text Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[29][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[29][1], "165");	// Text Output Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[30][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[30][1], "205");	// Toggle Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[31][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[31][1], "245");	// Bar Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[32][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[32][1], "285");	// Bar Chart Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[33][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[33][1], "325");	// Basic Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[34][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[34][1], "365");	// Button Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[35][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[35][1], "405");	// Drop Down Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[36][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[36][1], "445");	// Group Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[37][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[37][1], "485");	// Linear Gauge Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[38][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[38][1], "525");	// List Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[39][0], "330");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[39][1], "565");	// Password Page
	
	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[40][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[40][1], "85");	// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[41][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[41][1], "125");	// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[42][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[42][1], "165");	// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[43][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[43][1], "205");	// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[44][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[44][1], "245");	// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[45][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[45][1], "285");	// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[46][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[46][1], "325");	// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[47][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[47][1], "365");	// Favorite Watch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[48][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[48][1], "405");	// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[49][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[49][1], "445");	// Fly Out Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[50][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[50][1], "485");	// Line Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[51][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[51][1], "525");	// Online Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[52][0], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[52][1], "565");	// Timeline Page
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[53][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[53][1], "85");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[54][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[54][1], "125");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[55][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[55][1], "165");		// Performance Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[56][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[56][1], "205");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[57][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[57][1], "245");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[58][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[58][1], "285");		// Ladder Editor Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[59][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[59][1], "325");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[60][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[60][1], "365");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[61][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[62][1], "405");		// Profile Generator Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[63][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[63][1], "445");		// Radial Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[64][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[64][1], "485");		// Sequencer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[65][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[65][1], "525");		// Table Item Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[66][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[66][1], "565");		// VNC Viewer Page	

	// 6. Reihe
	/* strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[67][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[67][1], "85");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[68][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[68][1], "125");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[69][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[69][1], "165");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[70][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[70][1], "205");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[71][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[71][1], "245");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[72][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[72][1], "285");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[73][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[73][1], "325");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[74][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[74][1], "365");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[75][0], "720");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[75][1], "405");		// RESERVE
	
	// 7. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[76][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[76][1], "85");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[77][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[77][1], "125");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[78][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[78][1], "165");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[79][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[79][1], "205");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[80][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[80][1], "245");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[81][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[81][1], "285");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[82][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[82][1], "325");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[83][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[83][1], "365");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[84][0], "850");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[84][1], "405");		// RESERVE */
	
	
	// MAIN PAGE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[67][0], "10");			// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[0].buttonCoords[67][1], "10");
	
	
	
	
	
	
	
	
	// Initialization of 19" PPC2100 (FERTIG)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].name, "PPC2100");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[1].size = 19;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[0][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[1][0], "80");		
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[1][1], "100");		// Stress Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[2][0], "80");		
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[2][1], "150");		// PDF Small Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[3][0], "80");		
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[3][1], "200");		// PDF Native Small Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[4][0], "80");		
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[4][1], "250");		// PDF Big Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[5][0], "80");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[5][1], "300");		// Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[6][0], "80");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[6][1], "350");		// Check Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[7][0], "80");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[7][1], "400");		// Date Time Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[8][0], "80");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[8][1], "450");		// Date Time Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[9][0], "80");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[9][1], "500");		// Ellipse Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[10][0], "80");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[10][1], "550");		// Image Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[11][0], "80");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[11][1], "600");		// Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[12][0], "80");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[12][1], "650");		// Label Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[13][0], "80");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[13][1], "700");		// Language Selector Page
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[14][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[14][1], "100");		// Line Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[15][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[15][1], "150");		// Login Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[16][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[16][1], "200");		// Login Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[17][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[17][1], "250");		// Login Info Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[18][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[18][1], "300");		// Logout Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[19][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[19][1], "350");		// Measurement System Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[20][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[20][1], "400");		// Momentary Push Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[21][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[21][1], "450");		// Navigation Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[22][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[22][1], "500");		// Navigation Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[23][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[23][1], "550");		// Numeric Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[24][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[24][1], "600");		// Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[25][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[25][1], "650");		// Progress Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[26][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[26][1], "700");		// Push Button Page
	
	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[27][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[27][1], "100");		// Rectangle Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[28][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[28][1], "150");		// Text Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[29][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[29][1], "200");		// Text Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[30][0], "420");			
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[30][1], "250");		// Toggle Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[31][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[31][1], "300");		// Bar Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[32][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[32][1], "350");		// Bar Chart Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[33][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[33][1], "400");		// Basic Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[34][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[34][1], "450");		// Button Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[35][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[35][1], "500");		// Drop Down Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[36][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[36][1], "550");		// Group Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[37][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[37][1], "600");		// Linear Gauge Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[38][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[38][1], "650");		// List Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[39][0], "420");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[39][1], "700");		// Password Page
	
	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[40][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[40][1], "100");		// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[41][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[41][1], "150");		// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[42][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[42][1], "200");		// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[43][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[43][1], "250");		// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[44][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[44][1], "300");		// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[45][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[45][1], "350");		// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[46][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[46][1], "400");		// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[47][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[47][1], "450");		// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[48][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[48][1], "500");		// Favorite Watch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[49][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[49][1], "550");		// Fly Out Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[50][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[50][1], "600");		// Line Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[51][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[51][1], "650");		// Online Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[52][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[52][1], "700");		// Timeline Page
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[53][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[53][1], "100");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[54][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[54][1], "150");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[55][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[55][1], "200");		// Performance Numeric Output
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[56][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[56][1], "250");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[57][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[57][1], "300");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[56][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[56][1], "350");		// Ladder Editor Output
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[57][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[57][1], "400");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[58][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[58][1], "450");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[59][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[59][1], "500");		// Profile Generator Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[60][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[60][1], "550");		// Radial Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[61][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[62][1], "600");		// Sequencer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[63][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[63][1], "650");		// Table Item Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[64][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[64][1], "700");		// VNC Viewer Page
	
	// 6. Reihe
/*	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[67][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[67][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[68][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[68][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[69][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[69][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[70][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[70][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[71][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[71][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[72][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[72][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[73][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[73][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[74][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[74][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[75][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[75][1], "0");		// RESERVE
	
	// 7. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[76][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[76][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[77][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[77][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[78][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[78][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[79][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[79][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[80][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[80][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[81][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[81][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[82][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[82][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[83][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[83][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[84][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[84][1], "0");		// RESERVE */
	
	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[85][0], "67");		// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[1].buttonCoords[85][1], "67");
	
	
	
	
	
	
	
	
	
	
	
	
	

	// Initialization of 7" PPT50 (KOORDINATEN!!!!)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].name, "PPT50");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[2].size = 7;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[0][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[1][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[1][1], "35"); 		// Stress Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[2][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[2][1], "55"); 		// PDF small
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[3][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[3][1], "70"); 		// PDF Page Small Native 
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[4][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[4][1], "85"); 		// PDF Page Big
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[5][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[5][1], "105");		// Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[6][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[6][1], "120");		// CheckBox Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[7][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[7][1], "145");	 	// DateTime Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[8][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[8][1], "175");	 	// DateTIME Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[9][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[9][1], "210"); 		// Ellipse Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[10][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[10][1], "240"); 		// Image Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[11][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[11][1], "265"); 		// ImageList Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[12][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[12][1], "290");	 	// Label Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[13][0], "30");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[13][1], "315");	 	// LanguageSelector Page
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[14][0], "85"); 
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[14][1], "35"); 		// Line Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[15][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[15][1], "55"); 		// Login Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[16][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[16][1], "70"); 		// LoginButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[17][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[17][1], "85"); 		// LoginInfo Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[18][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[18][1], "105"); 		// LogoutButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[19][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[19][1], "120"); 		// Measurement System Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[20][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[20][1], "145"); 		// Momentary Push Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[21][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[21][1], "175"); 		// Navigation Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[22][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[22][1], "210"); 		// NavigationBar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[23][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[23][1], "240"); 		// Numeric Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[24][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[24][1], "265"); 		// Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[25][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[25][1], "290"); 		// Progress Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[26][0], "85");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[26][1], "315"); 		// Pushbutton Page
	
	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[27][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[27][1], "35"); 		// Rectangle Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[28][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[28][1], "55"); 		// Text Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[29][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[29][1], "70"); 		// Text Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[30][0], "150");			
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[30][1], "85"); 		// Toggle Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[31][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[31][1], "105"); 		//  Bar Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[32][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[32][1], "120"); 		//  Bar Chart Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[33][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[33][1], "145"); 		//  Basic Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[34][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[34][1], "175"); 		//  Button Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[35][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[35][1], "210"); 		//  Drop Down Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[36][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[36][1], "240"); 		//  Group Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[37][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[37][1], "265"); 		//  Linear Gauge Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[38][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[38][1], "290"); 		//  List Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[39][0], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[39][1], "315"); 		//  Password Page

	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[40][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[40][1], "35");		// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[41][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[41][1], "55");		// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[42][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[42][1], "70");		// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[43][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[43][1], "85");		// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[44][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[44][1], "105");		// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[45][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[45][1], "120");		// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[46][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[46][1], "145");		// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[47][0], "245");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[47][1], "175");		// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[48][0], "240");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[48][1], "200");		// Favorite Watch Page!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[49][0], "235");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[49][1], "225");		// Fly Out Page!!!!!!!!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[50][0], "230");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[50][1], "250");		// Line Chart Page!!!!!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[51][0], "230");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[51][1], "275");		// Online Chart Page!!!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[52][0], "230");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[52][1], "300");		// Timeline Page!!!!!!!!!!!!!!
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[53][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[53][1], "35");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[54][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[54][1], "55");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[55][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[55][1], "70");		// Performance Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[56][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[56][1], "85");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[57][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[57][1], "105");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[58][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[58][1], "120");		// Ladder Editor Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[59][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[59][1], "145");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[60][0], "330");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[60][1], "175");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[61][0], "320");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[62][1], "200");		// Profile Generator Page!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[63][0], "315");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[63][1], "220");		// Radial Slider Page!!!!!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[64][0], "310");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[64][1], "245");		// Sequencer Page!!!!!!!!!!!!!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[65][0], "300");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[65][1], "265");		// Table Item Image List Page!!!!
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[66][0], "300");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[66][1], "290");		// VNC Viewer Page!!!!!!!!!!!!!!!
	
	// 6. Reihe
/*	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[67][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[67][1], "35");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[68][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[68][1], "55");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[69][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[69][1], "70");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[70][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[70][1], "85");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[71][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[71][1], "105");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[72][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[72][1], "120");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[73][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[73][1], "145");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[74][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[74][1], "175");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[75][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[75][1], "210");		// RESERVE
	
	// 7. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[76][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[76][1], "35");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[77][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[77][1], "55");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[78][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[78][1], "70");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[79][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[79][1], "85");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[80][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[80][1], "105");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[81][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[81][1], "120");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[82][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[82][1], "145");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[83][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[83][1], "175");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[84][0], "490");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[84][1], "210");		// RESERVE */
	
	
	// MAIN PAGE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[67][0], "10");			// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[2].buttonCoords[67][1], "10");


	
	
	
	
	
	
	

	// Initialization of 10" Linux-MP (1280 x 800)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].name, "MP_Linux");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[3].size = 10;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[0][0], "0"); 		// No Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[1][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[1][1], "106");		// Stress Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[2][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[2][1], "156");		// PDF Page Small
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[3][0], "90");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[3][1], "206");		// PDF Page Small Native
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[4][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[4][1], "256");		// PDF Page Big
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[5][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[5][1], "306");		// Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[6][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[6][1], "356");		// CheckBox Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[7][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[7][1], "406");		// DateTime Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[8][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[8][1], "456");		// DateTIME Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[9][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[9][1], "506");		// Ellipse Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[10][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[10][1], "556");		// Image Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[11][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[11][1], "606");		// ImageList Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[12][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[12][1], "656");		// Label Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[13][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[13][1], "706");		// LanguageSelector Page	
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[14][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[14][1], "106");		// Line Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[15][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[15][1], "156");		// Login Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[16][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[16][1], "206");		// LoginButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[17][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[17][1], "256");		// LoginInfo Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[18][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[18][1], "306");		// LogoutButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[19][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[19][1], "356");		// Measurement System Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[20][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[20][1], "406");		// Momentary Push Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[21][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[21][1], "456");		// Navigation Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[22][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[22][1], "506");		// NavigationBar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[23][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[23][1], "556");		// Numeric Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[24][0], "250");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[24][1], "606");		// Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[25][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[25][1], "656");		// Progress Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[26][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[26][1], "706");		// Pushbutton Page

	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[27][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[27][1], "106");		// Rectangle Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[28][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[28][1], "156");		// Text Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[29][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[29][1], "206");		// Text Output Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[30][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[30][1], "256");		// Toggle Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[31][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[31][1], "306");		// Bar Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[32][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[32][1], "356");		// Bar Chart Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[33][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[33][1], "406");		// Basic Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[34][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[34][1], "456");		// Button Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[35][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[35][1], "506");		// Drop Down Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[36][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[36][1], "556");		// Group Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[37][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[37][1], "606");		// Linear Gauge Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[38][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[38][1], "656");		// List Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[39][0], "410");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[39][1], "706");		// Password Page
	
	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[40][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[40][1], "106");		// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[41][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[41][1], "156");		// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[42][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[42][1], "206");		// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[43][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[43][1], "256");		// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[44][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[44][1], "306");		// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[45][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[45][1], "356");		// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[46][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[46][1], "406");		// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[47][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[47][1], "456");		// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[48][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[48][1], "506");		// Favorite Watch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[49][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[49][1], "556");		// Fly Out Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[50][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[50][1], "606");		// Line Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[51][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[51][1], "656");		// Online Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[52][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[52][1], "706");		// Timeline Page
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[53][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[53][1], "106");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[54][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[54][1], "156");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[55][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[55][1], "206");		// Performance Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[56][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[56][1], "256");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[57][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[57][1], "306");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[58][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[58][1], "456");		// Ladder Editor Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[59][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[59][1], "405");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[60][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[60][1], "456");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[61][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[62][1], "506");		// Profile Generator Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[63][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[63][1], "556");		// Radial Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[64][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[64][1], "606");		// Sequencer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[65][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[65][1], "656");		// Table Item Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[66][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[66][1], "706");		// VNC Viewer Page
	
	// 6. Reihe
	/*strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[67][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[67][1], "106");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[68][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[68][1], "156");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[69][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[69][1], "206");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[70][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[70][1], "256");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[71][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[71][1], "306");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[72][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[72][1], "356");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[73][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[73][1], "406");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[74][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[74][1], "456");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[75][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[75][1], "506");		// RESERVE
	
	// 7. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[76][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[76][1], "106");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[77][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[77][1], "156");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[78][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[78][1], "206");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[79][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[79][1], "256");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[80][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[80][1], "306");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[81][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[81][1], "356");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[82][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[82][1], "406");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[83][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[83][1], "456");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[84][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[84][1], "506");		// RESERVE */
	
	
	// MAIN PAGE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[67][0], "10");			// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[3].buttonCoords[67][1], "10");

	
	
	
	
	
	
	
	
	
	// Initialization of 10" Win-MP (1280 x 800) (FERTIG)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].name, "MP_Win");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[4].size = 10;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[0][0], "0"); 		// No Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[1][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[1][1], "106");		// Stress Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[2][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[2][1], "156");		// PDF Page Small
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[3][0], "90");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[3][1], "206");		// PDF Page Small Native
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[4][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[4][1], "256");		// PDF Page Big
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[5][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[5][1], "306");		// Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[6][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[6][1], "356");		// CheckBox Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[7][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[7][1], "406");		// DateTime Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[8][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[8][1], "456");		// DateTIME Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[9][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[9][1], "506");		// Ellipse Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[10][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[10][1], "556");		// Image Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[11][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[11][1], "606");		// ImageList Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[12][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[12][1], "656");		// Label Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[13][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[13][1], "706");		// LanguageSelector Page	
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[14][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[14][1], "106");		// Line Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[15][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[15][1], "156");		// Login Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[16][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[16][1], "206");		// LoginButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[17][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[17][1], "256");		// LoginInfo Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[18][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[18][1], "306");		// LogoutButton Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[19][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[19][1], "356");		// Measurement System Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[20][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[20][1], "406");		// Momentary Push Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[21][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[21][1], "456");		// Navigation Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[22][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[22][1], "506");		// NavigationBar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[23][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[23][1], "556");		// Numeric Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[24][0], "250");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[24][1], "606");		// Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[25][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[25][1], "656");		// Progress Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[26][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[26][1], "706");		// Pushbutton Page

	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[27][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[27][1], "106");		// Rectangle Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[28][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[28][1], "156");		// Text Input Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[29][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[29][1], "206");		// Text Output Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[30][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[30][1], "256");		// Toggle Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[31][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[31][1], "306");		// Bar Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[32][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[32][1], "356");		// Bar Chart Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[33][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[33][1], "406");		// Basic Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[34][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[34][1], "456");		// Button Bar Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[35][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[35][1], "506");		// Drop Down Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[36][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[36][1], "556");		// Group Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[37][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[37][1], "606");		// Linear Gauge Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[38][0], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[38][1], "656");		// List Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[39][0], "410");	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[39][1], "706");		// Password Page
	
	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[40][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[40][1], "106");		// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[41][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[41][1], "156");		// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[42][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[42][1], "206");		// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[43][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[43][1], "256");		// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[44][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[44][1], "306");		// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[45][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[45][1], "356");		// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[46][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[46][1], "406");		// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[47][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[47][1], "456");		// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[48][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[48][1], "506");		// Favorite Watch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[49][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[49][1], "556");		// Fly Out Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[50][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[50][1], "606");		// Line Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[51][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[51][1], "656");		// Online Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[52][0], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[52][1], "706");		// Timeline Page
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[53][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[53][1], "106");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[54][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[54][1], "156");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[55][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[55][1], "206");		// Performance Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[56][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[56][1], "256");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[57][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[57][1], "306");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[58][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[58][1], "456");		// Ladder Editor Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[59][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[59][1], "405");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[60][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[60][1], "456");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[61][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[62][1], "506");		// Profile Generator Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[63][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[63][1], "556");		// Radial Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[64][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[64][1], "606");		// Sequencer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[65][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[65][1], "656");		// Table Item Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[66][0], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[66][1], "706");		// VNC Viewer Page
	
	// 6. Reihe
	/*strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[67][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[67][1], "106");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[68][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[68][1], "156");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[69][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[69][1], "206");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[70][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[70][1], "256");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[71][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[71][1], "306");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[72][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[72][1], "356");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[73][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[73][1], "406");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[74][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[74][1], "456");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[75][0], "900");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[75][1], "506");		// RESERVE
	
	// 7. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[76][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[76][1], "106");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[77][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[77][1], "156");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[78][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[78][1], "206");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[79][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[79][1], "256");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[80][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[80][1], "306");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[81][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[81][1], "356");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[82][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[82][1], "406");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[83][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[83][1], "456");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[84][0], "1060");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[84][1], "506");		// RESERVE */
	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[67][0], "10");			// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[4].buttonCoords[67][1], "10");
	
	
	
	
	
	
	
	
	// Initialization of 15,6" PPC2100 ArWin (FERTIG)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].name, "PPC2100Win");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[5].size = 15;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[0][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[1][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[1][1], "105");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[2][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[2][1], "160");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[3][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[3][1], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[4][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[4][1], "260");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[5][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[5][1], "310");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[6][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[6][1], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[7][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[7][1], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[8][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[8][1], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[9][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[9][1], "520");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[10][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[10][1], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[11][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[11][1], "620");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[12][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[12][1], "670");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[13][0], "90");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[13][1], "720");
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[14][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[14][1], "105");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[15][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[15][1], "160");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[16][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[16][1], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[17][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[17][1], "260");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[18][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[18][1], "310");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[19][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[19][1], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[20][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[20][1], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[21][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[21][1], "160");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[22][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[22][1], "520");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[23][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[23][1], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[24][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[24][1], "620");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[25][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[25][1], "670");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[26][0], "250");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[26][1], "720");
	
	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[27][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[27][1], "105");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[28][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[28][1], "160");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[29][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[29][1], "200");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[30][0], "415");			
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[30][1], "260");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[31][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[31][1], "310");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[32][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[32][1], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[33][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[33][1], "410");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[34][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[34][1], "460");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[35][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[35][1], "520");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[36][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[36][1], "570");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[37][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[37][1], "620");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[38][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[38][1], "670");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[39][0], "415");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[39][1], "720");
	
	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[40][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[40][1], "106");		// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[41][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[41][1], "160");		// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[42][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[42][1], "205");		// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[43][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[43][1], "256");		// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[44][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[44][1], "306");		// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[45][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[45][1], "356");		// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[46][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[46][1], "410");		// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[47][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[47][1], "460");		// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[48][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[48][1], "515");		// Favorite Watch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[49][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[49][1], "570");		// Fly Out Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[50][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[50][1], "620");		// Line Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[51][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[51][1], "670");		// Online Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[52][0], "585");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[52][1], "720");		// Timeline Page
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[53][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[53][1], "105");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[54][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[54][1], "160");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[55][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[55][1], "205");		// Performance Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[56][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[56][1], "256");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[57][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[57][1], "306");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[58][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[58][1], "356");		// Ladder Editor Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[59][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[59][1], "410");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[60][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[60][1], "463");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[61][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[62][1], "515");		// Profile Generator Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[63][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[63][1], "570");		// Radial Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[64][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[64][1], "620");		// Sequencer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[65][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[65][1], "670");		// Table Item Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[66][0], "750");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[66][1], "720");		// VNC Viewer Page
	
	// 6. Reihe (noch nicht kontrolliert)
	/*strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[67][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[67][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[68][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[68][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[69][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[69][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[70][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[70][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[71][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[71][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[72][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[72][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[73][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[73][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[74][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[74][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[75][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[75][1], "0");		// RESERVE
	
	// 7. Reihe (noch nicht kontrolliert)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[76][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[76][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[77][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[77][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[78][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[78][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[79][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[79][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[80][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[80][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[81][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[81][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[82][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[82][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[83][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[83][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[84][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[84][1], "0");		// RESERVE */

	// MAINPAGE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[67][0], "10");		// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[5].buttonCoords[67][1], "10");
	
	
	
	
	
	
	
	
	
	
	
	
	
	// Initialization of 18,5 PPC910 ArWin (FERTIG)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].name, "PPC910Win");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].arduinoIp, "10.0.30.22");
	gMpvPerfTest.T_PageChange.mpVclient[6].size = 18;
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[0][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[0][1], "0");
	
	// 1. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[1][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[1][1], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[2][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[2][1], "220");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[3][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[3][1], "290");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[4][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[4][1], "365");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[5][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[5][1], "435");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[6][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[6][1], "510");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[7][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[7][1], "580");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[8][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[8][1], "650");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[9][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[9][1], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[10][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[10][1], "800");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[11][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[11][1], "870");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[12][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[12][1], "950");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[13][0], "120");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[13][1], "1015");
	
	// 2. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[14][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[14][1], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[15][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[15][1], "220");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[16][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[16][1], "290");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[17][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[17][1], "365");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[18][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[18][1], "435");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[19][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[19][1], "510");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[20][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[20][1], "580");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[21][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[21][1], "650");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[22][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[22][1], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[23][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[23][1], "800");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[24][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[24][1], "870");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[25][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[25][1], "950");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[26][0], "360");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[26][1], "1015");
	
	// 3. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[27][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[27][1], "150");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[28][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[28][1], "225");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[29][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[29][1], "295");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[30][0], "590");			
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[30][1], "365");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[31][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[31][1], "435");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[32][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[32][1], "510");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[33][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[33][1], "580");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[34][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[34][1], "650");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[35][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[35][1], "730");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[36][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[36][1], "800");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[37][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[37][1], "870");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[38][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[38][1], "940");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[39][0], "590");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[39][1], "1015");
	
	// 4. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[40][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[40][1], "150");		// Radial Gauge Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[41][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[41][1], "225");		// Radio Button Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[42][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[42][1], "295");		// Radio Button Group Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[43][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[43][1], "365");		// Tab Control Page	
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[44][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[44][1], "435");		// Tab Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[45][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[45][1], "510");		// Table Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[46][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[46][1], "580");		// Table Item Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[47][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[47][1], "650");		// Toggle Switch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[48][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[48][1], "730");		// Favorite Watch Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[49][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[49][1], "800");		// Fly Out Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[50][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[50][1], "870");		// Line Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[51][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[51][1], "940");		// Online Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[52][0], "825");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[52][1], "1015");		// Timeline Page
	
	// 5. Reihe
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[53][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[53][1], "150");		// Video Player Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[54][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[54][1], "225");		// Web Viewer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[55][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[55][1], "295");		// Performance Numeric Output Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[56][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[56][1], "365");		// Alarm List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[57][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[57][1], "435");		// Flex Box Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[58][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[58][1], "510");		// Ladder Editor Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[59][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[59][1], "580");		// Paper Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[60][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[60][1], "650");		// Pie Chart Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[61][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[62][1], "730");		// Profile Generator Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[63][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[63][1], "800");		// Radial Slider Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[64][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[64][1], "870");		// Sequencer Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[65][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[65][1], "940");		// Table Item Image List Page
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[66][0], "1055");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[66][1], "1015");		// VNC Viewer Page
	
	// 6. Reihe (noch nicht kontrolliert)
/*	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[67][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[67][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[68][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[68][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[69][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[69][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[70][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[70][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[71][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[71][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[72][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[72][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[73][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[73][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[74][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[74][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[75][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[75][1], "0");		// RESERVE
	
	// 7. Reihe (noch nicht kontrolliert)
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[76][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[76][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[77][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[77][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[78][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[78][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[79][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[79][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[80][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[80][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[81][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[81][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[82][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[82][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[83][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[83][1], "0");		// RESERVE
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[84][0], "0");
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[84][1], "0");		// RESERVE */

	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[67][0], "10");		// MAIN_PAGE	970 - 75
	strcpy((char*)&gMpvPerfTest.T_PageChange.mpVclient[6].buttonCoords[67][1], "10");
}








void _CYCLIC ProgramCyclic(void)
{	
	switch(step)
	{
		case WAIT_FOR_CMD:	// Wait for move and click command
			gMpvPerfTest.T_PageChange.moveToClicked = 0;
			if( gMpvPerfTest.T_PageChange.moveToCmd == 1 )
			{
				gMpvPerfTest.T_PageChange.moveToCmd = 0;
				step = OPEN_UDP;
			}
			break;
		
		case OPEN_UDP:	// Open UDP port
			UdpOpen_0.pIfAddr = 0;
			UdpOpen_0.port = 8888;			
			UdpOpen_0.enable = 1;
			UdpOpen(&UdpOpen_0);
		
			if( UdpOpen_0.status == ERR_OK )
			{
				udpIdent = UdpOpen_0.ident;
				step = SEND_X;
			}
			else if( UdpOpen_0.status != ERR_FUB_BUSY )
			{
				step = 777;
			}
			
			break;
			
		case SEND_X:	// send X coordinates to Arduino Leonardo
			UdpSend_0.ident = udpIdent;
			UdpSend_0.pHost = (UDINT)&gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].arduinoIp;
			UdpSend_0.port = 8888;
			UdpSend_0.pData = (UDINT)&gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].buttonCoords[gMpvPerfTest.T_PageChange.moveToPage][0];
			UdpSend_0.datalen = sizeof(gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].buttonCoords[gMpvPerfTest.T_PageChange.moveToPage][0]);
			UdpSend_0.enable = 1;
			UdpSend(&UdpSend_0);

			if( UdpSend_0.status == ERR_OK )
			{
				step = RECEIVE_X_ACK;
			}
			else if( UdpSend_0.status != ERR_FUB_BUSY )
			{
				step = 778;
			}
			
			break;
		
		case RECEIVE_X_ACK:	// Wait for response from Arduino Leonardo
			UdpRecv_0.ident = udpIdent;
			UdpRecv_0.pData = (UDINT)&recvString;
			UdpRecv_0.datamax = sizeof(recvString);
			UdpRecv_0.enable = 1;
			UdpRecv(&UdpRecv_0);
		
			if( UdpRecv_0.status == ERR_OK )
			{
				waitCounter = 0;
			
				if( strcmp((char*)&recvString, "receive") == 0 )				
					step = SEND_Y_CLICK;
			}
			else if( UdpRecv_0.status != ERR_FUB_BUSY && UdpRecv_0.status != udpERR_NO_DATA )
			{
				step = 779;
			}
			else if( waitCounter >= 3000 )
			{
				waitCounter = 0;
				step = CLOSE_UDP;
			}
			else
				waitCounter++;
			
			strcpy( (char*)&recvString, "");
			break;
		
		case SEND_Y_CLICK:	// Send Y coordinates to Arduino Leonardo, then it clicks automatically
			UdpSend_0.ident = udpIdent;
			UdpSend_0.pHost = (UDINT)&gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].arduinoIp;
			UdpSend_0.port = 8888;
			UdpSend_0.pData = (UDINT)&gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].buttonCoords[gMpvPerfTest.T_PageChange.moveToPage][1];
			UdpSend_0.datalen = sizeof(gMpvPerfTest.T_PageChange.mpVclient[gMpvPerfTest.T_PageChange.clientIndex].buttonCoords[gMpvPerfTest.T_PageChange.moveToPage][1]);
			UdpSend_0.enable = 1;
			UdpSend(&UdpSend_0);

			if( UdpSend_0.status == ERR_OK )
			{
				step = RECEIVE_CLICK_ACK;
			}
			else if( UdpSend_0.status != ERR_FUB_BUSY )
			{
				step = 780;
			}
			
			break;
		
		case RECEIVE_CLICK_ACK:	// Wait for click response from Arduino Leonardo
			UdpRecv_0.ident = udpIdent;
			UdpRecv_0.pData = (UDINT)&recvString;
			UdpRecv_0.datamax = sizeof(recvString);
			UdpRecv_0.enable = 1;
			UdpRecv(&UdpRecv_0);
		
			if( UdpRecv_0.status == ERR_OK )
			{
				if( strcmp((char*)&recvString, "clicked") == 0 )
				{
					gMpvPerfTest.T_PageChange.moveToClicked = 1;	// set clicked-flag
					step = CLOSE_UDP;
				}
			}
			else if( UdpRecv_0.status != ERR_FUB_BUSY && UdpRecv_0.status != udpERR_NO_DATA )
			{
				step = 781;
			}
			else if( waitCounter >= 3000 )
			{
				waitCounter = 0;
				step = CLOSE_UDP;
			}
			else
				waitCounter++;
			
			strcpy( (char*)&recvString, "");			
			break;
		
		case CLOSE_UDP:	// close UDP port
			UdpClose_0.ident = udpIdent;
			UdpClose_0.enable = 1;
			UdpClose(&UdpClose_0);

			if( UdpClose_0.status == ERR_OK )
			{
				step = WAIT_FOR_CMD;
			}
			else if( UdpClose_0.status != ERR_FUB_BUSY )
			{
				step = 782;
			}
			
			break;
		
	}
}

void _EXIT ProgramExit(void)
{
	// Insert code here 

}

