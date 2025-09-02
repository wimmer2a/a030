
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_CPC_OPEN_PORT = 0,
	STEP_CPC_SEND_INFO,
	STEP_CPC_WAIT_TIME,
	
	STEP_CPC_ERROR = 250,
};


void SendCpcInfo()
{
	/* ist die CPC IP verfügbar */
	if( (brsstrlen( (UDINT)&gMasterConfig.Cpc.IpAddress) != 0) || (brsstrlen( (UDINT)&gMasterConfig.Cpc.HostName) != 0) )
	{
		// wenn nur ein Hostname eingetragen ist, IP ermitteln
		if( brsstrlen( (UDINT)&gMasterConfig.Cpc.IpAddress) == 0 )
		{
			HostByName_1.enable = 1;
			HostByName_1.pName = (UDINT)&gMasterConfig.Cpc.HostName;
			HostByName(&HostByName_1);
			
			/* kein Fehler aufgetreten */
			if( HostByName_1.status == 0 )
			{
				if( HostByName_1.address != 0)
				{
					ethInetNtoa( HostByName_1.address, (UDINT)&gMasterConfig.Cpc.IpAddress );
				}
			}
		}
	
	
		/********************************/
		/* Schrittkette 				*/
		/********************************/
		switch( StepCpcInfo.No )
		{
			/********************************/
			/* Port öffnen 					*/
			/********************************/
			case STEP_CPC_OPEN_PORT:
				brsstrcpy( (UDINT)&StepCpcInfo.Text, (UDINT)"STEP_CPC_OPEN_PORT");
					
				UdpOpen_1.enable = 1;
				UdpOpen_1.pIfAddr = 0;
				UdpOpen_1.port = PORT_NUMBER_CPC_INFO;
				UdpOpen_1.options = 0;
				UdpOpen(&UdpOpen_1);
		
				/* kein Fehler */
				if( (UdpOpen_1.status == 0) || (UdpOpen_1.status == udpERR_ALREADY_EXIST))
				{
					/* Datenversion */
					CpcInfo.Version = 2;
														
					/* nächster Schritt */
					StepCpcInfo.No = STEP_CPC_WAIT_TIME;
				}
				/* Fehler aufgetreten */
				else if( (UdpOpen_1.status != 0) && (UdpOpen_1.status != 65535) )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"CpuState: UdpOpen_CpcInfo -> Status=" );
					brsitoa(UdpOpen_1.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, UdpOpen_1.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);
					/* nächster Schritt */
					StepCpcInfo.No = STEP_CPC_ERROR;
				}
				break;
			
			/********************************/
			/* Daten senden 				*/
			/********************************/
			case STEP_CPC_SEND_INFO:
				brsstrcpy( (UDINT)&StepCpcInfo.Text, (UDINT)"STEP_CPC_SEND_INFO");
		
				UdpSend_1.enable = 1;
				UdpSend_1.ident = UdpOpen_1.ident;
				if( brsstrlen( (UDINT)&gMasterConfig.Cpc.IpAddress) != 0 )
					UdpSend_1.pHost = (UDINT)&gMasterConfig.Cpc.IpAddress;
				else
					UdpSend_1.pHost = (UDINT)&gMasterConfig.Cpc.HostName;
				UdpSend_1.port = PORT_NUMBER_CPC_INFO;
				UdpSend_1.pData = (UDINT)&CpcInfo;
				UdpSend_1.datalen = sizeof(CpcInfo);
				UdpSend_1.flags = 0;
				UdpSend(&UdpSend_1);
				
				/* kein Fehler */
				if( UdpSend_1.status == 0 )
				{				

					/* Timer zurücksetzen */
					TON_CpcInterval.IN = 0;
					TON(&TON_CpcInterval);

					bCpcInfoSendError = 0;
					/* nächster Schritt */
					StepCpcInfo.No = STEP_CPC_WAIT_TIME;
				}
				/* Fehler aufgetreten */
				else if( UdpSend_1.status != 65535 )
				{
					if( bCpcInfoSendError == 0 )
					{
						bCpcInfoSendError = 1;
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&LogMsg, (UDINT)"CpuState: UdpOpen_CpcInfo -> Status=" );
						brsitoa(UdpSend_1.status, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_WARNING, UdpOpen_1.status, (UDINT)"CpuState", (UDINT)&LogMsg, 0);
					}
					/* nächster Schritt */
					StepCpcInfo.No = STEP_CPC_WAIT_TIME;
				}
				break;				
				
			/********************************/
			/* Intervallzeit abwarten		*/
			/********************************/
			case STEP_CPC_WAIT_TIME:
				brsstrcpy( (UDINT)&StepCpcInfo.Text, (UDINT)"STEP_CPC_WAIT_TIME");
						
				TON_CpcInterval.IN = 1;
				TON_CpcInterval.PT = gMasterConfig.Cpc.SendInterval_s * 1000;
				TON(&TON_CpcInterval);
				
				/* TestControl State -> TestCPUs nicht (mehr) eingeschaltet werden */
				if(gTestControlStepAdr != 0)
				{
					/* Pointer auf Step-Variablen */
					pTestControlStep = (Step_typ*)gTestControlStepAdr;						
				
					if( (pTestControlStep->No < 100) || (pTestControlStep->No > 110) )
					{
						brsstrcpy( (UDINT)&CpcInfo.StatusText, (UDINT)&gInfoStruct.Description); 
						brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"\\ ");
						brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)&pTestControlStep->Text); 				
					}
				}
					
				for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++ )
				{
					/* ist die CPU eingeschaltet? */
					if( gMasterConfig.Cpu[i].bDo == 1 )
					{
						/* Pointer auf die richtigen Cpu-Daten legen */
						pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);	
								
						brsstrcpy( (UDINT)&CpcInfo.StatusText, (UDINT)&gInfoStruct.Description); 
						brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"\\ ");
						brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)&gMasterConfig.Cpu[ i ].CpuName); 
						brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"\\ ");
						
						/* CPC Info bei nicht aktivem Testcase erstellen */
						switch( pCpuData->Status.Test.TestState)
						{
							case INIT: 				
								if( gMasterConfig.Cpu[i].bDo == 1 )
								{
									brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"BOOTUP"); 
								}			
								break;
								
							case WAIT: 				
								if( gMasterConfig.Cpu[i].bDo == 1 )
								{
									brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"WAIT"); 
								}			
								break;
								
							case SETUP: 		brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)" CPU RESET"); 	break;
							case INSTALL:		brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)" INSTALATION");	break;
							case TEST_IN_PAUSE:	brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)" PAUSE"); 		break;
							case TEST_IN_PROGRESS: 	
								if( pCpuData->Status.Test.ActiveSetupIdx != 255)
								{	
									if( brsstrlen( (UDINT)&gMasterConfig.Cpu[ i ].Setup[ pCpuData->Status.Test.ActiveSetupIdx ].Name )!= 0 )
									{	
										brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)&gMasterConfig.Cpu[ i ].Setup[ pCpuData->Status.Test.ActiveSetupIdx ].Name); 
										brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"\\ ");
									}
									brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)&pCpuData->Status.Test.Setup[ pCpuData->Status.Test.ActiveSetupIdx ].ActTestCase); 
								}
								else
								{
									brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)&pCpuData->Status.Test.Setup[0].ActTestCase); 
								}
								break;
							case FINISH: 			brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"FINISH TEST"); break;
							case COMPLETE_TEST: 	brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"COMPLETE TEST"); break;
							case CANCELED: 			brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"CANCELED"); break;
							case ERROR: 			brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"ERROR"); break;
							case CONNECTION_TIMEOUT: brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"CONNECTION_TIMEOUT"); break;
						}
						break;
					 }					
				}
								
				if( (TON_CpcInterval.Q == 1) && (gTestControl.Cmd.bStart == 1) )
				{
					/* nächster Schritt */
					StepCpcInfo.No = STEP_CPC_SEND_INFO;			
				}				
				/* wenn ExternalControl aktiviert, ist der Test auch gestartet */
				else if( gExternalControlAdr != 0 )
				{
					pExternalControl = (ExternControl_typ*)gExternalControlAdr;
				
					if( (pExternalControl->bActivateExternControl == 1) && (TON_CpcInterval.Q == 1) )
					{															
						brsstrcpy( (UDINT)&CpcInfo.StatusText, (UDINT)&gInfoStruct.Description); 
						brsstrcat( (UDINT)&CpcInfo.StatusText, (UDINT)"\\External test-preparations active");		
						
						/* nächster Schritt */
						StepCpcInfo.No = STEP_CPC_SEND_INFO;
					}
				}
				break;
				
			/********************************/
			/* Fehler	 					*/
			/********************************/
			case STEP_CPC_ERROR:
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CPC_ERROR");
				
				
				
				break;
		}
	}









}
