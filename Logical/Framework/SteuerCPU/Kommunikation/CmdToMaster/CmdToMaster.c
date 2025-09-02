/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CmdToMaster
 * File: CmdToMaster.c
 * Author: GPI
 ********************************************************************/

#include <bur/plctypes.h>
#include <asudp.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

void  Master();
void  Slave();

void _INIT CmdToMasterINIT( void )
{

	/* TestCPU: ermitteln der eigenen IP */
	if( brsstrlen( (UDINT)&gTestConfig.TestNetworkIf) != 0 )
	{
		/* die IP wird nur bei den Test-Cpus ermittelt werden */
		CfgGetIPAddr_0.enable = 1;
		CfgGetIPAddr_0.pDevice = (UDINT)&gTestConfig.TestNetworkIf;
		CfgGetIPAddr_0.pIPAddr = (UDINT)&OwnIpAddr;
		CfgGetIPAddr_0.Len = sizeof(OwnIpAddr);
		{
			CfgGetIPAddr(&CfgGetIPAddr_0);	
		}
		while(CfgGetIPAddr_0.status == 65535);
	}

	/* Interne ID setzen */
	gCmdToMaster.Data.InternalID = 1;

	/* Default-Powerfail Zeit setzen */
	DefaultPowerfailTime_ms = 3000;
	
	/* Hochlaufgrund ermitteln */
	RTInfo_0.enable = 1;
	RTInfo(&RTInfo_0);
	
	gRebootTime.InitReason = RTInfo_0.init_reason;
}

void _CYCLIC UdpCmdFromClientCYCLIC( void )
{
	/* aktuelle Zeit ermittlen */
	DTGetTime_0.enable = 1;
	DTGetTime(&DTGetTime_0);
	
	/* ist ein Master konfiguriert? ( keine IP Adresse/Hostname auf der TestCPU-Konfig-Struktur) */
	if( (brsstrlen( (UDINT)&gTestConfig.MasterIP) == 0) && (brsstrlen( (UDINT)&gTestConfig.MasterHostName) == 0) )
	{
		/************************************************************************************/
		/* nur weiter, wenn alle Adressen vorhanden sind									*/
		/************************************************************************************/
		if( (gCpuDataAdr == 0 ) || (gSupportCpuDataAdr == 0))
			return;
			
		/* Master-Behandlung */
		Master();
	}
	else
	{
		/* Slave-Behandlung */	
		Slave();
	}		
}
