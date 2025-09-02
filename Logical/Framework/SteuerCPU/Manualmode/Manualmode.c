/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: gManualMode
 * File: gManualMode.c
 * Author: GPI
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_WAIT_CMD,
	SWITCH_ALL_OFF,
	SWITCH_ALL_IO_OFF,
	SWITCH_ALL_IO_ON,
	SWITCH_ALL_CPU_OFF,
	SWITCH_ALL_CPU_ON,
	SWITCH_GROUP_IO_OFF,
	SWITCH_GROUP_IO_ON,
	
	RESET_ALL_CMD,

};


void _INIT gManualModeInit(void)
{
	brsstrcpy( (UDINT)&gManualMode.SelectedGroupName, (UDINT)"global");
	
	j = 0;
	
	/* IOs, welche zu aufsetzen von Images genutzt werden, sollen mit "gManualMode.bSwitchAllOn" nicht geschalten werden*/
	for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
	{
		for(j=0; j<sizeof( gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
		{
			/* die CPU wird per InitInstall aufgesetzt */
			if( gMasterConfig.Cpu[i].Setup[j].InitInstall.Mode != UndefinedMode)
			{
				/* alle IOs durchgehen */
				for( x=0; x<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); x++)
				{
					/* Passt der AliasIdx zusammen */
					if( gMasterConfig.IO[x].AliasIdxFromCpu == gMasterConfig.Cpu[i].Setup[j].InitInstall.IoIndex_BootStick )
						bIoDisabledFromCmd[x] = 1;
				}
			}
		}
	}
	
	j = 0;
	
}

void _CYCLIC gManualModeCyclic(void)
{
	
	TON_SwitchOnDelay.IN = 1;
	TON_SwitchOnDelay.PT = gMasterConfig.ParallelRun.SwitchOnDelay_ms;
	TON(&TON_SwitchOnDelay);	
	
	/* Manual Mode funktioniert nur, wenn kein Test aktive ist */
	if( gTestControl.Cmd.bStart == 0 )
	{
		
		switch( Step.No )
		{
		
			case STEP_WAIT_CMD:
				/* Schrittext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"STEP_WAIT_CMD" );
		
				if( gManualMode.bSwitchAllOff == 1)
				{
					/* naechster Schritt */
					Step.No = SWITCH_ALL_OFF;
				}
				else if( gManualMode.bSwitchAllIOsOff == 1 )
				{
					/* naechster Schritt */
					Step.No = SWITCH_ALL_IO_OFF;
				}				
				else if( gManualMode.bSwitchAllCPUsOff == 1 )
				{
					/* naechster Schritt */
					Step.No = SWITCH_ALL_CPU_OFF;
				}
				else if( gManualMode.bSwitchIOGroupOff == 1 )
				{
					/* naechster Schritt */
					Step.No = SWITCH_GROUP_IO_OFF;
				}				
				else if( (gManualMode.bSwitchAllOn == 1) || (gManualMode.bSwitchAllIOsOn == 1) )
				{
					/* naechster Schritt */
					Step.No = SWITCH_ALL_IO_ON;
				}
				else if( (gManualMode.bTransferMode == 1) || (gManualMode.bSwitchAllCPUsOn == 1) )
				{
					/* naechster Schritt */
					Step.No = SWITCH_ALL_CPU_ON;
				}				
				else if( gManualMode.bSwitchIOGroupOn == 1 )
				{
					/* naechster Schritt */
					Step.No = SWITCH_GROUP_IO_ON;
				}
				break;
		
			/************************************/	
			/* alles ausschalten (CPU und IO)	*/
			/************************************/	
			case SWITCH_ALL_OFF:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_ALL_OFF" );
				
				/* alle IOs ausschalten */
				for( i=0; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0] ); i++)
					gMasterConfig.IO[i].bDo = 0;
						
				/* alle CPUs ausschalten */
				for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0] ); i++)
					gMasterConfig.Cpu[i].bDo = 0;	
			
				/* naechster Schritt */
				Step.No = RESET_ALL_CMD;
				break;
		
			/************************************/	
			/* alle IOs ausschalten				*/
			/************************************/	
			case SWITCH_ALL_IO_OFF:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_ALL_IO_OFF" );
				
				/* alle IOs ausschalten */
				for( i=0; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0] ); i++)
					gMasterConfig.IO[i].bDo = 0;
			
				/* naechster Schritt */
				Step.No = RESET_ALL_CMD;
				break;				
								
			/************************************/	
			/* alle IOs einschalten				*/
			/************************************/	
			case SWITCH_ALL_IO_ON:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_ALL_IO_ON" );

				for( ;k < sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); )
				{
					/* ist der IO konfiguriert? */
					if( (gMasterConfig.IO[k].bEnable == 1) && (gMasterConfig.IO[k].bDo == 0) && (bIoDisabledFromCmd[k] == 0) )
					{
						/* Darf die CPU eingeschalten werden? */
						if( TON_SwitchOnDelay.Q == 1)
						{
							gMasterConfig.IO[k].bDo = 1;
							k++;
						}			
						break;
					}
					else
					{
						k++;
					}
				}			
				/* wurden alle IOs durchsucht? */
				if( k >= sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]) )
				{
					/* naechster Schritt */
					Step.No = RESET_ALL_CMD;
				}
				break;
						
			/************************************/	
			/* alle CPUs ausschalten 			*/
			/************************************/	
			case SWITCH_ALL_CPU_OFF:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_ALL_CPU_OFF" );
									
				/* alle CPUs ausschalten */
				for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0] ); i++)
					gMasterConfig.Cpu[i].bDo = 0;	
			
				/* naechster Schritt */
				Step.No = RESET_ALL_CMD;
				break;
				
			/************************************/	
			/* alle CPUs einschalten 			*/
			/************************************/	
			case SWITCH_ALL_CPU_ON:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_ALL_CPU_ON" );
			
				for( ;j < sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); )
				{
					/* ist die CPU konfiguriert? */
					if( (brsstrlen( (UDINT)&gMasterConfig.Cpu[j].CpuName) != 0) && (gMasterConfig.Cpu[j].bDo == 0) )
					{
						/* Darf die CPU eingeschalten werden? */
						if( TON_SwitchOnDelay.Q == 1)
						{
							gMasterConfig.Cpu[j].bDo = 1;
							j++;
						}			
						break;
					}
					else
					{
						j++;
					}
				}
				/* wurden alle CPUs durchsucht? */
				if( j >= sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]) )
				{
					/* naechster Schritt */
					Step.No = RESET_ALL_CMD;
				}	
				break;
				
			/****************************************/	
			/* alle IOs einer Gruppe ausschalten	*/
			/****************************************/	
			case SWITCH_GROUP_IO_OFF:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_GROUP_IO_OFF" );

				for(k=0 ;k < sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]) ;k++ )
				{
					/* ist der IO konfiguriert? */
					if( (gMasterConfig.IO[k].bEnable == 1) && 
						(bIoDisabledFromCmd[k] == 0) && 
						( ( (brsstrcmp( (UDINT)gManualMode.SelectedGroupName, (UDINT)"global") == 0) && 
							(brsstrlen((UDINT)&gMasterConfig.IO[k].CpuName) == 0) ) || 
						  (brsstrcmp((UDINT)&gMasterConfig.IO[k].CpuName, (UDINT)gManualMode.SelectedGroupName) == 0) ) && 
						(gMasterConfig.IO[k].AliasIdxFromCpu == gManualMode.SelectedGroupIdx) )
					{
							gMasterConfig.IO[k].bDo = 0;
					}
				}			
				/* naechster Schritt */
				Step.No = RESET_ALL_CMD;
				break;
				
			/****************************************/	
			/* alle IOs einer Gruppe einschalten	*/
			/****************************************/	
			case SWITCH_GROUP_IO_ON:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"SWITCH_GROUP_IO_ON" );

				for( ;k < sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); )
				{
					/* ist der IO konfiguriert? */
					if( (gMasterConfig.IO[k].bEnable == 1) && 
						(gMasterConfig.IO[k].bDo == 0) && 
						(bIoDisabledFromCmd[k] == 0) && 
						( ( (brsstrcmp( (UDINT)gManualMode.SelectedGroupName, (UDINT)"global") == 0) && 
							(brsstrlen((UDINT)&gMasterConfig.IO[k].CpuName) == 0) ) || 
						  (brsstrcmp((UDINT)&gMasterConfig.IO[k].CpuName, (UDINT)gManualMode.SelectedGroupName) == 0) ) && 
						(gMasterConfig.IO[k].AliasIdxFromCpu == gManualMode.SelectedGroupIdx) )
					{
						/* Darf die CPU eingeschalten werden? */
						if( TON_SwitchOnDelay.Q == 1)
						{
							gMasterConfig.IO[k].bDo = 1;
							k++;
						}			
						break;
					}
					else
					{
						k++;
					}
				}			
				/* wurden alle IOs durchsucht? */
				if( k >= sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]) )
				{
					/* naechster Schritt */
					Step.No = RESET_ALL_CMD;
				}
				break;			
			/************************************/	
			/* alles Kommandos zuruecksetzen	*/
			/************************************/	
			case RESET_ALL_CMD:
				/* Schritttext*/
				brsstrcpy( (UDINT)&Step.Text, (UDINT)"RESET_ALL_CMD" );
				
				/* Kommando zuruecksetzen */
				gManualMode.bSwitchAllOff = 0;
				gManualMode.bSwitchAllOn = 0;
				gManualMode.bSwitchAllIOsOff = 0;
				gManualMode.bSwitchAllIOsOn = 0;
				gManualMode.bSwitchAllCPUsOff = 0;
				gManualMode.bTransferMode = 0;
				gManualMode.bSwitchAllCPUsOn = 0;
				gManualMode.bSwitchIOGroupOff = 0;
				gManualMode.bSwitchIOGroupOn = 0;
				
				/* alle Zaehler zuruecksetzen, ( auch die nur in anderen Kommandos benutzt werden) */
				j = 0;
				k = 0;

				/* naechster Schritt */
				Step.No = STEP_WAIT_CMD;
	
				break;
		}
	}
		
	/* Timer zuruecksetzen */
	if( TON_SwitchOnDelay.Q == 1 )
	{
		TON_SwitchOnDelay.IN = 0;
		TON(&TON_SwitchOnDelay);	
	}
}

void _EXIT gManualModeExit(void)
{
	/* TODO: Add code here */
}
