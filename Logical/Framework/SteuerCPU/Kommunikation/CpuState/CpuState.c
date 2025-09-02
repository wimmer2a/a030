/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CpuState
 * File: CpuState.c
 * Author: GPI
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_OPEN_PORT = 0,
	STEP_WAIT_FOR_DATA,
	STEP_ERROR,

};

void Master();
void Slave();
void SendCpcInfo();

void _INIT CpuStateInit(void)
{
	/* TestCPU: ermitteln der eigenen IP */
	if( brsstrlen ( (UDINT)&gTestConfig.TestNetworkIf) != 0 )
	{
		/* die IP wird nur bei den Test-Cpus ermittelt werden */
		CfgGetIPAddr_0.enable = 1;
		CfgGetIPAddr_0.pDevice = (UDINT)&gTestConfig.TestNetworkIf;
		CfgGetIPAddr_0.pIPAddr = (UDINT)&OwnIpAdr;
		CfgGetIPAddr_0.Len = sizeof(OwnIpAdr);
		{
			CfgGetIPAddr(&CfgGetIPAddr_0);	
		}
		while(CfgGetIPAddr_0.status == 65535);
	}
				
	/********************************************************************************************/
	/* Initialisierung fuer Retain-Variablen des Frameworks, darf nur im Init aufgerufen werden */
	/********************************************************************************************/	
	
	/* Counter zuruecksetzen */
	TestCpuCnt = 0;

	/* Interface versionieren */
	UdpAliveData.FrameworkData[0] = InterfaceVersion[0] = 0xFF; 	// Startzeichen
	UdpAliveData.FrameworkData[1] = InterfaceVersion[1] = 0x06; 	// Major-Version -> muss mit Slave zusammenpassen
	UdpAliveData.FrameworkData[2] = InterfaceVersion[2] = 0x00; 	// Minor-version -> kann abweichen
	UdpAliveData.FrameworkData[3] = InterfaceVersion[3] = 0x00; 	// ID des Statuspacketes
	if (gTestConfig.bIsSupportCpu == 1)
		UdpAliveData.FrameworkData[4] = InterfaceVersion[4] = 0x01; 	// SupportCPU
	else
		UdpAliveData.FrameworkData[4] = InterfaceVersion[4] = 0x00; 	// TestCPU	

	UdpAliveData.FrameworkData[5] = InterfaceVersion[5] = 0x00; 	// not used
	UdpAliveData.FrameworkData[6] = InterfaceVersion[6] = 0x00; 	// not used
	UdpAliveData.FrameworkData[7] = InterfaceVersion[7] = 0x00; 	// not used
	
	UdpAliveData.Test.ActiveSetupIdx = 255;
}

void _CYCLIC CpuStateCyclic(void)
{
	/* Adresse weitergeben */
	gUdpAliveDataAdr = (UDINT)&UdpAliveData;

	/* ist ein Master konfiguriert? ( keine IP Adresse/Hostname auf der TestCPU-Konfig-Struktur) */
	if( (brsstrlen( (UDINT)&gTestConfig.MasterIP) == 0) && (brsstrlen( (UDINT)&gTestConfig.MasterHostName) == 0) )
	{		
		/************************************************************************************/
		/* nur weiter, wenn alle Adressen vorhanden sind									*/
		/************************************************************************************/
		if( (gCpuDataAdr == 0) || (gSupportCpuDataAdr == 0) )
			return;

		/* Master-Behandlung */
		Master();
		
		/* Status an das CPC senden */
		SendCpcInfo();	

		/* Pointer auf die richtigen Cpu-Daten legen */
		pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*TestCpuCnt);	
			
		/* nur CPU anpingen, wenn der DO ein und eine IP-Adresse angegeben ist */
		if( (brsstrlen( (UDINT)&pCpuData->IpAddr) != 0) && (gMasterConfig.Cpu[ TestCpuCnt ].bDo == 1) && (gMasterConfig.Simulation.bEnable == 0) )
		{
			/* CPUs durchpingen */
			IcmpPing_TestCpu.enable = 1;
			IcmpPing_TestCpu.pHost = (UDINT)&pCpuData->IpAddr;
			IcmpPing_TestCpu.timeout = 0;
			IcmpPing(&IcmpPing_TestCpu);
		
			/* Station ist Pingbar */
			if( IcmpPing_TestCpu.status == 0 )
			{
				/* Die TestCPU wird gerade aufgesetzt */
				if( pCpuData->Status.Test.TestState == INSTALL )
				{
					pCpuData->Status.OnlineState = INSTALLATION;
				}
				/* wenn die Station noch nicht im "RUN", erst mal auf PING setzen */
				else if( (pCpuData->Status.OnlineState != RUN) && (pCpuData->Status.OnlineState != VERSION_ERROR) )
				{
					pCpuData->Status.OnlineState = PING;
					pCpuData->CheckReconnection.bReconnectFailed = 0;
				}
				/* naechste Station anpingen */
				TestCpuCnt++;
			}
			/* Station ist nicht erreichbar */
			else if( IcmpPing_TestCpu.status == icmpERR_NO_RESPONSE )
			{
				/* Station ist nicht mehr online */
				if( pCpuData->CheckReconnection.bReconnectFailed == 1 )
					pCpuData->Status.OnlineState = RECONNECTION_ERROR;
				else if( pCpuData->Status.Test.TestState == INSTALL )
					pCpuData->Status.OnlineState = INSTALLATION;
				else
					pCpuData->Status.OnlineState = OFFLINE;
				
				/* AliveID-Merker zuruecksetzen */
				pCpuData->Intern.OldUdpAlivePackageID = 0;
				/* Status-Strukturen der Kommandos loeschen */
				brsmemset( (UDINT)&pCpuData->CmdToClient.Status, 0, sizeof(pCpuData->CmdToClient.Status) );
				
				/* naechste Station anpingen */
				TestCpuCnt++;
			}
			/* Fub-Fehler */
			else if( IcmpPing_TestCpu.status != 65535 )
			{
				/* Station ist ausgeschalten */
				pCpuData->Status.OnlineState = OFFLINE;
				/* naechste Station anpingen */
				TestCpuCnt++;		
			}
		}
		else if( pCpuData->Status.Test.TestState == INSTALL )
		{
			/* bei Installation */
			pCpuData->Status.OnlineState = INSTALLATION;
			/* naechste Station anpingen */
			TestCpuCnt++;		
		}
		else if( gMasterConfig.Cpu[ TestCpuCnt ].bDo == 0 )
		{
			/* wenn der Ausgang nicht geschalten ist, muss die CPU aus sein */
			pCpuData->Status.OnlineState = OFFLINE;
			/* naechste Station anpingen */
			TestCpuCnt++;		
		}
		else
		{
			/* naechste Station anpingen */
			TestCpuCnt++;		
		}
		
		/* Station Zaehler auf max Index begrenzen */
		if( TestCpuCnt > MAX_IDX_TEST_CPU )
		{
			/* wieder bei der ersten Station beginnen */
			TestCpuCnt = 0;
		}
		
		/************************************************/
		/* auf Aenderung ueberpruefen 					*/
		/*************************''''*******************/
		for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
		{
			/* Pointer auf die richtigen Cpu-Daten legen */
			pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	

			if( pCpuData->Status.OnlineState != OldOnlineState[i] )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName );
				brsstrcat( (UDINT)&LogMsg, (UDINT)": OnlineState change to " );
				if( pCpuData->Status.OnlineState == OFFLINE )
				{	
					brsstrcat( (UDINT)&LogMsg, (UDINT)"OFFLINE");
					/* Kommandointerface reseten */
					pCpuData->CmdFromClient.Data.InternalID = 0;
				}
				else if( pCpuData->Status.OnlineState == PING )
					brsstrcat( (UDINT)&LogMsg, (UDINT)"PING");
				else if( pCpuData->Status.OnlineState == RUN )
					brsstrcat( (UDINT)&LogMsg, (UDINT)"RUN");
				else if( pCpuData->Status.OnlineState == VERSION_ERROR )
					brsstrcat( (UDINT)&LogMsg, (UDINT)"VERSION_ERROR");
				else if( pCpuData->Status.OnlineState == INSTALLATION )
					brsstrcat( (UDINT)&LogMsg, (UDINT)"INSTALLATION");
				else 
					brsstrcat( (UDINT)&LogMsg, (UDINT)"UNKNOWN");
					
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CpuState", (UDINT)&LogMsg, 0);			
				
				OldOnlineState[i] = pCpuData->Status.OnlineState;
			} 
		}
		/************************************/
		/* SupportCPUs						*/
		/************************************/
		
		/* Pointer auf die richtigen Cpu-Daten legen */
		pSupportCpuData = (Cpu_typ*)(gSupportCpuDataAdr + sizeof(Cpu_typ)*SupportCpuCnt);	
			
		/* nur SupportCPU anpingen, wenn der DO ein und eine IP-Adresse angegeben ist */
		if( (brsstrlen( (UDINT)&pSupportCpuData->IpAddr) != 0) && (gMasterConfig.IO[ pSupportCpuData->Intern.IoIdx ].bDo == 1) && (gMasterConfig.Simulation.bEnable == 0) )
		{
			/* CPUs durchpingen */
			IcmpPing_SupportCpu.enable = 1;
			IcmpPing_SupportCpu.pHost = (UDINT)&pSupportCpuData->IpAddr;
			IcmpPing_SupportCpu.timeout = 0;
			IcmpPing(&IcmpPing_SupportCpu);
		
			/* Station ist Pingbar */
			if( IcmpPing_SupportCpu.status == 0 )
			{
				/* Die SupportCPU wird gerade aufgesetzt */
				if( pSupportCpuData->Status.Test.TestState == INSTALL )
				{
					pSupportCpuData->Status.OnlineState = INSTALLATION;
				}
					/* wenn die SupportCPU noch nicht im "RUN", erst mal auf PING setzen */
				else if( (pSupportCpuData->Status.OnlineState != RUN) && (pSupportCpuData->Status.OnlineState != VERSION_ERROR) )
				{
					pSupportCpuData->Status.OnlineState = PING;
					pSupportCpuData->CheckReconnection.bReconnectFailed = 0;
				}
				/* naechste SupportCPU anpingen */
				SupportCpuCnt++;
			}
				/* SupportCPU ist nicht erreichbar */
			else if( IcmpPing_SupportCpu.status == icmpERR_NO_RESPONSE )
			{
				/* Station ist nicht mehr online */
				if( pSupportCpuData->CheckReconnection.bReconnectFailed == 1 )
					pSupportCpuData->Status.OnlineState = RECONNECTION_ERROR;
				else if( pSupportCpuData->Status.Test.TestState == INSTALL )
					pSupportCpuData->Status.OnlineState = INSTALLATION;
				else
					pSupportCpuData->Status.OnlineState = OFFLINE;
				
				/* AliveID-Merker zuruecksetzen */
				pSupportCpuData->Intern.OldUdpAlivePackageID = 0;
				/* Status-Strukturen der Kommandos loeschen */
				brsmemset( (UDINT)&pSupportCpuData->CmdToClient.Status, 0, sizeof(pSupportCpuData->CmdToClient.Status) );
				
				/* naechste SupportCPU anpingen */
				SupportCpuCnt++;
			}
				/* Fub-Fehler */
			else if( IcmpPing_SupportCpu.status != 65535 )
			{
				/* SupportCPU ist ausgeschalten */
				pSupportCpuData->Status.OnlineState = OFFLINE;
				/* SupportCPU Station anpingen */
				SupportCpuCnt++;		
			}
		}
		else if( pSupportCpuData->Status.Test.TestState == INSTALL )
		{
			/* bei Installation */
			pSupportCpuData->Status.OnlineState = INSTALLATION;
			/* naechste Station anpingen */
			SupportCpuCnt++;		
		}
		else if( gMasterConfig.IO[ pSupportCpuData->Intern.IoIdx ].bDo == 0 )
		{
			/* wenn der Ausgang nicht geschalten ist, muss die CPU aus sein */
			pSupportCpuData->Status.OnlineState = OFFLINE;
			/* naechste SupportCPU anpingen */
			SupportCpuCnt++;		
		}
		else
		{
			/* naechste SupportCPU anpingen */
			SupportCpuCnt++;		
		}
		
		/* Zaehler auf max Index begrenzen */
		if( SupportCpuCnt > MAX_IDX_SUPPORT_CPU )
		{
			/* wieder bei der ersten SupportCPU beginnen */
			SupportCpuCnt = 0;
		}	
	}
	else
	{
		/* Slave-Behandlung */	
		Slave();
	}
}
