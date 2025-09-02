
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_ValLog.h"

#ifdef __cplusplus
	};
#endif

enum{
	STEP_CHECK_FILENAME = 0,
	STEP_CREATE_FILE,
	STEP_DELETE_FILE,
	STEP_WRITE_HEADER,
	STEP_CLOSE_FILE,
};


/* TODO: Add your comment here */
void GPI_ValueLogFile(struct GPI_ValueLogFile* inst)
{
	
	ValueLogIntern_typ *pIntern;
	
//	USINT	*pUsint,
//			i;
	
//	BOOL	bDotFound;
	
	
	/* ist das enable gesetzt? */
	if(	inst->bEnable == 0 )
	{
		inst->Status = 65534;	
		return;
	}
	else
	{
		inst->Status = 65535;	

	}	
	
	/* Ident überprüfen */
	if( inst->Ident == 0 )
	{
		inst->Status = errGPI_VALUE_LOG_IDENT;	
		return;
	}
		
	/* Device überprüfen */
	if( inst->pDevice == 0 )
	{
		inst->Status = errGPI_VALUE_LOG_FILEDEVICE;	
		return;
	}		
	/* FileName überprüfen */
	if( inst->pFileName == 0 )
	{
		inst->Status = errGPI_VALUE_LOG_FILENAME;	
		return;
	}
	
	/* Pointer auf interne Struktur legen */
	pIntern = (ValueLogIntern_typ*)inst->Ident;
	
	/************************************************/
	/* Schrittkette									*/
	/************************************************/
	switch( pIntern->StepNewFile.No )
	{
		/********************************************************************/
		/* FileName kontrollieren 											*/
		/********************************************************************/
		case STEP_CHECK_FILENAME:
			brsstrcpy( (UDINT)&pIntern->StepNewFile.Text, (UDINT)"STEP_CHECK_FILENAME");
			
			/* FileNamen in interne Struktur übernehmen */
			if(	brsstrlen((UDINT)inst->pFileName) <= sizeof( pIntern->FileName ) )
			{
				brsstrcpy( (UDINT)&pIntern->FileName, (UDINT)inst->pFileName);
			}
			else
			{
				/* Fehler zurückmelden*/
				inst->Status = errGPI_VALUE_LOG_FILENAME_LENGHT;	
				return;	
			}

			/* FileDevice in interne Struktur übernehmen */
			if(	brsstrlen( (UDINT)inst->pDevice) <= sizeof( pIntern->Device ) )
			{
				brsstrcpy( (UDINT)&pIntern->Device, (UDINT)inst->pDevice);
			}
			else
			{
				/* Fehler zurückmelden*/
				inst->Status = errGPI_VALUE_LOG_DEVICE_TOO_LONG;	
				return;	
			}			
						
//			/* Merker zurücksetzen */
//			bDotFound = 0;
//		
//			/* Filenamen nach Fileextension durchsuchen */
//			for(i=brsstrlen((UDINT)inst->pFileName); i>0; i--)
//			{
//				/* Pointer auf String legen */
//				pUsint = (USINT*)(inst->pFileName + i);
//				/* ist dieses Zeichen ein Punkt */
//				if( *pUsint == '.')
//				{
//					/* Punkt gefunden */
//					bDotFound = 1;
//					break;
//				}
//			}
			
			/* Fileextension ersetzen durch das ausgewählte Fileformat */
			if( inst->FileFormat == CSV_FORMAT )
			{
				/* Fileformat intern merken */
				pIntern->FileFormat = inst->FileFormat;
//				if( bDotFound == 0 )
//					brsstrcat( (UDINT)pIntern->FileName, ".csv");
//				else
//					brsmemcpy( (UDINT)pIntern->FileName+i, ".csv", 4);
					
				/* nächster Schritt */
				pIntern->StepNewFile.No = STEP_CREATE_FILE;	
			}
			else
			{
				/* Fehler zurückmelden*/
				inst->Status = errGPI_VALUE_LOG_FILE_FORMAT;	
				return;				
			}
			break;

		/********************************************************************/
		/* File erstellen 													*/
		/********************************************************************/
		case STEP_CREATE_FILE:
			brsstrcpy( (UDINT)&pIntern->StepNewFile.Text, (UDINT)"STEP_CREATE_FILE");
	
			pIntern->FileCreate_0.enable = 1;
			pIntern->FileCreate_0.pDevice = (UDINT)&pIntern->Device;
			pIntern->FileCreate_0.pFile = (UDINT)&pIntern->FileName;
			FileCreate(&pIntern->FileCreate_0);
			
			/* File konnte erstellt werden */
			if( pIntern->FileCreate_0.status == 0 )
			{
				/* ist ein Header angegeben */
				if( inst->pHeader != 0 )
				{
					/* nächster Schritt */
					pIntern->StepNewFile.No = STEP_WRITE_HEADER;	
				}
				else
				{
					/* nächster Schritt */
					pIntern->StepNewFile.No = STEP_CLOSE_FILE;	
				}					
			
			}
			/* das File existiert bereits? */
			else if( pIntern->FileCreate_0.status == fiERR_EXIST )
			{
				/* soll das File überschrieben werden? */
				if( inst->bOverWriteExistingFile == 1 )
				{
					/* nächster Schritt */
					pIntern->StepNewFile.No = STEP_DELETE_FILE;	
				}
				/* File darf nicht gelöscht werden -> bestehendes File verwenden */
				else
				{
					/* Schrittkette zurücksetzen */
					pIntern->StepNewFile.No = 0;
					/* Status zurück */
					inst->Status = pIntern->FileCreate_0.status;					
				}
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileCreate_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepNewFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileCreate_0.status;								
			}	
			break;

		/********************************************************************/
		/* Header ins File schreiben 										*/
		/********************************************************************/
		case STEP_WRITE_HEADER:
			brsstrcpy( (UDINT)&pIntern->StepNewFile.Text, (UDINT)"STEP_WRITE_HEADER");			
			
			pIntern->FileWrite_0.enable = 1;
			pIntern->FileWrite_0.ident = pIntern->FileCreate_0.ident;
			pIntern->FileWrite_0.offset = 0;
			pIntern->FileWrite_0.pSrc = inst->pHeader;
			pIntern->FileWrite_0.len = brsstrlen( (UDINT)inst->pHeader );
			FileWrite(&pIntern->FileWrite_0);
			
			/* File konnte geschrieben werden */
			if( pIntern->FileWrite_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepNewFile.No = STEP_CLOSE_FILE;				
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileWrite_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepNewFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileWrite_0.status;								
			}	
			break;	
					
		/********************************************************************/
		/* File löschen 													*/
		/********************************************************************/
		case STEP_DELETE_FILE:
			brsstrcpy( (UDINT)&pIntern->StepNewFile.Text, (UDINT)"STEP_DELETE_FILE");

			pIntern->FileDelete_0.enable = 1;
			pIntern->FileDelete_0.pDevice = (UDINT)&pIntern->Device;
			pIntern->FileDelete_0.pName = (UDINT)&pIntern->FileName;
			FileDelete(&pIntern->FileDelete_0);
			
			/* File konnte gelöscht werden */
			if( pIntern->FileDelete_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepNewFile.No = STEP_CREATE_FILE;				
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileDelete_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepNewFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileDelete_0.status;								
			}	
			break;
				
		/********************************************************************/
		/* File schließen 													*/
		/********************************************************************/		
		case STEP_CLOSE_FILE:
			brsstrcpy( (UDINT)&pIntern->StepNewFile.Text, (UDINT)"STEP_CLOSE_FILE");
			
			pIntern->FileClose_0.enable = 1;
			pIntern->FileClose_0.ident = pIntern->FileCreate_0.ident;
			FileClose(&pIntern->FileClose_0);
			
			/* File konnte geschlossen werden */
			if( pIntern->FileClose_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepNewFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileDelete_0.status;								
			}	
			break;
							
			
			
	}
	
			
	


}
