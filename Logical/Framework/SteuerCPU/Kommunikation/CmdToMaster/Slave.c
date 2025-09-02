/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: CmdToMaster
 * File: Slave.c
 * Author: GPI
 ********************************************************************
 * Implementation of program CmdToMaster
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif


enum{
	STEP_OPEN_PORT = 0,
	STEP_WAIT,
	STEP_CREATE_AR_LOG_ENTRY,
	STEP_WAIT_AR_LOGGER_BUFFER_EMPTY,
	STEP_SEND_CMD,
	STEP_RECEIVE_DATA,
	
	STEP_WAIT_LOGBOOK_EMPTY,
	STEP_LOG_FILE_CLOSE,
	STEP_SAVE_RETAIN,
	
	STEP_ERROR,
};

void Slave(void)
{

	/* Zeit merken, mit welcher der RunMode erreicht wurde */
	if( gRebootTime.DT_RunMode == 0)
		gRebootTime.DT_RunMode = DTGetTime_0.DT1;

	/* erst wenn die Restart-Zeit von RETAIN-Var ausgelesen wurde, Zeit ermitteln */	
	if( (gRebootTime.DT_Restart != 0) && (gRebootTime.RebootTime_s == 0) )
	{
		/* Zeitdifferenz */
		gRebootTime.RebootTime_s = DiffDT( gRebootTime.DT_RunMode,gRebootTime.DT_Restart);
		/* Korrekturwert fuer Powerfailkommando abziehen */
		gRebootTime.RebootTime_s = gRebootTime.RebootTime_s - gRebootTime.PowerfailCorrValue_ms/1000;
		/* Korrekturwert ruecksetzen */
		gRebootTime.PowerfailCorrValue_ms = 0;
	}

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
			UdpOpen_0.port = PORT_NUMBER_CMD_TO_MASTER;
			if(gTestConfig.Simulation.bEnable == 1)
				 UdpOpen_0.port += (gTestConfig.Simulation.CpuSimID * CNT_TEST_CPU);
			UdpOpen_0.options = 0;
			UdpOpen(&UdpOpen_0);
			
			/* Funktion fertig? */
			if( UdpOpen_0.status == 0 )
			{
				/* naechster Schritt */
				Step.No = STEP_WAIT;	
			}
			/* Fehler aufgetreten */
			else if( (UdpOpen_0.status != 0) && (UdpOpen_0.status != 65535) )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpOpen -> Status=" );
				brsitoa(UdpOpen_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpOpen_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
				/* naechster Schritt */
				Step.No = STEP_ERROR;
			}
			break;

		/************************/
		/* auf Kommandos warten */
		/************************/		
		case STEP_WAIT:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT");
			
			/* soll ein Kommando geschickt werden */
			if( gCmdToMaster.bSend == 1 )
			{
				if( gCmdToMaster.UsedSendProtocol == ICN_CMD )
				{
					iCN_CmdToMaster.bActive = 1;
				}
				else
				{
					iCN_CmdToMaster.bActive = 0;
				}
				
				/* Merker setzen */ 
				bCmdActive = 1;
				/* Status zuruecksetzen */
				brsmemset( (UDINT)&gCmdToMaster.Status, 0, sizeof(gCmdToMaster.Status) );
				
				/* bei den Restart-Kommandos zuerst das Logfile schliessen */
				if( (gCmdToMaster.Data.Cmd == POWERFAIL_CPU) || 
					(gCmdToMaster.Data.Cmd == WARMRESTART_CPU) ||
					(gCmdToMaster.Data.Cmd == TESTSYSTEM_POWERFAIL) ||
					(gCmdToMaster.Data.Cmd == COLDRESTART_CPU) )
				{		 
				 	/* sind mehr als 1 Testcase gestartet? */
					if( gActiveTestCases > 1 )
					{
						/* Logeintrag erstellen */
						brsstrcpy( (UDINT)&LogMsg, (UDINT)"Reboot-command and (" );
						brsitoa(gActiveTestCases, (UDINT)&TmpStr);
						brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
						brsstrcpy( (UDINT)&LogMsg, (UDINT)") active testcases are not allowed" );
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpOpen_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
						/* naechster Schritt */
						Step.No = STEP_ERROR;
					}
					else
					{
						/* ist das File bereits geschlossen? */
						if( IsFileClosed( gLogIdent ) == 0 )
						{
						 	/* Logfile schliessen */
							TestLogEntry( gLogIdent, LOG_TYPE_CLOSE, (UDINT)"", 0, TASK_CLASS_4);
						}
						
						// Reboot-Kommando merken
						if( gCmdToMaster.Data.Cmd == WARMRESTART_CPU ) 					
							gRebootTime.RebootType = REBOOT_WARMSTART;
							
						if( gCmdToMaster.Data.Cmd == COLDRESTART_CPU )
							gRebootTime.RebootType = REBOOT_COLDSTART;
							
						if( (gCmdToMaster.Data.Cmd == POWERFAIL_CPU) || (gCmdToMaster.Data.Cmd == TESTSYSTEM_POWERFAIL) )
							gRebootTime.RebootType = REBOOT_POWERFAIL;
								
						/* naechster Schritt */
						Step.No = STEP_WAIT_LOGBOOK_EMPTY;
					}
				}
				else
				{
					/* Kommando senden*/
					Step.No = STEP_CREATE_AR_LOG_ENTRY;
				}
			}
			else
			{
				/* Zyklischen Status abholen */
				Step.No = STEP_RECEIVE_DATA;
			}
			break;
	
		/************************/
		/* Kommando schicken 	*/
		/************************/		
		case STEP_CREATE_AR_LOG_ENTRY:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_CREATE_AR_LOG_ENTRY");
		
			/* Logeintrag erstellen */
			brsstrcpy( (UDINT)&LogMsg, (UDINT)"send Command to master: CMD=" );
			switch(gCmdToMaster.Data.Cmd)
			{
				case WAIT_NO_CMD: 						brsstrcat( (UDINT)&LogMsg, (UDINT)"WAIT_NO_CMD"); break;
				case WARMRESTART_CPU: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"WARMRESTART_CPU"); break;
				case COLDRESTART_CPU: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"COLDRESTART_CPU"); break;
				case POWERFAIL_CPU: 					brsstrcat( (UDINT)&LogMsg, (UDINT)"POWERFAIL_CPU");  break;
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
				case TESTSYSTEM_POWERFAIL:			 	brsstrcat( (UDINT)&LogMsg, (UDINT)"TESTSYSTEM_POWERFAIL"); gRebootTime.RebootType = REBOOT_POWERFAIL; break;
				case GLOBAL_ANALOG_IO_GET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_ANALOG_IO_GET_VALUE"); break;
				case GLOBAL_ANALOG_IO_SET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"GLOBAL_ANALOG_IO_SET_VALUE"); break;
				case EXCLUSIVE_ANALOG_IO_GET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_ANALOG_IO_GET_VALUE"); break;
				case EXCLUSIVE_ANALOG_IO_SET_VALUE:		brsstrcat( (UDINT)&LogMsg, (UDINT)"EXCLUSIVE_ANALOG_IO_SET_VALUE"); break;	
				case GET_MASTER_ACTUAL_DATE_AND_TIME:	brsstrcat( (UDINT)&LogMsg, (UDINT)"GET_MASTER_ACTUAL_DATE_AND_TIME"); break;
				case SUPPORT_CPU_GET_RESULTS:			brsstrcat( (UDINT)&LogMsg, (UDINT)"SUPPORT_CPU_GET_RESULTS"); break;
				case SUPPORT_CPU_RESET_ALL:				brsstrcat( (UDINT)&LogMsg, (UDINT)"SUPPORT_CPU_RESET_ALL"); break;
				
				default:
					brsitoa(gCmdToMaster.Data.Cmd, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					break;
			}
			brsstrcat( (UDINT)&LogMsg, (UDINT)";DATA_UDINT= ");						
			
			for(y=0; y<sizeof(gCmdToMaster.Data.CmdData)/sizeof(gCmdToMaster.Data.CmdData[0]); y++)
			{
				brsitoa(gCmdToMaster.Data.CmdData[y], (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);						
				brsstrcat( (UDINT)&LogMsg, (UDINT)" | ");						
			}
			brsstrcat( (UDINT)&LogMsg, (UDINT)";DATA_REAL= ");						
			
			for(y=0; y<sizeof(gCmdToMaster.Data.CmdDataReal)/sizeof(gCmdToMaster.Data.CmdDataReal[0]); y++)
			{
				brsitoa(gCmdToMaster.Data.CmdDataReal[y], (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);						
				brsstrcat( (UDINT)&LogMsg, (UDINT)" | ");						
			}
			
			GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

			/* bei den Restart-Kommandos zuerst das Logfile schliessen */
			if( (gCmdToMaster.Data.Cmd == POWERFAIL_CPU) || 
				(gCmdToMaster.Data.Cmd == WARMRESTART_CPU) ||
				(gCmdToMaster.Data.Cmd == TESTSYSTEM_POWERFAIL) ||
				(gCmdToMaster.Data.Cmd == COLDRESTART_CPU) )
			{
				/* naechster Schritt */
				Step.No = STEP_WAIT_AR_LOGGER_BUFFER_EMPTY;
			}
			else
			{
				/* naechster Schritt */
				Step.No = STEP_SEND_CMD;
			}
			break;
			
		/************************/
		/* Kommando schicken 	*/
		/************************/
		case STEP_WAIT_AR_LOGGER_BUFFER_EMPTY:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_AR_LOGGER_BUFFER_EMPTY");			
			
			/* sind alle Eintraege in den Logger geschrieben? */
			if( GPI_ArLogBufferEmpty( gFrameworkLoggerIdent ) == 1 ) 
			{
				/* naechster Schritt */
				Step.No = STEP_SEND_CMD;
			}
			break;
						
		/************************/
		/* Kommando schicken 	*/
		/************************/
		case STEP_SEND_CMD:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SEND_CMD");			
			
			/* Kommandos per iCN umleiten? */
			if( iCN_CmdToMaster.bActive == 0 )
			{
				UdpSend_0.enable = 1;
				UdpSend_0.ident =  UdpOpen_0.ident;
				UdpSend_0.pHost = (UDINT)&gTestConfig.MasterIP;
				UdpSend_0.port = PORT_NUMBER_CMD_TO_MASTER;
				UdpSend_0.pData = (UDINT)&gCmdToMaster.Data;
				UdpSend_0.datalen = sizeof(gCmdToMaster.Data);
				UdpSend_0.flags = 0;
				UdpSend(&UdpSend_0);
				
				if( UdpSend_0.status == 0 )
				{
					/* naechster Schritt */
					Step.No = STEP_RECEIVE_DATA;
				}
				else if( UdpSend_0.status != 65535 )
				{
					/* Logeintrag erstellen */
					brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpSend -> Status=" );
					brsitoa(UdpSend_0.status, (UDINT)&TmpStr);
					brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpSend_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
					
					/* Fehler aufgetreten */
					Step.No = STEP_ERROR;				
				}
			}
			else
			{
				/* neues Kommandoflag setzen */
				iCN_CmdToMaster.bNewCmd = 1;
				/* IP-Adresse mitgeben */
				brsmemcpy( (UDINT)&iCN_CmdToMaster.IpAddr, (UDINT)&OwnIpAddr, sizeof( OwnIpAddr) );
				/* Daten umkopieren */
				brsmemcpy( (UDINT)&iCN_CmdToMaster.Data, (UDINT)&gCmdToMaster.Data, sizeof(gCmdToMaster.Data) );
				/* naechster Schritt */
				Step.No = STEP_RECEIVE_DATA;
			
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
			
			if( (UdpRecv_0.status == 0) || (iCN_CmdToMaster.bActive == 1) )
			{
				/* sind die Daten vom Master gekommen */
				if( (brsstrcmp( (UDINT)&ReceiveIP, (UDINT)&gTestConfig.MasterIP) == 0) || (iCN_CmdToMaster.bActive == 1) )
				{				
					/* Groesse der empfangen Daten ueberpruefen */
					if( (UdpRecv_0.recvlen == sizeof(gCmdToMaster.Status)) || (iCN_CmdToMaster.bActive == 1) )
					{				
						if( iCN_CmdToMaster.bActive == 1 )
							/* Daten umkopieren */
							brsmemcpy( (UDINT)&gCmdToMaster.Status, (UDINT)&iCN_CmdToMaster.Status, sizeof(gCmdToMaster.Status) );
						else 
							/* Daten umkopieren */
							brsmemcpy( (UDINT)&gCmdToMaster.Status, (UDINT)&ReceiveBuffer, sizeof(gCmdToMaster.Status) );
						
						/* passt die interne ID zusammen? */
						if( gCmdToMaster.Status.InternalID != gCmdToMaster.Data.InternalID )
						{
							/* ID passt nicht, Kommando noch mal schicken */
							if( gCmdToMaster.bSend == 1 ) 
							{
								if( bCmdActive == 1 )
									Step.No = STEP_SEND_CMD;
								else
									Step.No = STEP_WAIT;
							}
						}
						else
						{
							/* Flag zuruecksetzen */
							gCmdToMaster.bSend = 0;
							iCN_CmdToMaster.bNewCmd = 0;
							bCmdActive = 0;
							/* Interne ID erhoehen */
							gCmdToMaster.Data.InternalID++;		
							/* InternalID -> 0 und 1 als wert sind nicht erlaubt */
							if( (gCmdToMaster.Data.InternalID == 0) || (gCmdToMaster.Data.InternalID == 1) )
								gCmdToMaster.Data.InternalID = 2;					
							/* wurde das Kommando beendet */
							if( gCmdToMaster.Status.bFinished == 1)
							{
								/* entscheiden, ob noch ein Restart-Mode notwendig ist */
								if( (gCmdToMaster.Data.Cmd == WARMRESTART_CPU) || 
									( (gTestConfig.Simulation.bEnable == 1) && ((gCmdToMaster.Data.Cmd == POWERFAIL_CPU) || (gCmdToMaster.Data.Cmd == TESTSYSTEM_POWERFAIL)) ) )
								{
									SYSreset(1,1);
									Step.No = 99; // SYSreset nur einmal ausführen
								}
								else if( gCmdToMaster.Data.Cmd == COLDRESTART_CPU )
								{
									SYSreset(1,2);
									Step.No = 99; // SYSreset nur einmal ausführen
								}
								else
								{
									/* in den Warte Schritt */
									Step.No = STEP_WAIT;
								}
							}						
						}
					}
					else
					{
						/* die Groessee passt nicht zusammen -> Fehler */
						/* Flag zuruecksetzen */
						gCmdToMaster.bSend = 0;
						/* FehlerFlag setzen */
						gCmdToMaster.Status.bError = 1;
						/* in den Warte Schritt */
						Step.No = STEP_WAIT;						
					}
				}
				else
				{
					/* Packete von anderen CPUs werden ignoriert */
				}
			}
			else if( UdpRecv_0.status == udpERR_NO_DATA )
			{					
				/* es soll ein Kommando geschickt werden, und es ist noch keines aktiv */
				if( (gCmdToMaster.bSend == 1) && (bCmdActive == 0) ) 
				{
					Step.No = STEP_WAIT;
				}
			}
			else if( UdpRecv_0.status != 65535 )
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"UdpRecv -> Status=" );
				brsitoa(UdpRecv_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, UdpRecv_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);
				/* Fehler aufgetreten */
				Step.No = STEP_ERROR;				
			}		
			break;		
					
		/************************************************************/
		/* Warten bis Logbuch-Buffer leer ist, und dann neu starten */
		/************************************************************/
		case STEP_WAIT_LOGBOOK_EMPTY:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_LOGBOOK_EMPTY"); 
			
			if( IsBufferEmpty(gLogIdent) != ERR_LOG_BUFFER_NOT_EMPTY )
			{
				Step.No = STEP_LOG_FILE_CLOSE;
			}
			break;

		/**********************************************************************/
		/* einen FileClose mit dem Log-File machen (sonst Problem mit AR010)  */
		/**********************************************************************/
		case STEP_LOG_FILE_CLOSE:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_LOG_FILE_CLOSE");

			FileCloseStatus = TestLogFileClose( gLogIdent );

			if( (FileCloseStatus == 0) || (FileCloseStatus == fiERR_FILE_NOT_OPENED) )
			{
				/* RebootZeit merken */
				gRebootTime.DT_Restart = DTGetTime_0.DT1;
				/* beim Powerfail-Kommando Ausschaltzeit merken*/
				if( (gCmdToMaster.Data.Cmd == POWERFAIL_CPU) || (gCmdToMaster.Data.Cmd == TESTSYSTEM_POWERFAIL) )
				{
					if( gCmdToMaster.Data.CmdData[0] == 0)
						gRebootTime.PowerfailCorrValue_ms = DefaultPowerfailTime_ms;
					else
						gRebootTime.PowerfailCorrValue_ms = gCmdToMaster.Data.CmdData[0];				
				}
				
				/* nï¿½chster Schritt */
				Step.No = STEP_SAVE_RETAIN;					
			}
			break;
			
		/**********************************************************************/
		/* Retainvariablen speichern										  */
		/**********************************************************************/
		case STEP_SAVE_RETAIN:
			/* Schritt-Text */
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_SAVE_RETAIN");

			GPI_SaveRetainVarEx_0.bEnable = 1;
			GPI_SaveRetainVarEx_0.pIdent = gRetainVar.Ident;
			GPI_SaveRetainVarEx_0.pFileName = (UDINT)&gRetainVar.FileName;
			GPI_SaveRetainVarEx_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
//			brsstrcpy( (UDINT)&GPI_SaveRetainVarEx_0.PvNameVarList, (UDINT)"gRetainVar.VarName");
			GPI_SaveRetainVarEx_0.Option = GPI_RETAIN_SAVETYPE_MEMORY;
			GPI_SaveRetainVarEx(&GPI_SaveRetainVarEx_0);			
			
			if( GPI_SaveRetainVarEx_0.status == 0 )
			{
				/* Kommando senden */
				Step.No = STEP_CREATE_AR_LOG_ENTRY;					
			}
			else if( GPI_SaveRetainVarEx_0.status != 65535)
			{
				/* Logeintrag erstellen */
				brsstrcpy( (UDINT)&LogMsg, (UDINT)"GPI_SaveRetainVarEx -> Status=" );
				brsitoa(GPI_SaveRetainVarEx_0.status, (UDINT)&TmpStr);
				brsstrcat( (UDINT)&LogMsg, (UDINT)&TmpStr);
				GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_SaveRetainVarEx_0.status, (UDINT)"CmdToMaster", (UDINT)&LogMsg, 0);

				ERRxwarning(GPI_SaveRetainVarEx_0.status,0, "GPI_RetainVar:Fehler beim Erstellen"); 		// Ersetzen, FUB fällt mit AS6.0 weg
				
				Step.No = STEP_ERROR;								
			}
			break;			
									
		/*******************/
		/* Fehlerhandling  */
		/*******************/		
		case STEP_ERROR:
			brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_ERROR");
			
			/* fuer spaeter */


			/* Flag zuruecksetzen */
			gCmdToMaster.bSend = 0;
			/* FehlerFlag setzen */
			gCmdToMaster.Status.bError = 1;
			gCmdToMaster.Status.bTimeOut = 1;
			
			/* wenn keine Open-Fehler -> in den Warte Schritt */
			if( UdpOpen_0.status == 0 )
			{
				Step.No = STEP_WAIT;			
			}
			break;	
	}
	
	
	
}
