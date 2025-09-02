/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestLogOpenFile.c
 * Author: user
 * Created: March 07, 2012
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_Logger.h"
#include "Log_intern.h"
#include <fileio.h>
#include <sys_lib.h>
#include <AsTime.h>

enum{
	STEP_INIT_FUNCTION = 0,
	STEP_OPEN_FILE,
	STEP_READ_CLOSEMARK,
	STEP_CREATE_NEW_FILEHEADER,
	STEP_WRITE_FILEHEADER,
};

/********************************************************************
 * Funktion: TestLogOpenFile()
 * Beschreibung:
 * 	
 ********************************************************************/
UINT TestLogOpenFile(UDINT pFileName, UDINT pDevice, UDINT Option, UDINT Ident)
{

			UINT				Status = ERR_LOG_BUSY;
			LOG_HEADER_typ		*pHeader;
	static 	USINT				CloseMark[CLOSE_MARK_LEN];
	
	static	USINT				FileHeaderString[500];
			USINT				Mark[2];
			STRING				TmpDateTime[20];
			
			DTGetTime_typ		DTGetTime_1;
			USINT				TmpString[5];
			DTStructure 		DTStruct;
	
		

	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( (pFileName == 0) || (pDevice == 0) )
	{
		return ERR_LOG_NULL_PTR;	
	}

	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( Ident == 0 )
	{
		return ERR_LOG_IDENT_ZERO;	
	}
	else
	{
		/* Ident zuweisen */
		pHeader = (LOG_HEADER_typ*)Ident;


		/****************************************************************************/
		/* Schrittkette																*/
		/****************************************************************************/
		switch(pHeader->OpenFile.Step.No)
		{
			/************************************************************************/
			/* neues Log-File erstellen												*/
			/************************************************************************/
			case STEP_INIT_FUNCTION:
				brsstrcpy( (UDINT)&pHeader->OpenFile.Step.Text, (UDINT)"STEP_INIT_FUNCTION");
				
				/* ist bereits das File geöffnet */
				if( pHeader->FileIdent != 0 )
				{
					Status = ERR_LOG_FILE_ALREADY_OPEN;
				}
				else
				{
					/* zur Sicherheit FUB-Speicher loeschen, damit sicher kein Datenmuell vorhanden ist */
					brsmemset( (UDINT)&pHeader->OpenFile.LogFileOpen, 0, sizeof(pHeader->OpenFile.LogFileOpen) );
					brsmemset( (UDINT)&pHeader->OpenFile.LogFileRead, 0, sizeof(pHeader->OpenFile.LogFileRead) );
					brsmemset( (UDINT)&pHeader->OpenFile.LogFileWrite, 0, sizeof(pHeader->OpenFile.LogFileWrite) );
					
					/* Monitorinhalt loeschen */
					brsmemset( (UDINT)&pHeader->Monitor, 0, sizeof(pHeader->Monitor) );
				
					/* naechster Schritt */
					pHeader->OpenFile.Step.No = STEP_OPEN_FILE;
				}
				break;
	
			/************************************************************************/
			/* Log-File oeffnen														*/
			/************************************************************************/
			case STEP_OPEN_FILE:
				brsstrcpy( (UDINT)&pHeader->OpenFile.Step.Text, (UDINT)"STEP_OPEN_FILE");
	
				/* File erzeugen */
				pHeader->OpenFile.LogFileOpen.enable = 1;
				pHeader->OpenFile.LogFileOpen.pFile = pFileName;
				pHeader->OpenFile.LogFileOpen.pDevice = pDevice;
				pHeader->OpenFile.LogFileOpen.mode = fiREAD_WRITE;
				FileOpen( &pHeader->OpenFile.LogFileOpen );	
				
				/* File wurde erzeugt */
				if( pHeader->OpenFile.LogFileOpen.status == 0 )
				{					
					/* FileIdent merken */
					pHeader->FileIdent = pHeader->OpenFile.LogFileOpen.ident;

					/* es sind keine Daten vorhanden -> neuen Fileheader erstellen */
					if( pHeader->OpenFile.LogFileOpen.filelen == 0 )
					{
						/* naechster Schritt */
						pHeader->OpenFile.Step.No = STEP_CREATE_NEW_FILEHEADER;
					}
					else
					{						
						/* naechster Schritt */
						pHeader->OpenFile.Step.No = STEP_READ_CLOSEMARK;
					}
				}
				/* es ist ein anderer Fehler aufgetreten */
				else if( pHeader->OpenFile.LogFileOpen.status != ERR_FUB_BUSY)
				{
					/* naechster Schritt */
					pHeader->OpenFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->OpenFile.LogFileOpen.status;
				}
				break;

			/************************************************************************/
			/* falls vorhanden, CloseMark auslesen									*/
			/************************************************************************/
			case STEP_READ_CLOSEMARK:
				brsstrcpy( (UDINT)&pHeader->OpenFile.Step.Text, (UDINT)"STEP_READ_CLOSEMARK");

				pHeader->OpenFile.LogFileRead.enable = 1;
				pHeader->OpenFile.LogFileRead.ident = pHeader->OpenFile.LogFileOpen.ident;
				pHeader->OpenFile.LogFileRead.offset = pHeader->OpenFile.LogFileOpen.filelen - sizeof(CloseMark);
				pHeader->OpenFile.LogFileRead.pDest = (UDINT)&CloseMark;
				pHeader->OpenFile.LogFileRead.len = CLOSE_MARK_LEN;
				FileRead(&pHeader->OpenFile.LogFileRead);

				/* File wurde erzeugt */
				if( pHeader->OpenFile.LogFileRead.status == 0 )
				{
					/* ist die Pass-Close-Marke vorhanden */
					if( brsmemcmp( (UDINT)CLOSE_MARK_PASS, (UDINT)CloseMark, CLOSE_MARK_LEN) == 0 )
					{
						pHeader->Write.TestFailed = 0;
						/* Offset merken */
						pHeader->FileOffset = pHeader->OpenFile.LogFileRead.offset;
						/* Status zurueckliefern */
						Status = pHeader->OpenFile.LogFileRead.status;
					}
					/* ist die Failed-Close-Marke vorhanden */
					else if( brsmemcmp( (UDINT)CLOSE_MARK_FAIL, (UDINT)CloseMark, CLOSE_MARK_LEN) == 0 )
					{
						pHeader->Write.TestFailed = 1;
						/* Offset merken */
						pHeader->FileOffset = pHeader->OpenFile.LogFileRead.offset;
						/* Status zurueckliefern */
						Status = pHeader->OpenFile.LogFileRead.status;
					}
					else
					{
						/* Offset merken */
						pHeader->FileOffset = pHeader->OpenFile.LogFileOpen.filelen;
						/* Status zurueckliefern */
						Status = ERR_LOG_CLOSE_MARK_NOT_FOUND;
					}				
	
					/* naechster Schritt */
					pHeader->OpenFile.Step.No = STEP_INIT_FUNCTION;
				}
				/* es ist ein Fehler aufgetreten */
				else if( pHeader->OpenFile.LogFileRead.status != ERR_FUB_BUSY)
				{
					/* naechster Schritt */
					pHeader->OpenFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->OpenFile.LogFileRead.status;
				}
				break;

			/************************************************************************/
			/* Fileheader zusammenbauen												*/
			/************************************************************************/
			case STEP_CREATE_NEW_FILEHEADER:
				brsstrcpy( (UDINT)&pHeader->OpenFile.Step.Text, (UDINT)"STEP_CREATE_NEW_FILEHEADER");
						
				Mark[0] = 34;	/* Asciizeichen ["] */
				Mark[1] = 0;	/* Nullterminierung */	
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
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"?>\n<?xml-stylesheet type=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"text/xsl" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)" href=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->XSL_FileName );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );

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
				/* AsVersion */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<ASVersion>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->AS_Version );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</ASVersion>'\n" );
				/* Name des Targets */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Target>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->CPU_Type );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Target>'\n" );
				/* Windows Version */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<WindowsVersion>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->WindowsVersion );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</WindowsVersion>'\n" );
				/* Windows Sprache */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<WindowsLanguage>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->WindowsLanguage );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</WindowsLanguage>'\n" );
				/* AR-Version */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<ARVersion>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->Version );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</ARVersion>'\n" );
				/* Name des Testers */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Tester>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->Tester );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Tester>'\n" );
				/* Beschreibung */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Description>" );
//				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->Description );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Description>'\n" );				
				/* Ende Testinformation */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'</TestInfo>\n" );		
				
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<Steps>\n" );		

				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<Step Name=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"LogfileEmtpyError" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)" Time=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)" />\n" );
					

				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<LogEintrag String=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"XML-File empty -> new file header created" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)" Time=" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)" />\n" );
				
				
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<Result Value=");
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"FAIL");
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"/>\n" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Step>\n" );				
			
				pHeader->Write.TestFailed = 1;	
				
				/* naechster Schritt */
				pHeader->OpenFile.Step.No = STEP_WRITE_FILEHEADER;

					
				/* kein break, damit gleich mit dem Schreiben begonnen werden kann */
				// break;

			/************************************************************************/
			/* Fileheader ins File schreiben										*/
			/************************************************************************/
			case STEP_WRITE_FILEHEADER:
				brsstrcpy( (UDINT)&pHeader->OpenFile.Step.Text, (UDINT)"STEP_WRITE_FILEHEADER");

				/* FileHeader ins File eintragen */
				pHeader->OpenFile.LogFileWrite.enable = 1;
				pHeader->OpenFile.LogFileWrite.ident = 	pHeader->FileIdent;
				pHeader->OpenFile.LogFileWrite.offset = 0;
				pHeader->OpenFile.LogFileWrite.pSrc = (UDINT)&FileHeaderString;
				pHeader->OpenFile.LogFileWrite.len = brsstrlen( (UDINT)&FileHeaderString );
				FileWrite( &pHeader->OpenFile.LogFileWrite );	
				
				/* File wurde erzeugt */
				if( pHeader->OpenFile.LogFileWrite.status == 0 )
				{
					/* FileIdent und Offset merken */
					pHeader->FileOffset = pHeader->OpenFile.LogFileWrite.len;
					/* naechster Schritt */
					pHeader->OpenFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->OpenFile.LogFileWrite.status;
				}
				/* es ist ein Fehler aufgetreten */
				else if( pHeader->OpenFile.LogFileWrite.status != ERR_FUB_BUSY)
				{
					/* naechster Schritt */
					pHeader->OpenFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->OpenFile.LogFileWrite.status;
				}
				break;




		}

	}
	return Status;
	
}
