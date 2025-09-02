
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

enum{
	STEP_CONFIG_INSTALL_WAIT = 0,
	STEP_CONFIG_INSTALL_WAIT_TIME,
	STEP_CONFIG_INSTALL_WAIT_INSTALLATION,
};


UINT ConfigInstall( USINT CpuIndex, USINT SetupIndex)
{
	UINT	Status = 65535;
	
	/* ist die Extene Kontrolle möglich? */
	if( gExternalControlAdr == 0)
		return 1;
	
	/* Pointer auf Struktur */
	pExternalControl = (ExternControl_typ*)gExternalControlAdr;
					
	/* Ist ein Config-Installation vorgesehen? */
	if( gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].ConfigInstall.bEnable == 1 )
	{
		/* Schrittkette */
		switch( CpuData[ CpuIndex ].Intern.ConfigInstall.Step.No )
		{				
			/********************************************/		
			/* */
			/********************************************/		
			case STEP_CONFIG_INSTALL_WAIT:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.ConfigInstall.Step.Text, (UDINT)"STEP_CONFIG_INSTALL_WAIT");
			
				/* es ist keine Installation bereits aktiv? */
				if( (pExternalControl->InstallScript.Status.bBusy == 0) && (pExternalControl->InstallScript.Data.Cmd == SCRIPT_NO_CMD) )
				{
					/* Kommando an das externe Script übergeben */
					/* Configname = CpuName + SetupName */
					brsstrcpy( (UDINT)&pExternalControl->InstallScript.Data.CmdDataString, (UDINT)&gMasterConfig.Cpu[i].CpuName);
					brsstrcat( (UDINT)&pExternalControl->InstallScript.Data.CmdDataString, (UDINT)"_");
					brsstrcat( (UDINT)&pExternalControl->InstallScript.Data.CmdDataString, (UDINT)&gMasterConfig.Cpu[i].Setup[j].Name);
					/* Kommandoflag setzen */
					pExternalControl->InstallScript.Data.Cmd = INSTALL_CONFIG;
					/* Status zurücksetzen */
					pExternalControl->InstallScript.Status.bBusy = 0;
					pExternalControl->InstallScript.Status.bFinished = 0;
					pExternalControl->InstallScript.Status.bError = 0;
					brsstrcpy( (UDINT)&pExternalControl->InstallScript.Status.ErrorText, (UDINT)"");
					
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);
					
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Step.No = STEP_CONFIG_INSTALL_WAIT_TIME;
				}
				else
				{
					/* warten, bis Kommandoschnittstelle frei ist */
				}
				break;				
			
			/********************************************************************/		
			/* Wartezeit bis das Kommando vom externen Script übernommen wurde	*/
			/********************************************************************/		
			case STEP_CONFIG_INSTALL_WAIT_TIME:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.ConfigInstall.Step.Text, (UDINT)"STEP_CONFIG_INSTALL_WAIT_TIME");
				
				CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.PT = 120000;	
				TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);
				
				/* die Zeit ist abgelaufen, und das Kommando wurde nicht übernommen -> Fehler */
				if( CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.Q == 1 ) 
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);
					
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)": command was not accepted by the external script, Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ConfigInstall", (UDINT)&Description, 0);						
					/* Fehler */
					Status = 1;
					
					/* Kommandoflag setzen */
					pExternalControl->InstallScript.Data.Cmd = SCRIPT_NO_CMD;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Step.No = STEP_CONFIG_INSTALL_WAIT;
				}
				else if( pExternalControl->InstallScript.Status.bBusy == 1 )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);
				
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Step.No = STEP_CONFIG_INSTALL_WAIT_INSTALLATION;
				}
				break;
				
			/********************************************/		
			/* Wartezeit 								*/
			/********************************************/		
			case STEP_CONFIG_INSTALL_WAIT_INSTALLATION:
				/* Schritttext */
				brsstrcpy( (UDINT)&CpuData[ CpuIndex ].Intern.ConfigInstall.Step.Text, (UDINT)"STEP_CONFIG_INSTALL_WAIT_INSTALLATION");
				
				CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 1;
				CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.PT = gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].ConfigInstall.InstallTimeOut_s * 1000;	
				TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);
				
				/* die Zeit ist abgelaufen, und das Kommando wurde nicht fertig abgearbeitet -> Fehler */
				if( CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.Q == 1 ) 
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);
					
					/* Logbucheintrag erstellen */
					brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
					brsstrcat( (UDINT)&Description, (UDINT)": TimeOut during ConfigInstallation, Setup:");
					brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
					EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
					/* AR-Logger Eintrag*/
					GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ConfigInstall", (UDINT)&Description, 0);						
					/* Fehler */
					Status = 1;
					
					/* Kommandoflag setzen */
					pExternalControl->InstallScript.Data.Cmd = SCRIPT_NO_CMD;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Step.No = STEP_CONFIG_INSTALL_WAIT;
				}
				/* Kommando abgeschlossen */
				else if( pExternalControl->InstallScript.Status.bFinished == 1 )
				{
					/* Timer zurücksetzen */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0.IN = 0;
					TON(&CpuData[ CpuIndex ].Intern.ConfigInstall.Ton_0);

										
					/* ist ein Fehler aufgetreten */
					if( pExternalControl->InstallScript.Status.bError == 1 )
					{
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)": error during ConfigInstallation, Setup:");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
						brsstrcat( (UDINT)&Description, (UDINT)" , ErrorText = ");
						brsstrcat( (UDINT)&Description, (UDINT)&pExternalControl->InstallScript.Status.ErrorText);
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_ERROR_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, 0, (UDINT)"TestControl_ConfigInstall", (UDINT)&Description, 0);						
						/* Fehler */
						Status = 1;
					}
					else
					{
						/* Logbucheintrag erstellen */
						brsstrcpy( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].CpuName);
						brsstrcat( (UDINT)&Description, (UDINT)",Setup:");
						brsstrcat( (UDINT)&Description, (UDINT)&gMasterConfig.Cpu[ CpuIndex ].Setup[ SetupIndex ].Name);
						brsstrcat( (UDINT)&Description, (UDINT)",InitInstall successful");
						EntryStatus = TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, (UDINT)&Description, DTGetTime_0.DT1, TASK_CLASS_4);
						/* AR-Logger Eintrag*/
						GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0 , (UDINT)"TestControl_ConfigInstall", (UDINT)&Description, 0);						
						
						/* Fehler */
						Status = 0;
					}
						
					/* Kommandoflag setzen */
					pExternalControl->InstallScript.Data.Cmd = SCRIPT_NO_CMD;
					/* nächster Schritt */
					CpuData[ CpuIndex ].Intern.ConfigInstall.Step.No = STEP_CONFIG_INSTALL_WAIT;
						
				}
				break;
		
		}
	}			
	return Status;
}
