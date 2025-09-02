/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CpuState
 * File: Slave.c
 * Author: GPI
 ********************************************************************
 * Implementation of program CpuState
 ********************************************************************/
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif


enum{
	STEP_OPEN_PORT = 0,
	STEP_SEND_ALIVE,
	STEP_ERROR,
};


void  Slave()
{
	/* TestCPU: falls keine MasterIP vorhanden ist, per HostName ermitteln(falls vorhanden) */
	if( (brsstrlen( (UDINT)&gTestConfig.MasterIP) == 0) && (brsstrlen( (UDINT)&gTestConfig.MasterHostName) != 0) )
	{
		HostByName_0.enable = 1;
		HostByName_0.pName = (UDINT)&gTestConfig.MasterHostName;
		HostByName(&HostByName_0);
		
		/* kein Fehler aufgetreten */
		if( HostByName_0.status == 0 )
		{
			if( HostByName_0.address != 0)
			{
				ethInetNtoa( HostByName_0.address, (UDINT)&gTestConfig.MasterIP );
			}
		}	
	}


	/* Schrittkette */
	switch(Step.No)
	{
		/********************/
		/* UDP Port oeffnen */
		/********************/		
		case STEP_OPEN_PORT:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_OPEN_PORT");
						
			UdpOpen_0.enable = 1;
			UdpOpen_0.pIfAddr = (UDINT)&OwnIpAdr;
			UdpOpen_0.port = PORT_NUMBER_ALIVE;
			UdpOpen_0.options = 0;
			UdpOpen(&UdpOpen_0);
			
			/* Funktion fertig? */
			if( (UdpOpen_0.status == 0) || (UdpOpen_0.status == udpERR_ALREADY_EXIST) )
			{
				/* TestName mit schicken */
				brsstrcpy( (UDINT)&UdpAliveData.Cpu.Name, (UDINT)&gTestConfig.CpuName);
				/* CpuTyp eintragen */
				brsstrcpy( (UDINT)&UdpAliveData.Cpu.CpuType, (UDINT)&gInfoStruct.CPU_Type);
				/* Runtime und StudioVersion eintragen */
				brsstrcpy( (UDINT)&UdpAliveData.Cpu.ArVersion, (UDINT)&gInfoStruct.Version);
				brsstrcpy( (UDINT)&UdpAliveData.Cpu.AsVersion, (UDINT)&gBuildInfo.GPI_AS_H_Version);
				/* Framework-Version eintragen */
				brsstrcpy( (UDINT)&UdpAliveData.FrameworkVersion, (UDINT)&gFW_Version);
				/* naechster Schritt */
				Step.No = STEP_SEND_ALIVE;	
			}
			/* Fehler aufgetreten */
			else if( (UdpOpen_0.status != 0) && (UdpOpen_0.status != 65535) )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"CpuState: UdpOpen: Status=" );
				brsitoa(UdpOpen_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpOpen_0.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}
			break;
			
		/********************/
		/* auf Daten warten */
		/********************/		
		case STEP_SEND_ALIVE:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SEND_ALIVE");

			// wenn keine MasterIP vorhanden ist, nichts machen
			if(	brsstrlen( (UDINT)&gTestConfig.MasterIP) == 0 )
				break;
			
			TON_Alive.IN = 1;
			TON_Alive.PT = 10000;
			TON(&TON_Alive);
			
			/* Zyklisch das Alive Signal schicken bzw bei Aenderung */			
			if( (TON_Alive.Q >= 1 ) || ( brsmemcmp( (UDINT)&UdpAliveData, (UDINT)&OldUdpAliveData, sizeof(OldUdpAliveData)) != 0 ))
			{
				/* ID hochzaehlen */
				UdpAliveData.FrameworkData[3] = OldUdpAliveData.FrameworkData[3] + 1;
				
				UdpSend_0.enable = 1;
				UdpSend_0.ident =  UdpOpen_0.ident;
				UdpSend_0.pHost = (UDINT)&gTestConfig.MasterIP;
				UdpSend_0.port = PORT_NUMBER_ALIVE;
				UdpSend_0.pData = (UDINT)&UdpAliveData;
				UdpSend_0.datalen = sizeof(UdpAliveData);
				UdpSend_0.flags = 0;
				UdpSend(&UdpSend_0);
				
				if( UdpSend_0.status == 0 )
				{
					/* Zeit zuruecksetzen */
					TON_Alive.IN = 0;
					TON(&TON_Alive);
					/* gesendete Daten merken */
					brsmemcpy( (UDINT)&OldUdpAliveData, (UDINT)&UdpAliveData, sizeof(OldUdpAliveData) );
				}
				/* Host nicht erreichbar */
				else if( UdpSend_0.status == udpERR_UNREACHABLE )
				{
					/* einfach weitermachen */
				}
				else if( UdpSend_0.status != 65535 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"CpuState: UdpSend: Status=" );
					brsitoa(UdpSend_0.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_0.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);
					/* Fehler aufgetreten */
					Step.No = STEP_ERROR;				
				}
			}
			break;
			
		/*******************/
		/* Fehlerhandling  */
		/*******************/		
		case STEP_ERROR:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR");
			
			/* fuer spaeter */
			
//			Step.No = STEP_WAIT_FOR_DATA;
			
			break;	
	}
}
