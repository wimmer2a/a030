/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: hw_mod_list.c
 * Author: user
 * Created: November 05, 2007
 *******************************************************************/

#include <bur/plctypes.h>
#include <asio.h>
#include <asiodiag.h>
#include <fileio.h>
#include <asepl.h>
#include "log_intern.h"
#include "GPI_Logger.h"

/*
	%IW.IF6.ST1.ModuleID
	%IW.IF6.ST1.HardwareVariant
	%IW.IF6.ST1.FirmwareVersion
	%ID.IF6.ST1.SerialNumber	
*/

enum{
	STEP_CREATE_MODULE_INFO = 0,
	STEP_FILE_CREATE,
	STEP_FILE_DELETE,
	STEP_CREATE_FILEHEADER,
	STEP_MODULE_PATH,
	STEP_PLUGGED_MODULE_NO,
	STEP_CONFIG_MODULE_NO,
	STEP_MODULE_PLUGGED_BUS,
	STEP_MODULE_HW_MODULE_NAME,
	STEP_MODULE_CONFIG_BUS,
	STEP_MODULE_SERIAL_NO,
	STEP_MODULE_ID,
	STEP_MODULE_FIRMWARE_VERSION,
	STEP_MODULE_HW_VARIANT,
	STEP_MODULE_SERIAL_NO_OVER_PL,
	STEP_MODULE_ID_OVER_PL,
	STEP_CREATE_ENTRY,
	STEP_WRITE_ENTRY,
	STEP_WRITE_ENTRY_LAST,	
	STEP_FILE_CLOSE,
	STEP_DISPOSE_MODULE_INFO,
};

/************************************************************/
/* Funktion erzeugt eine Hardware-Modul Liste im xml-Format */
/************************************************************/
UINT ExportHwModuleList( UDINT pFileName, UDINT pDevice, UDINT pStyleSheetName, UDINT Option)
{

#ifdef _SG4

			UINT				Status = 65535;
	static	UINT				Step = 0;
	static	UINT				ModuleIndex = 0;
	static	STRING				ModulePath[80];
	static	STRING				PluggedModuleNo[100];
	static	STRING				ConfigModuleNo[100];	
	static	STRING				PluggedModuleBus[100];
	static	STRING				ConfigModuleBus[100];	
	static	STRING				HardwareModuleName[100];	
	static	STRING				ModuleSerialNo[30];
	static	STRING				ModuleID[30];
	static	STRING				ModuleFirmwareVersion[30];
	static	STRING				ModuleHardwareVariant[30];
	static	STRING				PathSerialNo[100];
	static	STRING				PathModuleID[100];
	static	STRING				PathModuleHardwareVariant[100];
	static	STRING				PathModuleFirmwareVersion[100];
	static	DiagCreateInfo_typ	CreateModuleInfo;
	static	DiagDisposeInfo_typ	DisposeModuleInfo;	
	static	DiagGetStrInfo_typ	GetModuleInfo;
	static	AsIODPStatus_typ	AsIODPStatus_0;
	static	FileCreate_typ		ModuleFileCreate;
	static	FileDelete_typ		ModuleFileDelete;
	static	FileWrite_typ		ModuleFileWrite;
	static	FileClose_typ		ModuleFileClose;
	static	EplSDORead_typ		EplSDOReadX20;
	static	USINT				PL_Device[100];
	static	DINT				PL_NodeNumber;
			USINT				Mark[2];
	static	USINT				ModuleText[800];
	static	UDINT				FileOffset;	
			USINT				Cnt = 0;
			STRING				TmpStr[10];
			USINT				i,j;
			UDINT				AdrDot = 0;
			USINT				*pUsint;
			UDINT				AdrModulePath;
	static	UDINT				TmpSerialnumber;
	static	UDINT				TmpModuleID;
			UINT				MemLen;
			UDINT				pSrc, pDest, Diff;

	/* Eingabeparameter UEberpruefung (Nullpointer)*/
	if( (pFileName == 0) || (pDevice == 0) )
	{
		return ERR_LOG_NULL_PTR;	
	}
	
	switch(Step)
	{	
		/*********************************************/
		/* Schritt: Modul-Info aller Module erzeugen */
		/*********************************************/
		case STEP_CREATE_MODULE_INFO:
			CreateModuleInfo.enable = 1;
			CreateModuleInfo.infoKind = asdiagALL;
			DiagCreateInfo( &CreateModuleInfo );
			/* kein Fehler */
			if( CreateModuleInfo.status == 0 )
			{
				Step = STEP_FILE_CREATE;
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( CreateModuleInfo.status != 65535 )
			{
				Status = CreateModuleInfo.status;
			}
			break;		
		
		/************************************/
		/* Schritt: ein neues File erzeugen */
		/************************************/
		case STEP_FILE_CREATE:
			/* ein File erzeugen */
			ModuleFileCreate.enable = 1;
			ModuleFileCreate.pFile = (UDINT)pFileName;
			ModuleFileCreate.pDevice = pDevice;
			FileCreate( &ModuleFileCreate);
			
			/* Kein Fehler */
			if( ModuleFileCreate.status == 0 )
			{
				FileOffset = 0;
				ModuleIndex = 0;
				/* File Header erzeugen*/
				Step = STEP_CREATE_FILEHEADER;
			}
			/* File existiert bereits */
			else if( ModuleFileCreate.status == fiERR_EXIST )
			{
				/* File loeschen */
				Step = STEP_FILE_DELETE;	
			}
			/* sonstige Fehler -> Abbruch */
			else if( ModuleFileCreate.status != 65535 )
			{
				/* Fehler einfach zurueckgeben*/
				Step = STEP_CREATE_MODULE_INFO;
				Status = ModuleFileCreate.status;	
			}
			/* FUB noch nicht fertig */
			else
			{
				Status = ModuleFileCreate.status;				
			}			
			break;

		/*************************/
		/* Schritt: File l�schen */
		/*************************/
		case STEP_FILE_DELETE:
			/* File loeschen */
			ModuleFileDelete.enable = 1;
			ModuleFileDelete.pName = (UDINT)pFileName;
			ModuleFileDelete.pDevice = pDevice;
			FileDelete( &ModuleFileDelete);
			
			/* kein Fehler */
			if( ModuleFileDelete.status == 0 )
			{
				/* File erzeugen */
				Step = STEP_FILE_CREATE;
			}
			/* Fehler -> Abbruch */
			else if( ModuleFileDelete.status != 65535 )
			{
				/* Fehler zurueckgeben */
				Status = ModuleFileDelete.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;
			}
			/* FUB noch nicht fertig */
			else
			{
				Status = ModuleFileDelete.status;					
			}
			break;
		
		/********************************/
		/* Schritt: Fileheader erzeugen */
		/********************************/		
		case STEP_CREATE_FILEHEADER:
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */	
			/* Fileheader zusammenbauen */
			brsstrcpy( (UDINT)&ModuleText, (UDINT)"<?xml version=");
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
			brsstrcat( (UDINT)&ModuleText, (UDINT)"1.0" );
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );				
			brsstrcat( (UDINT)&ModuleText, (UDINT)" encoding=" );
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );	
			brsstrcat( (UDINT)&ModuleText, (UDINT)"ISO-8859-1" );
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
			/* xsl-File */
			if( pStyleSheetName != 0)
			{
				brsstrcat( (UDINT)&ModuleText, (UDINT)"?>\n<?xml-stylesheet type=" );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );	
				brsstrcat( (UDINT)&ModuleText, (UDINT)"text/xsl" );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );	
				brsstrcat( (UDINT)&ModuleText, (UDINT)" href=" );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
				brsstrcat( (UDINT)&ModuleText, (UDINT)pStyleSheetName );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
			}		
			brsstrcat( (UDINT)&ModuleText, (UDINT)"?>\n<ModuleList>\n" );
			/* erzeugter Header ins File schreiben */
			Step = 	STEP_WRITE_ENTRY;	
			break;
			
		/*****************************/
		/* Schritt: Modul-Pfad holen */
		/*****************************/	
		case STEP_MODULE_PATH:
			GetModuleInfo.enable = 1;
			GetModuleInfo.ident = CreateModuleInfo.ident;
			GetModuleInfo.index = ModuleIndex;
			GetModuleInfo.infoCode = asdiagPATH;
			GetModuleInfo.pBuffer = (UDINT)&ModulePath;
			GetModuleInfo. bufferLen = sizeof(ModulePath);
			DiagGetStrInfo( &GetModuleInfo );
			/* kein Fehler */
			if( GetModuleInfo.status == 0 )
			{
				Step = STEP_PLUGGED_MODULE_NO;				
			}
			/* alle Module ausgelesen */
			else if( GetModuleInfo.status == 30803 )
			{
				/* File-Ende schreiben */
				brsstrcpy( (UDINT)&ModuleText, (UDINT)"</ModuleList>");	
				/* letzten Eintrag schreiben */		
				Step = STEP_WRITE_ENTRY_LAST;
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( GetModuleInfo.status != 65535 )
			{			
				Status = GetModuleInfo.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;
			}
			break;
	
		/**********************************************/
		/* Schritt: gestecktes Modulbezeichnung holen */
		/**********************************************/
		case STEP_PLUGGED_MODULE_NO:			
			GetModuleInfo.enable = 1;
			GetModuleInfo.ident = CreateModuleInfo.ident;
			GetModuleInfo.index = ModuleIndex;
			GetModuleInfo.infoCode = asdiagPLUGGED_MODULE;	
			GetModuleInfo.pBuffer = (UDINT)&PluggedModuleNo;
			GetModuleInfo. bufferLen = sizeof(PluggedModuleNo);
			DiagGetStrInfo( &GetModuleInfo );	
			/* kein Fehler */
			if( GetModuleInfo.status == 0 )
			{
				Step = STEP_CONFIG_MODULE_NO;				
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( GetModuleInfo.status != 65535 )
			{
				Status = GetModuleInfo.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;	

		/**************************************************/
		/* Schritt: konfigurierte Modulbezeichnung holen  */
		/**************************************************/
		case STEP_CONFIG_MODULE_NO:			
			GetModuleInfo.enable = 1;
			GetModuleInfo.ident = CreateModuleInfo.ident;
			GetModuleInfo.index = ModuleIndex;
			GetModuleInfo.infoCode = asdiagCONFIG_MODULE;
			GetModuleInfo.pBuffer = (UDINT)&ConfigModuleNo;
			GetModuleInfo. bufferLen = sizeof(ConfigModuleNo);
			DiagGetStrInfo( &GetModuleInfo );
			/* kein Fehler */
			if( GetModuleInfo.status == 0 )
			{
				Step = STEP_MODULE_PLUGGED_BUS;				
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( GetModuleInfo.status != 65535 )
			{
				Status = GetModuleInfo.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;			
	
		/***************************************/
		/* Schritt: gesteckter Modul-Bus holen */
		/***************************************/	
		case STEP_MODULE_PLUGGED_BUS:
			GetModuleInfo.enable = 1;
			GetModuleInfo.ident = CreateModuleInfo.ident;
			GetModuleInfo.index = ModuleIndex;
			GetModuleInfo.infoCode = asdiagPLUGGED_BUS;		
			GetModuleInfo.pBuffer = (UDINT)&PluggedModuleBus;
			GetModuleInfo. bufferLen = sizeof(PluggedModuleBus);			
			DiagGetStrInfo( &GetModuleInfo );
			/* kein Fehler */
			if( GetModuleInfo.status == 0 )
			{
				Step = STEP_MODULE_HW_MODULE_NAME;				
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( GetModuleInfo.status != 65535 )
			{
				Status = GetModuleInfo.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;		

		/************************************/
		/* Schritt: Hardwaremodulname holen */
		/************************************/	
		case STEP_MODULE_HW_MODULE_NAME:
			GetModuleInfo.enable = 1;
			GetModuleInfo.ident = CreateModuleInfo.ident;
			GetModuleInfo.index = ModuleIndex;
			GetModuleInfo.infoCode = asdiagHARDWARE_MODULE_NAME;		
			GetModuleInfo.pBuffer = (UDINT)&HardwareModuleName;
			GetModuleInfo. bufferLen = sizeof(HardwareModuleName);			
			DiagGetStrInfo( &GetModuleInfo );
			/* kein Fehler */
			if( GetModuleInfo.status == 0 )
			{
				Step = STEP_MODULE_CONFIG_BUS;				
			}
				/* sonstige Fehler -> ABBRUCH */
			else if( GetModuleInfo.status != 65535 )
			{
				Status = GetModuleInfo.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;		
		
		/********************************************/
		/* Schritt: konfigurierter Modul-Bus holen  */
		/********************************************/	
		case STEP_MODULE_CONFIG_BUS:			
			GetModuleInfo.enable = 1;
			GetModuleInfo.ident = CreateModuleInfo.ident;
			GetModuleInfo.index = ModuleIndex;
			GetModuleInfo.infoCode = asdiagCONFIG_BUS;		
			GetModuleInfo.pBuffer = (UDINT)&ConfigModuleBus;
			GetModuleInfo. bufferLen = sizeof(ConfigModuleBus);
			DiagGetStrInfo( &GetModuleInfo );
			/* kein Fehler */
			if( GetModuleInfo.status == 0 )
			{
				/* n�chstes Modul */
				ModuleIndex++;	
				/* ist eine Modul gesteckt? */
				if( brsstrlen( (UDINT)&PluggedModuleNo ) != 0 )
				{							
					/* Powerlink-Buskoppler */
					if( ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20BC0083", 9 ) == 0 ) ||
						( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20BC1083", 9 ) == 0 ) ||
						( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20BC8083", 9 ) == 0 ) ||
						( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X67BC8321", 9 ) == 0 )  )
					{			
						/* ganzen Modulpfad durchparsen */
						for( i =  brsstrlen( (UDINT)&ModulePath ) ; i > 0 ; i--)
						{
							/* Startadresse vom String */
							AdrModulePath = (UDINT)&ModulePath;
							/* nach "ST" suchen */
							if( brsmemcmp( (UDINT)(AdrModulePath + i), (UDINT)"ST", 2) == 0 )
							{
								brsmemset( (UDINT)&PL_Device, 0 , sizeof(PL_Device) );
								brsmemcpy( (UDINT)&PL_Device, (UDINT)AdrModulePath, i - 1 );
								PL_NodeNumber = brsatoi( (UDINT)AdrModulePath + i + 2 );
								break;
							}
						}			
						Step = STEP_MODULE_SERIAL_NO_OVER_PL;							
					}
					/* X20 I/O Module */
					else if( ( ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20", 3 ) == 0 ) ||
							   ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X67", 3 ) == 0 ) ) && 
							 ( brsstrcmp( (UDINT)&ModulePath, (UDINT)"$root" ) != 0 ) && 
							 ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20IF", 5 ) != 0 ) &&
							 ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X67IF", 5 ) != 0 ))
					{
						/* Seriennummer Datenpunkt */
						brsstrcpy( (UDINT)&PathSerialNo, (UDINT)"%ID." );
						brsstrcat( (UDINT)&PathSerialNo, (UDINT)&ModulePath);
						brsstrcat( (UDINT)&PathSerialNo, (UDINT)".SerialNumber");
						Step = STEP_MODULE_SERIAL_NO;
					}
					/* X20 CPU */
					else if( ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20", 3 ) == 0 ) && 
							 ( brsstrcmp( (UDINT)&ModulePath, (UDINT)"$root" ) == 0 ) )
					{
						/* Seriennummer Datenpunkt */
						brsstrcpy( (UDINT)&PathSerialNo, (UDINT)"%ID.SerialNumber" );
						Step = STEP_MODULE_SERIAL_NO;					
					}

					else
					{					
						/* gestecktes Modul hat keine besonderes Info */
						brsmemset( (UDINT)&ModuleSerialNo, 0, sizeof(ModuleSerialNo) );	
						brsmemset( (UDINT)&ModuleID, 0, sizeof(ModuleID) );	
						brsmemset( (UDINT)&ModuleFirmwareVersion, 0, sizeof(ModuleFirmwareVersion) );	
						brsmemset( (UDINT)&ModuleHardwareVariant, 0, sizeof(ModuleHardwareVariant) );	
						Step = STEP_CREATE_ENTRY;
					}
				}
				else
				{
					/* kein Modul gesteckt -> Infos koennen nicht ausgelesen werden */
					brsmemset( (UDINT)&ModuleSerialNo, 0, sizeof(ModuleSerialNo) );	
					brsmemset( (UDINT)&ModuleID, 0, sizeof(ModuleID) );	
					brsmemset( (UDINT)&ModuleFirmwareVersion, 0, sizeof(ModuleFirmwareVersion) );	
					brsmemset( (UDINT)&ModuleHardwareVariant, 0, sizeof(ModuleHardwareVariant) );	
					Step = STEP_CREATE_ENTRY;									
				}				
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( GetModuleInfo.status != 65535 )
			{
				Status = GetModuleInfo.status;
			}
			break;
			
		/**********************************/
		/* Schritt: Seriennummer auslesen */
		/**********************************/	
		case STEP_MODULE_SERIAL_NO:
			AsIODPStatus_0.enable = 1;
			AsIODPStatus_0.pDatapoint = (UDINT)&PathSerialNo;
			AsIODPStatus( &AsIODPStatus_0 );
			/* kein Fehler */
			if( AsIODPStatus_0.status == 0 )
			{
				brsitoa( AsIODPStatus_0.value, (UDINT)&ModuleSerialNo );
				Cnt = brsstrlen ( (UDINT)&ModuleSerialNo);
				/* Seriennummer auf 7 Stellen auffuellen */
				if( Cnt < 7 )
				{
					brsmemset( (UDINT)&TmpStr, 0, sizeof(TmpStr) );
					/* bis Sieben Zaehlen */
					for( ; Cnt < 7 ; Cnt++ )
					{
						brsstrcat( (UDINT)&TmpStr, (UDINT)"0");
					}
					/* Strings zusammenfuegen und umkopieren */
					brsstrcat( (UDINT)&TmpStr, (UDINT)&ModuleSerialNo );				
					brsstrcpy( (UDINT)&ModuleSerialNo, (UDINT)&TmpStr );
				}
				/* X20-CPU */
				if( ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20", 3 ) == 0 ) && 
				    ( brsstrcmp( (UDINT)&ModulePath, (UDINT)"$root" ) == 0 ) )
				{
					brsstrcpy( (UDINT)&PathModuleID, (UDINT)"%IW.ModuleID" );			
				}
				/* SafeLogic / X20HB8815 */
				else if( (brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20SL", 5 ) == 0) ||
						 (brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20HB8815", 9 ) == 0 ) )
				{	
					brsstrcpy( (UDINT)&PathModuleID, (UDINT)"%ID." );
					brsstrcat( (UDINT)&PathModuleID, (UDINT)&ModulePath);
					brsstrcat( (UDINT)&PathModuleID, (UDINT)".ModuleID");						
				}					
				else
				{
					brsstrcpy( (UDINT)&PathModuleID, (UDINT)"%IW." );
					brsstrcat( (UDINT)&PathModuleID, (UDINT)&ModulePath);
					brsstrcat( (UDINT)&PathModuleID, (UDINT)".ModuleID");	
				}			
				Step = STEP_MODULE_ID;
			}
			/* Modul-Info nicht aktiviert */
			else if( AsIODPStatus_0.status == 30151 )
			{
				brsstrcpy( (UDINT)&ModuleSerialNo, (UDINT)"not possible" );
				brsstrcpy( (UDINT)&ModuleID, (UDINT)"not possible" );
				brsstrcpy( (UDINT)&ModuleFirmwareVersion, (UDINT)"not possible" );
				brsstrcpy( (UDINT)&ModuleHardwareVariant, (UDINT)"not possible" );				
				Step = STEP_CREATE_ENTRY;
			}
			/* sonstige Fehler -> ABBRUCH */
			else if( AsIODPStatus_0.status != 65535 )
			{
				Status = AsIODPStatus_0.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;
	
		/******************************/
		/* Schritt: Modul-ID auslesen */
		/******************************/	
		case STEP_MODULE_ID:
			AsIODPStatus_0.enable = 1;
			AsIODPStatus_0.pDatapoint = (UDINT)&PathModuleID;
			AsIODPStatus( &AsIODPStatus_0 );
			/* kein Fehler */
			if( AsIODPStatus_0.status == 0 )
			{
				brsitoa( AsIODPStatus_0.value, (UDINT)&ModuleID );
				/* X20-CPU */
				if( ( brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20", 3 ) == 0 ) && 
				    ( brsstrcmp( (UDINT)&ModulePath, (UDINT)"$root" ) == 0 ) )
				{
					/* diese Infos gibt es bei X20-CPU's nicht */
					brsmemset( (UDINT)&ModuleFirmwareVersion, 0, sizeof(ModuleFirmwareVersion) );	
					brsmemset( (UDINT)&ModuleHardwareVariant, 0, sizeof(ModuleHardwareVariant) );						
					Step = STEP_CREATE_ENTRY;			
				}
				/* SafeLogic / X20HB8815 */
				else if( (brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20SL", 5 ) == 0) ||
						 (brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20HB8815", 9 ) == 0 ) )
				{
					brsstrcpy( (UDINT)&PathModuleFirmwareVersion, (UDINT)"%ID." );
					brsstrcat( (UDINT)&PathModuleFirmwareVersion, (UDINT)&ModulePath);
					brsstrcat( (UDINT)&PathModuleFirmwareVersion, (UDINT)".FirmwareVersion");				
					Step = STEP_MODULE_FIRMWARE_VERSION;					
				}				
				else
				{				
					brsstrcpy( (UDINT)&PathModuleFirmwareVersion, (UDINT)"%IW." );
					brsstrcat( (UDINT)&PathModuleFirmwareVersion, (UDINT)&ModulePath);
					brsstrcat( (UDINT)&PathModuleFirmwareVersion, (UDINT)".FirmwareVersion");				
					Step = STEP_MODULE_FIRMWARE_VERSION;
				}
			}		
			/* sonstige Fehler -> ABBRUCH */
			else if( AsIODPStatus_0.status != 65535 )
			{
				Status = AsIODPStatus_0.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;

		/************************************/
		/* Schritt: Modul-Firmware auslesen */
		/************************************/	
		case STEP_MODULE_FIRMWARE_VERSION:
			AsIODPStatus_0.enable = 1;
			AsIODPStatus_0.pDatapoint = (UDINT)&PathModuleFirmwareVersion;
			AsIODPStatus( &AsIODPStatus_0 );
			/* kein Fehler */
			if( AsIODPStatus_0.status == 0 )
			{
				brsitoa( AsIODPStatus_0.value, (UDINT)&ModuleFirmwareVersion );
				/* SafeLogic / X20HB8815 */
				if( (brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20SL", 5 ) == 0) ||
					(brsmemcmp( (UDINT)&PluggedModuleNo, (UDINT)"X20HB8815", 9 ) == 0 ) )
				{
					brsstrcpy( (UDINT)&PathModuleHardwareVariant, (UDINT)"%ID." );
					brsstrcat( (UDINT)&PathModuleHardwareVariant, (UDINT)&ModulePath);
					brsstrcat( (UDINT)&PathModuleHardwareVariant, (UDINT)".HardwareVariant");				
					Step = STEP_MODULE_HW_VARIANT;
				}
				else
				{
					brsstrcpy( (UDINT)&PathModuleHardwareVariant, (UDINT)"%IW." );
					brsstrcat( (UDINT)&PathModuleHardwareVariant, (UDINT)&ModulePath);
					brsstrcat( (UDINT)&PathModuleHardwareVariant, (UDINT)".HardwareVariant");				
					Step = STEP_MODULE_HW_VARIANT;
				}
			}			
			/* sonstige Fehler -> ABBRUCH */
			else if( AsIODPStatus_0.status != 65535 )
			{
				Status = AsIODPStatus_0.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;
			
		/********************************************/
		/* Schritt: Modul-Hardwarevariante auslesen */
		/********************************************/
		case STEP_MODULE_HW_VARIANT:
			AsIODPStatus_0.enable = 1;
			AsIODPStatus_0.pDatapoint = (UDINT)&PathModuleHardwareVariant;
			AsIODPStatus( &AsIODPStatus_0 );
			/* kein Fehler */
			if( AsIODPStatus_0.status == 0 )
			{
				brsitoa( AsIODPStatus_0.value, (UDINT)&ModuleHardwareVariant );		
				Step = STEP_CREATE_ENTRY;
			}				
			/* sonstige Fehler -> ABBRUCH */
			else if( AsIODPStatus_0.status != 65535 )
			{
				Status = AsIODPStatus_0.status;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;				
			}
			break;

		/******************************************************************/
		/* Schritt: Module-Seriennummer vom Powerlink-Buskoppler auslesen */
		/******************************************************************/		
		case STEP_MODULE_SERIAL_NO_OVER_PL:
			
			EplSDOReadX20.enable = 1;
			EplSDOReadX20.pDevice = (char*)PL_Device;
			EplSDOReadX20.node = PL_NodeNumber;
			EplSDOReadX20.index = 0x1018;
			EplSDOReadX20.subindex = 4;
			EplSDOReadX20.pData = (UDINT)&TmpSerialnumber;
			EplSDOReadX20.datalen = sizeof(TmpSerialnumber);
			EplSDORead( &EplSDOReadX20);
			
			if( EplSDOReadX20.status != 65535 )
			{
				brsitoa( TmpSerialnumber , (UDINT)&ModuleSerialNo );
				Step = STEP_MODULE_ID_OVER_PL;	
			}
			
			break;

		/*******************************************************/
		/* Schritt: ModuleID vom Powerlink-Buskoppler auslesen */
		/*******************************************************/		
		case STEP_MODULE_ID_OVER_PL:

			EplSDOReadX20.enable = 1;
			EplSDOReadX20.pDevice = (char*)PL_Device;
			EplSDOReadX20.node = PL_NodeNumber;
			EplSDOReadX20.index = 0x1018;
			EplSDOReadX20.subindex = 2;
			EplSDOReadX20.pData = (UDINT)&TmpModuleID;
			EplSDOReadX20.datalen = sizeof(TmpModuleID);
			EplSDORead( &EplSDOReadX20);
			
			if( EplSDOReadX20.status != 65535 )
			{
				brsitoa( TmpModuleID , (UDINT)&ModuleID );
				Step = STEP_CREATE_ENTRY;	
			}
			
			break;			
		/***********************************/
		/* Schritt: Modul-Eintrag erzeugen */
		/***********************************/					
		case STEP_CREATE_ENTRY:
			/* String loeschen */
			brsmemset( (UDINT)&ModuleText, 0 , sizeof(ModuleText) );
			/**************/
			/* Modul-Pfad */
			/**************/
			brsstrcpy( (UDINT)&ModuleText, (UDINT)"    <Module>\n        <Path>");
			/* Steckplatznummer mit fuehrenden Nullen auffuellen (ST1 -> ST001) */ 
			/* Variable vorbelegen -> Adresse vom Modulpfadstring-Ende */
			AdrDot = (UDINT)(&ModulePath) + brsstrlen( (UDINT)&ModulePath );
			/* ganzen Modulpfad durchparsen */
			for( i =  brsstrlen( (UDINT)&ModulePath ) ; i > 0 ; i--)
			{
				/* Startadresse vom String */
				AdrModulePath = (UDINT)&ModulePath;
				/* nach "ST" suchen */
				if( brsmemcmp( (UDINT)(AdrModulePath + i), (UDINT)"ST", 2) == 0 )
				{	
					/* die Zahl nach dem "ST" zurueckschieben, damit sie dreistellig wird */			
					pSrc = (UDINT)(AdrModulePath + i) + brsstrlen( (UDINT)"ST" );
					/* wieviel Nullen sind zum Einfuegen */
					Diff = AdrDot - pSrc;
					pDest = pSrc + (3 - Diff);
					/* alles nach der Zahl zurueckschieben */
					MemLen = brsstrlen( (UDINT)pSrc ) + 1 ;
					
					brsmemmove( (UDINT)pDest,
							 	(UDINT)pSrc, 
							 	MemLen);
					/* Nullen einfuegen */		
					for( j = 0 ; Diff < 3 ; Diff++,j++)
					{
						pUsint = (USINT*)(AdrModulePath + i + brsstrlen((UDINT)"ST") + j);
						*pUsint = '0';	
					}
				}
				/* Adresse vom aktuellen "." im String merken */
				if( brsmemcmp( (UDINT)(AdrModulePath + i), (UDINT)".", 1) == 0 )
				{
					AdrDot = (UDINT)(AdrModulePath + i);	
				}		
			}
			/* Pfad zum String hinzufuegen */
			brsstrcat( (UDINT)&ModuleText, (UDINT)&ModulePath);
			/************************/
			/* Konfiguriertes Modul */
			/************************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</Path>\n        <ConfigModule>");
			/* ist das Modul konfiguriert? */
			if( brsstrlen( (UDINT)&ConfigModuleNo ) == 0 )
			{			
				/* Modul nicht konfiguriert */
				brsstrcat( (UDINT)&ModuleText, (UDINT)"not config");
			}
			else
			{	
				/* konifiguriertes Modul eintragen */
				brsstrcat( (UDINT)&ModuleText, (UDINT)&ConfigModuleNo);
			}
			/********************/
			/* Gestecktes Modul */
			/********************/			
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</ConfigModule>\n        <PluggedModule>");
			/* ist ein Modul gesteckt */
			if( brsstrlen( (UDINT)&PluggedModuleNo ) == 0 )
			{
				/* kein Modul gesteckt */
				brsstrcat( (UDINT)&ModuleText, (UDINT)"unplugged");
			}
			else if( brsstrcmp( (UDINT)&PluggedModuleNo, (UDINT)&ConfigModuleNo) != 0 )
			{
				/* anderes Modul gesteckt als konfiguriert */	
				brsstrcat( (UDINT)&ModuleText, (UDINT)&PluggedModuleNo);
			}
			else
			{
				/* gleiches Modul gesteckt wie konfiguriert */
				brsstrcat( (UDINT)&ModuleText, (UDINT)"same");				
			}
			/****************************/
			/* konfigurierter Modul-Bus */
			/****************************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</PluggedModule>\n        <ConfigBus>");
			if( ( brsstrlen( (UDINT)&ConfigModuleBus ) == 0 ) &&
				( brsstrcmp( (UDINT)&ModulePath, (UDINT)"$root") != 0 ) )
			{	
				/* Modul hat keinen konfigurierten Bus (ausschliesslich CPU) */		
				brsstrcat( (UDINT)&ModuleText, (UDINT)"not config");
			}
			else
			{			
				/* konfigurierter Bus eintragen */
				brsstrcat( (UDINT)&ModuleText, (UDINT)&ConfigModuleBus);
			}
			/***********************/
			/*gesteckter Modul-Bus */
			/***********************/
			brsstrcat( (UDINT)&ModuleText,(UDINT) "</ConfigBus>\n        <PluggedBus>");
			if( ( brsstrlen( (UDINT)&PluggedModuleBus ) == 0 ) &&
				( brsstrlen( (UDINT)&ConfigModuleBus ) != 0 ) )
			{
				/* keine Module gesteckt */
				brsstrcat( (UDINT)&ModuleText, (UDINT)"unplugged");
			}
			else if( brsstrcmp( (UDINT)&PluggedModuleBus, (UDINT)&ConfigModuleBus) != 0 )
			{
				/* anderer Bus gesteckt als konfiguriert */
				brsstrcat( (UDINT)&ModuleText, (UDINT)&PluggedModuleBus);
			}
			else
			{
				/* gleicher Bus gestekct wie konfiguriert */
				brsstrcat( (UDINT)&ModuleText, (UDINT)"same");			
			}						
			/************/
			/* Modul-ID */
			/************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</PluggedBus>\n        <ModuleID>");
			brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleID);
			/**********************/
			/* Modul-Seriennummer */
			/**********************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</ModuleID>\n        <SerialNo>");
			brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleID);
			brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleSerialNo);					
			/******************/
			/* Modul-Firmware */
			/******************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</SerialNo>\n        <Firmware>");
			brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleFirmwareVersion);	
			/**************************/
			/* Modul-Hardwarevariante */
			/**************************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</Firmware>\n        <HardwareVariant>");
			brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleHardwareVariant);					
			/**************/
			/* Ende Modul */
			/**************/
			brsstrcat( (UDINT)&ModuleText, (UDINT)"</HardwareVariant>\n    </Module>\n");	
			/* kein break, damit gleich mit Schreiben begonnen wird */
			Step = STEP_WRITE_ENTRY;
				
		/*****************************************/
		/* Schritt: Eintraege ins File schreiben */
		/*****************************************/				
		case STEP_WRITE_ENTRY:
		case STEP_WRITE_ENTRY_LAST:
			/* Eintrag ins File schreiben */
			ModuleFileWrite.enable = 1;
			ModuleFileWrite.ident = ModuleFileCreate.ident;
			ModuleFileWrite.offset = FileOffset;
			ModuleFileWrite.pSrc = (UDINT)&ModuleText;
			ModuleFileWrite.len = brsstrlen( (UDINT)&ModuleText);
			FileWrite(&ModuleFileWrite);
			/* kein Fehler  */
			if( ModuleFileWrite.status == 0 )
			{	
				/* letzter Eintrag ins File */							
				if( Step == STEP_WRITE_ENTRY_LAST )
				{
					/* File schliessen */
					Step = STEP_FILE_CLOSE;
				}
				else
				{
					/* Fileoffset um gerade geschriebenen Eintrag erhoehen */
					FileOffset += ModuleFileWrite.len;
					/* naechsten Eintrag erhoehen */
					Step = STEP_MODULE_PATH;
				}
			}
			/* sonstige Fehler -> Abbruch */
			else if( ModuleFileWrite.status != 65535 )
			{
				/* Schrittkette zur�cksetzen */
				ModuleIndex = 0;
				FileOffset = 0;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;
				Status = ModuleFileWrite.status;
			}
			/* FUB noch nicht fertig */
			else
			{
				Status = ModuleFileWrite.status;	
			}
			break;

		/****************************/
		/* Schritt: File schliessen */
		/****************************/			
		case STEP_FILE_CLOSE:
			/* File schliessen */
			ModuleFileClose.enable = 1;
			ModuleFileClose.ident = ModuleFileCreate.ident;
			FileClose( &ModuleFileClose );
			/* kein Fehler */
			if ( ModuleFileClose.status == 0 )
			{
				Step = STEP_DISPOSE_MODULE_INFO;			
			}			
			/* sobald der FUB fertig ist, Schrittkette zuruecksetzen */
			else if( ModuleFileClose.status != 65535 )
			{
				/* Schrittkette zuruecksetzen */
				ModuleIndex = 0;
				FileOffset = 0;
				/* Schritt wieder auf Startschritt stellen */
				Step = STEP_CREATE_MODULE_INFO;
				Status = ModuleFileClose.status;
			}
			break;	
			
		/***************************/
		/* Schritt: File schlie�en */
		/***************************/			
		case STEP_DISPOSE_MODULE_INFO:
			/* File schliessen */
			DisposeModuleInfo.enable = 1;
			DisposeModuleInfo.ident = CreateModuleInfo.ident;
			DiagDisposeInfo( &DisposeModuleInfo );
			/* Status zurueckgeben*/
			Status = DisposeModuleInfo.status;
			
			/* sobald der FUB fertig ist, Schrittkette zuruecksetzen */
			if( DisposeModuleInfo.status != 65535 )
			{
				/* Schrittkette zuruecksetzen */
				ModuleIndex = 0;
				FileOffset = 0;
				Step = STEP_FILE_CREATE;
				Status = ModuleFileClose.status;
			}
			break;				
	}
	/* Status zurueckgeben */	
	return Status;

#else
	UINT				Status = ERR_LOG_NO_ERROR;
	return Status;
#endif	
	
}	
/*	
VORLAGE XSL-File f�r diese HardwaremoduleListe 
*/
/*	
	
<?xml version="1.0" encoding="ISO-8859-1"?>
<!-- Edited with XML Spy v2007 (http://www.altova.com) -->
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
<xsl:template match="/">
  <html>
  <body>
    <h2>HARDWARE MODULES</h2>
    <table border="1">
      <tr bgcolor="#9acd32">
        <th>Path</th>
				<th>Configured</th>
				<th>Plugged</th>
        <th>Config Bus</th>
        <th>Plugged Bus</th>
        <th>ModuleID</th>
				<th>SerialNo</th> 
				<th>Firmware</th>  
				<th>HardwareVariant</th>
			 												       
      </tr>
      <xsl:for-each select="ModuleList/Module">
      <xsl:sort select="Path" />
      <tr>
        <td><xsl:value-of select="Path"/></td>
        <td><xsl:value-of select="ConfigModule"/></td>
        <td><xsl:value-of select="PluggedModule"/></td>
        <td><xsl:value-of select="ConfigBus"/></td>
        <td><xsl:value-of select="PluggedBus"/></td>
        <td><xsl:value-of select="ModuleID"/></td>
        <td><xsl:value-of select="SerialNo"/></td> 
        <td><xsl:value-of select="Firmware"/></td>
        <td><xsl:value-of select="HardwareVariant"/></td>
   
      </tr>
      </xsl:for-each>
    </table>
  </body>
  </html>
</xsl:template>
</xsl:stylesheet>	
*/
