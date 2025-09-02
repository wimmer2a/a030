/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CmdToClient
 * File: CmdToClient.c
 * Author: GPI
 ********************************************************************
 * Implementation of program CmdToClient
 ********************************************************************/

#include <bur/plctypes.h>
#include <asudp.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

enum 
{
	STEP_OPEN_PORT = 0,
	STEP_WAIT,
	STEP_WAIT_FOR_DATA,
	STEP_CHECK_DATA,
	STEP_SEND_TEST_CASE,
	STEP_WAIT_FOR_RECONNECTION,
	
	STEP_ERROR,	
};

void Master( void )
{
	/* Schrittkette */
	switch(Step.No)
	{
		/*******************/
		/* UDP Port oeffnen */
		/*******************/		
		case STEP_OPEN_PORT:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_OPEN_PORT");
						
			UdpOpen_0.enable = 1;
			UdpOpen_0.pIfAddr = 0;
			UdpOpen_0.port = PORT_NUMBER_CMD_FROM_MASTER;
			UdpOpen_0.options = 0;
			UdpOpen(&UdpOpen_0);
			
			/* Funktion fertig? */
			if( UdpOpen_0.status == 0 )
			{
				/* naechster Schritt */			
				Step.No = STEP_WAIT_FOR_DATA;	
			}
			/* Fehler aufgetreten */
			else if( (UdpOpen_0.status != 0) && (UdpOpen_0.status != 65535) )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpOpen -> Status=" );
				brsitoa(UdpOpen_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpOpen_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);	
				/* naechster Schritt */			
				Step.No = STEP_ERROR;
			}
			break;

		/********************/
		/* auf Daten warten */
		/********************/		
		case STEP_WAIT_FOR_DATA:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_FOR_DATA");
			
			UdpRecv_0.enable = 1;
			UdpRecv_0.ident = UdpOpen_0.ident;
			UdpRecv_0.pData = (UDINT)&ReceiveBuffer;
			UdpRecv_0.datamax = sizeof(ReceiveBuffer);
			UdpRecv_0.flags = 0;
			UdpRecv_0.pIpAddr = (UDINT)&ReceiveIP;
			UdpRecv(&UdpRecv_0); 
			
			if( UdpRecv_0.status == udpERR_NO_DATA )
			{
				/* keine Daten vorhanden */
			}
			/* Daten */
			else if( UdpRecv_0.status == 0 )
			{		
				/* Packetgroesse kontrollieren */
				if( sizeof(pCpuData->CmdToClient.Status) == UdpRecv_0.recvlen )
				{				
					/* Bufferdaten zusammenstellen */
					for(i=0;i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
					{
						/* Pointer auf die richtigen Cpu-Daten legen */
						pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
		
						/* Kommando einer CPU zuweisen */
						if( ((brsstrcmp( (UDINT)&pCpuData->IpAddr, (UDINT)&ReceiveIP) == 0) && (gMasterConfig.Cpu[i].bDo == 1) ) ||
							( (gMasterConfig.Simulation.bEnable == 1) && ( UdpRecv_0.port == PORT_NUMBER_CMD_FROM_MASTER + ((i+1) * CNT_TEST_CPU))) )
						{
							/* Daten umkopieren */
							brsmemcpy( (UDINT)&pCpuData->CmdToClient.Status, (UDINT)&ReceiveBuffer, sizeof(pCpuData->CmdToClient.Status) );

							/* passt die interne ID zusammmen, das ist das aktuell gesendete Kommando angekommen */
							if( pCpuData->CmdToClient.Data.InternalID == pCpuData->CmdToClient.Status.InternalID )
							{
								/* Interne Kommando-ID erhoehen fuer das naechste Kommando */
								pCpuData->CmdToClient.Data.InternalID++;
								/* InternalID -> 0 und 1 als wert sind nicht erlaubt */
								if( (pCpuData->CmdToClient.Data.InternalID == 0) || (pCpuData->CmdToClient.Data.InternalID == 1) )
									pCpuData->CmdToClient.Data.InternalID = 2;					
								/* Kommando wurde gesendet Flag zuruecksetzen */
								pCpuData->CmdToClient.bSend = 0;	
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Send command successful" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, UdpSend_Cmd[i].status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);	
								
							}
							
//							/* wurde das Kommando fertig abgearbeitet */
//							if( pCpuData->CmdToClient.Status.bFinished == 1 )
//							{
//								memset( &pCpuData->CmdToClient.Data, 0, sizeof(pCpuData->CmdToClient.Data) );
//							}
							break;
						}
					}

				
					/* Bufferdaten zusammenstellen */
					for(i=0;i<CNT_SUPPORT_CPU; i++)
					{
						/* Pointer auf die richtigen Cpu-Daten legen */
						pSupportCpuData = (Cpu_typ*)(gSupportCpuDataAdr + sizeof(Cpu_typ)*i);	
		
						/* Kommando einer Support CPU zuweisen */
						if( (brsstrcmp( (UDINT)&pSupportCpuData->IpAddr, (UDINT)&ReceiveIP) == 0) && (gMasterConfig.IO[ pSupportCpuData->Intern.IoIdx ].bDo == 1) )
						{
							/* Daten umkopieren */
							brsmemcpy( (UDINT)&pSupportCpuData->CmdToClient.Status, (UDINT)&ReceiveBuffer, sizeof(pSupportCpuData->CmdToClient.Status) );

							/* passt die interne ID zusammmen, das ist das aktuell gesendete Kommando angekommen */
							if( pSupportCpuData->CmdToClient.Data.InternalID == pSupportCpuData->CmdToClient.Status.InternalID )
							{
								/* Interne Kommando-ID erhoehen fuer das naechste Kommando */
								pSupportCpuData->CmdToClient.Data.InternalID++;
								/* InternalID -> 0 und 1 als wert sind nicht erlaubt */
								if( (pSupportCpuData->CmdToClient.Data.InternalID == 0) || (pSupportCpuData->CmdToClient.Data.InternalID == 1) )
									pSupportCpuData->CmdToClient.Data.InternalID = 2;					
								/* Kommando wurde gesendet Flag zuruecksetzen */
								pSupportCpuData->CmdToClient.bSend = 0;	
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ pSupportCpuData->Intern.IoIdx ].Name); 
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Send command successful" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, UdpSend_Cmd[i].status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);	
								
							}
							
//							/* wurde das Kommando fertig abgearbeitet */
//							if( pSupportCpuData->CmdToClient.Status.bFinished == 1 )
//							{
//								memset( &pCpuData->CmdToClient.Data, 0, sizeof(pCpuData->CmdToClient.Data) );
//							}
							break;
						}
					}
				}				
				else
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpRecv_0.recvlen false ( " );
					brsitoa(UdpRecv_0.recvlen, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)" bytes, excpected " );
					brsitoa( sizeof(pCpuData->CmdToClient.Status), (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)" bytes) " );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);			
					/* Fehler zurueckschicken */
					pCpuData->CmdToClient.Status.bError = 1;
				}
			}
			else if( UdpRecv_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpRecv -> Status=" );
				brsitoa(UdpRecv_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);	
				/* Fehler aufgetreten */
				Step.No = STEP_ERROR;				
			}
			break;
			
		/*******************/
		/* Fehlerhandling  */
		/*******************/		
		case STEP_ERROR:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR");
			
			/* fuer spaeter */
			
			Step.No = STEP_WAIT_FOR_DATA;
			
			break;	
	}
	
	/************************************************************************/
	/* Kommandos abarbeiten													*/
	/************************************************************************/
	/* Schleife ueber alle CPUs */
	for(i=0;i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
	{
		/* Pointer auf die richtigen Cpu-Daten legen */
		pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
	
		/* aktuelles Kommando schicken, aber nur wenn die Gegenstelle im Run ist */
		if( (pCpuData->Status.OnlineState == RUN) && (pCpuData->CmdToClient.bSend == 1) && ( TON_0[i].Q == 1) )
		{
			/*********************/
			/* Status schicken   */
			/*********************/		
			UdpSend_Cmd[i].enable = 1;
			UdpSend_Cmd[i].ident = UdpOpen_0.ident;
			UdpSend_Cmd[i].pHost = (UDINT)&pCpuData->IpAddr;
			UdpSend_Cmd[i].port = PORT_NUMBER_CMD_FROM_MASTER;
			if(gMasterConfig.Simulation.bEnable == 1)
				UdpSend_Cmd[i].port += ((i+1) * CNT_TEST_CPU);
			UdpSend_Cmd[i].pData = (UDINT)&pCpuData->CmdToClient.Data;
			UdpSend_Cmd[i].datalen = sizeof(pCpuData->CmdToClient.Data);
			UdpSend_Cmd[i].flags = 0;
			UdpSend(&UdpSend_Cmd[i]);
	
			/* Funktion fertig? */
			if( UdpSend_Cmd[i].status == 0 )
			{
				/* Timer zuruecksetzen */
				TON_0[i].IN = 0;
				TON(&TON_0[i]);	
			}
			/* Fehler aufgetreten */
			else if( (UdpSend_Cmd[i].status != 0) && (UdpSend_Cmd[i].status != 65535) )
			{
				/* spaetere Fehlerbehandlung */	
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
				brsstrcat( (UDINT)&LogMsg, (UDINT)": UdpSend_Cmd -> Status=" );
				brsitoa(UdpSend_Cmd[i].status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_Cmd[i].status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
			}
		}
		else 	
		{	
			/* nur alle x Sekunden ein neues Kommando schicken */
			TON_0[i].IN = 1;
			TON_0[i].PT = 1000;
			TON(&TON_0[i]);
		
		}	
	}

	/************************************************************************/
	/* Kommandos abarbeiten	SupportCPU										*/
	/************************************************************************/
	/* Schleife ueber alle CPUs */
	for(i=0;i<CNT_SUPPORT_CPU; i++)
	{
		/* Pointer auf die richtigen Cpu-Daten legen */
		pSupportCpuData = (Cpu_typ*)(gSupportCpuDataAdr + sizeof(Cpu_typ)*i);
	
		/* aktuelles Kommando schicken, aber nur wenn die Gegenstelle im Run ist */
		if( (pSupportCpuData->Status.OnlineState == RUN) && (pSupportCpuData->CmdToClient.bSend == 1) && ( TON_1[i].Q == 1) )
		{
			/*********************/
			/* Status schicken   */
			/*********************/		
			UdpSend_Cmd_Support[i].enable = 1;
			UdpSend_Cmd_Support[i].ident = UdpOpen_0.ident;
			UdpSend_Cmd_Support[i].pHost = (UDINT)&pSupportCpuData->IpAddr;
			UdpSend_Cmd_Support[i].port = PORT_NUMBER_CMD_FROM_MASTER;
			if(gMasterConfig.Simulation.bEnable == 1)
				UdpSend_Cmd_Support[i].port += ((i+1) * CNT_TEST_CPU);
			UdpSend_Cmd_Support[i].pData = (UDINT)&pSupportCpuData->CmdToClient.Data;
			UdpSend_Cmd_Support[i].datalen = sizeof(pSupportCpuData->CmdToClient.Data);
			UdpSend_Cmd_Support[i].flags = 0;
			UdpSend(&UdpSend_Cmd_Support[i]);
	
			/* Funktion fertig? */
			if( UdpSend_Cmd_Support[i].status == 0 )
			{
				/* Timer zuruecksetzen */
				TON_1[i].IN = 0;
				TON(&TON_1[i]);	
			}
			/* Fehler aufgetreten */
			else if( (UdpSend_Cmd_Support[i].status != 0) && (UdpSend_Cmd_Support[i].status != 65535) )
			{
				/* spaetere Fehlerbehandlung */	
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
				brsstrcat( (UDINT)&LogMsg, (UDINT)": UdpSend_Cmd_Support -> Status=" );
				brsitoa(UdpSend_Cmd_Support[i].status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_Cmd_Support[i].status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
			}
		}
		else 	
		{	
			/* nur alle x Sekunden ein neues Kommando schicken */
			TON_1[i].IN = 1;
			TON_1[i].PT = 1000;
			TON(&TON_1[i]);
		
		}	
	}	
			
}
