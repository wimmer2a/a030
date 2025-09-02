/********************************************************************
 * COPYRIGHT -- Bernecker + Rainer
 ********************************************************************
 * Program: Config_Template
 * File: Config_Template.c
 * Author: kreilg
 ********************************************************************
 * Implementation of program Config_Template
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT SystemConfigInit(void)
{
	gmpvPerfTest.T_PageChangeNew.PAGE_CYCLES = 3;
	gmpvPerfTest.T_PageChangeNew.ServerIsClient = 0;
	gmpvPerfTest.T_PageChangeNew.stresslevel[0].level = 10;
	gmpvPerfTest.T_PageChangeNew.stresslevel[0].testMe = 1;
	gmpvPerfTest.T_PageChangeNew.stresslevel[1].level = 40;
	gmpvPerfTest.T_PageChangeNew.stresslevel[1].testMe = 0;
	gmpvPerfTest.T_PageChangeNew.stresslevel[2].level = 70;
	gmpvPerfTest.T_PageChangeNew.stresslevel[2].testMe = 0;
	gmpvPerfTest.T_PageChangeNew.Client_testMe[0] = 0;
	gmpvPerfTest.T_PageChangeNew.Client_testMe[1] = 1;
	gmpvPerfTest.T_PageChangeNew.Client_testMe[2] = 1;
	gmpvPerfTest.T_PageChangeNew.Client_testMe[3] = 0;
	gmpvPerfTest.T_PageChangeNew.Client_testMe[4] = 0;
	
	/*****************************************************************************************/
	/* IF, �ber welche das Testnetzwerk erreichbar ist,zB IF2(Ethernet) oder IF3 (Powerlink) */
	/*****************************************************************************************/
	brsstrcpy( (UDINT)&gTestConfig.TestNetworkIf, (UDINT)"IF2" );						// MANUAL CONFIGURATION
	/* IP-Adresse des Masters */
	brsstrcpy( (UDINT)&gTestConfig.MasterIP, (UDINT)"172.19.30.20" );				// MANUAL CONFIGURATION
	/* eindeutiger Name der TestCPU zur Identifikationen am Master */
	brsstrcpy( (UDINT)&gTestConfig.CpuName, (UDINT)"CP1_CP3687X" );							// MANUAL CONFIGURATION
			
	/*******************************************************************************************/
	/* Filedevice auf dieser CPU, auf welchem alle Daten gespeichert werden (root-Verzeichnis) */
	/*******************************************************************************************/
	brsstrcpy( (UDINT)&gTestConfig.FileDeviceName, (UDINT)"root" );
	brsstrcpy( (UDINT)&gTestConfig.FileDeviceParameter, (UDINT)"/DEVICE=F:\\" );		// MANUAL CONFIGURATION
	/* Ordner, in welchem die durch den Test erstellte Files liegen sollten */
	brsstrcpy( (UDINT)&gTestConfig.LogDir, (UDINT)"LogFiles" );							
	/* Logfile Name */
	brsstrcpy( (UDINT)&gLogFileName, (UDINT)&gTestConfig.LogDir );
	brsstrcat( (UDINT)&gLogFileName, (UDINT)"/" );							
	brsstrcat( (UDINT)&gLogFileName, (UDINT)"mappView_PerfTest.xml" );						// MANUAL CONFIGURATION

	/************************************************************************************************************************/
	/* Verhalten der Testcases																								*/
	/************************************************************************************************************************/
	/* Testcases sollen bereits registriert Tests ersetzten ( hilfreich bei der Testerstellung) */
	gTestConfig.TestCase.bOverWriteExisting = 1;									// MANUAL CONFIGURATION
	/* Testcases d�rfen parallel gestartet werden */
	gTestConfig.TestCase.bParallelRun = 0;											// MANUAL CONFIGURATION
	
	/************************************************************************************************************************/
	/* Freier Speicher auf der CF 																							*/
	/************************************************************************************************************************/
	/* Mindestgr��e des freien Speicher(Byte) auf der CF bzw am Filedevice (gTestConfig.FileDeviceParameter) */
	gTestConfig.MemCheck.MinMemSize = 10000000;										// MANUAL CONFIGURATION

	/************************************************************************************************************************/
	/* Infostruktur f�llen f�rs LogFile																						*/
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
	/* Windows Sprache */
	brsstrcpy( (UDINT)&gInfoStruct.WindowsLanguage, (UDINT)&gBuildInfo.GPI_AS_H_WinLanguage);

	/* Runtime Version ermitteln */
	GetRuntimeVersion( (UDINT)&gInfoStruct.Version);
	/* Beschreibung */
	brsstrcpy( (UDINT)&gInfoStruct.Description, (UDINT)"Performance Test of mappView components");				// MANUAL CONFIGURATION	
				
}

void _CYCLIC SystemConfigCyclic(void)
{
	/* TODO: Add code here */
}

void _EXIT SystemConfigExit(void)
{
	/* TODO: Add code here */
}
