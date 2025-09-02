/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: Config_Template
 * File: Config_Template.c
 * Author: GPI
 ********************************************************************
 * Implementation of program Config_Template
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT SystemConfigInit(void) 
{
	/****************************************************************************************/
	/* Name des Testaufbaus, ueber welchen der Aufbau eindeutig zugewiesen werden kann		*/
	/****************************************************************************************/
	brsstrcpy( (UDINT)gMasterConfig.TestSystemName, (UDINT)"Axxx_TemplateName" );	// configure this parameter manually

	/****************************************************************************************/
	/* IF, ueber welche das Testnetzwerk erreichbar ist,zB IF2(Ethernet) oder IF3 (Powerlink)*/
	/****************************************************************************************/
//	brsstrcpy( (UDINT)gMasterConfig.TestNetworkIf, (UDINT)"IF2" );					// Default: IF2 -> otherwise configure this parameter manually
	
	/* sollen die CPUs parallel oder nach einander gestartet werden */
//	gMasterConfig.ParallelRun.bEnable = 1;											// Default: 0 -> otherwise configure this parameter manually
	/* Einschaltverzoegerung der CPUs bei Parallelmode */
//	gMasterConfig.ParallelRun.SwitchOnDelay_ms = 500;								// Default: 500 -> otherwise configure this parameter manually
	
	/****************************************************************************************/
	/* nach einem Rebootcommando wird die CPU automatisch nach einem Connection-Timeout neu gestartet (Powerfail) */
	/****************************************************************************************/
//	gMasterConfig.Connection.bAutoRebootAfterTimeOut = 1;							// Default: 1 -> otherwise configure this parameter manually
	/* wie oft soll ein Neustart versucht werden */
//	gMasterConfig.Connection.AutoRebootCnt = 2;						 // 0...Unendlich, Default: 2 -> otherwise configure this parameter manually
	/* wie oft darf waehrend des ganzen Tests ein automatischer Neustart gemacht werden */
//	gMasterConfig.Connection.MaxCntAutoReboot = 10;					 // 0...Unendlich, Default: 10 -> otherwise configure this parameter manually	
	/* Timeout f�r die Verbindung zu den Cpus waehrend den Tests */	
//	gMasterConfig.Connection.TimeOut_ms = 120000; 									// Default: 120000 -> otherwise configure this parameter manually

	/****************************************************************************************/
	/* Filedevice auf dieser CPU, auf welchem alle Daten gespeichert werden (root-Verzeichnis) */
	/****************************************************************************************/
//	brsstrcpy( (UDINT)&gMasterConfig.FileDeviceName, (UDINT)"root" );				// Default: root -> otherwise configure this parameter manually
//	brsstrcpy( (UDINT)&gMasterConfig.FileDeviceParameter, (UDINT)"/DEVICE=F:\\" );	// Default: /DEVICE=F:\\ -> otherwise configure this parameter manually
	/* Ergebnisordner */
//	brsstrcpy( (UDINT)&gMasterConfig.LogDir, (UDINT)"Results" );					// Default: Results -> otherwise configure this parameter manually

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
	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[0], (UDINT)"xxxx.xxxx@br-automation.com");			
//	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[1], (UDINT)"");
//	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[2], (UDINT)"");
//	brsstrcpy( (UDINT)&gMasterConfig.Mail.Receiver[3], (UDINT)"");
	
	/************************************************************************************************************************/
	/* Freier Speicher auf der CF 																							*/
	/************************************************************************************************************************/
	/* Mindestgroesse des freien Speicher(Byte) auf der CF bzw am Filedevice (gTestConfig.FileDeviceParameter) 
		 0 -> Abfrage ist deaktiviert */
//	gMasterConfig.MemCheck.MinMemSizePerCpu = 0;											// Default: 0 -> otherwise configure this parameter manually

	/************************************************************************************************************************/
	/* Visualisierung																										*/
	/************************************************************************************************************************/
//	gMasterConfig.Visu.UsedPlatform = Platform_VC;									// Default: Platform_VC -> otherwise configure this parameter manually
	/* Name der Visualisierung in der Softwarekonfiguration (only VC4) */
//	brsstrcpy( (UDINT)&gMasterConfig.Visu.VisuName ,(UDINT)"Visu_T");				// Default: Visu_T -> otherwise configure this parameter manually
	/* Visualisierung nach einer bestimmten Zeit sperren */
//	gMasterConfig.Visu.Lock.bEnable = 1;											// Default: 1 -> otherwise configure this parameter manually
	/* Passwort */
	brsstrcpy( (UDINT)&gMasterConfig.Visu.Lock.Password ,(UDINT)"123");				// Default: 123 -> otherwise configure this parameter manually
	/* Zeit, nach der ohne Touchaenderung die Visu gesperrt wird (only VC4)*/
//	gMasterConfig.Visu.Lock.LockTime_ms = 300000;		// 5 min					// Default: 300000 -> otherwise configure this parameter manually

	/************************************************************************************************************************/
	/* CPC Infos																											*/
	/************************************************************************************************************************/
	/* IP Addresse vom CPC -> leere IP-Adresse/Hostname deaktiviert die Funktion*/
//	brsstrcpy( (UDINT)&gMasterConfig.Cpc.IpAddress , (UDINT)"xxx.xxx.xxx.xxx");		// Default: '' -> otherwise configure this parameter manually	
	brsstrcpy( (UDINT)&gMasterConfig.Cpc.HostName, (UDINT)"CPCxx.brtst.net");		// Default: CPCxx.brtst.net -> otherwise configure this parameter manually	
	/* Schnittstelle, auf welchem das CPC erreicht wird */
//	brsstrcpy( (UDINT)gMasterConfig.Cpc.If, (UDINT)"IF2" );							// Default: IF2 -> otherwise configure this parameter manually
	/* Sende-Intervall */	 
//	gMasterConfig.Cpc.SendInterval_s = 60;											// Default: 60 -> otherwise configure this parameter manually
				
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

	/************************************************************************************************************************/
	/* Defaultsettings 																										*/
	/************************************************************************************************************************/	
	/* Default-Settings fuer Seriellen Betrieb*/
//	gMasterConfig.DefaultTestSettings.TestCpu.Mode = OneCycle;							// Default: OneCycle -> otherwise configure this parameter manually
//	gMasterConfig.DefaultTestSettings.TestCpu.Repeats = 0;								// Default: 0 -> otherwise configure this parameter manually
//	gMasterConfig.DefaultTestSettings.TestCpu.Duration_h = 0;							// Default: 0 -> otherwise configure this parameter manually
	
	/* Default-Settings fuer parallelen Betrieb*/
//	gMasterConfig.DefaultTestSettings.TestSystem.Mode = SINGLE;							// Default: SINGLE -> otherwise configure this parameter manually
//	gMasterConfig.DefaultTestSettings.TestSystem.Repeats = 0;							// Default: 0 -> otherwise configure this parameter manually
//	gMasterConfig.DefaultTestSettings.TestSystem.Duration_h = 0;						// Default: 0 -> otherwise configure this parameter manually

	/************************************************************************************************/
	// MANUAL CONFIGURATION // MANUAL CONFIGURATION // MANUAL CONFIGURATION // MANUAL CONFIGURATION 	
	/************************************************************************************************/
	
	/* 	*****************************************************************************************
		Hier werden alle Testlinge/Testteilnehmer angelegt 
		Diese ist notwendig, das die MasterCPU ueber die Clients bescheid weis.
		
		!!! Es muss darauf geachtet werden, das die CPU-Namen mit dem im DO zusammenpasst !!!

		Konstante CNT_TEST_CPU in Global.var beachten ( Maximale Anzahl der Testteilnehmer )
				
		******************************************************************************************
	*/
	
	/************************************************************************************************************/
	/* Beispiel-Konfiguration ohne Setups */
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[0].CpuName, (UDINT)"CPxx_Template1");				// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[0].Description, (UDINT)"Template1 TestCPU");		// MANUAL CONFIGURATION
//	gMasterConfig.Cpu[0].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/************************************************************************************************************/
	
	/************************************************************************************************************/
	/* Beispiel-Konfiguration mit mehreren Setups*/
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[1].CpuName, (UDINT)"CPxx_Template2");				// MANUAL CONFIGURATION
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[1].Description, (UDINT)"Template2 TestCPU");		// MANUAL CONFIGURATION
//	gMasterConfig.Cpu[1].bDo im IO-Map dem richtigen Ausgang zuweisen 
	
	gMasterConfig.Cpu[1].Setup[0].bEnable = 1;
	gMasterConfig.Cpu[1].Setup[0].bEnableDefaultValue = 1;
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[1].Setup[0].Name, (UDINT)"Setup1");
	
	gMasterConfig.Cpu[1].Setup[1].bEnable = 1;
	gMasterConfig.Cpu[1].Setup[1].bEnableDefaultValue = 0;
	brsstrcpy( (UDINT)&gMasterConfig.Cpu[1].Setup[1].Name, (UDINT)"Setup2");
	/************************************************************************************************************/


//	gMasterConfig.Cpu[1].bDo im IO-Map dem richtigen Ausgang zuweisen 

	/* 	*****************************************************************************************
		Hier werden alle IOs angelegt 
		Was mit den IOs waerend des Test passiert, muss jeder im TestControl bzw UdpCommandFromClient selber ausprogrammieren
		Im Template werden die IOs zu TestStart einmal ausgeschalten und wieder eingeschalten (reset)
		
		Da das Framework auf gleichzeitigen Test meherere Testlinge ausgelegt ist, 
		wird die Zuordnung der IO-Knoten ueber den CPU-Namen gemacht
		-> !!! keine angegebener CPU-Name bedeutet "Testglobale" IOs (IOs koennen von allen CPUs geschalten werden) !!!
		
		!!! STRUKTURGROESSE IN GLOBAL.typ beachten !!!
		******************************************************************************************
	*/

	/* wird der IO-Datenpunkt verwendet? */
	gMasterConfig.IO[0].bEnable = 1;
	/* soll der Ausgang Invertiert behandelt werden */
	gMasterConfig.IO[0].bInverted = 0;
	/* soll der Datenpunkt automatisch zum Testanfang ein-/ausgeschalten werden */
	gMasterConfig.IO[0].TestStart.bAutoOn = 0;
	gMasterConfig.IO[0].TestStart.bAutoOff = 1;
	/* soll der Datenpunkt automatisch zum Testende aus-/eingeschalten werden */
	gMasterConfig.IO[0].TestEnd.bAutoOn = 0;
	gMasterConfig.IO[0].TestEnd.bAutoOff = 0;
	/* Name des IOs */
	brsstrcpy( (UDINT)&gMasterConfig.IO[0].Name, (UDINT)"IO1_X20BC0083");
	/* Beschreibung des IOs */
	brsstrcpy( (UDINT)&gMasterConfig.IO[0].Description, (UDINT)"Template IO X20BC0083");
	/* IP-Adresse des IOs, falls derIO im Testnetzwerk pingbar ist */
//	brsstrcpy( (UDINT)&gMasterConfig.IO[0].IpAddr, "xxx.xxx.xxx.xxx");
	brsstrcpy( (UDINT)&gMasterConfig.IO[0].IpAddr, (UDINT)"");	
//	gMasterConfig.IO[i].bDo im IO-Map dem richtigen Ausgang zuweisen 
	/* Darf der IO-Datenpunkt nur von einer bestimmten CPU gesteuert werden, muss hier der CPU-Name eingetragen werden*/
	brsstrcpy( (UDINT)&gMasterConfig.IO[0].CpuName,(UDINT)"");
	/* Index, mit welchem der IO-Datenpunkt ueber ein Kommando angesprochen werden kann (Indizes duerfen mehrfach verwendet werden -> ertellen von Gruppen) */
	gMasterConfig.IO[0].AliasIdxFromCpu = 0;
	/* IO bei TestCPU wechseln powerfailen (nicht bei Parallellauf moeglich) */
	gMasterConfig.IO[0].bRebootAfterTestCpuChange = 0;
	/* IO soll beim ControlCPU Startup automatisch eingeschalten werden */
	gMasterConfig.IO[0].FrameworkStartUp.bAutoOn = 0;
		
	
	/* +/- 10V Ausgangsmodul */
	gMasterConfig.AdditionalIO.Analog[0].bEnable = 1;
	/* Beschreibung fuer die Visu bzw zum Debuggen */
	brsstrcpy( (UDINT)&gMasterConfig.AdditionalIO.Analog[0].Description, (UDINT)"Spannungsversorgung Testaufbau");
	
	gMasterConfig.AdditionalIO.Analog[0].TestStart.bEnable = 1;
	gMasterConfig.AdditionalIO.Analog[0].TestStart.SetValue = 5;

	gMasterConfig.AdditionalIO.Analog[0].TestStop.bEnable = 1;
	gMasterConfig.AdditionalIO.Analog[0].TestStop.SetValue = -5;

	/* Einheit des Ausgangs wird in [V] angegeben*/
	brsstrcpy( (UDINT)&gMasterConfig.AdditionalIO.Analog[0].UnitText, (UDINT)"[V]");
	gMasterConfig.AdditionalIO.Analog[0].Curve[0].bEnable = 1;
	gMasterConfig.AdditionalIO.Analog[0].Curve[0].OutputValue = -32768;
	gMasterConfig.AdditionalIO.Analog[0].Curve[0].SetValue = -10;
	
	gMasterConfig.AdditionalIO.Analog[0].Curve[1].bEnable = 1;
	gMasterConfig.AdditionalIO.Analog[0].Curve[1].OutputValue = 32767;
	gMasterConfig.AdditionalIO.Analog[0].Curve[1].SetValue = 10;
	// gMasterConfig.AdditionalIO.Analog[0].iOutput -> im IO-Mapping an den richtigen Ausgang mappen




		
}

void _CYCLIC SystemConfigCyclic(void)
{
	/* TODO: Add code here */
}

void _EXIT SystemConfigExit(void)
{
	/* TODO: Add code here */
}
