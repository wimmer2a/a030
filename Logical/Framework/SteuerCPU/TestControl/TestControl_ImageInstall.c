
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

enum{
	STEP_INIT_INSTALL_WAIT = 0,
	STEP_INIT_INSTALL_WAIT_TIME,
	STEP_INIT_INSTALL_UDP_OPEN,
	STEP_INIT_INSTALL_READY_FOR_UDP_SEND,	
	STEP_INIT_INSTALL_UDP_SEND,
	STEP_INIT_INSTALL_UDP_RECV,
	STEP_INIT_INSTALL_UDP_CLOSE,
	STEP_INIT_INSTALL_SWITCH_ON_USB,
	STEP_INIT_INSTALL_SWITCH_ON_CPU,
	STEP_INIT_INSTALL_WAIT_IMAGE_COPY_READY,
	STEP_INIT_INSTALL_WAIT_SWITCH_ON_CPU_2,
	STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY,
	STEP_INIT_INSTALL_WAIT_ARWIN_FILES,
	STEP_INIT_INSTALL_POWERFAIL_CPU,
	STEP_INIT_WAIT_FOR_RUN,
};


UINT ImageInstall( USINT CpuIndex, USINT SetupIndex)
{
	UINT	Status = 65535;
	
	USINT 	TmpCnt,
			CntCpuIsCopyingImage; 
			
	BOOL	bFound = 0;

				
	/* Ist ein Initial-Installation vorgesehen? */
	if( gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.Mode != UndefinedMode )
	{
		/* Schrittkette */
		switch( CpuData[ CpuIndex ].Intern.InitInstall.Step.No )
		{				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_WAIT:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT");
				
				/* Welche Installation ist konfiguriert? */
				if( gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.Mode == ARwin )
				{
					/* Flag zurücksetzen */
					bFound = 0;
					/* BootStick-IO suchen */
					for( n=0; n<sizeof(gMasterConfig.IO )/sizeof(gMasterConfig.IO[0] ); n++)
					{
						/* ist der Datenpunkt konfiguriert und passt er zur CPU */
						if( (gMasterConfig.IO[n].bEnable == 1) && 
							( brsstrcmp( (UDINT)&gMasterConfig.IO[n].CpuName, (UDINT)&gMasterConfig.Cpu[CpuIndex].CpuName) == 0 ) &&
							(gMasterConfig.IO[n].AliasIdxFromCpu == gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.IoIndex_BootStick) )
						{
							/* BootStick-IO gefunden */
							CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex = n;
							bFound = 1;
							break;
						}
					}		
					if(bFound == 0 )
					{
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)": USB-IO not found at Setup:");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
						/* Fehler, kein passendes IO gefunden */
						Status = 1;
						/* nächster Schritt */
						CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
					}
					else
					{
						/* passendes IO gefunden -> es kann aufgesetzt werden */
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)", Setup:");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
						brsstrcat( (UDINT)&Description, (UDINT)" InitIstall started");
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
						/* alle beteiligte Datenpunkte ausschalten */
						gMasterConfig.Cpu[ CpuIndex ].bDo = 0;
						gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].bDo = 0;
						/* Timer zurücksetzen */
						CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
						TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
						/* nächster Schritt */
						CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT_TIME;
					}
				}
				else
				{
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)": wrong InitInstall configuration at Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
					/* Fehler */
					Status = 1;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				break;				
			
			/********************************************/		
			/* Wartezeit 								*/
			/********************************************/		
			case STEP_INIT_INSTALL_WAIT_TIME:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_TIME");
				
				/* wieviele CPUs sind gerade beim Installieren des Images? */
				for(TmpCnt=0; TmpCnt<sizeof(CpuData)/sizeof(CpuData[0]); TmpCnt++)
				{					
					CntCpuIsCopyingImage = 0;
					/* ist die CPU gerade beim Image kopieren? */
					if( (CpuData[ TmpCnt ].Intern.InitInstall.Step.No >= STEP_INIT_INSTALL_UDP_OPEN) &&
						(CpuData[ TmpCnt ].Intern.InitInstall.Step.No < STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY) )
					{
						CntCpuIsCopyingImage++;
					}
				}
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 2000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				if( (CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1) && (CntCpuIsCopyingImage < 5) )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_UDP_OPEN;
				}
				break;
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_UDP_OPEN:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_UDP_OPEN");
				
				CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.enable = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.pIfAddr = 0;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.port = PORT_NUMBER_INIT_INSTALL;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.options = 0;
				UdpOpen(&CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0);			
				
				/* keine Fehler */
				if( (CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.status == 0) || 
					(CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.status == udpERR_ALREADY_EXIST)  )
				{
					/* Zähler zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.UpdSendCnt = 0;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_READY_FOR_UDP_SEND;	
				}
				else if( CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.status != 65535 )
				{
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)": wrong InitInstall configuration at Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.status, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
			
					/* Fehler */
					Status = 1;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				break;
					
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_READY_FOR_UDP_SEND:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_READY_FOR_UDP_SEND");
					
				/* es ist kein Senden an den ImageServer aktive */
				if( bInitInstallUpdSendActive == 0 )
				{
					/* Senden für andere CPUs blockieren */
					bInitInstallUpdSendActive = 1;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_UDP_SEND;		
				}
				break;
									
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_UDP_SEND:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_UDP_SEND");
				
				CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.enable = 1 ;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.ident = CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.ident;
				if( brsstrlen( (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.IP_ImageServer) != 0 )
					CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.pHost = (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.IP_ImageServer;
				else
					CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.pHost = (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.HostName_ImageServer;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.port = PORT_NUMBER_INIT_INSTALL;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.pData = (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImagePath;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.datalen = brsstrlen( (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImagePath);
				CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.flags = 0;
				UdpSend(&CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0);				

				/* keine Fehler */
				if( CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.status == 0 ) 
				{
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_UDP_RECV;	
				}
				else if( CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.status != 65535 )
				{
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)",UdpSend Error:");
					brsitoa( CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CpuData[ CpuIndex ].Intern.InitInstall.UdpSend_0.status , (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
			
					/* Fehler */
					Status = 1;
					/* Senden wieder freigeben */
					bInitInstallUpdSendActive = 0;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				break;
								
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_UDP_RECV:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_UDP_RECV");
				
				CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.enable = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.ident = CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.ident;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.pData = (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.UDPanswer;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.datamax = sizeof(CpuData[ CpuIndex ].Intern.InitInstall.UDPanswer);
				CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.flags = 0;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.pIpAddr = 0;
				UdpRecv(&CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0);
							
				/* keine Fehler */
				if( CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status == 0 ) 
				{
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					
					/* ist eine richtige Antwort angekommen? */
					if( brsstrcmp( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.UDPanswer, (UDINT)"ok") == 0 )
					{
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
						brsstrcat( (UDINT)&Description, (UDINT)",ImageServer response ok");
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status , (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);

						/* Senden wieder freigeben */
						bInitInstallUpdSendActive = 0;						
						/* nächster Schritt */
						CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_UDP_CLOSE;	
					}
					else
					{
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
						brsstrcat( (UDINT)&Description, (UDINT)",UdpRecv wrong response");
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status , (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
				
						/* Fehler */
						Status = 1;
						/* Senden wieder freigeben */
						bInitInstallUpdSendActive = 0;						
						/* nächster Schritt */
						CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
					}
				}				
				/* keine Fehler */
				else if( CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status == udpERR_NO_DATA ) 
				{
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 10000;	// 10s
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);	
					
					/* nach einer gewissen Zeit das UDP-Paket noch einmal schicken */
					if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
					{				
						/* Timer zurücksetzen */
						CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
						TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
						/* Zähler erhöhen */
						CpuData[ CpuIndex ].Intern.InitInstall.UpdSendCnt++;
						
						if( CpuData[ CpuIndex ].Intern.InitInstall.UpdSendCnt < 10 )
						{
							/* Logbucheintrag erstellen */
							brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
							brsstrcat( (UDINT)&Description, (UDINT)": no response from ImageServer IP=");
							brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.IP_ImageServer);
							EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
							/* AR-Logger Eintrag*/
							GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
							
							/* Fehler */
							Status = 1;
							
							/* Senden wieder freigeben */
							bInitInstallUpdSendActive = 0;
		
							/* nächster Schritt */
							CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
						}
						else
						{
							/* nächster Schritt */
							CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_UDP_SEND;
						}
					}	
				}
				else if( CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status != 65535 )
				{
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)",UdpRecv Error:");
					brsitoa( CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CpuData[ CpuIndex ].Intern.InitInstall.UdpRecv_0.status , (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
			
					/* Fehler */
					Status = 1;
					
					/* Senden wieder freigeben */
					bInitInstallUpdSendActive = 0;

					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				break;
			
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_UDP_CLOSE:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_UDP_CLOSE");
				
				CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0.enable = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0.ident = CpuData[ CpuIndex ].Intern.InitInstall.UdpOpen_0.ident;
// bei parallelstart dürfte der Close erst passieren, wenn alle CPUs fertig sind, wenn kein Close gemacht wird, sollte es auch egal sein
//				UdpClose(&CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0);

				/* keine Fehler */
				if( CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0.status == 0 )
				{
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_SWITCH_ON_USB;	
				}
				else if( CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0.status != 65535 )
				{
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)": wrong InitInstall configuration at Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)",UdpRecv Error:");
					brsitoa( CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);					
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, CpuData[ CpuIndex ].Intern.InitInstall.UdpClose_0.status, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_SWITCH_ON_USB;
				}
				break;											
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_SWITCH_ON_USB:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_SWITCH_ON_USB");
					
				gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].bDo = 1;	
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 2000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"InitInstall - BootStick (CPU:" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)") exclusiver IO ->" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)" switched on" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl_ImageInstall",  (UDINT)&Description, 0);										
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_SWITCH_ON_CPU;
				}
				break;				
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_SWITCH_ON_CPU:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_SWITCH_ON_CPU");
					
				gMasterConfig.Cpu[CpuIndex].bDo = 1;	
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 5000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"InitInstall CPU=" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)" switched on" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT_IMAGE_COPY_READY;
				}
				break;				
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_WAIT_IMAGE_COPY_READY:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_IMAGE_COPY_READY");
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImageCopyTimeOut_s * 1000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				/* Installation ist fertig, wenn der DI abfällt */
				if( gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].bDi == 0 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"InitInstall - Image install finished (CPU:" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)") exclusiver IO ->" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)" switched off" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);

					/* USB-Stick ausschalten */
					gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].bDo = 0;

					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"InitInstall CPU=" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)" switched off" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);

					/* CPU ausschalten */
					gMasterConfig.Cpu[CpuIndex].bDo = 0;
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT_SWITCH_ON_CPU_2;				
				}
				/* Zeit ist abgelaufen */
				else if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* USB-Stick ausschalten */
					gMasterConfig.IO[ CpuData[ CpuIndex ].Intern.InitInstall.ARwin.IoIndex ].bDo = 0;
					/* CPU ausschalten */
					gMasterConfig.Cpu[CpuIndex].bDo = 0;
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)", Timeout copy image-files: Timeout=");
					brsitoa( gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImageCopyTimeOut_s * 1000, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
// APC2100 schaltet sich nicht selbständig ab -> DI bleibt immer gesetzt und es kommt immer eine Timeout -> deswegen Timeout != Fehler
// Workaround APC2100		/* Fehler */
// Workaround APC2100		Status = 1;		
// Workaround APC2100		/* nächster Schritt */
// Workaround APC2100		CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT_SWITCH_ON_CPU_2;
				}
				break;

			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_WAIT_SWITCH_ON_CPU_2:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_SWITCH_ON_CPU_2");
					
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 10000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)"InitInstall CPU=" );
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)" switched on" );
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);

					/* CPU einschalten */
					gMasterConfig.Cpu[CpuIndex].bDo = 1;	
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY;
				}
				break;	
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_IMAGE_BOOT_READY");
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImageBootTimeOut_s * 1000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				/* Installation ist fertig, wenn der CPU im RUN ist */
				if( CpuData[ CpuIndex ].Status.OnlineState == RUN )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT_ARWIN_FILES;
				}
				/* Zeit ist abgelaufen */
				else if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)",Timeout boot from image: Timeout=");
					brsitoa( gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImageCopyTimeOut_s * 1000, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
			
					/* Fehler */
					Status = 1;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				break;	
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_WAIT_ARWIN_FILES:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT_ARWIN_FILES");
				
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 60000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{					
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);		
				
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_POWERFAIL_CPU;
			}
			break;
			
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_INSTALL_POWERFAIL_CPU:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_POWERFAIL_CPU");
				
				/* CPU ausschalten */ 
				gMasterConfig.Cpu[ CpuIndex ].bDo = 0;
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = 10000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* CPU einschalten */
					gMasterConfig.Cpu[ CpuIndex ].bDo = 1;
					
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);		
				
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_WAIT_FOR_RUN;
			}
			break;
				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_INIT_WAIT_FOR_RUN:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_WAIT_FOR_RUN");
				
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.PT = gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImageBootTimeOut_s * 1000;	
				TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
				
				
				/* Installation ist fertig, wenn der CPU im RUN ist */
				if( CpuData[ CpuIndex ].Status.OnlineState == RUN )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)",InitInstall successful");
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0 , (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						

					/* aufsetzen ist fertig */
					Status = 0;
					/* nächster Schritt */
					brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.InitInstall.Step.Text, (UDINT)"STEP_INIT_INSTALL_WAIT");
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				/* Zeit ist abgelaufen */
				else if( CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.Q == 1 )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.InitInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.InitInstall.Ton_0);
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					brsstrcat( (UDINT)&Description, (UDINT)",Timeout boot from image: Timeout=");
					brsitoa( gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].InitInstall.ImageCopyTimeOut_s * 1000, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&Description, (UDINT)&TmpStr);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ImageInstall", (UDINT)&Description, 0);						
			
					/* Fehler */
					Status = 1;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.InitInstall.Step.No = STEP_INIT_INSTALL_WAIT;
				}
				break;	
											
		
		}
	}			
	return Status;
}
