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
#include "string.h"

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT SystemConfigInit(void)
{
	/*****************************************************************************************/
	/* IF, über welche das Testnetzwerk erreichbar ist,zB IF2(Ethernet) oder IF3 (Powerlink) */
	/*****************************************************************************************/
	strcpy( (char*)&gTestConfig.TestNetworkIf, "IF2" );						// MANUAL CONFIGURATION
	/* IP-Adresse des Masters */
	strcpy( (char*)&gTestConfig.MasterIP, "xxx.xxx.xxx.xxx" );				// MANUAL CONFIGURATION
	/* eindeutiger Name der TestCPU zur Identifikationen am Master */
	strcpy( (char*)&gTestConfig.CpuName, "xxxxx" );							// MANUAL CONFIGURATION
			
	/*******************************************************************************************/
	/* Filedevice auf dieser CPU, auf welchem alle Daten gespeichert werden (root-Verzeichnis) */
	/*******************************************************************************************/
	strcpy( (char*)&gTestConfig.FileDeviceName, "root" );
	strcpy( (char*)&gTestConfig.FileDeviceParameter, "/DEVICE=F:\\" );		// MANUAL CONFIGURATION
	/* Ordner, in welchem die durch den Test erstellte Files liegen sollten */
	strcpy( (char*)&gTestConfig.LogDir, "LogFiles" );							
	/* Logfile Name */
	strcpy( (char*)&gLogFileName, (char*)&gTestConfig.LogDir );
	strcat( (char*)&gLogFileName, "/" );							
	strcat( (char*)&gLogFileName, "MyFirstTest.xml" );						// MANUAL CONFIGURATION
	
	/**************************************************************/
	/* soll die TestCPU selbstständig ein Erbegnisfile schicken?  */
	/**************************************************************/
	gTestConfig.Mail.bEnable = 0;
	/* Mailserver-IP */
	strcpy( (char*)&gTestConfig.Mail.ServerIP, "10.43.10.254");
	/* Mail Sender ( nur Buchstaben und Zahlen ) */
	strcpy( (char*)&gTestConfig.Mail.Sender, "MyFirstTest");				// MANUAL CONFIGURATION
	/* Mail-Empfänger */
	strcpy( (char*)&gTestConfig.Mail.Receiver[0], "xxxx.xxxx@br-automation.com" );	// MANUAL CONFIGURATION
	strcpy( (char*)&gTestConfig.Mail.Receiver[1], "" );
	strcpy( (char*)&gTestConfig.Mail.Receiver[2], "" );
	strcpy( (char*)&gTestConfig.Mail.Receiver[3], "" );
	
	/************************************************************************************************************************/
	/* Verhalten der Testcases																								*/
	/************************************************************************************************************************/
	/* Testcases sollen bereits registriert Tests ersetzten ( hilfreich bei der Testerstellung) */
	gTestConfig.TestCase.bOverWriteExisting = 1;									// MANUAL CONFIGURATION
	/* Testcases dürfen parallel gestartet werden */
	gTestConfig.TestCase.bParallelRun = 1;											// MANUAL CONFIGURATION
	
	/************************************************************************************************************************/
	/* Freier Speicher auf der CF 																							*/
	/************************************************************************************************************************/
	/* Mindestgröße des freien Speicher(Byte) auf der CF bzw am Filedevice (gTestConfig.FileDeviceParameter) */
	gTestConfig.MemCheck.MinMemSize = 10000000;										// MANUAL CONFIGURATION

	/************************************************************************************************************************/
	/* Infostruktur füllen fürs LogFile																						*/
	/************************************************************************************************************************/
	/* Stylesheet Name */
	strcpy( (char*)&gInfoStruct.XSL_FileName, (char*)"Testcase.xsl");
	/* CPU-Typ ermitteln */
	GetCpuType( (UDINT)&gInfoStruct.CPU_Type);
	/* Tester*/
	strcpy( (char*)&gInfoStruct.Tester, (char*)&gBuildInfo.GPI_AS_H_Win_User);
	/* Windows Version */
	strcpy( (char*)&gInfoStruct.WindowsVersion, (char*)&gBuildInfo.GPI_AS_H_WinVersion);
	/* AS Version */
	strcpy( (char*)&gInfoStruct.AS_Version, (char*)&gBuildInfo.GPI_AS_H_Version);
	/* Windows Sprache */
	strcpy( (char*)&gInfoStruct.WindowsLanguage, (char*)&gBuildInfo.GPI_AS_H_WinLanguage);

	/* Runtime Version ermitteln */
	GetRuntimeVersion( (UDINT)&gInfoStruct.Version);
	/* Beschreibung */
	strcpy( (char*)&gInfoStruct.Description, (char*)"MyFirstTest");				// MANUAL CONFIGURATION	
				
}

void _CYCLIC SystemConfigCyclic(void)
{
	/* TODO: Add code here */
}

void _EXIT SystemConfigExit(void)
{
	/* TODO: Add code here */
}
