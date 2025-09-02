/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Programm: CmdToClient
 * Datei: CmdToClient.c
 * Autor: GPI
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void  Master();
void  Slave();

void _INIT CmdToClientINIT( void )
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
}

void _CYCLIC CmdToClientCYCLIC( void )
{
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
