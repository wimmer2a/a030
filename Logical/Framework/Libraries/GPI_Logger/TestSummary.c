/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestSummary.c
 * Author: user
 * Created: March 9, 2011
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_Logger.h"
#include "Log_intern.h"
#include <fileio.h>
#include <sys_lib.h>
#include <AsTime.h>

/********************************************************************
 * Funktion: TestSummaryInit()
 * Beschreibung:
 * 	
 ********************************************************************/
UINT TestSumInit(UDINT pFileName, UDINT	pDevice, UDINT Option, UDINT AdrInfoStruct, UDINT pIdent)
{
#ifdef _SG4

	UINT				Status = ERR_LOG_NO_ERROR;
	BOOL				InitOk = 0;
	UDINT				*pUdint;
	UDINT				MemAdr;
	FileCreate_typ		SummaryFileCreate;
	FileWrite_typ		SummaryFileWrite;	
	FileClose_typ		SummaryFileClose;	
	USINT				FileHeaderString[500];
	USINT				Mark[2];
	INFO_STRUCT_typ 	*pInfoStruct;
	STRING				TmpDateTime[20];
	DTGetTime_typ		DTGetTime_1;
	USINT				TmpString[10];
	DTStructure 		DTStruct;
	USINT				ErrorStr[40];
	USINT				ErrorNo[10];
	SUMMARY_HEADER_typ	*pHeader;

	
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( pIdent == 0 )
	{
		ERRxwarning( ERR_LOG_NULL_PTR, 0, (char*)"TestSummaryInit(): pIdent = 0 ");
		return ERR_LOG_NULL_PTR;	
	}
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( AdrInfoStruct == 0 ) 
	{
		ERRxwarning( ERR_LOG_NULL_PTR, 0, (char*)"TestSummaryInit(): AdrInfoStruct = 0 ");
		return ERR_LOG_NULL_PTR;	
	}
	if( Option == LOG_OPTION_FILE_CREATE  )
	{
		/* Struktur löschen, weil nur C-intern */
		brsmemset( (UDINT)&SummaryFileCreate, 0, sizeof(SummaryFileCreate) );
		/* File erzeugen */
		SummaryFileCreate.enable = 1;
		SummaryFileCreate.pFile = pFileName;
		SummaryFileCreate.pDevice = pDevice;
		
		/* Fub solange aufrufen, bis er fertig oder Fehler hat */
		{
			FileCreate( &SummaryFileCreate );	
		}		
		while( SummaryFileCreate.status == 65535 );	
		
		/* Status kontrollieren */
		if( SummaryFileCreate.status == 0 )
		{				
			/* Infostruktur holen */
			pInfoStruct = (INFO_STRUCT_typ*)AdrInfoStruct;
		
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */	
			
			brsmemset( (UDINT)FileHeaderString, 0, sizeof(FileHeaderString) );
	
			/* Fileheader zusammenbauen */
			brsstrcpy( (UDINT)&FileHeaderString, (UDINT)"<?xml version=");
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"1.0" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );				
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)" encoding=" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"ISO-8859-1" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
			/* xsl-File */
			if(pInfoStruct->XSL_FileName != 0)
			{
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"?>\n<?xml-stylesheet type=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"text/xsl" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)" href=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&pInfoStruct->XSL_FileName );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
			}
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"?>\n<Testscript Name=" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"Logbook" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
			/* Testinformationen */
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)">\n<TestInfo>'\n" );
			/* Datum und Uhrzeit */
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<DateTime>" );
			brsmemset( (UDINT)&TmpDateTime, 0, sizeof(TmpDateTime) );
			brsmemset( (UDINT)&DTGetTime_1, 0, sizeof(DTGetTime_1) );
			/* Zeit ermitteln */
			DTGetTime_1.enable = 1;
			DTGetTime(&DTGetTime_1);
			/* umwandeln in Kalender-Struktur */
			DT_TO_DTStructure( DTGetTime_1.DT1, (UDINT)&DTStruct); 
			/* Tag */
			brsitoa( DTStruct.day, (UDINT)&TmpString[0]);
			brsstrcpy( (UDINT)&TmpDateTime[0], (UDINT)&TmpString[0] );
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)".");
			/* Monat */
			brsitoa( DTStruct.month, (UDINT)&TmpString[0]);
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)&TmpString[0] );
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)".");				
			/* Jahr */
			brsitoa( DTStruct.year, (UDINT)&TmpString[0]);
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)&TmpString[0] );
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)" ");	
			/* Stunden */
			brsitoa( DTStruct.hour, (UDINT)&TmpString[0]);
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)&TmpString[0] );
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)":");	
			/* Minuten */			
			brsitoa( DTStruct.minute, (UDINT)&TmpString[0]);
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)&TmpString[0] );
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)":");
			/* Sekunden */
			brsitoa( DTStruct.second, (UDINT)&TmpString[0]);
			brsstrcat( (UDINT)&TmpDateTime[0], (UDINT)&TmpString[0] );					
	
			
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&TmpDateTime );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</DateTime>'\n" );
			/* Name des Targets */
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Target>" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&pInfoStruct->CPU_Type );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Target>'\n" );
			/* AR-Version */
			brsstrcat( (UDINT)&FileHeaderString,(UDINT) "'<ARVersion>" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&pInfoStruct->Version );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</ARVersion>'\n" );
			/* Name des Testers */
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Tester>" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&pInfoStruct->Tester );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Tester>'\n" );
			/* Beschreibung */
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Description>" );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)&pInfoStruct->Description );
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Description>'\n" );				
			/* Ende Testinformation */
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'</TestInfo>\n" );		
			
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<Steps>\n" );				
			brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<Step>\n" );				
		
			/* Struktur loeschen, weil nur C-intern */
			brsmemset( (UDINT)&SummaryFileWrite, 0, sizeof(SummaryFileWrite) );				
		
			/* FileHeader ins File eintragen */
			SummaryFileWrite.enable = 1;
			SummaryFileWrite.ident = SummaryFileCreate.ident;
			SummaryFileWrite.offset = 0;
			SummaryFileWrite.pSrc = (UDINT)&FileHeaderString;
			SummaryFileWrite.len = brsstrlen( (UDINT)&FileHeaderString );
			/* Fub solange aufrufen, bis er fertig oder Fehler hat */
			{
				FileWrite( &SummaryFileWrite );	
			}		
			while( SummaryFileWrite.status == 65535 );					
			
			/* Status kontrollieren */
			if( SummaryFileWrite.status == 0 )
			{
				InitOk = 1;
			}
			else
			{
				Status = SummaryFileWrite.status;
			}
		}
		else
		{
			Status = SummaryFileCreate.status;	
		}			
	}
	else if( Option == LOG_OPTION_FILE_OPEN  )
	{
		/* vorerst nichts zu machen */
		InitOk = 1;
	}
	
	if( InitOk == 1 )
	{
		/* Bufferspeicher allokieren */
		Status = TMP_alloc( sizeof(SUMMARY_HEADER_typ), (void**)&MemAdr);

		/* Status kontrollieren */
		if( Status == ERR_LOG_NO_ERROR )
		{
			/* reservierten Speicher loeschen */
			brsmemset( (UDINT)MemAdr, 0, sizeof(SUMMARY_HEADER_typ) );								
			/* Ident zurueckgeben */ 
			pUdint = (UDINT*)pIdent;
			*pUdint	= MemAdr;
			/* Flag fuer Result setzen */
			pHeader = (SUMMARY_HEADER_typ*)MemAdr;
			pHeader->TestCaseResult = 255;
		}
		
		/* File wieder schliessen */
		if( Option == LOG_OPTION_FILE_CREATE  )
		{
			brsmemset( (UDINT)&SummaryFileClose, 0, sizeof(FileClose_typ) );
			/* File wieder schliessen */
			SummaryFileClose.enable = 1;
			SummaryFileClose.ident = SummaryFileCreate.ident;
		
			/* Fub solange aufrufen, bis er fertig oder Fehler hat */
			{
				FileClose(&SummaryFileClose);	
			}		
			while( SummaryFileClose.status == 65535 );						
		
			/* wenn Fehler -> an Status uebergeben */
			if( SummaryFileClose.status != 0 )
			{
				Status = SummaryFileClose.status;	
			}
		}
		else if( Option == LOG_OPTION_FILE_OPEN  )
		{
				Status = ERR_LOG_NO_ERROR;	
		}				
	}
	
	if( Status != 0 )
	{
		/* Fehlertext zusammenstellen */
		brsstrcpy( (UDINT)&ErrorStr, (UDINT)"TestSummaryInit(): error ( ");
		brsitoa(Status, (UDINT)&ErrorNo);
		brsstrcat( (UDINT)&ErrorStr, (UDINT)&ErrorNo);
		brsstrcat( (UDINT)&ErrorStr, (UDINT)" ) ");
		/* Fehler ins AS-Logbuch eintragen */
		ERRxwarning( Status, 0, (char*)&ErrorStr);
	}
	return Status;
	
	#else

	UINT				Status = ERR_LOG_NO_ERROR;
	return Status;
	
	#endif	
}


/********************************************************************
 * Funktion: TestSummaryCyclic()
 * Beschreibung:
 *
 ********************************************************************/
UINT TestSumCyclic( UDINT pFileName, UDINT	pDevice, UDINT Ident)
{
#ifdef _SG4

	UINT				Status = ERR_LOG_NO_ERROR;
	SUMMARY_HEADER_typ	*pHeader;
	USINT				Mark[2];


	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( pFileName == 0 )
	{
		ERRxwarning( ERR_LOG_NULL_PTR, 0, (char*)"TestSummaryCyclic(): pFileName = 0 ");
		return ERR_LOG_NULL_PTR;	
	}
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( pDevice == 0 )
	{
		ERRxwarning( ERR_LOG_NULL_PTR, 0, (char*)"TestSummaryCyclic(): pDevice = 0 ");
		return ERR_LOG_NULL_PTR;	
	}
		
	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		ERRxwarning( ERR_LOG_NULL_PTR, 0, (char*)" TestSummaryCyclic(): Ident = 0 ");
		return ERR_LOG_NULL_PTR;
	}	
	
	/* Header holen */
	pHeader = (SUMMARY_HEADER_typ*)Ident;

	/* ist das File bereits geoeffnet? */
	if( pHeader->FileOpen_0.ident == 0 )
	{
		/* File zuerst oeffnen */	
		pHeader->Step = OPEN_FILE;

	}
	
	/* Schrittkette Fileschreiben */
	switch( pHeader->Step )
	{
		/* Warteschritt */
		case WAIT:
			/* Kontrolle, ein neuer Eintrag vorhanden ist */
			if( pHeader->TestCaseName[0] != 0 )
			{
				/* Eintrag erstellen */	
				pHeader->Step = CREATE_FILE_ENTRY_NAME;
			}
		
			/* Kontrolle, ein neuer Eintrag vorhanden ist */
			if( pHeader->TestCaseResult == 254)
			{
				/* Eintrag erstellen */	
				pHeader->Step = CREATE_FILE_ENTRY_FINISH;
			}
			else if( pHeader->TestCaseResult != 255)
			{
				/* Eintrag erstellen */	
				pHeader->Step = CREATE_FILE_ENTRY_RESULT;
			}
			break;

		/* File oeffnen */
		case OPEN_FILE:
			
			pHeader->FileOpen_0.enable = 1;
			pHeader->FileOpen_0.pDevice = pDevice;
			pHeader->FileOpen_0.pFile = pFileName;
			pHeader->FileOpen_0.mode = fiREAD_WRITE;
			FileOpen(&pHeader->FileOpen_0);
			
			/* kein Fehler aufgetreten */
			if( pHeader->FileOpen_0.status == 0 )
			{
				/* Ident und Offset fuer FileWrite merken */
				pHeader->FileWrite_0.ident = pHeader->FileOpen_0.ident;
				pHeader->FileOffset = pHeader->FileOpen_0.filelen;
				pHeader->Step = WAIT;
			}
			/* Fehler beim oeffnen -> Loggereintrag erstellen*/
			else if( pHeader->FileOpen_0.status != 65535 )
			{
				ERRxwarning( ERR_LOG_FILE_OPEN, pHeader->FileOpen_0.status, (char*)"TestSummaryCyclic(): FileOpen() error ");	
			}
			break;

		/* den File Eintrag generieren */	
		case CREATE_FILE_ENTRY_FINISH:
			
			/* wurde das File geschlossen */
			if( pHeader->Close == 1 )
			{
				ERRxwarning( ERR_LOG_FILE_CLOSED, 0, (char*)"TestSummaryCyclic(): file already closed");	
				Status =  ERR_LOG_FILE_CLOSED;
				break;
			}
			
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */
			
			brsstrcpy( (UDINT)pHeader->TmpBuffer, (UDINT)"</Step");
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)">\n");	
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)"</Steps");
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)">\n");	
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)"</Testscript");
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)">\n");	
			/* auf Schreibbuffer umkopieren */
			brsstrcpy( (UDINT)pHeader->WriteBuffer, (UDINT)pHeader->TmpBuffer);
			/* Name loeschen */
			brsmemset( (UDINT)&pHeader->TestCaseName[0], 0, sizeof(pHeader->TestCaseName) );
			/* Testergebnisflag zuruecksetzen */
			pHeader->TestCaseResult = 255;		
			/* zurueck und warten auf Resultat */		
			pHeader->Step = FILE_WRITE;
			
			break;
			
		/* den File Eintrag generieren */	
		case CREATE_FILE_ENTRY_NAME:
			
			/* wurde das File geschlossen */
			if( pHeader->Close == 1 )
			{
				ERRxwarning( ERR_LOG_FILE_CLOSED, 0, (char*)"TestSummaryCyclic(): file already closed");	
				Status =  ERR_LOG_FILE_CLOSED;
				break;
			}
			
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */
			
			brsstrcpy( (UDINT)pHeader->TmpBuffer, (UDINT)"<LogEintrag Name=");
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)&Mark);
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)pHeader->TestCaseName );
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)&Mark);			 
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)" Result=");
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)&Mark);			
			/* Name loeschen */
			brsmemset( (UDINT)&pHeader->TestCaseName[0], 0, sizeof(pHeader->TestCaseName) );
			/* zurueck und warten auf Resultat */		
			pHeader->Step = WAIT;
			
			break;

		/* den File Eintrag generieren */	
		case CREATE_FILE_ENTRY_RESULT:
			
			/* wurde das File geschlossen */
			if( pHeader->Close == 1 )
			{
				ERRxwarning( ERR_LOG_FILE_CLOSED, 0, (char*)"TestSummaryCyclic(): file already closed");	
				Status =  ERR_LOG_FILE_CLOSED;
				break;
			}
			
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */
			
			if( pHeader->TestCaseResult == 1)
				brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)"PASS");
			else
				brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)"FAIL");
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)&Mark);
			brsstrcat( (UDINT)pHeader->TmpBuffer, (UDINT)"/>\n");	
			
			/* auf Schreibbuffer umkopieren */
			brsstrcpy( (UDINT)pHeader->WriteBuffer, (UDINT)pHeader->TmpBuffer);

			/* Testergebnisflag zurï¿½cksetzen */
			pHeader->TestCaseResult = 255;		
			/* naechster Schritt */				
			pHeader->Step = FILE_WRITE;
			/* keine break, damit gleich mit dem Schreiben begonnen werden kann */
		
		case FILE_WRITE:
			
			/* Daten ins File schreiben */
			pHeader->FileWrite_0.enable = 1;
			pHeader->FileWrite_0.ident = pHeader->FileOpen_0.ident;
			pHeader->FileWrite_0.offset = pHeader->FileOffset;
			pHeader->FileWrite_0.pSrc = (UDINT)pHeader->WriteBuffer;
			pHeader->FileWrite_0.len = brsstrlen( (UDINT)pHeader->WriteBuffer );
			FileWrite( &pHeader->FileWrite_0 );
			
			/* Status auswerten */
			if( pHeader->FileWrite_0.status == 0)
			{		
				pHeader->FileOffset += pHeader->FileWrite_0.len;
				/* naechster Schritt */
				pHeader->Step = WAIT;	
			}
			else if( pHeader->FileWrite_0.status != 65535 )
			{
				ERRxwarning( pHeader->FileWrite_0.status , 0, (char*)" TestSummaryCyclic():FileWrite ");
			}
			break;	
	}
	return Status;
	
#else

	UINT				Status = ERR_LOG_NO_ERROR;
	return Status;
	
#endif	
}
/********************************************************************
 * Funktion: TestSummaryClose()
 * Beschreibung:
 *
 ********************************************************************/
UINT TestSumClose( UDINT Ident )
{
#ifdef _SG4

	SUMMARY_HEADER_typ		*pHeader;

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_NULL_PTR;
	}	
	
	/* Header holen */
	pHeader = (SUMMARY_HEADER_typ*)Ident;

	/* File schliessen */
	pHeader->FileClose_0.enable = 1;
	pHeader->FileClose_0.ident = pHeader->FileOpen_0.ident;
	FileClose(&pHeader->FileClose_0);
	
	return pHeader->FileClose_0.status;
	
#else
	UINT				Status = ERR_LOG_NO_ERROR;
	return Status;
#endif		

}
