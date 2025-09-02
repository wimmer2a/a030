/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_ARLog
 * File: DeleteArLog.c
 * Author: GPI
 * Created: May 19, 2014
 ********************************************************************/

#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif

	#include "GPI_ARLog.h"

#ifdef __cplusplus
	};
#endif

enum{
	STEP_INIT_VAR = 0,
	STEP_DIR_INFO,
	STEP_DEV_LINK,
	STEP_DELETE_FILE,
	STEP_DEV_UNLINK,
};

void DeleteArLog(struct DeleteArLog* inst)
{

#ifdef _SG4

static 	INTERN_DELETE_AR_LOG_typ Intern;
		BOOL	bLoggerFound = 0;

	
	/* Fub nur ausfuehren, wenn = 1 */
	if( inst->enable == 1 )
	{
		/* ist ueberhaupt ein Logbuch zum loeschen ausgewaehlt? */	
		if( (inst->ArLogSystem == 1) || 
			(inst->ArLogUser == 1) || 
			(inst->ArLogSafety == 1) || 
			(inst->ArLogFieldbus == 1) || 
			(inst->ArLogRedundancy == 1) ||	
			(inst->ArLogMapp == 1) ||	
			(inst->ArLogGmc == 1) ||
			(inst->ArLogConnectivity == 1) ||
			(inst->ArLogTextSystem == 1) ||
			(inst->ArLogUnitSystem == 1) ||
			(inst->ArLogAccessSecurity == 1) ||
			(inst->ArLogFirewall == 1) ||
			(inst->ArLogMotion == 1) ||
			(inst->ArLogVisualisation == 1) ||
			(inst->ArLogDiag == 1) )	
		{	
		
			inst->status = ERR_FUB_BUSY;
			
			/* Schrittkette */
			switch(inst->Step.No)
			{
				/********************************************************/
				/* static Variable initialisieren						*/
				/********************************************************/
				case STEP_INIT_VAR:
					brsstrcpy( (UDINT)&inst->Step.Text, (UDINT)"STEP_INIT_VAR");	
				
					/* Interne Variable reseten */
					brsmemset( (UDINT)&Intern, 0, sizeof(Intern) );
					/* Devices festlegen */
					brsstrcpy( (UDINT)&Intern.DeviceStr[0], (UDINT)"/DEVICE=C:\\RPSHD\\SYSROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[1], (UDINT)"/DEVICE=C:\\RPSHDS\\SYSROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[2], (UDINT)"/DEVICE=D:\\RPSHD\\SYSROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[3], (UDINT)"/DEVICE=E:\\RPSHDS\\SYSROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[4], (UDINT)"/DEVICE=C:\\RPSHD\\USERROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[5], (UDINT)"/DEVICE=C:\\RPSHDS\\USERROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[6], (UDINT)"/DEVICE=D:\\RPSHD\\USERROM\\");
					brsstrcpy( (UDINT)&Intern.DeviceStr[7], (UDINT)"/DEVICE=E:\\RPSHDS\\USERROM\\");

					Intern.Logger[0].bDelete = inst->ArLogSystem; 
					brsstrcpy( (UDINT)&Intern.Logger[0].FileName, (UDINT)"arlogsys.br");

					Intern.Logger[1].bDelete = inst->ArLogUser; 
					brsstrcpy( (UDINT)&Intern.Logger[1].FileName, (UDINT)"arlogusr.br");

					Intern.Logger[2].bDelete = inst->ArLogSafety; 
					brsstrcpy( (UDINT)&Intern.Logger[2].FileName, (UDINT)"safety.br");

					Intern.Logger[3].bDelete = inst->ArLogFieldbus; 
					brsstrcpy( (UDINT)&Intern.Logger[3].FileName, (UDINT)"fieldbus.br");

					Intern.Logger[4].bDelete = inst->ArLogRedundancy;	
					brsstrcpy( (UDINT)&Intern.Logger[4].FileName, (UDINT)"redundancy.br");

					Intern.Logger[5].bDelete = inst->ArLogMapp;	
					brsstrcpy( (UDINT)&Intern.Logger[5].FileName, (UDINT)"mapp.br");

					Intern.Logger[6].bDelete = inst->ArLogGmc;
					brsstrcpy( (UDINT)&Intern.Logger[6].FileName, (UDINT)"GMC.br");

					Intern.Logger[7].bDelete = inst->ArLogConnectivity;
					brsstrcpy( (UDINT)&Intern.Logger[7].FileName, (UDINT)"arlogconn.br");

					Intern.Logger[8].bDelete = inst->ArLogTextSystem;
					brsstrcpy( (UDINT)&Intern.Logger[8].FileName, (UDINT)"textsys.br");

					Intern.Logger[9].bDelete = inst->ArLogAccessSecurity;
					brsstrcpy( (UDINT)&Intern.Logger[9].FileName, (UDINT)"accsec.br");

					Intern.Logger[10].bDelete = inst->ArLogFirewall;
					brsstrcpy( (UDINT)&Intern.Logger[10].FileName, (UDINT)"firewall.br");

					Intern.Logger[11].bDelete = inst->ArLogMotion;
					brsstrcpy( (UDINT)&Intern.Logger[11].FileName, (UDINT)"motion.br");

					Intern.Logger[12].bDelete = inst->ArLogVisualisation;
					brsstrcpy( (UDINT)&Intern.Logger[12].FileName, (UDINT)"visu.br");
					
					Intern.Logger[13].bDelete = inst->ArLogUnitSystem;					
					brsstrcpy( (UDINT)&Intern.Logger[13].FileName, (UDINT)"unitsys.br");

					Intern.Logger[14].bDelete = inst->ArLogDiag;					
					brsstrcpy( (UDINT)&Intern.Logger[14].FileName, (UDINT)"");
					
					/* Zaehler initialisieren */
					Intern.DevCnt = 0;
					
					/* naechster Schritt */
					inst->Step.No = STEP_DEV_LINK;
					/* kein break; */		
					
				/********************************************************/
				/* FileDevice linken									*/
				/********************************************************/
				case STEP_DEV_LINK:
					brsstrcpy( (UDINT)&inst->Step.Text, (UDINT)"STEP_DEV_LINK");	
	
					Intern.DevLink_0.enable = 1;
					Intern.DevLink_0.pDevice = (UDINT)"DelArLog";
					Intern.DevLink_0.pParam = (UDINT)&Intern.DeviceStr[ Intern.DevCnt ];
					DevLink(&Intern.DevLink_0);		
					
					/* kein Fehler */
					if( (Intern.DevLink_0.status == 0) || (Intern.DevLink_0.status == fiERR_DEVICE_ALREADY_EXIST) )
					{
						/* naechster Schritt */
						inst->Step.No = STEP_DIR_INFO;
					
					}
					else if(Intern.DevLink_0.status != 65535 )
					{
						/* Schrittkette zuruecksetzen */
						inst->Step.No = 0;
						/*Fehler zurueckgeben */
						inst->status = Intern.DevLink_0.status;
					}
					break;
	
				/********************************************************/
				/* Verzeichnis auslesen									*/
				/********************************************************/
				case STEP_DIR_INFO:
					brsstrcpy( (UDINT)&inst->Step.Text, (UDINT)"STEP_DIR_INFO");					
					
					Intern.DirInfo_0.enable = 1;
					Intern.DirInfo_0.pDevice = (UDINT)"DelArLog";
					Intern.DirInfo_0.pPath = 0;
					DirInfo(&Intern.DirInfo_0);	
					
					/* kein Fehler */
					if( Intern.DirInfo_0.status == 0 )
					{
						inst->i = 0;
						/* naechster Schritt */
						inst->Step.No = STEP_DELETE_FILE;
					
					}
					else if(Intern.DirInfo_0.status == fiERR_DIR_NOT_EXIST )
					{
						/* naechster Schritt */
						inst->Step.No = STEP_DEV_UNLINK;				
					
					}
					else if(Intern.DirInfo_0.status != 65535 )
					{
						/* Schrittkette zuruecksetzen */
						inst->Step.No = 0;
						/*Fehler zurueckgeben */
						inst->status = Intern.DirInfo_0.status;
					}
					break;
					
				/********************************************************/
				/* Files loeschen										*/
				/********************************************************/
				case STEP_DELETE_FILE:
					brsstrcpy( (UDINT)&inst->Step.Text, (UDINT)"STEP_DELETE_FILE");	
					
					
					Intern.FileDelete_0.enable = Intern.Logger[inst->i].bDelete;
					Intern.FileDelete_0.pDevice = (UDINT)"DelArLog";				
					Intern.FileDelete_0.pName = (UDINT)&Intern.Logger[inst->i].FileName;
					FileDelete(&Intern.FileDelete_0);
				
					/* kein Fehler */
					if( (Intern.FileDelete_0.status == 0 ) || (Intern.FileDelete_0.status == fiERR_FILE_NOT_FOUND) || (Intern.FileDelete_0.status == ERR_FUB_ENABLE_FALSE) )
					{
						inst->i++;
						/* Merker zuruecksetzen */
						bLoggerFound = 0;	
						/* n�chstes Logbuch suchen */
						for( ; inst->i<sizeof(Intern.Logger)/sizeof(Intern.Logger[inst->i]); inst->i++)
						{
							if( Intern.Logger[inst->i].bDelete == 1)
							{
								bLoggerFound = 1;
								break;
							}
						}
						
						if(bLoggerFound == 1 )
						{
							/* naechster Schritt */
							inst->Step.No = STEP_DELETE_FILE;
						}
						else
						{
							/* naechster Schritt */
							inst->Step.No = STEP_DEV_UNLINK;				
						}		
					}
					else if(Intern.FileDelete_0.status != 65535 )
					{
						/* Schrittkette zuruecksetzen */
						inst->Step.No = 0;
						/*Fehler zurueckgeben */
						inst->status = Intern.FileDelete_0.status;
					}
					break;		
							
				/********************************************************/
				/* Device unlinken										*/
				/********************************************************/
				case STEP_DEV_UNLINK:
					brsstrcpy( (UDINT)&inst->Step.Text, (UDINT)"STEP_DEV_UNLINK");	
					
					Intern.DevUnlink_0.enable = 1;
					Intern.DevUnlink_0.handle = Intern.DevLink_0.handle;
					DevUnlink(&Intern.DevUnlink_0);
					
					/* kein Fehler */
					if( Intern.DevUnlink_0.status == 0 )
					{
						/* naechstes Device */
						Intern.DevCnt++;
						/* sind alle Devices durchsucht worden? */
						if( Intern.DevCnt < (sizeof(Intern.DeviceStr)/sizeof(Intern.DeviceStr[0])) )
						{
							/* n�chster Schritt */
							inst->Step.No = STEP_DEV_LINK;
						}
						else
						{
							/* Schrittkette zur�cksetzen */
							inst->Step.No = 0;
							/*Fehler zurueckgeben */
							inst->status = Intern.DevLink_0.status;					
						}
					}
					else if(Intern.DevUnlink_0.status == 0 )
					{
					
					}
					else if(Intern.DevUnlink_0.status != 65535 )
					{
						/* Schrittkette zuruecksetzen */
						inst->Step.No = 0;
						/*Fehler zurueckgeben */
						inst->status = Intern.DevLink_0.status;
					}
					break;				
													
											
					
					
			}
		}
		else
		{
			inst->status = errGPI_ARLOG_NO_FILE_SELECTED;
		}
	}
	/* FUB reseten */
	else
	{
		inst->status = ERR_FUB_ENABLE_FALSE;
	}
#else
	inst->status = 0;
#endif

}
