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
	/****************************************************************************************/
	/* Name des Testaufbaus, ueber welchen der Aufbau eindeutig zugewiesen werden kann		*/
	/****************************************************************************************/
	brsstrcpy( (UDINT)gMasterConfig.TestSystemName, (UDINT)"A30_MappView_Performance_Test" );	// configure this parameter manually
	
	/****************************************************************************************/
	/* IF, über welche das Testnetzwerk erreichbar ist,zB IF2(Ethernet) oder IF3 (Powerlink)*/
	/****************************************************************************************/
	brsstrcpy( (UDINT)&gMasterConfig.TestNetworkIf, (UDINT)"IF2" );						// MANUAL CONFIGURATION
	
	/* sollen die CPUs parallel oder nach einander gestartet werden */
	gMasterConfig.ParallelRun.bEnable = 0;										// MANUAL CONFIGURATION
	/* Einschaltverzögerung der CPUs bei Parallelmode */
	gMasterConfig.ParallelRun.SwitchOnDelay_ms = 500;		
	
	/****************************************************************************************/
	/* nach einem Rebootcommando wird die CPU automatisch nach einem Connection-Timeout neu gestartet (Powerfail) */
	gMasterConfig.Connection.bAutoRebootAfterTimeOut = 1;						// MANUAL CONFIGURATION	
	/* wie oft soll ein Neustart versucht werden */
	gMasterConfig.Connection.AutoRebootCnt = 2;			// 0...Unendlich		// MANUAL CONFIGURATION	
	/* wie oft darf während des ganzen Tests ein automatischer Neustart gemacht werden */
	gMasterConfig.Connection.MaxCntAutoReboot = 0;		// 0...Unendlich		// MANUAL CONFIGURATION		
	/* Timeout für die Verbindung zu den Cpus während den Tests */	
	gMasterConfig.Connection.TimeOut_ms = 120000000; 	// 2 min

	/****************************************************************************************/
	/* Filedevice auf dieser CPU, auf welchem alle Daten gespeichert werden (root-Verzeichnis) */
	/****************************************************************************************/
	brsstrcpy( (UDINT)&gMasterConfig.FileDeviceName, (UDINT)"root" );
	brsstrcpy( (UDINT)&gMasterConfig.FileDeviceParameter, (UDINT)"/DEVICE=F:\\" );		// MANUAL CONFIGURATION
	/* Ergebnisordner */
	brsstrcpy( (UDINT)&gMasterConfig.LogDir, (UDINT)"Results" );	
		
	/****************************************************************************************/
	/* Anmeldedaten Server						 											*/
	/****************************************************************************************/
	/* IP Adresse/Host des Servers */
	brsstrcpy( (UDINT)&gMasterConfig.CredentialsServer.Host, (UDINT)"172.19.21.17");					// Default: 0 -> otherwise configure this parameter manually
			
	/****************************************************************************************/
	/* soll eine Mail vom Master geschickt werden 											*/
	/****************************************************************************************/
	gMasterConfig.Mail.bEnable = 1;																		// Default: 0 -> otherwise configure this parameter manually
	/* Automatische Mailserver Daten-Ermittlung */
	gMasterConfig.Mail.bGetServerCredentials = 1;
	/* Mail Server IP */
	//	brsstrcpy( (UDINT)&gMasterConfig.Mail.ServerIP, (UDINT)"192.168.112.26");							// Default: '' -> otherwise configure this parameter manually
	//	brsstrcpy( (UDINT)&gMasterConfig.Mail.ServerHostName, (UDINT)"extmail.br-automation.com");			// Default: extmail.br-automation.com -> otherwise configure this parameter manually
	/* Mail-Empfaenger */
	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[0], (UDINT)"alexander.wimmer2@br-automation.com");	// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[1], (UDINT)"");
	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[2], (UDINT)"");
	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[3], (UDINT)"");
	
	/************************************************************************************************************************/
	/* Freier Speicher auf der CF 																							*/
	/************************************************************************************************************************/
	/* Mindestgröße des freien Speicher(Byte) auf der CF bzw am Filedevice (gTestConfig.FileDeviceParameter) 
		 0 -> Abfrage ist deaktiviert */
	gTestConfig.MemCheck.MinMemSize = 1000000;										// MANUAL CONFIGURATION

	/************************************************************************************************************************/
	/* Visualisierung																										*/
	/************************************************************************************************************************/
	gMasterConfig.Visu.UsedPlatform = PlatForm_mappView;									// Default: Platform_VC -> otherwise configure this parameter manually
	/* Name der Visualisierung in der Softwarekonfiguration */
	brsstrcpy( (UDINT)&gMasterConfig.Visu.VisuName , (UDINT)"Visu_T");						// MANUAL CONFIGURATION	
	/* Visualisierung nach einer bestimmten Zeit sperren */
	gMasterConfig.Visu.Lock.bEnable = 1;										// MANUAL CONFIGURATION	
	/* Passwort */
	brsstrcpy( (UDINT)&gMasterConfig.Visu.Lock.Password , (UDINT)"A30gpi");					// MANUAL CONFIGURATION	
	/* Zeit, nach der ohne Touchänderung die Visu gesperrt wird */
	gMasterConfig.Visu.Lock.LockTime_ms = 600000;		// 10 min				// MANUAL CONFIGURATION	

	/************************************************************************************************************************/
	/* CPC Infos																											*/
	/************************************************************************************************************************/
	/* IP Addresse vom CPC -> leere IP-Adresse deaktiviert die Funktion*/
//	brsstrcpy( (UDINT)&gMasterConfig.Cpc.IpAddress , (UDINT)"xxx.xxx.xxx.xxx");				// MANUAL CONFIGURATION	
	brsstrcpy( (UDINT)&gMasterConfig.Cpc.IpAddress , (UDINT)"172.19.30.16");								// MANUAL CONFIGURATION	
	/* Schnittstelle, auf welchem das CPC erreicht wird */
	brsstrcpy( (UDINT)&gMasterConfig.Cpc.If, (UDINT)"IF2" );									// MANUAL CONFIGURATION
	/* Sende-Intervall */	 
	gMasterConfig.Cpc.SendInterval_s = 60;											// MANUAL CONFIGURATION	
				
	/************************************************************************************************************************/
	/* Ablage der Resultate auf dem Netzwerk																				*/
	/************************************************************************************************************************/
	/* */
	gMasterConfig.ResultFile.bGetServerCredentials = 1;
	//	brsstrcpy( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)"/SIP=172.19.xxx.xxx /PROTOCOL=cifs /SHARE=TestResults /USER=lokal_gpi /PASSWORD=lokal_gpi" );
	//	brsstrcpy( (UDINT)&gMasterConfig.ResultFile.DevLinkParameter, (UDINT)"/SNAME=ategge4395.br-automation.co.at /PROTOCOL=cifs /SHARE=TestResults /USER=lokal_gpi /PASSWORD=lokal_gpi" );

	/* */
	//	brsstrcpy( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\\\172.18.3.254\\TestResults\\" );
	//	brsstrcpy( (UDINT)&gMasterConfig.ResultFile.MailPath, (UDINT)"\\\\ategge4395.br-automation.co.at\\TestResults\\" );	
	
	/************************************************************************************************/
	// MANUAL CONFIGURATION // MANUAL CONFIGURATION // MANUAL CONFIGURATION // MANUAL CONFIGURATION 	
	/************************************************************************************************/
	
	/* 	*****************************************************************************************
		Hier werden alle Testlinge/Testteilnehmer angelegt 
		Diese ist notwendig, das die MasterCPU über die Clients bescheid weis.
		
		!!! Es muss darauf geachtet werden, das die CPU-Namen mit dem im DO zusammenpasst !!!

		Konstante CNT_TEST_CPU in Global.var beachten ( Maximale Anzahl der Testteilnehmer )
				
		******************************************************************************************
	*/
	
	
	// 1. DO
	
	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[0].CpuName, (UDINT)"CP1_CP3687X");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[0].Description, (UDINT)"mappView-Server #01: X20CP3687X");
	//	gMasterConfig.Cpu[0].bDo im IO-Map dem richtigen Ausgang zuweisen
	
	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[1].CpuName, (UDINT)"CP2_CP1382");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[1].Description, (UDINT)"mappView-Server #02: X20CP1382");
	//	gMasterConfig.Cpu[2].bDo im IO-Map dem richtigen Ausgang zuweisen
	
	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[2].CpuName, (UDINT)"CP3_APC910");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[2].Description, (UDINT)"mappView-Server #03: 5PC900.TS77-08");
	//	gMasterConfig.Cpu[3].bDo im IO-Map dem richtigen Ausgang zuweisen
	
	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[3].CpuName, (UDINT)"CP4_APC2200");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[3].Description, (UDINT)"mappView-Server #04: 5PC2100.BY01-000");
	//	gMasterConfig.Cpu[4].bDo im IO-Map dem richtigen Ausgang zuweisen

	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[4].CpuName, (UDINT)"CP5_CP0484");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[4].Description, (UDINT)"mappView-Server #05: X20CP0484");
	//	gMasterConfig.Cpu[5].bDo im IO-Map dem richtigen Ausgang zuweisen

	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[5].CpuName, (UDINT)"CP6_PPC50");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[5].Description, (UDINT)"mappView-Server #06: 4PPC50");
	//	gMasterConfig.Cpu[8].bDo im IO-Map dem richtigen Ausgang zuweisen
	
	/* Konfiguration der verfügbaren Test-CPUs */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[6].CpuName, (UDINT)"CP7_PPC80");							// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[6].Description, (UDINT)"mappView-Server #07: 4PPC80");
	//	gMasterConfig.Cpu[9].bDo im IO-Map dem richtigen Ausgang zuweisen
		
	
	// 2.DO
	
//	/* Konfiguration der verfügbaren Test-CPUs */
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[10].CpuName, (UDINT)"C01_T30_10");							// MANUAL CONFIGURATION
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[10].Description, (UDINT)"mappView-Client #01: 6PPT30.101G-20B");
//	//	gMasterConfig.Cpu[0].bDo im IO-Map dem richtigen Ausgang zuweisen 
//	
//	/* Konfiguration der verfügbaren Test-CPUs */
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[11].CpuName, (UDINT)"C02_T50_07");							// MANUAL CONFIGURATION
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[11].Description, (UDINT)"mappView-Client #02: 6PPT50.0702-20B");
//	//	gMasterConfig.Cpu[1].bDo im IO-Map dem richtigen Ausgang zuweisen 
//	
//	/* Konfiguration der verfügbaren Test-CPUs */
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[12].CpuName, (UDINT)"C03_MPwin_10");							// MANUAL CONFIGURATION
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[12].Description, (UDINT)"mappView-Client #03: Mobile Panel mit Windows 7");
//	//	gMasterConfig.Cpu[2].bDo im IO-Map dem richtigen Ausgang zuweisen 
//	
//	/* Konfiguration der verfügbaren Test-CPUs */
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[13].CpuName, (UDINT)"C04_MPlin_07");							// MANUAL CONFIGURATION
//	brsstrcpy( (UDINT)&gMasterConfig.Cpu[13].Description, (UDINT)"mappView-Client #04: Mobile Panel (linux-basiert)");
//	//	gMasterConfig.Cpu[3].bDo im IO-Map dem richtigen Ausgang zuweisen 
	

//	 	*****************************************************************************************
//		Hier werden alle IOs angelegt 
//		Was mit den IOs wärend des Test passiert, muss jeder im TestControl bzw UdpCommandFromClient mselber ausprogrammieren
//		Im Template werden die IOs zu TestStart einmal ausgeschalten und wieder eingeschalten (reset)
//		
//		Da das Framework auf gleichzeitigen Test meherere Testlinge ausgelegt ist, 
//		wird die Zuordnung der IO-Knoten über den CPU-Namen gemacht
//		-> !!! keine angegebener CPU-Name bedeutet "Testglobale" IOs (IOs können von allen CPUs geschalten werden) !!!
//		
//		!!! STRUKTURGRÖßE IN GLOBAL.typ beachten !!!
//		******************************************************************************************
	

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[0].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[0].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[0].TestStart.bAutoOn = 0;
	gMasterConfig.IO[0].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[0].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[0].Description, (UDINT)"IO1_PPT30");
//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[0].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[0].AliasIdxFromCpu = 0;
	
	
	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[1].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[1].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[1].TestStart.bAutoOn = 0;
	gMasterConfig.IO[1].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[1].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[1].Description, (UDINT)"IO2_PPC2100-Win7");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[1].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[1].AliasIdxFromCpu = 1;


	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[2].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[2].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[2].TestStart.bAutoOn = 0;
	gMasterConfig.IO[2].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[2].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[2].Description, (UDINT)"IO3_PPT50");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[2].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[2].AliasIdxFromCpu = 2;
	
	
	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[3].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[3].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[3].TestStart.bAutoOn = 0;
	gMasterConfig.IO[3].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[3].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[3].Description, (UDINT)"IO4_MP-Linux");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[3].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[3].AliasIdxFromCpu = 3;
	

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[4].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[4].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[4].TestStart.bAutoOn = 0;
	gMasterConfig.IO[4].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[4].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[4].Description, (UDINT)"IO5_MP-Win");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[4].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[4].AliasIdxFromCpu = 4;

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[5].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[5].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[5].TestStart.bAutoOn = 0;
	gMasterConfig.IO[5].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[5].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[5].Description, (UDINT)"IO6_PPC2100-Win");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[5].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[5].AliasIdxFromCpu = 5;

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[6].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[6].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[6].TestStart.bAutoOn = 0;
	gMasterConfig.IO[6].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[6].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[6].Description, (UDINT)"IO7_PPC910-Win");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[6].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[6].AliasIdxFromCpu = 6;
	
	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[7].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[7].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[7].TestStart.bAutoOn = 0;
	gMasterConfig.IO[7].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[7].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[7].Description, (UDINT)"IO8_PPC50");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[7].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[7].AliasIdxFromCpu = 7;

	

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[28].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[28].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[28].TestStart.bAutoOn = 1;
	gMasterConfig.IO[28].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[28].TestEnd.bAutoOff = 1	;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[28].Description, (UDINT)"IO29_Powerlink-HUB");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[28].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[28].AliasIdxFromCpu = 28;		

		
	
	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[29].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[29].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[29].TestStart.bAutoOn = 1;
	gMasterConfig.IO[29].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[29].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[29].Description, (UDINT)"IO30_BC0083-Photosensoren");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[29].CpuName, (UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[29].AliasIdxFromCpu = 29;		

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[30].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[30].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[30].TestStart.bAutoOn = 1;
	gMasterConfig.IO[30].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[30].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[30].Description, (UDINT)"USB_Switch_PPC2100");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[30].CpuName, (UDINT)"CP7_PPC2100win");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[30].AliasIdxFromCpu = 30;		
	
	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[31].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[31].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang eingeschalten werden */
	gMasterConfig.IO[31].TestStart.bAutoOn = 1;
	gMasterConfig.IO[31].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende ausgeschalten werden */
	gMasterConfig.IO[31].TestEnd.bAutoOff = 1;
	/* Beschreibung für die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.IO[31].Description, (UDINT)"USB_Switch_PPC910");
	//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[31].CpuName, (UDINT)"CP8_PPC910win");
	/* Index, mit welchem der IO-Datenpunkt über ein Kommando angesprochen werden kann (Indizes dürfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[31].AliasIdxFromCpu = 31;		
}


void _CYCLIC SystemConfigCyclic(void)
{
	/* TODO: Add code here */
}

void _EXIT SystemConfigExit(void)
{
	/* TODO: Add code here */
}
