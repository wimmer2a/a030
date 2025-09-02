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

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif


enum{
	STEP_OPEN_PORT = 0,
	STEP_SEND_STATUS,
	STEP_RECEIVE_DATA,
	STEP_ERROR,
};

void Slave(void)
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
			if(gTestConfig.Simulation.bEnable == 1)
				UdpOpen_0.port += (gTestConfig.Simulation.CpuSimID * CNT_TEST_CPU );
			UdpOpen_0.options = 0;
			UdpOpen(&UdpOpen_0);
			
			/* Funktion fertig? */
			if( UdpOpen_0.status == 0 )
			{
				Step.No = STEP_RECEIVE_DATA;	
			}
			/* Fehler aufgetreten */
			else if( (UdpOpen_0.status != 0) && (UdpOpen_0.status != 65535) )
			{
				/* spaetere Fehlerbehandlung */	
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpOpen -> Status=" );
				brsitoa(UdpOpen_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpOpen_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}
			break;

		/******************************/
		/* warten bis Kommando fertig */	
		/******************************/
		case STEP_RECEIVE_DATA:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_RECEIVE_DATA");
	
			UdpRecv_0.enable = 1;
			UdpRecv_0.ident = UdpOpen_0.ident;
			UdpRecv_0.pData = (UDINT)& ReceiveBuffer;
			UdpRecv_0.datamax = sizeof(ReceiveBuffer);
			UdpRecv_0.flags = 0;
			UdpRecv_0.pIpAddr = (UDINT)&ReceiveIP;
			UdpRecv(&UdpRecv_0);
			
			if( UdpRecv_0.status == 0 )
			{
				/* sind die Daten vom Master gekommen */
				if( brsstrcmp( (UDINT)&ReceiveIP, (UDINT)&gTestConfig.MasterIP) == 0)
				{				
					/* Groesse der empfangen Daten ueberpruefen */
					if( UdpRecv_0.recvlen == sizeof(gCmdFromMaster.Data) )
					{				
						/* um welches Kommando handelt es sich? */
						pCmd = (CmdFromMaster_typ*)&ReceiveBuffer;
				
						/* Daten umkopieren */
						brsmemcpy( (UDINT)&gCmdFromMaster.Data, (UDINT)&ReceiveBuffer, sizeof(gCmdFromMaster.Data) );	
						
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&LogMsg, (UDINT)"New Command received: CMD=" );
						
						switch(gCmdFromMaster.Data.Cmd)
						{
							case NO_CMD:						brsstrcat( (UDINT)&LogMsg, (UDINT)"NO_CMD"); break;
							case PAUSE:							brsstrcat( (UDINT)&LogMsg, (UDINT)"PAUSE"); break;
							case RESET:							brsstrcat( (UDINT)&LogMsg, (UDINT)"RESET"); break;
							case START_SINGLE:					brsstrcat( (UDINT)&LogMsg, (UDINT)"START_SINGLE"); break;
							case START_MULTI:					brsstrcat( (UDINT)&LogMsg, (UDINT)"START_MULTI"); break;
							case START_DURATION:				brsstrcat( (UDINT)&LogMsg, (UDINT)"START_DURATION"); break;
							case CANCEL:						brsstrcat( (UDINT)&LogMsg, (UDINT)"CANCEL"); break;
							case COPY_RESULT:					brsstrcat( (UDINT)&LogMsg, (UDINT)"COPY_RESULT"); break;
							case RESET_WITHOUT_CON_CHECK:		brsstrcat( (UDINT)&LogMsg, (UDINT)"RESET_WITHOUT_CON_CHECK"); break;
							
							default:					
								brsitoa(gCmdFromMaster.Data.Cmd, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
						}
						brsstrcat( (UDINT)&LogMsg, (UDINT)";DATA= ");						
						
						for(y=0; y<sizeof(gCmdFromMaster.Data.CmdData)/sizeof(gCmdFromMaster.Data.CmdData[0]); y++)
						{
							brsitoa(gCmdFromMaster.Data.CmdData[y], (UDINT)&TmpStr);
							brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);						
							brsstrcat( (UDINT)&LogMsg, (UDINT)" | ");						
						}
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
										
					}
					else
					{
						/* die Groesse passt nicht zusammen -> Fehler */
						/* FehlerFlag setzen */
						gCmdFromMaster.Status.bError = 1;
					}
				}
				else
				{
					/* Packete von anderen CPUs werden ignoriert */
				}
			}
			else if( UdpRecv_0.status == udpERR_NO_DATA )
			{
					/* in diesem Schritt bleiben */
			}
			else if( UdpRecv_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpRecv -> Status=" );
				brsitoa(UdpRecv_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;				
			}		
			break;			
			
//		/************************/
//		/* Status schicken 		*/
//		/************************/		
//		case STEP_SEND_STATUS:
//			brsstrcpy( (UDINT)&Step.Text, "STEP_SEND_STATUS");
//	
//			UdpSend_0.enable = 1;
//			UdpSend_0.ident =  UdpOpen_0.ident;
//			UdpSend_0.pHost = (UDINT)IP_MASTER_CPU;
//			UdpSend_0.port = PORT_NUMBER_CMD_FROM_MASTER;
//			UdpSend_0.pData = (UDINT)&gCmdFromMaster.Status;
//			UdpSend_0.datalen = sizeof(gCmdFromMaster.Status);
//			UdpSend_0.flags = 0;
//			UdpSend(&UdpSend_0);
//			
//			if( UdpSend_0.status == 0 )
//			{
//				/* ist das Kommando fertig abgearbeitet? */
//				if( gCmdFromMaster.Status.bBusy == 0 )
//				{				
//					/* n�chster Schritt */
//					Step.No = STEP_RECEIVE_DATA;
//				}
//			}
//			else if( UdpSend_0.status != 65535 )
//			{
//				/* Fehler aufgetreten */
//				Step.No = STEP_ERROR;				
//			}		
//			break;
						
		/*******************/
		/* Fehlerhandling  */
		/*******************/		
		case STEP_ERROR:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR");
			
			/* fuer spaeter */

			/* FehlerFlag setzen */
			gCmdFromMaster.Status.bError = 1;
			gCmdFromMaster.Status.bTimeOut = 1;
			/* ist keine UDP-Open Fehler vorhanden */
			if( UdpOpen_0.status == 0 )
			{
				/* in den Warte Schritt */
				Step.No = STEP_RECEIVE_DATA;			
			}
			break;	
	}	

	/* sobald sich ein Status aendert, aktuellen Status schicken */
	if( (UdpOpen_0.status == 0) && 
		( ( brsmemcmp( (UDINT)&gCmdFromMaster.Status, (UDINT)&OldCmdFromMaster.Status, sizeof(gCmdFromMaster.Status) ) != 0) || (TON_SendStatus.Q == 1)  ) )
		//		  ( (TON_SendStatus.Q == 1) && (gCmdFromMaster.Status.bBusy == 1) ) ) )
		{
		UdpSend_0.enable = 1;
		UdpSend_0.ident =  UdpOpen_0.ident;
		UdpSend_0.pHost = (UDINT)&gTestConfig.MasterIP;
		UdpSend_0.port = PORT_NUMBER_CMD_FROM_MASTER;
		UdpSend_0.pData = (UDINT)&gCmdFromMaster.Status;
		UdpSend_0.datalen = sizeof(gCmdFromMaster.Status);
		UdpSend_0.flags = 0;
		UdpSend(&UdpSend_0);
		
		if( UdpSend_0.status == 0 )
		{
			/* Timer zuruecksetzen */
			TON_SendStatus.IN = 0;
			TON(&TON_SendStatus);

			/* alten Status merken */
			brsmemcpy( (UDINT)&OldCmdFromMaster.Status, (UDINT)&gCmdFromMaster.Status, sizeof(gCmdFromMaster.Status)	);		
		}
		else if( UdpSend_0.status == udpERR_PARAMETER )
		{
			/* Logeintrag erstellen */
			brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpSend -> Status=" );
			brsitoa(UdpSend_0.status, (UDINT)&TmpStr);
			brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
			brsstrcat( (UDINT)&LogMsg, (UDINT)"(");
			brsstrcat( (UDINT)&LogMsg, (UDINT)&gTestConfig.MasterIP);
			brsstrcat( (UDINT)&LogMsg, (UDINT)")");
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
			/* Fehler aufgetreten */
			//		Step.No = STEP_ERROR;				
		}		
		
		
		else if( UdpSend_0.status != 65535 )
		{
			/* Logeintrag erstellen */
			brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpSend -> Status=" );
			brsitoa(UdpSend_0.status, (UDINT)&TmpStr);
			brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_0.status, (UDINT)"CmdToClient", (UDINT)&LogMsg, 0);
			/* Fehler aufgetreten */
	//		Step.No = STEP_ERROR;				
		}		
	}
	else
	{
		TON_SendStatus.IN = 1;
		TON_SendStatus.PT = 2000;
		TON(&TON_SendStatus);
	}



}



