/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CmdToMaster
 * File: Master.c
 * Author: GPI
 ********************************************************************
 * Implementation of program CmdToMaster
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
	
	STEP_ERROR,	
};

UINT GetLinearCurveValue( REAL SetValue, ConfigMasterAddIOAnalog_typ *pAnalogIO );


void Master( void )
{

	/* Schrittkette */
	switch(Step.No)
	{
		/********************/
		/* UDP Port �effnen */
		/********************/		
		case STEP_OPEN_PORT:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_OPEN_PORT");
						
			UdpOpen_0.enable = 1;
			UdpOpen_0.pIfAddr = 0;
			UdpOpen_0.port = PORT_NUMBER_CMD_TO_MASTER;
			UdpOpen_0.options = 0;
			UdpOpen(&UdpOpen_0);
			
			/* Funktion fertig? */
			if( UdpOpen_0.status == 0 )
			{
				Step.No = STEP_WAIT_FOR_DATA;	
			}
			/* Fehler aufgetreten */
			else if( (UdpOpen_0.status != 0) && (UdpOpen_0.status != 65535) )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpOpen -> Status=" );
				brsitoa(UdpOpen_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpOpen_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
				/*naechster Schritt */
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
			else if( (UdpRecv_0.status == 0) || ((iCN_CmdToMaster.bActive == 1) && (iCN_CmdToMaster.bNewCmd == 1)) )
			{		
				/* Packetgroesse kontrollieren */
				if( (sizeof(pCpuData->CmdFromClient.Data) == UdpRecv_0.recvlen) || (iCN_CmdToMaster.bActive == 1) )
				{				
					/* Bufferdaten zusammenstellen */
					for(i=0;i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
					{
						/* Pointer auf die richtigen Cpu-Daten legen */
						pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	

						/* Kommando einer CPU zuweisen */
						if( ((brsstrcmp( (UDINT)&pCpuData->IpAddr, (UDINT)&ReceiveIP) == 0) && (gMasterConfig.Cpu[i].bDo == 1)) ||
							( (iCN_CmdToMaster.bActive == 1) && (brsstrcmp( (UDINT)&pCpuData->IpAddr, (UDINT)&iCN_CmdToMaster.IpAddr) == 0)) ||
							( (gMasterConfig.Simulation.bEnable == 1) && ( UdpRecv_0.port == PORT_NUMBER_CMD_TO_MASTER + ((i+1) * CNT_TEST_CPU))) )
						{
							/* nochmal die gleiche Abfrage, damit evtuell auch Kommandos die ber UDP kommen, parallel mit iCN-Kommandos */
							if( (iCN_CmdToMaster.bActive == 1 ) || (brsstrcmp((UDINT)&pCpuData->IpAddr, (UDINT)&iCN_CmdToMaster.IpAddr) == 0) )
								pReceiveData = (CpuCmdFromClientData_typ*)&iCN_CmdToMaster.Data;
							else
								pReceiveData = (CpuCmdFromClientData_typ*)&ReceiveBuffer;
							
							/* gab es bereits eine Kommando mit der aktuellen ID? */
							if( pCpuData->CmdFromClient.Data.InternalID != pReceiveData->InternalID )
							{
								/* nochmal die gleiche Abfrage, damit evtuell auch Kommandos die ber UDP kommen, parallel mit iCN-Kommandos */
								if( (iCN_CmdToMaster.bActive == 1 ) || (brsstrcmp((UDINT)&pCpuData->IpAddr, (UDINT)&iCN_CmdToMaster.IpAddr) == 0) )
								{
									pCpuData->CmdFromClient.Type = ICN_CMD;
									/* Daten umkopieren */
									brsmemcpy( (UDINT)&pCpuData->CmdFromClient.Data, (UDINT)&iCN_CmdToMaster.Data, sizeof(pCpuData->CmdFromClient.Data) );
								}
								else
								{
									pCpuData->CmdFromClient.Type = UDP_CMD;
									/* Daten umkopieren */
									brsmemcpy( (UDINT)&pCpuData->CmdFromClient.Data, (UDINT)&ReceiveBuffer, sizeof(pCpuData->CmdFromClient.Data) );
								}
								/* eventueller Fehlerstatus des vorherigen Kommandos loeschen */
								pCpuData->CmdFromClient.Status.bError = 0;
								/* alten Status loeschen */
								brsmemset( (UDINT)&OldCmdFromClientStatus[i], 0, sizeof(OldCmdFromClientStatus[0]) );
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": command recived from " );								
								brsstrcat( (UDINT)&LogMsg, (UDINT)&pCpuData->IpAddr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" | " );					
								switch(pCpuData->CmdFromClient.Data.Cmd)
								{
									case WAIT_NO_CMD: 						brsstrcat( (UDINT)&LogMsg, (UDINT)"WAIT_NO_CMD"); break;
									case WARMRESTART_CPU: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"WARMRESTART_CPU"); break;
									case COLDRESTART_CPU: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"COLDRESTART_CPU"); break;
									case POWERFAIL_CPU: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"POWERFAIL_CPU"); break;
									case SW_ALL_IO_OFF: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"SW_ALL_IO_OFF"); break;
									case SW_ALL_IO_ON: 						brsstrcat( (UDINT)&LogMsg, (UDINT)"SW_ALL_IO_ON"); break;
									case SW_ALL_IO_POWERFAIL: 				brsstrcat( (UDINT)&LogMsg, (UDINT)"SW_ALL_IO_POWERFAIL"); break;
									case GLOBAL_IO_SW_ALL_OFF: 				brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_IO_SW_ALL_OFF"); break;
									case GLOBAL_IO_SW_ALL_ON: 				brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_IO_SW_ALL_ON"); break;
									case GLOBAL_IO_SW_ALL_POWERFAIL: 		brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_IO_SW_ALL_POWERFAIL"); break;
									case GLOBAL_IO_SW_SINGLE_OFF: 			brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_IO_SW_SINGLE_OFF"); break;
									case GLOBAL_IO_SW_SINGLE_ON: 			brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_IO_SW_SINGLE_ON"); break;
									case GLOBAL_IO_SW_SINGLE_POWERFAIL: 	brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_IO_SW_SINGLE_POWERFAIL"); break;
									case EXCLUSIVE_IO_SW_ALL_OFF: 			brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_IO_SW_ALL_OFF"); break;
									case EXCLUSIVE_IO_SW_ALL_ON: 			brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_IO_SW_ALL_ON"); break;
									case EXCLUSIVE_IO_SW_ALL_POWERFAIL: 	brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_IO_SW_ALL_POWERFAIL"); break;
									case EXCLUSIVE_IO_SW_SINGLE_OFF: 		brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_IO_SW_SINGLE_OFF"); break;
									case EXCLUSIVE_IO_SW_SINGLE_ON: 		brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_IO_SW_SINGLE_ON"); break;
									case EXCLUSIVE_IO_SW_SINGLE_POWERFAIL: 	brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_IO_SW_SINGLE_POWERFAIL"); break;
									case TESTSYSTEM_POWERFAIL:			 	brsstrcat( (UDINT)&LogMsg, (UDINT)"TESTSYSTEM_POWERFAIL"); break;
									case GLOBAL_ANALOG_IO_GET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_ANALOG_IO_GET_VALUE"); break;
									case GLOBAL_ANALOG_IO_SET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_ANALOG_IO_SET_VALUE"); break;
									case EXCLUSIVE_ANALOG_IO_GET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_ANALOG_IO_GET_VALUE"); break;
									case EXCLUSIVE_ANALOG_IO_SET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_ANALOG_IO_SET_VALUE"); break;
									case GET_MASTER_ACTUAL_DATE_AND_TIME:	brsstrcat( (UDINT)&LogMsg, (UDINT)"GET_MASTER_ACTUAL_DATE_AND_TIME"); break;
									case SUPPORT_CPU_GET_RESULTS:			brsstrcat( (UDINT)&LogMsg, (UDINT)"SUPPORT_CPU_GET_RESULTS"); break;
									case SUPPORT_CPU_RESET_ALL:				brsstrcat( (UDINT)&LogMsg, (UDINT)"SUPPORT_CPU_RESET_ALL"); break;
									default:
										brsstrcat( (UDINT)&LogMsg, (UDINT)" | ");						
										brsitoa(pCpuData->CmdFromClient.Data.Cmd, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
										break;
								}
								
								brsstrcat( (UDINT)&LogMsg, (UDINT)";DATA_UDINT= ");						
								for(y=0; y<sizeof(pCpuData->CmdFromClient.Data.CmdData)/sizeof(pCpuData->CmdFromClient.Data.CmdData[0]); y++)
								{
									brsstrcat( (UDINT)&LogMsg, (UDINT)" | ");						
									brsitoa(pCpuData->CmdFromClient.Data.CmdData[y], (UDINT)&TmpStr);
									brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);						
								}											
								brsstrcat( (UDINT)&LogMsg, (UDINT)";DATA_REAL= ");						
								for(y=0; y<sizeof(gCmdToMaster.Data.CmdDataReal)/sizeof(gCmdToMaster.Data.CmdDataReal[0]); y++)
								{
									brsitoa(gCmdToMaster.Data.CmdDataReal[y], (UDINT)&TmpStr);
									brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);						
									brsstrcat( (UDINT)&LogMsg, (UDINT)" | ");						
								}
							
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, UdpRecv_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);	
							}
							break;
						}
					}
				}
				else
				{
					/* Fehler zurueckschicken */
			// Pointer nicht zugewiesen
				//	pCpuData->CmdFromClient.Status.bError = 1;
				}
			}
			else if( UdpRecv_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"CmdToMaster: UdpRecv -> Status=" );
				brsitoa(UdpRecv_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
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
	/* Schleife ueber den ganzen Buffer */
	for(i=0;i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
	{
		/* Pointer auf die richtigen Cpu-Daten legen */
		pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
	
		/* interne ID umkopieren, weil ein neues Kommando vorhanden ist */
		pCpuData->CmdFromClient.Status.InternalID = pCpuData->CmdFromClient.Data.InternalID;
		
		switch(pCpuData->CmdFromClient.Data.Cmd)
		{
			case WAIT_NO_CMD:
				/* wenn kein Test laeuft, Zaehler zuruecksetzen */
				if( gTestControl.Cmd.bStart == 0 )
				{
					pCpuData->CheckReconnection.OverAllCnt = 0;
				}
				/* Zaehler reseten */
				Cnt[i] = 0;
				/* Merker zuruecksetzen */
				bFirstToggleFinished[i] = 0;
				bCpuSwitchTestsystemPowerfail[i] = 0;

				break;
		
			case POWERFAIL_CPU:
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
				/* CPU auschalten */
				if( gMasterConfig.Cpu[i].bDo == 1 )
				{
					gMasterConfig.Cpu[i].bDo = 0;
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
					brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd POWERFAIL_CPU -> Cpu switched off" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);						
				}
				/* bei Bedarf Defaultwert setzen */
				if( pCpuData->CmdFromClient.Data.CmdData[0] == 0 )
					RestartTimer[i].PT = DefaultPowerfailTime_ms;
				else
					RestartTimer[i].PT = pCpuData->CmdFromClient.Data.CmdData[0];
				
				/* Timer starten */
				RestartTimer[i].IN = 1;
				TON(&RestartTimer[i]);
				
				/* ist der Timer abgelaufen? */
				if( RestartTimer[i].Q == 1 )
				{
					pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;
					/* CPU einchalten */
					gMasterConfig.Cpu[i].bDo = 1;
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
					brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd POWERFAIL_CPU -> Cpu switched on" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);						
					/* Status richtig setzen */
					pCpuData->CmdFromClient.Status.bBusy = 0;
					pCpuData->CmdFromClient.Status.bFinished = 1;
					/* Onlinecheck-Flag setzen */
					pCpuData->CheckReconnection.bStart = 1;
					/* Timer zuruecksetzen */
					RestartTimer[i].IN = 0;
					TON(&RestartTimer[i]); 
				}
				break;

			case WARMRESTART_CPU:
				/* Logeintrag erstellen */
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);		
				/* die Test-CPU führt eine gewuenschten Neustart selber aus */
				pCpuData->CmdFromClient.Status.bBusy = 0;
				pCpuData->CmdFromClient.Status.bFinished = 1;
				/* Onlinecheck-Flag setzen */
				pCpuData->CheckReconnection.bStart = 1;
				/* Kommando loeschen */
				pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;
				break;
							
			case COLDRESTART_CPU:
				/* Logeintrag erstellen */
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);		
				/* die Test-CPU faehrt eine gewünschten Neustart selber aus */
				pCpuData->CmdFromClient.Status.bBusy = 0;
				pCpuData->CmdFromClient.Status.bFinished = 1;
				/* Onlinecheck-Flag setzen */
				pCpuData->CheckReconnection.bStart = 1;
				/* Kommando loeschen */
				pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;
				
				break;
					
			case SW_ALL_IO_ON:
			case GLOBAL_IO_SW_ALL_ON:
			case GLOBAL_IO_SW_SINGLE_ON:
			case EXCLUSIVE_IO_SW_ALL_ON:
			case EXCLUSIVE_IO_SW_SINGLE_ON:				
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
				
				/* darf ein IO gesetzt werden ? */
				if( TON_SwitchOnDelay[i].Q == 1 )
				{
					/* sind alle IOs richtig gesetzt? */
					if( Cnt[i] >= sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]) )
					{
						for( x=0; x<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); x++)
						{
							
							/* ist eine Fehler an einem IO aufgetreten? */
							if( (gMasterConfig.IO[x].bDoStatus != 0) && ( IoSwitchedByCmd[i].bSwitch[x] == 1) )
							{
								/* Fehlerbit setzen */
								pCpuData->CmdFromClient.Status.bError = 1;
							}
						}
						
						/* Flags leoschen */
						brsmemset( (UDINT)&IoSwitchedByCmd[i].bSwitch[0], 0, sizeof(IoSwitchedByCmd[0]) );
						/* Kommando loeschen */
						pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;
						/* Status richtig setzen */					
						pCpuData->CmdFromClient.Status.bBusy = 0;
						pCpuData->CmdFromClient.Status.bFinished = 1;
						/* Zaehler reseten */
						Cnt[i] = 0;
					}
					else
					{
						/* alle IOs durchsuchen */
						for(; Cnt[i]<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); Cnt[i]++)
						{
							/* ist der IO-Punkt konfiguriert? */
							if( gMasterConfig.IO[ Cnt[i] ].bEnable == 1 )
							{
								/* alle globalen und exclusiven IOs einschalten */
								if( ( pCpuData->CmdFromClient.Data.Cmd == SW_ALL_IO_ON ) &&
									( (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) ||	/* dieser IO-Punkt gehoert zu dieser CPU (exclusive)*/ 
								 	  (brsstrlen( (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) ) )										/* globaler IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd SW_ALL_IO_ON -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );

									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);										

									/* IO einschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 0)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}
								}
								/* alle globale IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_IO_SW_ALL_ON) &&
								 	     (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) )							/* globaler IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_IO_SW_ALL_ON -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO einschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 0)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}
								}
								/* bestimmte globale IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_IO_SW_SINGLE_ON) &&
								 	     (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) && 							/* globaler IO Punkt */
									     (gMasterConfig.IO[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes ueberpruefen */									
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_IO_SW_SINGLE_ON -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO einschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 0)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}						
								/* alle exclusiven IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_IO_SW_ALL_ON) &&
								 	     (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0) )	/* exclusiver IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_IO_SW_ALL_ON -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO einschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 0)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;	
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}
								/* bestimmte exclusiveb IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_IO_SW_SINGLE_ON) &&
								 	     (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0) && 	/* exclusiver IO Punkt */
									     (gMasterConfig.IO[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )				/* index des IO Punktes ueberpruefen */									
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)"CmdToMaster: Cmd EXCLUSIVE_IO_SW_SINGLE_ON -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO einschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 0)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;	
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}	
							}
						}				
					}
				}		
				break;

			case SW_ALL_IO_OFF:
			case GLOBAL_IO_SW_ALL_OFF:
			case GLOBAL_IO_SW_SINGLE_OFF:
			case EXCLUSIVE_IO_SW_ALL_OFF:
			case EXCLUSIVE_IO_SW_SINGLE_OFF:
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
				
				/* darf ein IO gesetzt werden ? */
				if( TON_SwitchOnDelay[i].Q == 1 )
				{
					/* sind alle IOs richtig gesetzt? */
					if( Cnt[i] >= sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]) )
					{
						for( x=0; x<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); x++)
						{
							/* ist eine Fehler an einem IO aufgetreten? */
							if( (gMasterConfig.IO[x].bDoStatus != 0) && (IoSwitchedByCmd[i].bSwitch[x] == 1) )
							{
								/* Fehlerbit setzen */
								pCpuData->CmdFromClient.Status.bError = 1;
							}
						}
						
						/* Flags loeschen */
						brsmemset( (UDINT)&IoSwitchedByCmd[i].bSwitch[0], 0, sizeof(IoSwitchedByCmd[0]) );
						/* Kommando loeschen */
						pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;
						/* Status richtig setzen */					
						pCpuData->CmdFromClient.Status.bBusy = 0;
						pCpuData->CmdFromClient.Status.bFinished = 1;
						/* Zaehler reseten */
						Cnt[i] = 0;
					}
					else
					{
						/* alle IOs durchsuchen */
						for(; Cnt[i]<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); Cnt[i]++)
						{
							/* ist der IO-Punkt konfiguriert? */
							if( gMasterConfig.IO[ Cnt[i] ].bEnable == 1 )
							{
								/* alle globalen und exclusiven IOs ausschalten */
								if( ( pCpuData->CmdFromClient.Data.Cmd == SW_ALL_IO_OFF ) &&
									( (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) ||	/* dieser IO-Punkt gehoert zu dieser CPU (exclusive)*/ 
								 	  (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) ) )										/* globaler IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd SW_ALL_IO_OFF -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO ausschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 1)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}
								/* alle globale IOs ausschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_IO_SW_ALL_OFF) &&
								 	     (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) )							/* globaler IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_IO_SW_ALL_OFF -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO ausschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 1)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}
								/* bestimmte globale IOs ausschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_IO_SW_SINGLE_OFF) &&
								 	     (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) && 							/* globaler IO Punkt */
									     (gMasterConfig.IO[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes überprüfen */									
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_IO_SW_SINGLE_OFF -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO ausschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 1)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}						
								/* alle exclusiven IOs ausschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_IO_SW_ALL_OFF) &&
								 	     (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0) )	/* exclusiver IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_IO_SW_ALL_OFF -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO ausschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 1)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;	
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}
								/* bestimmte exclusiveb IOs ausschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_IO_SW_SINGLE_OFF) &&
								 	     (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0) && 	/* exclusiver IO Punkt */
									     (gMasterConfig.IO[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )				/* index des IO Punktes ueberpruefen */									
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_IO_SW_SINGLE_OFF -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

									/* IO ausschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bInverted == 1)
									{
										/* FLag setzen, da dieser IO per Kommando gesetzt wurde */
										IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;
										/* IO schalten */
										gMasterConfig.IO[ Cnt[i] ].bDo = 1;
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;	
									}
									else
									{
										gMasterConfig.IO[ Cnt[i] ].bDo = 0;
									}						
								}	
							}
						}				
					}
				}
				break;	

			case SW_ALL_IO_POWERFAIL:
			case GLOBAL_IO_SW_ALL_POWERFAIL:
			case GLOBAL_IO_SW_SINGLE_POWERFAIL:
			case EXCLUSIVE_IO_SW_ALL_POWERFAIL:
			case EXCLUSIVE_IO_SW_SINGLE_POWERFAIL:
			case TESTSYSTEM_POWERFAIL:				
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
				
				/* darf ein IO gesetzt werden ? */
				if( TON_SwitchOnDelay[i].Q == 1 )
				{
					/* sind alle IOs richtig gesetzt? */
					if( Cnt[i] >= sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]) )
					{
						/* ist der erste Schaltvorgang beendet? */
						if( bFirstToggleFinished[i] == 1 )
						{						
							/* muss das TestSystem geschalten werden? -> CPU noch bedienen */
							if( pCpuData->CmdFromClient.Data.Cmd == TESTSYSTEM_POWERFAIL )
							{
								gMasterConfig.Cpu[i].bDo = 1;
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd TESTSYSTEM_POWERFAIL -> CPU switched on" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);												
							}

							for( x=0; x<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); x++)
							{
								/* ist eine Fehler an einem IO aufgetreten? */
								if( (gMasterConfig.IO[x].bDoStatus != 0) && ( IoSwitchedByCmd[i].bSwitch[x] == 1) )
								{
									/* Fehlerbit setzen */
									pCpuData->CmdFromClient.Status.bError = 1;
								}
							}
							/* Flags loeschen */
							brsmemset( (UDINT)&IoSwitchedByCmd[i].bSwitch[0], 0, sizeof(IoSwitchedByCmd[0]) );
													
							/* Onlinecheck-Flag setzen, wenn das Testsystem neu gestartet wurde */
							if( pCpuData->CmdFromClient.Data.Cmd == TESTSYSTEM_POWERFAIL )
								pCpuData->CheckReconnection.bStart = 1;

							/* Kommando loeschen */
							pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;

							/* Status richtig setzen */					
							pCpuData->CmdFromClient.Status.bBusy = 0;
							pCpuData->CmdFromClient.Status.bFinished = 1;
						}
						else
						{
							/* muss das TestSystem geschalten werden? -> CPU noch bedienen */
							if( (pCpuData->CmdFromClient.Data.Cmd == TESTSYSTEM_POWERFAIL) && (bCpuSwitchTestsystemPowerfail[i] == 0) )
							{
								gMasterConfig.Cpu[i].bDo = 0;
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd TESTSYSTEM_POWERFAIL -> CPU switched off" );
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
								bCpuSwitchTestsystemPowerfail[i] = 1;
							}

							/* bei Bedarf Defaultwert setzen */
							if( pCpuData->CmdFromClient.Data.CmdData[1] == 0 )
								RestartTimer[i].PT = 3000;
							else
								RestartTimer[i].PT = pCpuData->CmdFromClient.Data.CmdData[1];
							
							/* Timer starten */
							RestartTimer[i].IN = 1;
							TON(&RestartTimer[i]);
							
							/* ist der Timer abgelaufen? */
							if( RestartTimer[i].Q == 1 )
							{						
								/* Zaehler reseten */
								Cnt[i] = 0;		
								/* Timer zuruecksetzen */
								RestartTimer[i].IN = 0;
								TON(&RestartTimer[i]); 										
								/* Merker setzen */					
								bFirstToggleFinished[i] = 1;
							}
						}
					}
					else
					{
						/* alle IOs durchsuchen */
						for(; Cnt[i]<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); Cnt[i]++)
						{
							/* ist der IO-Punkt konfiguriert? */
							if( gMasterConfig.IO[ Cnt[i] ].bEnable == 1 )
							{
								/* alle globalen und exclusiven IOs einschalten (auch beim TestSystemTest )*/
								if( ( (pCpuData->CmdFromClient.Data.Cmd == SW_ALL_IO_POWERFAIL) || (pCpuData->CmdFromClient.Data.Cmd == TESTSYSTEM_POWERFAIL) ) &&
									( (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) ||	/* dieser IO-Punkt gehoert zu dieser CPU (exclusive)*/ 
								 	  (brsstrlen( (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) ) )										/* globaler IO Punkt */
								{			
									/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									
									if( pCpuData->CmdFromClient.Data.Cmd == SW_ALL_IO_POWERFAIL )
										brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd SW_ALL_IO_POWERFAIL -> " );
									if( pCpuData->CmdFromClient.Data.Cmd == TESTSYSTEM_POWERFAIL )
										brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd TESTSYSTEM_POWERFAIL -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									
									/* beim ersten Durchlauf auschalten */
									if( bFirstToggleFinished[i] == 0)
									{
										if(	(gMasterConfig.IO[ Cnt[i] ].bDo == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
										else if( (gMasterConfig.IO[ Cnt[i] ].bDo == 0) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off INV" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
									}	
									else
									{
										if(	(IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
										}
										else if( (IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on INV" );
										}
									}
									
									if(	IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1 )
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);										
																			
									/* wurde der IO auf 1 geschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bDo == 1 )
									{
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}				
								}
								/* alle globale IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_IO_SW_ALL_POWERFAIL) &&
								 	     (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) )							/* globaler IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_IO_SW_ALL_POWERFAIL -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									
									/* beim ersten Durchlauf auschalten */
									if( bFirstToggleFinished[i] == 0)
									{
										if(	(gMasterConfig.IO[ Cnt[i] ].bDo == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
										else if( (gMasterConfig.IO[ Cnt[i] ].bDo == 0) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off INV" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
									}	
									else
									{
										if(	(IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
										}
										else if( (IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on INV" );
										}
									}
									
									if(	IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1 )
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);	
																		
									/* wurde der IO auf 1 geschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bDo == 1 )
									{
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}				
								}
								/* bestimmte globale IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_IO_SW_SINGLE_POWERFAIL) &&
								 	     (brsstrlen((UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0 ) && 							/* globaler IO Punkt */
									     (gMasterConfig.IO[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes ueberpruefen */									
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_IO_SW_SINGLE_POWERFAIL -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									
									/* beim ersten Durchlauf auschalten */
									if( bFirstToggleFinished[i] == 0)
									{
										if(	(gMasterConfig.IO[ Cnt[i] ].bDo == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
										else if( (gMasterConfig.IO[ Cnt[i] ].bDo == 0) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off INV" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
									}	
									else
									{
										if(	(IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
										}
										else if( (IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on INV" );
										}
									}
									
									if(	IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1 )
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);		
																											
									/* wurde der IO auf 1 geschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bDo == 1 )
									{
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}				
								}						
								/* alle exclusiven IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_IO_SW_ALL_POWERFAIL) &&
								 	     (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0) )	/* exclusiver IO Punkt */
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_IO_SW_ALL_POWERFAIL -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									
									/* beim ersten Durchlauf auschalten */
									if( bFirstToggleFinished[i] == 0)
									{
										if(	(gMasterConfig.IO[ Cnt[i] ].bDo == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
										else if( (gMasterConfig.IO[ Cnt[i] ].bDo == 0) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off INV" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
									}	
									else
									{
										if(	(IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
										}
										else if( (IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on INV" );
										}
									}
									
									if(	IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1 )
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);	
																												
									/* wurde der IO auf 1 geschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bDo == 1 )
									{
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}				
								}
								/* bestimmte exclusive IOs einschalten */
								else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_IO_SW_SINGLE_POWERFAIL) &&
								 	     (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&gMasterConfig.IO[ Cnt[i] ].CpuName) == 0) && 	/* exclusiver IO Punkt */
									     (gMasterConfig.IO[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )				/* index des IO Punktes ueberpruefen */									
								{			
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_IO_SW_SINGLE_POWERFAIL -> " );
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ Cnt[i] ].Name);
									
									/* beim ersten Durchlauf auschalten */
									if( bFirstToggleFinished[i] == 0)
									{
										if(	(gMasterConfig.IO[ Cnt[i] ].bDo == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
										else if( (gMasterConfig.IO[ Cnt[i] ].bDo == 0) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched off INV" );
											/* Flag setzen, da dieser IO per Kommando gesetzt wurde */
											IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] = 1;											
										}
									}	
									else
									{
										if(	(IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 0) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 1;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on" );
										}
										else if( (IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1) && (gMasterConfig.IO[ Cnt[i] ].bInverted == 1) )
										{
											gMasterConfig.IO[ Cnt[i] ].bDo = 0;
											brsstrcat( (UDINT)&LogMsg, (UDINT)" switched on INV" );
										}
									}

									if(	IoSwitchedByCmd[i].bSwitch[ Cnt[i] ] == 1 )
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);	
																												
									/* wurde der IO auf 1 geschalten */
									if( gMasterConfig.IO[ Cnt[i] ].bDo == 1 )
									{
										/* Einschaltverzoegerung zuruecksetzen */	
										TON_SwitchOnDelay[i].IN = 0;
										TON(&TON_SwitchOnDelay[i]);	
										Cnt[i]++;
										break;										
									}				
								}	
							}
						}				
					}
				}		
				break;				

			case GLOBAL_ANALOG_IO_SET_VALUE:
			case EXCLUSIVE_ANALOG_IO_SET_VALUE:				
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
		
				/* alle IOs durchsuchen */
				for(Cnt[i]=0; Cnt[i]<sizeof(gMasterConfig.AdditionalIO.Analog)/sizeof(gMasterConfig.AdditionalIO.Analog[0]); Cnt[i]++)
				{
					/* ist der IO-Punkt konfiguriert? */
					if( gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].bEnable == 1 )
					{
						if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_ANALOG_IO_SET_VALUE) &&
							(brsstrlen((UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].CpuName) == 0 ) && 							/* globaler IO Punkt */
						    (gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes ueberpruefen */									
						{	
														
							Status = GetLinearCurveValue( pCpuData->CmdFromClient.Data.CmdDataReal[0], &gMasterConfig.AdditionalIO.Analog[ Cnt[i] ]);
								
							if( Status == 0)
							{									
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_ANALOG_IO_SET_VALUE -> " );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" set to " );
								brsftoa( pCpuData->CmdFromClient.Data.CmdDataReal[0], (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].UnitText);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" (" );
								brsitoa( gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].iOutput, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
								brsstrcat( (UDINT)&LogMsg, (UDINT)" )" );
								
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
							}
							else
							{
								pCpuData->CmdFromClient.Status.bError = 1;
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": ERROR at Cmd GLOBAL_ANALOG_IO_SET_VALUE -> " );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" -> change to " );
								brsftoa( pCpuData->CmdFromClient.Data.CmdDataReal[0], (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].UnitText);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" not possible" );
								
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
								TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
							}	
						}											
						else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_ANALOG_IO_SET_VALUE) &&
							     (brsstrcmp((UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].CpuName, (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0 ) && 	/* exclusiver IO Punkt */
						    	 (gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes ueberpruefen */									
						{	
														
							Status = GetLinearCurveValue( pCpuData->CmdFromClient.Data.CmdDataReal[0], &gMasterConfig.AdditionalIO.Analog[ Cnt[i] ]);
								
							if( Status == 0)
							{									
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_ANALOG_IO_SET_VALUE -> " );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" set to " );
								brsftoa( pCpuData->CmdFromClient.Data.CmdDataReal[0], (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].UnitText);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" (" );
								brsitoa( gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].iOutput, (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
								brsstrcat( (UDINT)&LogMsg, (UDINT)" )" );
								
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
							}
							else
							{
								pCpuData->CmdFromClient.Status.bError = 1;
								/* Logeintrag erstellen */
								brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
								brsstrcat( (UDINT)&LogMsg, (UDINT)": ERROR at Cmd EXCLUSIVE_ANALOG_IO_SET_VALUE -> " );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].Description);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" -> change to " );
								brsftoa( pCpuData->CmdFromClient.Data.CmdDataReal[0], (UDINT)&TmpStr);
								brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
								brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].UnitText);
								brsstrcat( (UDINT)&LogMsg, (UDINT)" not possible" );
								
								GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
								TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
							}	
						}											
					}					
				}	
										
				/* Kommando loeschen */
				pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;

				/* Status richtig setzen */					
				pCpuData->CmdFromClient.Status.bBusy = 0;		
				/* es wurde kein Wert gefunden*/
										
				pCpuData->CmdFromClient.Status.bFinished = 1;
					
				break;				
																						
			case GLOBAL_ANALOG_IO_GET_VALUE:
			case EXCLUSIVE_ANALOG_IO_GET_VALUE:				
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					

				/* alle IOs durchsuchen */
				for(Cnt[i]=0; Cnt[i]<sizeof(gMasterConfig.AdditionalIO.Analog)/sizeof(gMasterConfig.AdditionalIO.Analog[0]); Cnt[i]++)
				{
					/* ist der IO-Punkt konfiguriert? */
					if( gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].bEnable == 1 )
					{
						/* globaler IO */
						if( (pCpuData->CmdFromClient.Data.Cmd == GLOBAL_ANALOG_IO_GET_VALUE) &&
							(brsstrlen((UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].CpuName) == 0 ) && 							/* globaler IO Punkt */
						    (gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes ueberpruefen */									
						{			
							/* alte Daten loeschen */
							brsmemset( (UDINT)&pCpuData->CmdFromClient.Status.ReceiveCmdData, 0, sizeof(pCpuData->CmdFromClient.Status.ReceiveCmdData));
							/*Gesetzten Wert uebergeben */							
							pCpuData->CmdFromClient.Status.ReceiveCmdData.ActAnalogValue = gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].ActValue;
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
							brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GLOBAL_ANALOG_IO_GET_VALUE -> " );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].Description);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" value =  " );
							brsftoa( pCpuData->CmdFromClient.Status.ReceiveCmdData.ActAnalogValue, (UDINT)&TmpStr);
							brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].UnitText);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" returned" );
							
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
						}
						/* exclusiver IO */											
						else if( (pCpuData->CmdFromClient.Data.Cmd == EXCLUSIVE_ANALOG_IO_GET_VALUE) &&
							     (brsstrcmp((UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].CpuName, (UDINT)&gMasterConfig.Cpu[i].CpuName) == 0 ) && 	/* exclusiver IO Punkt */
						    	 (gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].AliasIdxFromCpu == pCpuData->CmdFromClient.Data.CmdData[0]) )	/* index des IO Punktes ueberpruefen */									
						{	
							/* alte Daten loeschen */
							brsmemset( (UDINT)&pCpuData->CmdFromClient.Status.ReceiveCmdData, 0, sizeof(pCpuData->CmdFromClient.Status.ReceiveCmdData));
							/*Gesetzten Wert uebergeben */							
							pCpuData->CmdFromClient.Status.ReceiveCmdData.ActAnalogValue = gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].ActValue;	
							/* Logeintrag erstellen */
							brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
							brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd EXCLUSIVE_ANALOG_IO_GET_VALUE -> " );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].Description);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" value =  " );
							brsftoa( pCpuData->CmdFromClient.Status.ReceiveCmdData.ActAnalogValue, (UDINT)&TmpStr);
							brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
							brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.AdditionalIO.Analog[ Cnt[i] ].UnitText);
							brsstrcat( (UDINT)&LogMsg, (UDINT)" returned" );
							
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
						}
					}
				}
				
				/* Kommando loeschen */
				pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;

				/* Status richtig setzen */					
				pCpuData->CmdFromClient.Status.bBusy = 0;		
				/* es wurde kein Wert gefunden*/
										
				pCpuData->CmdFromClient.Status.bFinished = 1;	
				break;

				
			case GET_MASTER_ACTUAL_DATE_AND_TIME:			
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
				
				/* alte Daten loeschen */
				brsmemset( (UDINT)&pCpuData->CmdFromClient.Status.ReceiveCmdData, 0, sizeof(pCpuData->CmdFromClient.Status.ReceiveCmdData));
				/*Aktuelle Zeit uebergeben */
				pCpuData->CmdFromClient.Status.ReceiveCmdData.ActDateTime = (UDINT)DTGetTime_0.DT1;	
			
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
				brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd GET_MASTER_ACTUAL_DATE_AND_TIME -> actTime = " );
				ascDT( pCpuData->CmdFromClient.Status.ReceiveCmdData.ActDateTime, (UDINT)&TmpStr, sizeof(TmpStr));
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr );
				brsstrcat( (UDINT)&LogMsg, (UDINT)" returned" );			
		
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
				
				/* Kommando loeschen */
				pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;

				/* Status richtig setzen */					
				pCpuData->CmdFromClient.Status.bBusy = 0;		
				pCpuData->CmdFromClient.Status.bFinished = 1;	
				break;
				
			case SUPPORT_CPU_RESET_ALL:
			case SUPPORT_CPU_GET_RESULTS:			
				/* Flag setzen, dass das Kommando bearbeitet wird */
				pCpuData->CmdFromClient.Status.bBusy = 1;
				pCpuData->CmdFromClient.Status.bFinished = 0;					
				
				if( (gMasterConfig.ParallelRun.bEnable == 1) && (pCpuData->CmdFromClient.Data.Cmd == SUPPORT_CPU_RESET_ALL))
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
					brsstrcat( (UDINT)&LogMsg, (UDINT)": Cmd SUPPORT_CPU_RESET_ALL is not supported mit gMasterConfig.ParallelRun.bEnable = 1, CMD canceled" );
			
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
									
					/* Status richtig setzen */					
					pCpuData->CmdFromClient.Status.bBusy = 0;			
					pCpuData->CmdFromClient.Status.bError = 1;	
					pCpuData->CmdFromClient.Status.bFinished = 1;	
					break;
				}
				
				for(Cnt[i]=0;Cnt[i]<CNT_SUPPORT_CPU;Cnt[i]++)
				{	
					/* Pointer auf die richtigen Cpu-Daten legen */
					pSupportCpuData = (Cpu_typ*)(gSupportCpuDataAdr + sizeof(Cpu_typ)*Cnt[i]);	
			
					switch(SupportCpuStep[ Cnt[i] ])
					{					
						/* Komamndo an SupportCPU schicken */
						case 0:							
							/* CPU ist Online */	
							if(pSupportCpuData->Status.OnlineState == RUN)
							{
								SupportCpuStep[ Cnt[i] ] = 1;
							}
							break;
							
						/* Kommando kann geschickt werden */	
						case 1:
							/* es wird kein Kommando ausgeführt */
							if( (pSupportCpuData->CmdToClient.Status.bBusy == 0) && (pSupportCpuData->CmdToClient.bSend == 0) )
							{
								/* Kommando setzen */
								if(pCpuData->CmdFromClient.Data.Cmd == SUPPORT_CPU_GET_RESULTS)
								{
									/*Ergebnisse auf MasterCPU umkopieren */
									pSupportCpuData->CmdToClient.Data.Cmd = COPY_RESULT;
									/* nächster Schritt */
									SupportCpuStep[ Cnt[i] ] = 10;
									
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": SUPPORT_CPU_GET_RESULTS -> sending cmd COPY_RESULT to SupportCPU " );							
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ pSupportCpuData->Intern.IoIdx ].Name); 
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);			
								}
								else
								{
									pSupportCpuData->CmdToClient.Data.Cmd = RESET_WITHOUT_CON_CHECK;
									/* naechster Schritt */
									SupportCpuStep[ Cnt[i] ] = 11;
									
									/* Logeintrag erstellen */
									brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
									brsstrcat( (UDINT)&LogMsg, (UDINT)": SUPPORT_CPU_RESET_ALL -> sending cmd RESET to SupportCPU " );							
									brsstrcat( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[ pSupportCpuData->Intern.IoIdx ].Name); 
									GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);			
									
								}
								pSupportCpuData->CmdToClient.bSend = 1;
							}
							break;		
							
						case 10:
							
							/* warten, bis das Kommando fertig ist */
							if( (pSupportCpuData->CmdToClient.bSend == 0) && 
								(pSupportCpuData->CmdToClient.Status.bFinished == 1) )
							{
								/* eventuellen Fehler merken */
								bSupportCpuCmdError |= pSupportCpuData->CmdToClient.Status.bError;
								/* naechster Schritt */
								SupportCpuStep[ Cnt[i] ] = 100;
							}
							break;
							
						case 11:						
							/* beim RESET startet die CPU neu, deswegen muss das Kommando erneut geschickt werden */
							if( (pSupportCpuData->Status.OnlineState == RUN) && 
								(pSupportCpuData->CmdToClient.Status.bBusy == 0) &&
								(pSupportCpuData->CmdToClient.Status.ActCmd != RESET) && 
								(pSupportCpuData->CmdToClient.bSend == 0) )
							{
								pSupportCpuData->CmdToClient.Data.Cmd = RESET_WITHOUT_CON_CHECK;			
								pSupportCpuData->CmdToClient.bSend = 1;
								/* nächster Schritt */
								SupportCpuStep[ Cnt[i] ] = 10;
							}
							break;
							
							
							
						case 100:
						
							/* auf die anderen CPUs warten */
							break;											
					}
				}
				
				bSupportCpuCmdFinished = 1;
				
				for(Cnt[i]=0;Cnt[i]<CNT_SUPPORT_CPU;Cnt[i]++)
				{	
					if( (SupportCpuStep[ Cnt[i] ] != 100) && (SupportCpuStep[ Cnt[i] ] != 0) )
						bSupportCpuCmdFinished = 0; 
				}
				
				if(bSupportCpuCmdFinished == 1)
				{	
					/* Schrittkette zuruecksetzen */
					brsmemset( (UDINT)&SupportCpuStep, 0,sizeof(SupportCpuStep));
					/* Kommando loeschen */
					pCpuData->CmdFromClient.Data.Cmd = WAIT_NO_CMD;
					/* Status richtig setzen */	
					pCpuData->CmdFromClient.Status.bError = bSupportCpuCmdError;
					pCpuData->CmdFromClient.Status.bBusy = 0;										
					pCpuData->CmdFromClient.Status.bFinished = 1;
					
					/* Merker loeschen */
					bSupportCpuCmdError = 0;	
				}
				break;
				
				
				
			default:
				/* Kommando nicht projektiert */			
				pCpuData->CmdFromClient.Status.bError = 1;
				pCpuData->CmdFromClient.Status.bBusy = 0;
				pCpuData->CmdFromClient.Status.bFinished = 1;
				
				break;
		}
			
		/* Einschaltverzoegerung */
		TON_SwitchOnDelay[i].IN = 1;
		TON_SwitchOnDelay[i].PT = gMasterConfig.ParallelRun.SwitchOnDelay_ms;
		TON(&TON_SwitchOnDelay[i]);
		
							
		/************************************************************************************/
		/* aktueller Status des Kommando schicken, aber nur wenn die Gegenstelle im Run ist */
		/************************************************************************************/
		if( pCpuData->Status.OnlineState == RUN ) 
		{ 
		    if( ( brsmemcmp( (UDINT)&pCpuData->CmdFromClient.Status, (UDINT)&OldCmdFromClientStatus[i], sizeof(OldCmdFromClientStatus[i]) ) != 0) || (TON_SendStatus[i].Q == 1) )
			{
				if( CmdFromClientStatus[i].InternalID == 0 )
				{
					/* aktuellen Status merken, damit er sich in der Zwischenzeit aendern kann */
					brsmemcpy( (UDINT)&CmdFromClientStatus[i], (UDINT)&pCpuData->CmdFromClient.Status, sizeof(CmdFromClientStatus[i]) );		
				}
				
				if( pCpuData->CmdFromClient.Type == UDP_CMD )
				{	
					/*********************/
					/* Status schicken   */
					/*********************/		
					UdpSend_State[i].enable = 1;
					UdpSend_State[i].ident = UdpOpen_0.ident;
					UdpSend_State[i].pHost = (UDINT)&pCpuData->IpAddr;
					UdpSend_State[i].port = PORT_NUMBER_CMD_TO_MASTER;
					if(gMasterConfig.Simulation.bEnable == 1)
						UdpSend_State[i].port += ((i+1) * CNT_TEST_CPU);
					else
					UdpSend_State[i].pData = (UDINT)&CmdFromClientStatus[i];
					UdpSend_State[i].datalen = sizeof(CmdFromClientStatus[i]);
					UdpSend_State[i].flags = 0;
					UdpSend(&UdpSend_State[i]);
			
					/* Funktion fertig? */
					if( UdpSend_State[i].status == 0 )
					{
						/* Timer zuruecksetzen */
						TON_SendStatus[i].IN = 0;
						TON(&TON_SendStatus[i]);
						
						/* alten Status merken */
						brsmemcpy( (UDINT)&OldCmdFromClientStatus[i], (UDINT)&CmdFromClientStatus[i], sizeof(OldCmdFromClientStatus[i]) );
						/* loeschen */
						brsmemset( (UDINT)&CmdFromClientStatus[i], 0, sizeof(CmdFromClientStatus[i]) );		
					}
					/* Fehler aufgetreten */
					else if( (UdpSend_State[i].status != 0) && (UdpSend_State[i].status != 65535) )
					{
						/* spaetere Fehlerbehandlung */	
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName );
						brsstrcat( (UDINT)&LogMsg, (UDINT)"(CmdToMaster): UdpSend -> Status=" );
						brsitoa(UdpSend_State[i].status, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_State[i].status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
					}
				}
				else if( pCpuData->CmdFromClient.Type == ICN_CMD )
				{
					/* Status uebergeben */
					brsmemcpy( (UDINT)&iCN_CmdToMaster.Status, (UDINT)&CmdFromClientStatus[i], sizeof(CmdFromClientStatus[i]) );
					/* alten Status merken */
					brsmemcpy( (UDINT)&OldCmdFromClientStatus[i], (UDINT)&CmdFromClientStatus[i], sizeof(OldCmdFromClientStatus[i]) );
					/* loeschen */
					brsmemset( (UDINT)&CmdFromClientStatus[i], 0, sizeof(CmdFromClientStatus[i]) );				
				}
			}					
			else
			{
				TON_SendStatus[i].IN = 1;
				TON_SendStatus[i].PT = 5000;
				TON(&TON_SendStatus[i]);
			}
		}
		else
		{
			TON_SendStatus[i].IN = 0;
			TON(&TON_SendStatus[i]);
		}		
		
		/**************************************************************/
		/* soll die Verbindung nach einem Restart ueberprueft werden? */	
		/**************************************************************/
		/* soll ein automatischer Neustart der CPU gemacht werden, wenn diese nicht nach einem WS/CS oder PF online kommen? */
		if( (gMasterConfig.Connection.bAutoRebootAfterTimeOut == 1) && (gTestControl.Cmd.bStart == 1))
		{	
			/* es wurde eine WS/CS oder PF auf der CPU ausgeloest */
			if( (pCpuData->CheckReconnection.bStart == 1) && (pCpuData->Status.OnlineState != RUN) )
			{
				/* wurde ein Logeintrag bereits erstellt? */
				if( bLogEntryCheckReconnection[i] == 0 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName);
					brsstrcat( (UDINT)&LogMsg, (UDINT)": Initiate reconnection check with " );
					brsitoa(gMasterConfig.Connection.TimeOut_ms, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)"ms timeout" );					
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);				
					/* Flag setzen */
					bLogEntryCheckReconnection[i] = 1;
				}
				
				
				pCpuData->CheckReconnection.TON_0.IN = 1;
				pCpuData->CheckReconnection.TON_0.PT = gMasterConfig.Connection.TimeOut_ms;
				TON(&pCpuData->CheckReconnection.TON_0);
			
				/* die CPU kam nicht im gewuenschten TimeOut online */
				if(pCpuData->CheckReconnection.TON_0.Q == 1 )
				{
					/* Flag zuruecksetzen */
					pCpuData->CheckReconnection.bStart = 0;
					bLogEntryCheckReconnection[i] = 0;
					
					/* Timer zuruecksetzen */
					pCpuData->CheckReconnection.TON_0.IN = 0;
					TON(&pCpuData->CheckReconnection.TON_0);
										
					/* sind die eingestellten Wiederholungen aufgebraucht? ( falls konfiguriert) */
					if( ( (pCpuData->CheckReconnection.OverAllCnt < gMasterConfig.Connection.MaxCntAutoReboot) || (gMasterConfig.Connection.MaxCntAutoReboot == 0) ) &&
						( (pCpuData->CheckReconnection.Cnt < gMasterConfig.Connection.AutoRebootCnt) || (gMasterConfig.Connection.AutoRebootCnt == 0)) ) 
					{
						/* Zaehler erhoehen */
						pCpuData->CheckReconnection.Cnt++;
						pCpuData->CheckReconnection.OverAllCnt++;
						/* Powerfail ausloesen */
						pCpuData->CmdFromClient.Data.Cmd = POWERFAIL_CPU;
						pCpuData->CmdFromClient.Data.CmdData[0] = 0;
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)": connection timeout after reboot -> automatic Powerfail triggered [ ");
						brsitoa(pCpuData->CheckReconnection.Cnt, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" / ");
						brsitoa(gMasterConfig.Connection.AutoRebootCnt, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" ]");						
						TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						
						/* Logeintrag erstellen */
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"CmdToMaster", (UDINT)&Description, 0);
					}
					/* die CPU wurde insgesamt schon zu oft neugestartet (wenn konfiguriert) */
					else if( (gMasterConfig.Connection.MaxCntAutoReboot != 0) && (pCpuData->CheckReconnection.OverAllCnt >= gMasterConfig.Connection.MaxCntAutoReboot) )
					{
						/* Test als fertig markieren */
						pCpuData->CmdToClient.Status.bError = 1;
						pCpuData->CmdToClient.Status.bBusy = 0;
						pCpuData->CmdToClient.Status.bTimeOut = 1;
						pCpuData->CmdToClient.Status.bFinished = 1;
						/* Merker setzen */
						pCpuData->CheckReconnection.bReconnectFailed = 1;
						
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)": max automatic Powerfails [ ");
						brsitoa(gMasterConfig.Connection.MaxCntAutoReboot, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" ] reached -> test CANCELED");						
						TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						
						/* Logeintrag erstellen */
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"CmdToMaster", (UDINT)&Description, 0);
						
					}
					else
					{
						/* CPU ist weiter nicht im RUN und darf auch nicht mehr neu gestartet werden */
						/* Test als fertig markieren */
						pCpuData->CmdToClient.Status.bError = 1;
						pCpuData->CmdToClient.Status.bBusy = 0;
						pCpuData->CmdToClient.Status.bTimeOut = 1;
						pCpuData->CmdToClient.Status.bFinished = 1;
						/* Merker setzen */
						pCpuData->CheckReconnection.bReconnectFailed = 1;
						/* Status setzen */
						pCpuData->Status.OnlineState = RECONNECTION_ERROR;
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[i].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)": connection timeout -> max automatic reboot reached [ ");
						brsitoa(pCpuData->CheckReconnection.Cnt, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" / ");
						brsitoa(gMasterConfig.Connection.AutoRebootCnt, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&Description, (UDINT)" ] -> test CANCELED");						
						TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						
						/* Logeintrag erstellen */
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"CmdToMaster", (UDINT)&Description, 0);
					}		
				}				
			}
			/* die CPU ist wieder im RUN, und der Timer wurde einmal gestartet(d.h. die CPU war offline -> wichtig fuer WS/CS) */
			else if( (pCpuData->CheckReconnection.bStart == 1) && (pCpuData->Status.OnlineState == RUN) && (pCpuData->CheckReconnection.TON_0.IN == 1) )
			{
				/* Flag zuruecksetzen */
				pCpuData->CheckReconnection.bStart = 0;
				bLogEntryCheckReconnection[i] = 0;
				/* Zaehler zuruecksetzen */
				pCpuData->CheckReconnection.Cnt = 0;				
				/* Timer zuruecksetzen */
				pCpuData->CheckReconnection.TON_0.IN = 0;
				TON(&pCpuData->CheckReconnection.TON_0);			
			}
		}
		else
		{
			pCpuData->CheckReconnection.bStart = 0;
			bLogEntryCheckReconnection[i] = 0;
		}	
	}	
}
