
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
	STEP_CREATE_DATA = 0,
	STEP_OPEN_FILE,
	STEP_WRITE_FILE,
	STEP_CLOSE_FILE,
};


UINT brsitoa_User( UDINT Value, UDINT pString)
{
	
	UDINT	Divisor,
			ValueIntern;
			
	USINT	Result,
			*pUsint,
			StringLen = 0;	
	
	SINT	i;
	
	ValueIntern = Value;
			
	for(i=9 ; i>=0 ; i--)
	{
		
		Divisor = brmpow(10,i);
		Result = ValueIntern / Divisor;
		
		if( (Result != 0) || (StringLen > 0))
		{
			pUsint = (USINT*)(pString + StringLen);
			*pUsint = Result + 48;
		
			StringLen++;
			
			ValueIntern -= Divisor * Result;
		}	
	}

	if( StringLen == 0 )
	{
		pUsint = (USINT*)(pString + StringLen);
		*pUsint = '0';
	
		StringLen++;
	}
	
	pUsint = (USINT*)(pString + StringLen);
	*pUsint = 0;
	
	
	return 0;
}


/* TODO: Add your comment here */
void GPI_ValueLogEntry(struct GPI_ValueLogEntry* inst)
{
	ValueLogIntern_typ *pIntern;
	
	ValueLogData_typ	*pData;
	
	
	USINT			*pBuffer;
	UINT			i;
	STRING			TmpString[80];
	
	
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
		
	/* pData überprüfen */
	if( inst->pData == 0 )
	{
		inst->Status = errGPI_VALUE_LOG_DATA;	
		return;
	}
		
		
	/* pData überprüfen */
	if( inst->pDataSize%sizeof(ValueLogData_typ) != 0 )
	{
		inst->Status = errGPI_VALUE_LOG_DATASIZE;	
		return;
	}
			
	
		
	/* Pointer auf interne Struktur legen */
	pIntern = (ValueLogIntern_typ*)inst->Ident;
	/* Pointer auf Filepuffer legen */
	pBuffer = (USINT*)(inst->Ident + sizeof(ValueLogIntern_typ));
	
	/************************************************/
	/* Schrittkette									*/
	/************************************************/
	switch( pIntern->StepEntry.No )
	{
		
		/********************************************************************/
		/* File öffnen	 													*/
		/********************************************************************/
		case STEP_CREATE_DATA:
			brsstrcpy( (UDINT)&pIntern->StepEntry.Text, (UDINT)"STEP_CREATE_DATA");
			
			/* Offset zurücksetzen */
			pIntern->BufferOffset = 0;
			
			/* Pointer auf die Daten legen */
			for(i=0; i<inst->pDataSize/sizeof(ValueLogData_typ); i++)
			{
				pData = (ValueLogData_typ*)(inst->pData + sizeof(ValueLogData_typ)*i);
			
				/* ist der Wert verwendet */
				if( pData->bEnable == 1)
				{
					/* welcher Datentyp ist verwendet? */
					switch( pData->DataTyp)
					{
						case DATATYP_STRING:	
							/* String einfach in den Buffer kopieren */
							brsstrcpy(	(UDINT)pBuffer + pIntern->BufferOffset, (UDINT)pData->pString);
							/* Offset erhöhen */
							pIntern->BufferOffset = pIntern->BufferOffset + brsstrlen( (UDINT)pData->pString );
							break;
							
						case DATATYP_DINT:
							/* Zahlenwert in einen String umwandeln */
							brsitoa( pData->DintValue, (UDINT)&TmpString);	
							/* String einfach in den Buffer kopieren */
							brsstrcpy(	(UDINT)pBuffer + pIntern->BufferOffset,(UDINT)&TmpString);
							/* Offset erhöhen */
							pIntern->BufferOffset = pIntern->BufferOffset + brsstrlen( (UDINT)&TmpString);
							break;

						case DATATYP_UDINT:
							/* Zahlenwert in einen String umwandeln */
							brsitoa_User( pData->DintValue, (UDINT)&TmpString);	
							/* String einfach in den Buffer kopieren */
							brsstrcpy(	(UDINT)pBuffer + pIntern->BufferOffset,(UDINT)&TmpString);
							/* Offset erhöhen */
							pIntern->BufferOffset = pIntern->BufferOffset + brsstrlen( (UDINT)&TmpString);
							break;
													
						case DATATYP_REAL:
							/* Zahlenwert in einen String umwandeln */
							brsftoa( pData->RealValue, (UDINT)&TmpString);	
							/* String einfach in den Buffer kopieren */
							brsstrcpy(	(UDINT)pBuffer + pIntern->BufferOffset,(UDINT)&TmpString);
							/* Offset erhöhen */
							pIntern->BufferOffset = pIntern->BufferOffset + brsstrlen( (UDINT)&TmpString );
							break;
					}
									
					/* Trennzeichen noch anhängen */
					brsstrcpy(	(UDINT)pBuffer + pIntern->BufferOffset, (UDINT)";");
					/* Offset erhöhen */
					pIntern->BufferOffset = pIntern->BufferOffset + brsstrlen( (UDINT)";" );		
				}	
			}
			
			/* Zeilenumbruch noch anhängen */
			brsstrcpy(	(UDINT)pBuffer + pIntern->BufferOffset,(UDINT)"\n");
			/* Offset erhöhen */
			pIntern->BufferOffset = pIntern->BufferOffset + brsstrlen( (UDINT)"\n" );
			
			/* nächster Schritt */
			pIntern->StepEntry.No = STEP_OPEN_FILE;
			break;
			
		/********************************************************************/
		/* File öffnen	 													*/
		/********************************************************************/
		case STEP_OPEN_FILE:
			brsstrcpy( (UDINT)&pIntern->StepEntry.Text, (UDINT)"STEP_OPEN_FILE");
	
			pIntern->FileOpen_0.enable = 1;
			pIntern->FileOpen_0.pDevice = (UDINT)&pIntern->Device;
			pIntern->FileOpen_0.pFile = (UDINT)&pIntern->FileName;
			pIntern->FileOpen_0.mode = fiREAD_WRITE;
			FileOpen(&pIntern->FileOpen_0);
					
			/* File konnte geöffnet werden */
			if( pIntern->FileOpen_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepEntry.No = STEP_WRITE_FILE;
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileOpen_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepEntry.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileOpen_0.status;								
			}	
			break;
			
		/********************************************************************/
		/* Daten ins File schreiben											*/
		/********************************************************************/
		case STEP_WRITE_FILE:
			brsstrcpy( (UDINT)&pIntern->StepEntry.Text, (UDINT)"STEP_WRITE_FILE");

			pIntern->FileWrite_0.enable = 1;
			pIntern->FileWrite_0.ident = pIntern->FileOpen_0.ident;
			pIntern->FileWrite_0.offset = pIntern->FileOpen_0.filelen;
			pIntern->FileWrite_0.pSrc = (UDINT)pBuffer;
			pIntern->FileWrite_0.len = pIntern->BufferOffset;
			FileWrite(&pIntern->FileWrite_0);
			
			/* File konnte geschrieben werden */
			if( pIntern->FileWrite_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepEntry.No = STEP_CLOSE_FILE;
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileWrite_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepEntry.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileWrite_0.status;								
			}	
			break;
				
		/********************************************************************/
		/* File schließen 													*/
		/********************************************************************/		
		case STEP_CLOSE_FILE:
			brsstrcpy( (UDINT)&pIntern->StepEntry.Text, (UDINT)"STEP_CLOSE_FILE");
			
			pIntern->FileClose_0.enable = 1;
			pIntern->FileClose_0.ident = pIntern->FileOpen_0.ident;
			FileClose(&pIntern->FileClose_0);
			
			/* File konnte geschlossen werden */
			if( pIntern->FileClose_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepEntry.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileClose_0.status;								
			}	
			break;
							
			
			
	}
}

