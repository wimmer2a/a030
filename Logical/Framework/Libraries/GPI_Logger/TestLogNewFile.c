/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestLogNewFile.c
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
	STEP_CREATE_FILE,
	STEP_CREATE_FILEHEADER,
	STEP_DELETE_FILE,
	STEP_WRITE_FILEHEADER,

};

/********************************************************************
 * Funktion: TestLogNewFile()
 * Beschreibung:
 * 	
 ********************************************************************/
UINT TestLogNewFile(UDINT pFileName, UDINT pDevice, UDINT pInfoStruct, UDINT Option, UDINT Ident)
{

static	USINT				FileHeaderString[500];

		UINT				Status = ERR_LOG_BUSY;
		LOG_HEADER_typ		*pHeader;
		USINT				Mark[2];
		INFO_STRUCT_typ 	*InfoStruct;
		STRING				TmpDateTime[20];
		DTGetTime_typ		DTGetTime_1;
		USINT				TmpString[5];
		DTStructure 		DTStruct;
	

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( (pFileName == 0) || (pDevice == 0) || (pInfoStruct == 0) )
	{
		return ERR_LOG_NULL_PTR;	
	}

	/* Eingabeparameter Üeberpruefung (Nullpointer)*/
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
		switch(pHeader->NewFile.Step.No)
		{
			/************************************************************************/
			/* neues Log-File erstellen												*/
			/************************************************************************/
			case STEP_INIT_FUNCTION:
				brsstrcpy( (UDINT)&pHeader->NewFile.Step.Text, (UDINT)"STEP_INIT_FUNCTION");
				
				/* zur Sicherheit FUB-Speicher loeschen, damit sicher kein Datenmuell vorhanden ist */
				brsmemset( (UDINT)&pHeader->NewFile.LogFileCreate, 0, sizeof(pHeader->NewFile.LogFileCreate) );
				brsmemset( (UDINT)&pHeader->NewFile.LogFileDelete, 0, sizeof(pHeader->NewFile.LogFileDelete) );
				brsmemset( (UDINT)&pHeader->NewFile.LogFileWrite, 0, sizeof(pHeader->NewFile.LogFileWrite) );
				
				/* Failed-Flags loeschen */
				pHeader->Write.TestCaseFailed = 0;
				pHeader->Write.TestFailed = 0;
				/* Counter loeschen */
				pHeader->BufferFullErrorCnt = 0;
				
				/* Monitorinhalt loeschen */
				brsmemset( (UDINT)&pHeader->Monitor, 0, sizeof(pHeader->Monitor) );
			
				/* naechster Schritt */
				pHeader->NewFile.Step.No = STEP_CREATE_FILE;
				
				break;
	
			/************************************************************************/
			/* neues Log-File erstellen												*/
			/************************************************************************/
			case STEP_CREATE_FILE:
				brsstrcpy( (UDINT)&pHeader->NewFile.Step.Text, (UDINT)"STEP_CREATE_FILE");
	
				/* File erzeugen */
				pHeader->NewFile.LogFileCreate.enable = 1;
				pHeader->NewFile.LogFileCreate.pFile = pFileName;
				pHeader->NewFile.LogFileCreate.pDevice = pDevice;
				FileCreate( &pHeader->NewFile.LogFileCreate );	
				
				/* File wurde erzeugt */
				if( pHeader->NewFile.LogFileCreate.status == 0 )
				{
					/* naechster Schritt */
					pHeader->NewFile.Step.No = STEP_CREATE_FILEHEADER;
				}
				/* File existiert bereits und es darf geloescht werden */
				else if( (pHeader->NewFile.LogFileCreate.status == fiERR_EXIST ) && ( Option == LOG_OPTION_OW_FILE) )
				{
					/* naechster Schritt */
					pHeader->NewFile.Step.No = STEP_DELETE_FILE;
				}
				/* es ist ein anderer Fehler aufgetreten */
				else if( pHeader->NewFile.LogFileCreate.status != ERR_FUB_BUSY)
				{
					/* naechster Schritt */
					pHeader->NewFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->NewFile.LogFileCreate.status;
				}
				break;

			/************************************************************************/
			/* bestehendes File loeschen											*/
			/************************************************************************/
			case STEP_DELETE_FILE:
				brsstrcpy( (UDINT)&pHeader->NewFile.Step.Text, (UDINT)"STEP_DELETE_FILE");

				pHeader->NewFile.LogFileDelete.enable = 1;
				pHeader->NewFile.LogFileDelete.pDevice = pDevice;
				pHeader->NewFile.LogFileDelete.pName = pFileName;
				FileDelete(&pHeader->NewFile.LogFileDelete);

				/* File wurde erzeugt */
				if( pHeader->NewFile.LogFileDelete.status == 0 )
				{
					/* naechster Schritt */
					pHeader->NewFile.Step.No = STEP_CREATE_FILE;
				}
				/* es ist ein Fehler aufgetreten */
				else if( pHeader->NewFile.LogFileDelete.status != ERR_FUB_BUSY)
				{
					/* naechster Schritt */
					pHeader->NewFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->NewFile.LogFileDelete.status;
				}
				break;

			/************************************************************************/
			/* Fileheader zusammenbauen												*/
			/************************************************************************/
			case STEP_CREATE_FILEHEADER:
				brsstrcpy( (UDINT)&pHeader->NewFile.Step.Text, (UDINT)"STEP_CREATE_FILEHEADER");
			
				/* Infostruktur holen */
				InfoStruct = (INFO_STRUCT_typ*)pInfoStruct;
			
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
				if(InfoStruct->XSL_FileName != 0)
				{
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)"?>\n<?xml-stylesheet type=" );
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)"text/xsl" );
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );	
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)" href=" );
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)&Mark );
					brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->XSL_FileName );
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
				/* AsVersion */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<ASVersion>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->AS_Version );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</ASVersion>'\n" );
				/* AsVersion */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<ASWorkingVersion>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->AS_WorkingVersion );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</ASWorkingVersion>'\n" );
				/* Name des Targets */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Target>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->CPU_Type );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Target>'\n" );
				/* Windows Version */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<WindowsVersion>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->WindowsVersion );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</WindowsVersion>'\n" );
				/* Windows Sprache */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<WindowsLanguage>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->WindowsLanguage );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</WindowsLanguage>'\n" );
				/* AR-Version */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<ARVersion>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->Version );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</ARVersion>'\n" );
				/* Name des Testers */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Tester>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->Tester );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Tester>'\n" );
				/* Beschreibung */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'<Description>" );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)&InfoStruct->Description );
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"</Description>'\n" );				
				/* Ende Testinformation */
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"'</TestInfo>\n" );		
				
				brsstrcat( (UDINT)&FileHeaderString, (UDINT)"<Steps>\n" );		

				/* naechster Schritt */
				pHeader->NewFile.Step.No = STEP_WRITE_FILEHEADER;

					
				/* kein break, damit gleich mit dem Schreiben begonnen werden kann */
				// break;

			/************************************************************************/
			/* Fileheader ins File schreiben										*/
			/************************************************************************/
			case STEP_WRITE_FILEHEADER:
				brsstrcpy( (UDINT)&pHeader->NewFile.Step.Text, (UDINT)"STEP_WRITE_FILEHEADER");

				/* FileHeader ins File eintragen */
				pHeader->NewFile.LogFileWrite.enable = 1;
				pHeader->NewFile.LogFileWrite.ident = pHeader->NewFile.LogFileCreate.ident;
				pHeader->NewFile.LogFileWrite.offset = 0;
				pHeader->NewFile.LogFileWrite.pSrc = (UDINT)&FileHeaderString;
				pHeader->NewFile.LogFileWrite.len = brsstrlen( (UDINT)&FileHeaderString );
				FileWrite( &pHeader->NewFile.LogFileWrite );	
				
				/* File wurde erzeugt */
				if( pHeader->NewFile.LogFileWrite.status == 0 )
				{
					/* FileIdent und Offset merken */
					pHeader->FileIdent = pHeader->NewFile.LogFileCreate.ident;
					pHeader->FileOffset = pHeader->NewFile.LogFileWrite.len;
					/* nï¿½chster Schritt */
					pHeader->NewFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->NewFile.LogFileWrite.status;
				}
				/* es ist ein Fehler aufgetreten */
				else if( pHeader->NewFile.LogFileWrite.status != ERR_FUB_BUSY)
				{
					/* naechster Schritt */
					pHeader->NewFile.Step.No = STEP_INIT_FUNCTION;
					/* Status zurueckliefern */
					Status = pHeader->NewFile.LogFileWrite.status;
				}
				break;

		}

	}
	return Status;
	
}
