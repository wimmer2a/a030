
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
	STEP_CHECK_VARLIST = 0,
	STEP_FILE_DELETE,
	STEP_FILE_CREATE,
	STEP_CREATE_DATA_SINGLE_VAR,
	STEP_CREATE_DATA_MEMORY,
	STEP_FILE_WRITE,
	STEP_FILE_CLOSE,
};



void GPI_SaveRetainVarEx(struct GPI_SaveRetainVarEx* inst)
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
			SaveType[30],
			FileString[80];
	
	USINT	*pUsint;
			
	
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
	/* Pointer zuweisen */
	pIntern = (GPI_RetainVar_intern_typ*)inst->pIdent;
	
	/* Variablenliste überprüfen */
	if( brsstrlen( (UDINT)&pIntern->VarList.PvName) == 0 )
	{
		inst->status = errGPI_RETAIN_VAR_LIST;
		return;
	}

	
	switch( pIntern->Write.Step.No)
	{

		/* übergebene Variable überprüfen */
		case STEP_CHECK_VARLIST:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_CHECK_VARLIST");

			Status = PV_ninfo((char*)&pIntern->VarList.PvName, &Datatyp, &Datalen, &Dimension);		
			
			if( Status == 0)
			{
				/* Stringarray */
				if(Datatyp == 9)
				{
					Status = PV_xgetadr((char*)&pIntern->VarList.PvName, &DataAdr, &Datalen);
				
					if( Status == 0)
					{					
						pIntern->Write.VarNameList.StartAdr = DataAdr;
						pIntern->Write.VarNameList.ElementSize = Datalen / Dimension;
						pIntern->Write.VarNameList.CntElement = Dimension;
						/* nächster Schritt */
						pIntern->Write.Step.No = STEP_FILE_DELETE;			
					}
					else
					{
						inst->status = errGPI_RETAIN_VAR_LIST;
					}					
				}
				else
				{
					inst->status = errGPI_RETAIN_VAR_LIST;
				}
			}
			else
			{
				inst->status = errGPI_RETAIN_VAR_LIST;
			}
			
			break;

		/* vorhandenes File löschen */
		case STEP_FILE_DELETE:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_FILE_DELETE");
	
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
				pIntern->Write.Step.No = STEP_CHECK_VARLIST;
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

				if(inst->Option == GPI_RETAIN_SAVETYPE_SINGLE_VAR)
				{		
					/* nächster Schritt */
					pIntern->Write.Step.No = STEP_CREATE_DATA_SINGLE_VAR;				
				}
				else if(inst->Option == GPI_RETAIN_SAVETYPE_MEMORY)
				{
					/* nächster Schritt */
					pIntern->Write.Step.No = STEP_CREATE_DATA_MEMORY;	
				}
				else
				{
					/* Schrittkette zurücksetzen */
					pIntern->Write.Step.No = STEP_CHECK_VARLIST;
					/* Fehler zurückgeben */
					inst->status = pIntern->Write.FileCreate_0.status;
				}
			}
			else if( pIntern->Write.FileCreate_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_CHECK_VARLIST;
				/* Fehler zurückgeben */
				inst->status = pIntern->Write.FileCreate_0.status;	
			}
			break;					
								
		/* Daten zusammenstellen -> Speicherbereich  */
		case STEP_CREATE_DATA_MEMORY:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_CREATE_DATA_MEMORY");
				
			/* Flag zurücksetzen */
			pIntern->Write.bVarNameFound = 0;	
										
			/* Daten zusammenstellen */
			for(i=0; i<pIntern->Write.VarNameList.CntElement; i++)
			{
				
				pUsint = (USINT*)pIntern->Write.VarNameList.StartAdr + ( pIntern->Write.VarNameList.ElementSize * i);
				
				if( brsstrlen((UDINT)pUsint) != 0 )
				{
					/* Flag setzen */
					pIntern->Write.bVarNameFound = 1;
					
					Status = PV_ninfo((char*)pUsint, &Datatyp, &Datalen, &Dimension);
					
					/* keine Fehler */
					if( Status == 0 )
					{
						Status = PV_xgetadr( (char*)pUsint, &DataAdr, &Datalen);
					
						/* keine Fehler */
						if( Status == 0 )
						{								
							/* Filekennung als erstes eintragen */
							if( pIntern->Write.WriteBufferOffset == 0 )
							{
								/* Startadresse ermitteln */
								Address = (UDINT)&pIntern->Write.FileBuffer;
								/* Speicherart ermittlen */
								brsstrcpy( (UDINT)&SaveType, (UDINT)"SaveType=MEMORY");
								brsstrcat( (UDINT)&SaveType, (UDINT)";\n");
								/* Länge ermitteln*/
								TmpLength = brsstrlen( (UDINT)&SaveType);
								/* String in den Buffer kopieren */
								brsmemcpy( (UDINT)Address, (UDINT)&SaveType, TmpLength);
						
								/* neuen Offset berechnen */
								pIntern->Write.WriteBufferOffset += TmpLength;									
							}
								
							TmpLength = brsstrlen( (UDINT)pUsint) + brsstrlen((UDINT)";") + sizeof(UDINT) + Datalen + brsstrlen( (UDINT)";DATA_START") + brsstrlen( (UDINT)"DATA_END;\n");
							
							/* hat der String noch im Filebuffer Platz? */
							if( TmpLength + pIntern->Write.WriteBufferOffset < sizeof( pIntern->Write.FileBuffer) )
							{
								Address = (UDINT)&pIntern->Write.FileBuffer;
								Address += pIntern->Write.WriteBufferOffset;
								/* Name in Buffer kopieren */
								brsstrcpy( (UDINT)Address, (UDINT)pUsint);
								Address += brsstrlen( (UDINT)pUsint);
								/*Trennzeichen*/
								brsstrcpy( (UDINT)Address, (UDINT)";");
								Address += brsstrlen( (UDINT)";");	
								/* Datenlänge */				
								brsmemcpy( (UDINT)Address, (UDINT)&Datalen, sizeof(Datalen));
								Address += sizeof(Datalen);			
								/*Trennzeichen*/
								brsstrcpy( (UDINT)Address, (UDINT)";DATA_START");
								Address += brsstrlen( (UDINT)";DATA_START");
								/* Daten */				
								brsmemcpy( (UDINT)Address, (UDINT)DataAdr, Datalen);
								Address += Datalen;			
								/*Trennzeichen*/
								brsstrcpy( (UDINT)Address, (UDINT)"DATA_END;\n");
								Address += brsstrlen( (UDINT)"DATA_END;\n");
													
								/* Offset berechnen */
								pIntern->Write.WriteBufferOffset += TmpLength;
							}
							else 
							{
								/* Schrittkette zurücksetzen */
								pIntern->Write.Step.No = STEP_CHECK_VARLIST;
								/* Fehler zurückgeben */
								inst->status = errGPI_RETAIN_BUFFER_FULL;	
								return;										
							}
						}
						else
						{
							/* Schrittkette zurücksetzen */
							pIntern->Write.Step.No = STEP_CHECK_VARLIST;
							/* Fehler zurückgeben */
							inst->status = Status;
							return;						
						}
					}
					else
					{
						/* Schrittkette zurücksetzen */
						pIntern->Write.Step.No = STEP_CHECK_VARLIST;
						/* Fehler zurückgeben */
						inst->status = Status;
						return;						
					}
				}
			}
			/* wurde ein Variablenname gefunden? */
			if( pIntern->Write.bVarNameFound == 0 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_CHECK_VARLIST;
				/* Fehler zurückgeben */
				inst->status = errGPI_RETAIN_NO_VARNAME_FOUND;
			}
			else
			{
				/* nächster Schritt */
				pIntern->Write.Step.No = STEP_FILE_WRITE;				
			}			
			break;		
				
		/* Daten zusammenstellen -> einzel Variablen  */
		case STEP_CREATE_DATA_SINGLE_VAR:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Write.Step.Text, (UDINT)"STEP_CREATE_DATA_SINGLE_VAR");
				
			/* Flag zurücksetzen */
			pIntern->Write.bVarNameFound = 0;	
										
			/* Daten zusammenstellen */
			for(i=0; i<pIntern->Write.VarNameList.CntElement; i++)
			{
				
				pUsint = (USINT*)(pIntern->Write.VarNameList.StartAdr + ( pIntern->Write.VarNameList.ElementSize * i));
				
				if( brsstrlen((UDINT)pUsint) != 0 )
				{
					/* Flag setzen */
					pIntern->Write.bVarNameFound = 1;
					
					Status = PV_ninfo((char*)pUsint, &Datatyp, &Datalen, &Dimension);
					
					/* keine Fehler */
					if( Status == 0 )
					{
						Status = PV_xgetadr( (char*)pUsint, &DataAdr, &Datalen);
					
						/* keine Fehler */
						if( Status == 0 )
						{
							brsstrcpy( (UDINT)&FileString, (UDINT)pUsint);
							brsstrcat( (UDINT)&FileString, (UDINT)";");
							brsstrcat( (UDINT)&FileString, (UDINT)&DataTypString);
							brsstrcat( (UDINT)&FileString, (UDINT)";");
							brsstrcat( (UDINT)&FileString, (UDINT)&ValueString);
							brsstrcat( (UDINT)&FileString, (UDINT)";\n");						
						
						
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
								brsstrcpy( (UDINT)&FileString, (UDINT)pUsint);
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
									/* Schrittkette zurücksetzen */
									pIntern->Write.Step.No = STEP_CHECK_VARLIST;
									/* Fehler zurückgeben */
									inst->status = errGPI_RETAIN_BUFFER_FULL;	
									break;										
								}
							
							}
							else
							{
								/* Schrittkette zurücksetzen */
								pIntern->Write.Step.No = STEP_CHECK_VARLIST;
								/* Schleife verlassen */
								break;
							}
						}
						else
						{
							/* Schrittkette zurücksetzen */
							pIntern->Write.Step.No = STEP_CHECK_VARLIST;
							/* Fehler zurückgeben */
							inst->status = Status;
							break;						
						}
					}
					else
					{
						/* Schrittkette zurücksetzen */
						pIntern->Write.Step.No = STEP_CHECK_VARLIST;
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
				pIntern->Write.Step.No = STEP_CHECK_VARLIST;
				/* Fehler zurückgeben */
				inst->status = errGPI_RETAIN_NO_VARNAME_FOUND;
			}
			else
			{
				/* nächster Schritt */
				pIntern->Write.Step.No = STEP_FILE_WRITE;				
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
				/* nächster Schritt */
				pIntern->Write.Step.No = STEP_FILE_CLOSE;			
			}
			else if( pIntern->Write.FileWrite_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Write.Step.No = STEP_CHECK_VARLIST;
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
				pIntern->Write.Step.No = STEP_CHECK_VARLIST;
				/* Fehler zurückgeben */
				inst->status = pIntern->Write.FileClose_0.status;	
			}
			break;						
	} 
	

}
