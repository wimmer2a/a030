
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_Retain.h"
#ifdef __cplusplus
	};
#endif

enum{
	STEP_FILE_DELETE = 0,
	STEP_FILE_CREATE,
	STEP_FILE_WRITE,
	STEP_FILE_CLOSE,
};



/* TODO: Add your comment here */
void GPI_SaveRetainVar(struct GPI_SaveRetainVar* inst)
{
	GPI_RetainVar_intern_typ 	*pIntern;
	
	UDINT	Datatyp, 
			Datalen, 
			DataAdr, 
			*pUdint,
			TmpLength,
			Address;
	
	BOOL	*pBool;
					
	UINT	Dimension,
			i,
			Status;

	STRING	ValueString[20],
			DataTypString[10],
			FileString[80],
			SaveType[30];
	
	
	/* Funktion enabled */
	if( inst->bEnable == 0)
	{
		inst->status = 65534;
		return;
	}
	else
	{
		inst->status = 65535;
	}	

	/* Ident überprüfen */
	if( inst->pIdent == 0 )
	{
		inst->status = errGPI_RETAIN_IDENT;
		return;
	}
	else
	{
		/* Pointer zuweisen */
		pIntern = (GPI_RetainVar_intern_typ*)inst->pIdent;
	}
	
	switch( pIntern->Write.Step.No)
	{
		/* vorhandenes File löschen */
		case STEP_FILE_DELETE:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_FILE_DELETE");
	
			inst->CreatedFileSize = 0;
			
			pIntern->Write.FileDelete_0.enable = 1;
			pIntern->Write.FileDelete_0.pDevice = inst->pDevice;
			pIntern->Write.FileDelete_0.pName = inst->pFileName;
			FileDelete(&pIntern->Write.FileDelete_0);
			
			/* File wurde erfolgreich gelöscht */
			if( (pIntern->Write.FileDelete_0.status == 0) || (pIntern->Write.FileDelete_0.status == fiERR_FILE_NOT_FOUND) )
			{
				/* nächster Schritt */
				pIntern->Write.Step.No = STEP_FILE_CREATE;			
			}
			else if( pIntern->Write.FileDelete_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_FILE_DELETE;
				/* Fehler zurückgeben */
				inst->status = pIntern->Write.FileDelete_0.status;	
			}
			break;
			
		/* File erstellen */
		case STEP_FILE_CREATE:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_FILE_CREATE");
			
			pIntern->Write.FileCreate_0.enable = 1;
			pIntern->Write.FileCreate_0.pDevice = inst->pDevice;
			pIntern->Write.FileCreate_0.pFile = inst->pFileName;
			FileCreate(&pIntern->Write.FileCreate_0);
			
			/* File wurde erfolgreich erstellt */
			if( pIntern->Write.FileCreate_0.status == 0 )
			{				
				/* FileWritebuffer löschen */
				brsmemset( (UDINT)&pIntern->Write.FileBuffer, 0, sizeof(&pIntern->Write.FileBuffer) );
				/* Offset zurücksetzen */
				pIntern->Write.WriteBufferOffset = 0;
				/* nächster Schritt */
				pIntern->Write.Step.No = STEP_FILE_WRITE;	

				/* Flag zurücksetzen */
				pIntern->Write.bVarNameFound = 0;							
				/* Daten zusammenstellen */
				for(i=0; i<sizeof(inst->VarList)/sizeof(inst->VarList[0]); i++)
				{
					if( brsstrlen((UDINT)&inst->VarList[i]) != 0 )
					{
						/* Flag setzen */
						pIntern->Write.bVarNameFound = 1;
						
						Status = PV_ninfo((char*)&inst->VarList[i], &Datatyp, &Datalen, &Dimension);
						
						/* keine Fehler */
						if( Status == 0 )
						{
							Status = PV_xgetadr( (char*)&inst->VarList[i], &DataAdr, &Datalen);
						
							/* keine Fehler */
							if( Status == 0 )
							{
								/* welcher Datatyp */
								switch( Datatyp )
								{	
									case 1: // BOOL
										if(Datalen == 1)
										{
											/*Datentypstring */
											brsstrcpy( (UDINT)&DataTypString, (UDINT)"BOOL");
											/* Pointer auf den Wert legen */
											pBool = (BOOL*)DataAdr;
											/* Umwandeln in STRING */
											brsitoa( *pBool, (UDINT)&ValueString);								
										}
										else
										{
											/* Fehler zurückgeben */
											inst->status = errGPI_RETAIN_WRONG_DATALEN;											
										}
										break;
																				
									case 7: // UDINT
										if(Datalen == 4)
										{
											/*Datentypstring */
											brsstrcpy( (UDINT)&DataTypString, (UDINT)"UDINT");
											/* Pointer auf den Wert legen */
											pUdint = (UDINT*)DataAdr;
											/* Umwandeln in STRING */
											brsitoa( *pUdint, (UDINT)&ValueString);
										}
										else
										{
											/* Fehler zurückgeben */
											inst->status = errGPI_RETAIN_WRONG_DATALEN;											
										}
										break;
									
									
									default:

										/* Fehler zurückgeben */
										inst->status = errGPI_RETAIN_DATATYP_NOT_IMPL;											
										break;
								}
								/* wurden die erforderlichen Daten ermittelt? */
								if( inst->status == 65535)
								{
									brsstrcpy( (UDINT)&FileString, (UDINT)&inst->VarList[i]);
									brsstrcat( (UDINT)&FileString, (UDINT)";");
									brsstrcat( (UDINT)&FileString, (UDINT)&DataTypString);
									brsstrcat( (UDINT)&FileString, (UDINT)";");
									brsstrcat( (UDINT)&FileString, (UDINT)&ValueString);
									brsstrcat( (UDINT)&FileString, (UDINT)";\n");
									
									/* Filekennung als erstes eintragen */
									if( pIntern->Write.WriteBufferOffset == 0 )
									{
										/* Startadresse ermitteln */
										Address = (UDINT)&pIntern->Write.FileBuffer;
										/* Speicherart ermittlen */
										brsstrcpy( (UDINT)&SaveType, (UDINT)"SaveType=SINGLE_VAR");
										brsstrcat( (UDINT)&SaveType, (UDINT)";\n");
										/* Länge ermitteln*/
										TmpLength = brsstrlen( (UDINT)&SaveType);
										/* String in den Buffer kopieren */
										brsmemcpy( (UDINT)Address, (UDINT)&SaveType, TmpLength);
								
										/* neuen Offset berechnen */
										pIntern->Write.WriteBufferOffset += TmpLength;									
									}
									
									TmpLength = brsstrlen( (UDINT)&FileString);
									/* hat der String noch im Filebuffer Platz? */
									if( TmpLength + pIntern->Write.WriteBufferOffset < sizeof( pIntern->Write.FileBuffer) )
									{
										Address = (UDINT)&pIntern->Write.FileBuffer;
										Address += pIntern->Write.WriteBufferOffset;
										/* String in den Buffer kopieren */
										brsmemcpy( (UDINT)Address, (UDINT)&FileString, TmpLength);
										/* Offset berechnen */
										pIntern->Write.WriteBufferOffset += TmpLength;
									}
									else 
									{
										/* Fehler zurückgeben */
										inst->status = errGPI_RETAIN_BUFFER_FULL;	
										break;										
									}
								
								}
								else
								{
									/* Schrittkette zurücksetzen */
									pIntern->Write.Step.No = STEP_FILE_DELETE;
									/* Schleife verlassen */
									break;
								}
							}
							else
							{
								/* Schrittkette zurücksetzen */
								pIntern->Write.Step.No = STEP_FILE_DELETE;
								/* Fehler zurückgeben */
								inst->status = Status;
								break;						
							}
						}
						else
						{
							/* Schrittkette zurücksetzen */
							pIntern->Write.Step.No = STEP_FILE_DELETE;
							/* Fehler zurückgeben */
							inst->status = Status;
							break;						
						}
					}
				}
				/* wurde ein Variablenname gefunden? */
				if( pIntern->Write.bVarNameFound == 0 )
				{
					/* Schrittkette zurücksetzen */
					pIntern->Write.Step.No = STEP_FILE_DELETE;
					/* Fehler zurückgeben */
					inst->status = errGPI_RETAIN_NO_VARNAME_FOUND;
					break;						
				
				}				
			}
			else if( pIntern->Write.FileCreate_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_FILE_DELETE;
				/* Fehler zurückgeben */
				inst->status = pIntern->Write.FileCreate_0.status;	
			}
			break;						
			
		/* File schreiben */
		case STEP_FILE_WRITE:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_FILE_WRITE");	
			
			pIntern->Write.FileWrite_0.enable = 1;
			pIntern->Write.FileWrite_0.ident = pIntern->Write.FileCreate_0.ident;
			pIntern->Write.FileWrite_0.offset = 0;
			pIntern->Write.FileWrite_0.pSrc = (UDINT)&pIntern->Write.FileBuffer[0];
			pIntern->Write.FileWrite_0.len = pIntern->Write.WriteBufferOffset;
			FileWrite(&pIntern->Write.FileWrite_0);
			
			/* File wurde erfolgreich geschrieben */
			if(  pIntern->Write.FileWrite_0.status == 0 )
			{
				
				inst->CreatedFileSize = pIntern->Write.WriteBufferOffset;
				/* nächster Schritt */
				pIntern->Write.Step.No = STEP_FILE_CLOSE;			
			}
			else if( pIntern->Write.FileWrite_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_FILE_DELETE;
				/* Fehler zurückgeben */
				inst->status = pIntern->Write.FileWrite_0.status;	
			}
			break;			
			
		/* File schliesen */
		case STEP_FILE_CLOSE:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_FILE_CLOSE");	
			
			pIntern->Write.FileClose_0.enable = 1;
			pIntern->Write.FileClose_0.ident = pIntern->Write.FileCreate_0.ident;
			FileClose(&pIntern->Write.FileClose_0);
						
			if( pIntern->Write.FileClose_0.status != 65535 )
			{
//				ERRxwarning(12345, 0, "GPI_RetainVar:File geschlossen");
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_FILE_DELETE;
				/* Fehler zurückgeben */
				inst->status = pIntern->Write.FileClose_0.status;	
			}
			break;						
	} 
	





}
