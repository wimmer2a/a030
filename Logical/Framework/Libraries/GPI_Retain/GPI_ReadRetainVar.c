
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
	STEP_FILE_OPEN = 0,
	STEP_FILE_READ,
	STEP_FILE_READ_SINGLE_VAR,
	STEP_FILE_READ_MEMORY,
	STEP_FILE_CLOSE,
};

enum{
	VAR_NAME = 0,
	
	DATATYP = 1,
	VALUE,
	
	ROW_END = 100,
};

/* Warm-/Kaltstart sicher Variablen lesen */
void GPI_ReadRetainVar(struct GPI_ReadRetainVar* inst)
{

	GPI_RetainVar_intern_typ 	*pIntern;
	
	UDINT	i,
			Datatyp,
			Datalen,
			RowStartIdx,
			DatatypStartIdx,
			DataStartIdx,
			ValueStartIdx,
			PvAdr,
			*pUdint,
			*pDataLen;
	
	BOOL	*pBool;
				
	UINT	Spalte,
			Dimension,
			Status;
	
	STRING	VarName[160],
			szDatatyp[80],
			szValue[80];
	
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
		
	switch( pIntern->Read.Step.No)
	{
		/* vorhandenes File öffnen */
		case STEP_FILE_OPEN:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Read.Step.Text, (UDINT)"STEP_FILE_OPEN");
			
			 pIntern->Read.FileOpen_0.enable = 1;
			 pIntern->Read.FileOpen_0.pDevice =  inst->pDevice;
			 pIntern->Read.FileOpen_0.pFile = inst->pFileName;
			 pIntern->Read.FileOpen_0.mode = fiREAD_ONLY;
			FileOpen(& pIntern->Read.FileOpen_0);

			/* File wurde erfolgreich geöffnet */
			if( pIntern->Read.FileOpen_0.status == 0  )
			{
				/* ist dir Filebuffer groß genug? */
				if( pIntern->Read.FileOpen_0.filelen < sizeof(pIntern->Read.FileBuffer) )
				{
					/* nächster Schritt */
					pIntern->Read.Step.No = STEP_FILE_READ;
				}
				else
				{
					/* Schrittkette zurücksetzen */
					pIntern->Read.Step.No = STEP_FILE_OPEN;
					/* Fehler zurückgeben */
					inst->status = errGPI_RETAIN_BUFFER_TOO_SMALL;
				}
			}
			else if( pIntern->Read.FileOpen_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Read.Step.No = STEP_FILE_OPEN;
				/* Fehler zurückgeben */
				inst->status = pIntern->Read.FileOpen_0.status;	
			}
			break;			
			
		/* vorhandenes File auslesen */
		case STEP_FILE_READ:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Read.Step.Text, (UDINT)"STEP_FILE_READ");
			
			pIntern->Read.FileRead_0.enable = 1;
			pIntern->Read.FileRead_0.ident = pIntern->Read.FileOpen_0.ident;
			pIntern->Read.FileRead_0.offset = 0;
			pIntern->Read.FileRead_0.pDest = (UDINT)&pIntern->Read.FileBuffer[0];
			pIntern->Read.FileRead_0.len = pIntern->Read.FileOpen_0.filelen;
			FileRead(&pIntern->Read.FileRead_0);
			
			/* File wurde erfolgreich gelesen */
			if( pIntern->Read.FileRead_0.status == 0  )
			{
				/* mit welcher Speicherart wurde das File gespeichert? -> Einzelvariablen */
				if( brsmemcmp( (UDINT)&pIntern->Read.FileBuffer[0], (UDINT)"SaveType=", 9 ) == 0 )
				{	
					/* mit welchem SaveType wurde das File erstellt */
					if( brsmemcmp( (UDINT)&pIntern->Read.FileBuffer[9], (UDINT)"SINGLE_VAR", 10 ) == 0 )
					{
						/* Startindex für's Auswerten setzen */
						pIntern->Read.StartIndex = 21;
						/* nächster Schritt */
						pIntern->Read.Step.No = STEP_FILE_READ_SINGLE_VAR;					
					}
					else if( brsmemcmp( (UDINT)&pIntern->Read.FileBuffer[9], (UDINT)"MEMORY", 6 ) == 0)
					{
						/* Startindex für's Auswerten setzen */
						pIntern->Read.StartIndex = 17;
						/* nächster Schritt */
						pIntern->Read.Step.No = STEP_FILE_READ_MEMORY;					
					}
					else
					{
						/* Schrittkette zurücksetzen */
						pIntern->Read.Step.No = STEP_FILE_OPEN;
						/* Fehler zurückgeben */
						inst->status = errGPI_RETAIN_INVALID_SAVETYPE;
					}
				}
				else
				{
					/* Schrittkette zurücksetzen */
					pIntern->Read.Step.No = STEP_FILE_OPEN;
					/* Fehler zurückgeben */
					inst->status = errGPI_RETAIN_INVALID_SAVETYPE;					
				}
				break;				
			}
			else if( pIntern->Read.FileRead_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Read.Step.No = STEP_FILE_OPEN;
				/* Fehler zurückgeben */
				inst->status = pIntern->Read.FileRead_0.status;	
			}
			break;	
					
				
		/* vorhandenes File auslesen */
		case STEP_FILE_READ_SINGLE_VAR:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Read.Step.Text, (UDINT)"STEP_FILE_READ_SINGLE_VAR");
				
		
			Spalte = VAR_NAME;
			RowStartIdx = pIntern->Read.StartIndex;
			/* Buffer durchparsen */
			for(i=pIntern->Read.StartIndex; i< pIntern->Read.FileOpen_0.filelen; i++)
			{
				
				switch( Spalte )
				{
					case VAR_NAME:	
						/* Trennzeichen suchen */
						if( pIntern->Read.FileBuffer[i] == ';')
						{
							/* Trennzeichen gefunden */
							brsmemset( (UDINT)&VarName, 0, sizeof(VarName));
							/* Name umkopieren */
							brsmemcpy( (UDINT)&VarName, (UDINT)&pIntern->Read.FileBuffer[ RowStartIdx], i - RowStartIdx);
							
							Status = PV_ninfo( (char*)&VarName, &Datatyp, &Datalen, &Dimension);
							/* kein Fehler */
							if( Status == 0 )
							{
								DatatypStartIdx = i+1;
								Spalte = DATATYP;
							}
							else
							{
								/* Schrittkette zurücksetzen */
								pIntern->Read.Step.No = STEP_FILE_OPEN;
								/* Fehler zurückgeben */
								inst->status = Status;	
								return;
							}						
						}
						/* Zeilenumbruch gefunden */	
						else if(pIntern->Read.FileBuffer[i] == '\n')
						{
							/* Schrittkette zurücksetzen */
							pIntern->Read.Step.No = STEP_FILE_OPEN;
							/* Fehler zurückgeben */
							inst->status = errGPI_RETAIN_FORMAT_ERROR;	
							return;
						}
						break;

					case DATATYP:	
						/* Trennzeichen suchen */
						if( pIntern->Read.FileBuffer[i] == ';')
						{
							/* Trennzeichen gefunden */
							brsmemset( (UDINT)&szDatatyp, 0, sizeof(szDatatyp));
							/* Datentyp umkopieren */
							brsmemcpy( (UDINT)&szDatatyp, (UDINT)&pIntern->Read.FileBuffer[ DatatypStartIdx], i - DatatypStartIdx);
						
							/* Passenden Datentyp suchen */
							if( (brsstrcmp( (UDINT)&szDatatyp, (UDINT)"BOOL") == 0) ||
								(brsstrcmp( (UDINT)&szDatatyp, (UDINT)"UDINT") == 0 ) )
							{
								ValueStartIdx = i+1;
								Spalte = VALUE;									
							}
							else
							{
								/* Schrittkette zurücksetzen */
								pIntern->Read.Step.No = STEP_FILE_OPEN;
								/* Fehler zurückgeben */
								inst->status = errGPI_RETAIN_DATATYP_DIFF;	
								return;								
							}		
						}
						/* Zeilenumbruch gefunden */	
						else if(pIntern->Read.FileBuffer[i] == '\n')
						{
							/* Schrittkette zurücksetzen */
							pIntern->Read.Step.No = STEP_FILE_OPEN;
							/* Fehler zurückgeben */
							inst->status = errGPI_RETAIN_FORMAT_ERROR;	
							return;
						}
						break;
						
					case VALUE:	
						/* Trennzeichen suchen */
						if( pIntern->Read.FileBuffer[i] == ';')
						{
							/* Trennzeichen gefunden */
							brsmemset( (UDINT)&szValue, 0, sizeof(szValue));
							/* Datentyp umkopieren */
							brsmemcpy( (UDINT)&szValue, (UDINT)&pIntern->Read.FileBuffer[ ValueStartIdx], i - ValueStartIdx);

							/* Adresse der Variable ermitteln */
							Status = PV_xgetadr( (char*)&VarName, &PvAdr, &Datalen);
							
							/* kein Fehler */
							if( Status == 0 )
							{							
								switch( Datatyp )
								{
									/* BOOL */
									case 1:
										/* Pointer auf Variable legen */
										pBool = (BOOL*)PvAdr;
										/* Variable beschreiben */
										*pBool = brsatoi( (UDINT)&szValue);
										/* Zeilenende suchen */
										Spalte = ROW_END;											
										break;
										
									/* UDINT */
									case 7:
										/* Pointer auf Variable legen */
										pUdint = (UDINT*)PvAdr;
										/* Variable beschreiben */
										*pUdint = brsatoi( (UDINT)&szValue);
										/* Zeilenende suchen */
										Spalte = ROW_END;											
										break;	
																								
									default:
										/* Schrittkette zurücksetzen */
										pIntern->Read.Step.No = STEP_FILE_OPEN;
										/* Fehler zurückgeben */
										inst->status = errGPI_RETAIN_DATATYP_NOT_IMPL;	
										return;										
								}
							}
							else
							{																					
								/* Schrittkette zurücksetzen */
								pIntern->Read.Step.No = STEP_FILE_OPEN;
								/* Fehler zurückgeben */
								inst->status = Status;	
								return;
							}
						}
						/* Zeilenumbruch gefunden */	
						else if(pIntern->Read.FileBuffer[i] == '\n')
						{
							/* Schrittkette zurücksetzen */
							pIntern->Read.Step.No = STEP_FILE_OPEN;
							/* Fehler zurückgeben */
							inst->status = errGPI_RETAIN_FORMAT_ERROR;	
							return;
						}
						break;							
						
					case ROW_END:	
						/* Trennzeichen suchen */

						if( (pIntern->Read.FileBuffer[i] == 0) || (pIntern->Read.FileBuffer[i+1] == 0) )
						{
							/* File ist zu ende*/
							/* nächster Schritt */
							pIntern->Read.Step.No = STEP_FILE_CLOSE;
						}
						else if( pIntern->Read.FileBuffer[i] == '\n')
						{
							/* Ende der Zeile ist erreicht, in nächster Zeile weitermachen */
							RowStartIdx = i+1;
							Spalte = VAR_NAME;									
						}
	
						break;							
				}
			}
			break;

	/* vorhandenes File auslesen */
		case STEP_FILE_READ_MEMORY:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Read.Step.Text, (UDINT)"STEP_FILE_READ_MEMORY");
				
		
			Spalte = VAR_NAME;
			RowStartIdx = pIntern->Read.StartIndex;
			/* Buffer durchparsen */
			for(i=pIntern->Read.StartIndex; i< pIntern->Read.FileOpen_0.filelen; i++)
			{
				
				switch( Spalte )
				{
					case VAR_NAME:	
						/* Trennzeichen suchen */
						if( pIntern->Read.FileBuffer[i] == ';')
						{
							/* Trennzeichen gefunden */
							brsmemset( (UDINT)&VarName, 0, sizeof(VarName));
							/* Name umkopieren */
							brsmemcpy( (UDINT)&VarName, (UDINT)&pIntern->Read.FileBuffer[ RowStartIdx], i - RowStartIdx);
							
							Status = PV_ninfo( (char*)&VarName, &Datatyp, &Datalen, &Dimension);
							/* kein Fehler */
							if( Status == 0 )
							{
							
							
							
								/* Anfangstag des Datenbereichs kontrollieren */
								if( brsmemcmp((UDINT)&pIntern->Read.FileBuffer[ i+5 ], (UDINT)";DATA_START", 11) == 0 )
								{
									/* Datenlänge auslesen */
									pDataLen = (UDINT*)&pIntern->Read.FileBuffer[ i+1 ];
									
									/* Datenlänge passt zusammen */
									if( *pDataLen == Datalen )
									{
										i += 16;
										/* Startindex */
										DataStartIdx = i;
										
										if( brsmemcmp((UDINT)&pIntern->Read.FileBuffer[ DataStartIdx + *pDataLen ], (UDINT)"DATA_END", 8) == 0 )
										{
											/* Adresse der Variable ermitteln */
											Status = PV_xgetadr( (char*)&VarName, &PvAdr, &Datalen);
											
											/* kein Fehler */
											if( Status == 0 )
											{							
												brsmemcpy( (UDINT)PvAdr, (UDINT)&pIntern->Read.FileBuffer[ DataStartIdx], Datalen);
								
												i+= Datalen;
												i+= 8;
												/* Zeilenende suchen */
												Spalte = ROW_END;
											}
											else
											{
												/* Schrittkette zurücksetzen */
												pIntern->Read.Step.No = STEP_FILE_OPEN;
												/* Fehler zurückgeben */
												inst->status = Status;	
												return;
											}
										}
										else
										{
											/* Schrittkette zurücksetzen */
											pIntern->Read.Step.No = STEP_FILE_OPEN;
											/* Fehler zurückgeben */
											inst->status = errGPI_RETAIN_FORMAT_ERROR;	
											return;
										}																				
									}
									else
									{
										/* Schrittkette zurücksetzen */
										pIntern->Read.Step.No = STEP_FILE_OPEN;
										/* Fehler zurückgeben */
										inst->status = errGPI_RETAIN_DATALEN_ERROR;	
										return;
									}
								}
								else
								{
									/* Schrittkette zurücksetzen */
									pIntern->Read.Step.No = STEP_FILE_OPEN;
									/* Fehler zurückgeben */
									inst->status = errGPI_RETAIN_FORMAT_ERROR;	
									return;
								}								
							}
							else
							{
								/* Schrittkette zurücksetzen */
								pIntern->Read.Step.No = STEP_FILE_OPEN;
								/* Fehler zurückgeben */
								inst->status = Status;	
								return;
							}						
						}
						/* Zeilenumbruch gefunden */	
						else if(pIntern->Read.FileBuffer[i] == '\n')
						{
							/* Schrittkette zurücksetzen */
							pIntern->Read.Step.No = STEP_FILE_OPEN;
							/* Fehler zurückgeben */
							inst->status = errGPI_RETAIN_FORMAT_ERROR;	
							return;
						}
						break;							
						
					case ROW_END:	
						/* Trennzeichen suchen */
						if( (pIntern->Read.FileBuffer[i] == 0) || (pIntern->Read.FileBuffer[i+1] == 0) )
						{
							/* File ist zu ende*/
							/* nächster Schritt */
							pIntern->Read.Step.No = STEP_FILE_CLOSE;
						}
						else if( pIntern->Read.FileBuffer[i] == '\n')
						{
							/* Ende der Zeile ist erreicht, in nächster Zeile weitermachen */
							RowStartIdx = i+1;
							Spalte = VAR_NAME;									
						}
	
						break;							
				}
			}
			break;


		/* File schliesen */
		case STEP_FILE_CLOSE:
			/* Schritttext umkopierten */
			brsstrcpy( (UDINT)&pIntern->Read.Step.Text, (UDINT)"STEP_FILE_CLOSE");	
			
			pIntern->Read.FileClose_0.enable = 1;
			pIntern->Read.FileClose_0.ident = pIntern->Read.FileOpen_0.ident;
			FileClose(&pIntern->Read.FileClose_0);
						
			if( pIntern->Read.FileClose_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->Read.Step.No = STEP_FILE_OPEN;
				/* Fehler zurückgeben */
				inst->status = pIntern->Read.FileClose_0.status;	
			}
			break;			
				
	
	}
}
