/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CpuState
 * File: Master.c
 * Author: GPI
 ********************************************************************
 * Implementation of CpuState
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


void Master()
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
			UdpOpen_0.port = PORT_NUMBER_ALIVE;
			UdpOpen_0.options = 0;
			UdpOpen(&UdpOpen_0);
			
			/* Funktion fertig? */
			if( (UdpOpen_0.status == 0) || (UdpOpen_0.status == udpERR_ALREADY_EXIST) )
			{
				Step.No = STEP_WAIT_FOR_DATA;	
			}
			/* Fehler aufgetreten */
			else if( (UdpOpen_0.status != 0) && (UdpOpen_0.status != 65535) )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"CpuState: UdpOpen -> Status=" );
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
		case STEP_WAIT_FOR_DATA:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_FOR_DATA");
			
			UdpRecv_0.enable = 1;
			UdpRecv_0.ident = UdpOpen_0.ident;
			UdpRecv_0.pData = (UDINT)&RecvBuffer;
			UdpRecv_0.datamax = sizeof(RecvBuffer);
			UdpRecv_0.flags = 0;
			UdpRecv_0.pIpAddr = (UDINT)&ReceiveIp;
			UdpRecv(&UdpRecv_0); 
			
			if( UdpRecv_0.status == udpERR_NO_DATA )
			{
				/* alle Timeouts hochzaehlen */
				for( i=0; i<sizeof(TON_0)/sizeof(TON_0[0]); i++ )
				{
					/* Pointer auf die richtigen Cpu-Daten legen */
					pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	

					/* Timeout */	
					TON_0[i].IN = 1;
					TON_0[i].PT = 12000;
					TON(&TON_0[i]);
					
					if( TON_0[i].Q == 1 )
					{	
						/* OnlineStatus setzen */
						if( pCpuData->Status.OnlineState == RUN )
						{
							if( pCpuData->CheckReconnection.bReconnectFailed == 1 )
								pCpuData->Status.OnlineState = RECONNECTION_ERROR;
							else
								pCpuData->Status.OnlineState = OFFLINE;
						}
					}
				}
			}
			/* Daten */
			else if( UdpRecv_0.status == 0 )
			{
				PackageCnt++;
				/* passt die Datenlaenge zusammen */
				if( UdpRecv_0.recvlen == sizeof(UdpAliveData_V4_typ) ) 
				{
					/* passt die Paketformatierung/Frameworkversion? */
					if( (RecvBuffer[0] == InterfaceVersion[0]) && 
					    ((RecvBuffer[1] == 4) || (RecvBuffer[1] == 5) || (RecvBuffer[1] == 6)) ) // Version 4 | 5 | 6 besitzen gleiche Status-Daten, Kommandoschnittstelle ist aber geaendert worden
					{
						/* Pointer auf die empfangenen Daten legen */
						pUdpAliveV4 = (UdpAliveData_V4_typ*)&RecvBuffer;
					
						/* handelt es sich um eine TestCPU oder um eine SupportCPU */
						if(RecvBuffer[4] == 0)
						{
							/* Es ist eine normale TestCPU */
						
							/* empfangene Daten auswerten */
							for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
							{
								/* Pointer auf die richtigen Cpu-Daten legen */
								pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
											
								/* gehoert die Cpu zu dem eingenen TestSystem */
								if( (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&pUdpAliveV4->Cpu.Name) == 0) && (gMasterConfig.Cpu[i].bDo == 1) )
								{
									/* IP- Adresse eintragen */
									brsstrcpy( (UDINT)&pCpuData->IpAddr, (UDINT)&ReceiveIp);
									/* CPU-Typ eintragen */
									brsstrcpy( (UDINT)&pCpuData->Status.CpuType, (UDINT)&pUdpAliveV4->Cpu.CpuType);
									/* Framework Version eintragen */
									brsstrcpy( (UDINT)&pCpuData->Status.FrameworkVersion, (UDINT)&pUdpAliveV4->FrameworkVersion);
										
									/* Version passt zusammen */
									if(RecvBuffer[1] == InterfaceVersion[1])
									{
										/* ID des Packetes kontrollieren? */
										TmpUsint = pCpuData->Intern.OldUdpAlivePackageID+1; // Überlauf vom Datentyp beachten
										
										if( TmpUsint != RecvBuffer[3] )
										{
											/* Statuspakete sind verloren gegangen */
											/* Logeintrag erstellen */
											brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName );
											brsstrcat( (UDINT)&LogMsg, (UDINT)": CpuState: Alive packages lost (" );
											brsitoa( RecvBuffer[3] - pCpuData->Intern.OldUdpAlivePackageID+1, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
											brsstrcat( (UDINT)&LogMsg, (UDINT)")" );
											GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status,(UDINT)"CpuState", (UDINT)&LogMsg, 0);									
										}
										/* aktuelle ID merken */
										pCpuData->Intern.OldUdpAlivePackageID = RecvBuffer[3];
										
										/* Aliveflag setzen */
										if( pCpuData->Status.Test.TestState == INSTALL ) 
										{	
											if( ( brsstrcmp( (UDINT)&pCpuData->Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY") == 0) || 
												( brsstrcmp( (UDINT)&pCpuData->Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_WAIT_FOR_RUN") == 0) )
											{
												pCpuData->Status.OnlineState = RUN;
											}
											else
											{
												pCpuData->Status.OnlineState = INSTALLATION;
											}
										}
										else
										{
											pCpuData->Status.OnlineState = RUN;
											/* Daten umkopieren */
										//	brsmemcpy( (UDINT)&pCpuData->Status.Test, (UDINT)&pUdpAliveV4->Test, sizeof(pCpuData->Status.Test) );										
										
											pCpuData->Status.Test.ActiveSetupIdx = pUdpAliveV4->Test.ActiveSetupIdx;
											brsstrcpy( (UDINT)&pCpuData->Status.Test.ActTestCaseStep, (UDINT)&pUdpAliveV4->Test.ActTestCaseStep);
											brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)&pUdpAliveV4->Test.ControlStep);
											pCpuData->Status.Test.TestState = pUdpAliveV4->Test.TestState;
											
											if( pCpuData->Status.Test.ActiveSetupIdx != 255 )
											{
												brsstrcpy( (UDINT)&pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].ActTestCase,(UDINT)&pUdpAliveV4->Test.Setup.ActTestCase);
												pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].ActTestCaseCnt = pUdpAliveV4->Test.Setup.ActTestCaseCnt;
												pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].ActTestSystemCnt = pUdpAliveV4->Test.Setup.ActTestSystemCnt;
												pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].bFinished = pUdpAliveV4->Test.Setup.bFinished;
												pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].bTestFailed = pUdpAliveV4->Test.Setup.bTestFailed;
												pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].SetTestCaseCnt = pUdpAliveV4->Test.Setup.SetTestCaseCnt;
											}
											brsmemcpy( (UDINT)&pCpuData->Status.User, (UDINT)&pUdpAliveV4->User, sizeof(pCpuData->Status.User) );
										}
										
										/* Reconnection-Fehler zuruecksetzen */
										 pCpuData->CheckReconnection.bReconnectFailed = 0;
										/* AS /AR Version in Strukur eintragen */
										brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)&pUdpAliveV4->Cpu.ArVersion);
										brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)&pUdpAliveV4->Cpu.AsVersion);
										/* aktueller Testdurchlaufzaehler */
										pCpuData->Status.ActTestCnt = pUdpAliveV4->Cpu.ActCnt;
									}
									else
									{
										/* Aliveflag setzen */
										pCpuData->Status.OnlineState = VERSION_ERROR;
										/* in diesem Fall kann die CPU fuer den Test nicht verwendet werden*/
										brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)"VERSION");
										brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)"MISMATCH");
										brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)"VERSION_MISMATCH");		
										pCpuData->CmdToClient.Status.bError = 1;
									}	
									
									/* Timer zuruecksetzen */
									TON_0[i].IN = 0;
									TON(&TON_0[i]);
									/* Timer zuruecksetzen */
									pCpuData->Intern.TON_0.IN = 0;
									TON(&pCpuData->Intern.TON_0);
								}
							}
						}
						else
						{
							/* es ist eine SupportCPU -> in den IOs suchen*/
							for( i=0; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++ )
							{
								/* gehoert die Cpu zu dem eingenen TestSystem und ist sie eingeschalten? */
								if( (brsstrcmp( (UDINT)&gMasterConfig.IO[i].Name, (UDINT)&pUdpAliveV4->Cpu.Name) == 0) && (gMasterConfig.IO[i].bDo == 1) )
								{
									/*Name der CPU passt mit einem IO Namen zusammen 
										-> Daten zur richtigen IP ablegen */
								
									bFound = 0;
									
									for(j=0; j< CNT_SUPPORT_CPU; j++)	
									{	
										/* Pointer auf die Cpu-Daten legen */
										pSupportCpuData = (Cpu_typ*)(gSupportCpuDataAdr + sizeof(Cpu_typ)*j);	
									
										/* es ist keine IP eingetragen -> Platz verwenden, oder
											die IP passt schon */
										if( (brsstrlen( (UDINT)&pSupportCpuData->IpAddr) == 0) || (brsstrcmp( (UDINT)&pSupportCpuData->IpAddr, (UDINT)&ReceiveIp) == 0) )
										{								
											/* Name merken */
											pSupportCpuData->Intern.IoIdx = i;
											/* IP- Adresse eintragen */
											brsstrcpy( (UDINT)&pSupportCpuData->IpAddr, (UDINT)&ReceiveIp);
											brsstrcpy( (UDINT)&gMasterConfig.IO[i].IpAddr, (UDINT)&ReceiveIp);
											/* CPU-Typ eintragen */
											brsstrcpy( (UDINT)&pSupportCpuData->Status.CpuType, (UDINT)&pUdpAliveV4->Cpu.CpuType);
											/* Framework Version eintragen */
											brsstrcpy( (UDINT)&pSupportCpuData->Status.FrameworkVersion, (UDINT)&pUdpAliveV4->FrameworkVersion);
											/* Flag setzen */
											bFound = 1;
											
											/* ID des Packetes kontrollieren? */
											TmpUsint = pCpuData->Intern.OldUdpAlivePackageID+1; // Überlauf vom Datentyp beachten
											
											if( TmpUsint != RecvBuffer[3] )
											{
												/* Statuspakete sind verloren gegangen */
												/* Logeintrag erstellen */
												brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName );
												brsstrcat( (UDINT)&LogMsg, (UDINT)": CpuState: Alive packages lost (" );
												brsitoa( RecvBuffer[3] - pSupportCpuData->Intern.OldUdpAlivePackageID+1, (UDINT)&TmpStr);
												brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
												brsstrcat( (UDINT)&LogMsg, (UDINT)")" );
												GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);									
											}
											/* aktuelle ID merken */
											pSupportCpuData->Intern.OldUdpAlivePackageID = RecvBuffer[3];
											
											/* Aliveflag setzen */
											if( pSupportCpuData->Status.Test.TestState == INSTALL ) 
											{	
												if( ( brsstrcmp( (UDINT)&pSupportCpuData->Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY") == 0) || 
													( brsstrcmp( (UDINT)&pSupportCpuData->Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_WAIT_FOR_RUN") == 0) )
												{
													pSupportCpuData->Status.OnlineState = RUN;
												}
												else
												{
													pSupportCpuData->Status.OnlineState = INSTALLATION;
												}
											}
											else
											{
												pSupportCpuData->Status.OnlineState = RUN;
												/* Daten umkopieren */
												pSupportCpuData->Status.Test.ActiveSetupIdx = pUdpAliveV4->Test.ActiveSetupIdx;
												brsstrcpy( (UDINT)&pSupportCpuData->Status.Test.ActTestCaseStep, (UDINT)&pUdpAliveV4->Test.ActTestCaseStep);
												brsstrcpy( (UDINT)&pSupportCpuData->Status.Test.ControlStep, (UDINT)&pUdpAliveV4->Test.ControlStep);
												pSupportCpuData->Status.Test.TestState = pUdpAliveV4->Test.TestState;
												
												if( pSupportCpuData->Status.Test.ActiveSetupIdx != 255 )
												{
													brsstrcpy( (UDINT)&pSupportCpuData->Status.Test.Setup[ pSupportCpuData->Status.Test.ActiveSetupIdx ].ActTestCase,(UDINT)&pUdpAliveV4->Test.Setup.ActTestCase);
													pSupportCpuData->Status.Test.Setup[ pSupportCpuData->Status.Test.ActiveSetupIdx ].ActTestCaseCnt = pUdpAliveV4->Test.Setup.ActTestCaseCnt;
													pSupportCpuData->Status.Test.Setup[ pSupportCpuData->Status.Test.ActiveSetupIdx ].ActTestSystemCnt = pUdpAliveV4->Test.Setup.ActTestSystemCnt;
													pSupportCpuData->Status.Test.Setup[ pSupportCpuData->Status.Test.ActiveSetupIdx ].bFinished = pUdpAliveV4->Test.Setup.bFinished;
													pSupportCpuData->Status.Test.Setup[ pSupportCpuData->Status.Test.ActiveSetupIdx ].bTestFailed = pUdpAliveV4->Test.Setup.bTestFailed;
													pSupportCpuData->Status.Test.Setup[ pSupportCpuData->Status.Test.ActiveSetupIdx ].SetTestCaseCnt = pUdpAliveV4->Test.Setup.SetTestCaseCnt;
												}
												brsmemcpy( (UDINT)&pSupportCpuData->Status.User, (UDINT)&pUdpAliveV4->User, sizeof(pSupportCpuData->Status.User) );
											}
											/* Reconnection-Fehler zuruecksetzen */
											 pSupportCpuData->CheckReconnection.bReconnectFailed = 0;
											/* AS /AR Version in Strukur eintragen */
											brsstrcpy( (UDINT)&pSupportCpuData->Status.ArVersion, (UDINT)&pUdpAliveV4->Cpu.ArVersion);
											brsstrcpy( (UDINT)&pSupportCpuData->Status.AsVersion, (UDINT)&pUdpAliveV4->Cpu.AsVersion);
											/* aktueller Testdurchlaufzaehler */
											pSupportCpuData->Status.ActTestCnt = pUdpAliveV4->Cpu.ActCnt;
											
											break;		
										}
			
										/* Timer zuruecksetzen */
										pSupportCpuData->Intern.TON_0.IN = 0;
										TON(&pSupportCpuData->Intern.TON_0);												
									}
									
									/* kein passenden Platz gefunden -> Fehler */
									if( bFound == 0 )
									{
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.IO[i].Name );
										brsstrcat( (UDINT)&LogMsg, (UDINT)": CpuState: SupportCPU has no internal space, CNT_SUPPORT_CPU to low (CNT_SUPPORT_CPU=" );
										brsitoa( CNT_SUPPORT_CPU, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)")" );
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);									

									}
								}
							}
						}
					}
					else
					{
						/* Interface-Fehler: Version passt nicht */					
					}					
				}
				/* passt die Datenlaenge zusammen */
				else if( UdpRecv_0.recvlen == sizeof(UdpAliveData_V2_typ) ) 
				{
					/* passt die Paketformatierung/Frameworkversion? */
					if( (RecvBuffer[0] == InterfaceVersion[0]) && 
					    (( RecvBuffer[1] == 2) || ( RecvBuffer[1] == 3)) ) // Version 2 und 3 besitzen gleiche Status-Daten, Kommandoschnittstelle ist aber geaendert worden
					{
						/* Pointer auf die empfangenen Daten legen */
						pUdpAliveV2 = (UdpAliveData_V2_typ*)&RecvBuffer;
						
						/* empfangene Daten auswerten */
						for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
						{
							/* Pointer auf die richtigen Cpu-Daten legen */
							pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
										
							/* gehoert die Cpu zu dem eingenen TestSystem */
							if( (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&pUdpAliveV2->Cpu.Name) == 0) && (gMasterConfig.Cpu[i].bDo == 1) )
							{
								/* IP- Adresse eintragen */
								brsstrcpy( (UDINT)&pCpuData->IpAddr, (UDINT)&ReceiveIp);
								/* CPU-Typ eintragen */
								brsstrcpy( (UDINT)&pCpuData->Status.CpuType, (UDINT)&pUdpAliveV2->Cpu.CpuType);
								/* Framework Version eintragen */
								brsstrcpy( (UDINT)&pCpuData->Status.FrameworkVersion, (UDINT)&pUdpAliveV2->FrameworkVersion);
									
								/* Version passt zusammen */
								if(RecvBuffer[1] == InterfaceVersion[1])
								{
									/* ID des Packetes kontrollieren? */
									TmpUsint = pCpuData->Intern.OldUdpAlivePackageID+1; // Überlauf vom Datentyp beachten
									
									if( TmpUsint != RecvBuffer[3] )
									{
										/* Statuspakete sind verloren gegangen */
										/* Logeintrag erstellen */
										brsstrcpy( (UDINT)&LogMsg, (UDINT)&gMasterConfig.Cpu[i].CpuName );
										brsstrcat( (UDINT)&LogMsg, (UDINT)": CpuState: Alive packages lost (" );
										brsitoa( RecvBuffer[3] - pCpuData->Intern.OldUdpAlivePackageID+1, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
										brsstrcat( (UDINT)&LogMsg, (UDINT)")" );
										GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status,(UDINT)"CpuState", (UDINT)&LogMsg, 0);									
									}
									/* aktuelle ID merken */
									pCpuData->Intern.OldUdpAlivePackageID = RecvBuffer[3];
									
									/* Aliveflag setzen */
									if( pCpuData->Status.Test.TestState == INSTALL ) 
									{	
										if( ( brsstrcmp( (UDINT)&pCpuData->Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY") == 0) || 
											( brsstrcmp( (UDINT)&pCpuData->Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_WAIT_FOR_RUN") == 0) )
										{
											pCpuData->Status.OnlineState = RUN;
										}
										else
										{
											pCpuData->Status.OnlineState = INSTALLATION;
										}
									}
									else
									{
										pCpuData->Status.OnlineState = RUN;
										/* Daten umkopieren */
										brsmemcpy( (UDINT)&pCpuData->Status.Test, (UDINT)&pUdpAliveV2->Test, sizeof(pCpuData->Status.Test) );
										brsmemcpy( (UDINT)&pCpuData->Status.User, (UDINT)&pUdpAliveV2->User, sizeof(pCpuData->Status.User) );
									}
									/* Reconnection-Fehler zuruecksetzen */
									 pCpuData->CheckReconnection.bReconnectFailed = 0;
									/* AS /AR Version in Strukur eintragen */
									brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)&pUdpAliveV2->Cpu.ArVersion);
									brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)&pUdpAliveV2->Cpu.AsVersion);
									/* aktueller Testdurchlaufzaehler */
									pCpuData->Status.ActTestCnt = pUdpAliveV2->Cpu.ActCnt;
									
								}
								else
								{
									/* Aliveflag setzen */
									pCpuData->Status.OnlineState = VERSION_ERROR;
									/* in diesem Fall kann die CPU fuer den Test nicht verwendet werden*/
									brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)"VERSION");
									brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)"MISMATCH");
									brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)"VERSION_MISMATCH");		
									pCpuData->CmdToClient.Status.bError = 1;
								}
								
								/* Timer zuruecksetzen */
								TON_0[i].IN = 0;
								TON(&TON_0[i]);
								/* Timer zuruecksetzen */
								pCpuData->Intern.TON_0.IN = 0;
								TON(&pCpuData->Intern.TON_0);
							}
						}
					}
					else
					{
						/* Interface-Fehler: Version passt nicht */					
					}					
				}				
				/* passt die Datenlaenge zusammen */
				else if( UdpRecv_0.recvlen == sizeof(UdpAliveData_V1_typ) ) 
				{
					/* passt die Paketformatierung/Frameworkversion? */
					if( (RecvBuffer[0] == InterfaceVersion[0]) && 	// Paketkennung
					    (RecvBuffer[1] == 1) )						// Version
					{
						/* Pointer auf die empfangenen Daten legen */
						pUdpAliveV1 = (UdpAliveData_V1_typ*)&RecvBuffer;
						
						/* empfangene Daten auswerten */
						for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
						{
							/* Pointer auf die richtigen Cpu-Daten legen */
							pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
						
							TeleCnt[i]++;
				
							/* gehï¿½rt die Cpu zu dem eingenen TestSystem */
							if( (brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&pUdpAliveV1->Cpu.Name) == 0) && (gMasterConfig.Cpu[i].bDo == 1) )
							{
								TeleCnt[i] = 0;
								/* IP- Adresse eintragen */
								brsstrcpy( (UDINT)&pCpuData->IpAddr, (UDINT)&ReceiveIp);
								/* Aliveflag setzen -> Falsche Frameworkversion */
								pCpuData->Status.OnlineState = VERSION_ERROR;
						
								
								/* in diesem Fall kann die CPU fuer den Test nicht verwendet werden*/
								brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)"VERSION");
								brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)"MISMATCH");
								brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)"VERSION_MISMATCH");		
								pCpuData->CmdToClient.Status.bError = 1;
								/* alle Setups kontrollieren */
								for(j=0; j<sizeof(pCpuData->TestSettings.Setup)/sizeof(pCpuData->TestSettings.Setup[0]); j++)
								{
									pCpuData->Status.Test.Setup[j].bTestFailed = 1;
									pCpuData->Status.Test.Setup[j].bFinished = 1;
								}
							}
						}
					}
					else
					{
						/* Interface-Fehler: Version passt nicht */
						/* Pointer auf die richtigen Cpu-Daten legen */
						pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
						/* in diesem Fall kann die CPU fuer den Test nicht verwendet werden*/
						brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)"VERSION");
						brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)"MISMATCH");
						brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)"VERSION_MISMATCH");		
						pCpuData->CmdToClient.Status.bError = 1;					
					}					
				}
				/* altes FrameworkInterface */
				else if( UdpRecv_0.recvlen == sizeof(UdpAliveData_V0_typ) ) 
				{
					/* V0 hat noch keine Versionskennung -> einfach mal den Pointer drauflegen und hoffen, die Daten passen zusammen */
					/* Pointer auf die empfangenen Daten legen */
					pUdpAliveV0 = (UdpAliveData_V0_typ*)&RecvBuffer;
						
					/* empfangene Daten auswerten */
					for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
					{
						/* Pointer auf die richtigen Cpu-Daten legen */
						pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
					
						TeleCnt[i]++;
				
						/* gehoert die Cpu zu dem eingenen TestSystem */
						if( brsstrcmp( (UDINT)&gMasterConfig.Cpu[i].CpuName, (UDINT)&pUdpAliveV0->Cpu.Name) == 0 )
						{
							TeleCnt[i] = 0;
							/* IP- Adresse eintragen */
							brsstrcpy( (UDINT)&pCpuData->IpAddr, (UDINT)&ReceiveIp);
							/* Aliveflag setzen -> Falsche Frameworkversion */
							pCpuData->Status.OnlineState = VERSION_ERROR;
							
							/* in diesem Fall kann die CPU fuer den Test nicht verwendet werden*/
							brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)"VERSION");
							brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)"MISMATCH");
							brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)"VERSION_MISMATCH");		
							pCpuData->CmdToClient.Status.bError = 1;
							/* alle Setups kontrollieren */
							for(j=0; j<sizeof(pCpuData->TestSettings.Setup)/sizeof(pCpuData->TestSettings.Setup[0]); j++)
							{
								pCpuData->Status.Test.Setup[j].bTestFailed = 1;
								pCpuData->Status.Test.Setup[j].bFinished = 1;
							}
						}
					}
				}
				else
				{
					/* Interface-Fehler: Groesse passt nicht */
					/* Pointer auf die richtigen Cpu-Daten legen */
					pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
					/* in diesem Fall kann die CPU fuer den Test nicht verwendet werden*/
					brsstrcpy( (UDINT)&pCpuData->Status.ArVersion, (UDINT)"VERSION");
					brsstrcpy( (UDINT)&pCpuData->Status.AsVersion, (UDINT)"MISMATCH");
					brsstrcpy( (UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)"VERSION_MISMATCH");		
					pCpuData->CmdToClient.Status.bError = 1;					
				}	
			}
			else if( UdpRecv_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"CpuState: UdpRecv -> Status=" );
				brsitoa(UdpRecv_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);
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
			
//			Step.No = STEP_WAIT_FOR_DATA;
			
			break;	
	}
}
