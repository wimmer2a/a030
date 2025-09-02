/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: NetworkOverview
 * File: NetworkOverview.c
 * Author: GPI
 ********************************************************************/
 
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	DhcpVisuStatusDatapoint = 0;
	/* Pfad umkopieren */
	brsstrcpy( (UDINT)&Interface, (UDINT)&gMasterConfig.TestNetworkIf);
}

void _CYCLIC ProgramCyclic(void)
{
	if( brsstrlen( (UDINT)&SearchPath) == 0 )
	{
		/* IP-Adresse des TestNetzwerkes */ 
		CfgGetIPAddr_0.enable = 1;
		CfgGetIPAddr_0.pDevice = (UDINT)&Interface;
		CfgGetIPAddr_0.pIPAddr = (UDINT)&IpAddress;
		CfgGetIPAddr_0.Len = sizeof(IpAddress);
		CfgGetIPAddr(&CfgGetIPAddr_0);
		
		if( CfgGetIPAddr_0.status == 0)
		{	
			// IP Adresse vorhanden( bei DHCP kann es machmal etwas dauern ) 
			if( brsstrcmp( (UDINT)&IpAddress, (UDINT)"0.0.0.0" ) != 0 )
			{
				/*Netzwerkadressen Segment ermitteln */
				brsstrcpy( (UDINT)&SearchPath, (UDINT)&IpAddress);
				/* letzte Stelle abschneiden */
				for( i=brsstrlen((UDINT)&SearchPath); i>0; i-- )
				{
					if(SearchPath[i] == '.')
					{
						/* MasterCpuIF-Index noch ermitteln */
						gNetworkOverview.MasterCpuIF = brsatoi( (UDINT)&SearchPath[i+1] );
						/* letzte Zahl(en) abschneiden */
						SearchPath[i+1] = 0;
						break;
					}
				}
				/* String in globale Struktur umkopieren */
				brsstrcpy( (UDINT)&gNetworkOverview.IpSegment, (UDINT)&SearchPath);	
				
				for(i=0; i<sizeof(NetworkOverviewData.IpAddress)/sizeof(NetworkOverviewData.IpAddress[i]); i++)
				{
					brsstrcpy( (UDINT)&NetworkOverviewData.IpAddress[i], (UDINT)&SearchPath);
					brsitoa(i, (UDINT)&TmpValue);
					brsstrcat( (UDINT)&NetworkOverviewData.IpAddress[i], (UDINT)&TmpValue);
				}
				
				for(i=0; i<sizeof(gNetworkOverview.Station)/sizeof(gNetworkOverview.Station[i]); i++)
				{
					gNetworkOverview.Station[i].CpuIndex = 65535;
					gNetworkOverview.Station[i].IoIndex = 65535;
					gNetworkOverview.Station[i].bCpc = 0;
				}				
			}
		}
	}
	else
	{
		/* darf man alle Netzwerkteilnehmer anpingen? */
		if( bScanNetwork == 1 )
		{
			/* aktuelle Zeit ermitteln */
			DTGetTime_0.enable = 1;
			DTGetTime(&DTGetTime_0);
	
			/* IP-Adresse für Ping zusammensetzen */
			brsstrcpy( (UDINT)&PingIp, (UDINT)&SearchPath);
			brsitoa( Index, (UDINT)&TmpValue);
			brsstrcat( (UDINT)&PingIp, (UDINT)&TmpValue);		
				
			IcmpPing_0.enable = 1;
			IcmpPing_0.pHost = (UDINT)&PingIp;
			IcmpPing_0.timeout = 0;
			IcmpPing(&IcmpPing_0);
			
			/* Ping ist beendet */
			if( IcmpPing_0.status != 65535 )
			{
				/* Gegenstelle hat geantwortet */
				if( IcmpPing_0.status == 0 )
				{
					/* eigene IP Adresse */
					if( brsstrcmp( (UDINT)&IpAddress, (UDINT)&PingIp) == 0 )
					{
						/* Beschreibung */
						brsstrcpy( (UDINT)&NetworkOverviewData.Description[Index], (UDINT)"ControlCPU");
						/* Online-State setzen */
						gNetworkOverview.Station[Index].OnlineState = RUN;
					}
					/* erst nach einigen erfolgreichen Ping in die Liste mit aufnehmen */
					else if( gNetworkOverview.Station[Index].PingCnt >= 3)
					{	
						/* IP-Adresse antwortet */
						gNetworkOverview.Station[Index].OnlineState = PING;
						/* Zeit merken */
						gNetworkOverview.Station[Index].LastPing = DTGetTime_0.DT1;
						
						bFound = 0;
						
						/* Vorhandene CPUs durchsuchen, ob die IP passen würde */
						for(i=0;i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]);i++)
						{
							/* Pointer auf die richtigen Cpu-Daten legen */
							pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
											
							if( brsstrcmp( (UDINT)&pCpuData->IpAddr, (UDINT)&PingIp) == 0 )
							{
								bFound = 1;
								/* CPU Index merken */
								gNetworkOverview.Station[Index].CpuIndex = i;
								gNetworkOverview.Station[Index].IoIndex = 65535;
								gNetworkOverview.Station[Index].bCpc = 0;
								/* Onlinestatus überprüfen */
								if( pCpuData->Status.OnlineState == RUN)
									gNetworkOverview.Station[Index].OnlineState = RUN;
								break;
							}
						}	
						
						/* ist schon eine Gegenstelle gefunden worden? */
						if( bFound == 0 )
						{	
							/* Vorhandene IOs durchsuchen, ob die IP passen würde */
							for(i=0; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]);i++)
							{
								if( brsstrcmp( (UDINT)&gMasterConfig.IO[i].IpAddr, (UDINT)&PingIp) == 0 )
								{
									bFound = 1;
									/* IO Index merken */
									gNetworkOverview.Station[Index].CpuIndex = 65535;
									gNetworkOverview.Station[Index].IoIndex = i;
									gNetworkOverview.Station[Index].bCpc = 0;
									break;
								}
							}
						}
						
						/* ist schon eine Gegenstelle gefunden worden? */
						if( bFound == 0 )
						{	
							if( brsstrcmp( (UDINT)&gMasterConfig.Cpc.IpAddress, (UDINT)&PingIp) == 0 )
							{
								bFound = 1;
								/* IO Index merken */
								gNetworkOverview.Station[Index].CpuIndex = 65535;
								gNetworkOverview.Station[Index].IoIndex = 65535;
								gNetworkOverview.Station[Index].bCpc = 1;
							}
						}
						/* wurde eine Gegenstelle gefunden? */
						if(	bFound == 0 )
						{
							gNetworkOverview.Station[Index].CpuIndex = 65535;
							gNetworkOverview.Station[Index].IoIndex = 65535;
							gNetworkOverview.Station[Index].bCpc = 0;
							
						}
					}
					else
					{
						gNetworkOverview.Station[Index].PingCnt++;
					}
				}
				else
				{
					/* keine Netzwerkteilnehmer vorhanden */
					gNetworkOverview.Station[Index].OnlineState = OFFLINE;	
					gNetworkOverview.Station[Index].PingCnt = 0;
				
				}
				
					
				/* Daten umkopieren */			
				NetworkOverviewData.OnlineState[Index] = gNetworkOverview.Station[Index].OnlineState;
				/* Zeit berechnen */
				if( gNetworkOverview.Station[Index].LastPing != 0)
					NetworkOverviewData.LastPing_s[Index] = DiffDT( DTGetTime_0.DT1, gNetworkOverview.Station[Index].LastPing);  
				/* Name/Beschreibung */
				if(gNetworkOverview.Station[Index].bCpc == 1)
					brsstrcpy( (UDINT)&NetworkOverviewData.Description[Index], (UDINT)"CPC");
					
				else if( gNetworkOverview.Station[Index].CpuIndex != 65535)
					brsstrcpy( (UDINT)&NetworkOverviewData.Description[Index], (UDINT)&gMasterConfig.Cpu[ gNetworkOverview.Station[Index].CpuIndex ].CpuName);
	
				else if( gNetworkOverview.Station[Index].IoIndex != 65535)
					brsstrcpy( (UDINT)&NetworkOverviewData.Description[Index], (UDINT)&gMasterConfig.IO[ gNetworkOverview.Station[Index].IoIndex ].Name);
					
				else if( brsstrcmp( (UDINT)&IpAddress, (UDINT)&PingIp) != 0 )
					brsstrcpy( (UDINT)&NetworkOverviewData.Description[Index], (UDINT)"unknown");
	
				
							
				/* nächste Station (aber nur bis 255 zählen) */
				if(Index < 254)
				{
					/* nächste IP-Adresse */
					Index++;
				}
				else
				{
					/* Index zurücksetzen */
					Index = 1;
					/* Flag setzen, das alle angepingt wurden */
					gNetworkOverview.bScanCycleFinished = 1;
				}
			}
			/* Merker setzen */
			bScanNetworkOld = 1;
			
			// Hostname ermitteln, wenn IP pingbar ist
			if( (NetworkOverviewData.OnlineState[ HostCnt ] != OFFLINE) && ( brsstrlen( (UDINT)&NetworkOverviewData.Hostname[ HostCnt ]) == 0) )
			{			
				ethInetAton( (UDINT)&NetworkOverviewData.IpAddress[ HostCnt ], (UDINT)&TestIP );
		
				HostByAddress_0.enable = 1;
				HostByAddress_0.address = TestIP;
				HostByAddress_0.pName = (UDINT)&TestHostname;
				HostByAddress_0.buflng = sizeof(TestHostname);
				HostByAddress(&HostByAddress_0);
			
				if( HostByAddress_0.status != 65535)
				{
					if( HostByAddress_0.status == 0)
						brsstrcpy( (UDINT)&NetworkOverviewData.Hostname[ HostCnt ], (UDINT)&TestHostname);
					else		
						brsstrcpy( (UDINT)&NetworkOverviewData.Hostname[ HostCnt ], (UDINT)"not available");
					
					if( HostCnt < 254)
						HostCnt++;
					else
						HostCnt = 1;				
				}
			
			}
			else
			{
				if( HostCnt < 254)
					HostCnt++;
				else
					HostCnt = 1;
			}
					
			
			
			
		}
		else
		{
			if( bScanNetworkOld == 1 )
			{
				/* Index zurücksetzen */
				Index = 0;
				
				/* Ping abbrechen */
				IcmpPing_0.enable = 0;
				IcmpPing(&IcmpPing_0);
			
				/* Einträge löschen */
	//			brsmemset( (UDINT)&NetworkOverviewData.Description, 0, sizeof(NetworkOverviewData.Description) );
				brsmemset( (UDINT)&NetworkOverviewData.OnlineState, 0, sizeof(NetworkOverviewData.OnlineState) );
				brsmemset( (UDINT)&NetworkOverviewData.Hostname, 0, sizeof(NetworkOverviewData.Hostname) );
				/* Merker zurücksetzen */
				bScanNetworkOld = 0;
			}
		}
	}
	
	// NETWORK DEBUGGING
	if( bGetDnsAddress == 1)
	{
		CfgGetDnsAddress_0.enable = 1;
		CfgGetDnsAddress_0.pDnsAddr1 = (UDINT)&DnsAddr1;
		CfgGetDnsAddress_0.pDnsAddr2 = (UDINT)&DnsAddr2;
		CfgGetDnsAddress_0.pDnsAddr3 = (UDINT)&DnsAddr3;
		CfgGetDnsAddress_0.Len1 = sizeof(DnsAddr1);
		CfgGetDnsAddress_0.Len2 = sizeof(DnsAddr2);
		CfgGetDnsAddress_0.Len3 = sizeof(DnsAddr3);
		CfgGetDnsAddress(&CfgGetDnsAddress_0);
	
		if( CfgGetDnsAddress_0.status != 65535)
			bGetDnsAddress = 0;
	}
	
	
}

void _EXIT ProgramExit(void)
{
	// Insert code here 

}

