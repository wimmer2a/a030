/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: FrameWorkInit
 * File: FrameWorkInit.c
 * Author: GPI
 ********************************************************************/
 
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{	
	/************************************************************************************/
	/* Kontrolle, ob der Konfigrationstask schon durchgelaufen ist						*/
	/************************************************************************************/	
	if( brsstrlen( (UDINT)&gTestConfig.CpuName) == 0)
		ERRxfatal(0, 0, "Cfg-task is not called before FrameWorkInit (check Software-mapping)");	// Ersetzen, FUB fällt mit AS6.0 weg

	/************************************************************************************/
	/* RetainVar initialisieren															*/
	/************************************************************************************/		
	RetainInitStatus = GPI_InitRetainVar( (UDINT)"gRetainVar", (UDINT)&gRetainVar.Ident);	
	/* FileName zusammensetzen */
	brsstrcpy( (UDINT)&gRetainVar.FileName, (UDINT)&gFrameWorkInternDirName);
	brsstrcat( (UDINT)&gRetainVar.FileName, (UDINT)"/RetainVar.rtv");

	
	/************************************************************************************/
	/* Framework-Debug-Logger erstellen			 										*/
	/************************************************************************************/	
	GPI_ArLogCreate_0.enable = 1;
	GPI_ArLogCreate_0.pName = (UDINT)"GPI_FRWS";
	GPI_ArLogCreate_0.BufferSizePerTaskClass = 2000;
	GPI_ArLogCreate(&GPI_ArLogCreate_0);
	/* kein Fehler */
	if( GPI_ArLogCreate_0.status == 0)
	{
		gFrameworkLoggerIdent = GPI_ArLogCreate_0.ident;		
		/*  Frameworkversion eintragen */
		brsstrcpy( (UDINT)&TmpStr, (UDINT)"Framework ");
		brsstrcat( (UDINT)&TmpStr, (UDINT)&gFW_Version);		
		GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_SUCCESS, 0, (UDINT)"FrameworkInit", (UDINT)&TmpStr, 0);
		
	}
	else
	{
		ERRxwarning( GPI_ArLogCreate_0.status, 0, "GPI-Framework logger not created"); 	// Ersetzen, FUB fällt mit AS6.0 weg
	}
	
	/************************************************************************************/	
	/* Filedevice erstellen																*/
	/************************************************************************************/	
	DevLink_0.enable = 1;
	DevLink_0.pDevice = (UDINT)&gTestConfig.FileDeviceName;
	DevLink_0.pParam = (UDINT)&gTestConfig.FileDeviceParameter;
	{
		DevLink(&DevLink_0);
	}
	while(DevLink_0.status == 65535);
	/* Logeintrag bei Fehler */
	if(DevLink_0.status != 0)
		GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DevLink_0.status, (UDINT)"FrameworkInit", (UDINT)&gTestConfig.FileDeviceParameter, 0); 	
	
	/************************************************************************************/
	/* Ordner für interne Frameworkdaten erstellen 										*/
	/************************************************************************************/	
	DirCreate_Intern.enable = 1;
	DirCreate_Intern.pDevice = (UDINT)&gTestConfig.FileDeviceName;
	DirCreate_Intern.pName = (UDINT)&gFrameWorkInternDirName;
	{
		DirCreate(&DirCreate_Intern);
	}
	while(DirCreate_Intern.status == 65535);	
	/* Logeintrag bei Fehler */
	if( (DirCreate_Intern.status != 0) && (DirCreate_Intern.status != fiERR_DIR_ALREADY_EXIST) )
		GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, DirCreate_Intern.status, (UDINT)"FrameworkInit", (UDINT)&gFrameWorkInternDirName, 0);

	/* Logfile Name */
	brsstrcpy( (UDINT)&gLogFileName, (UDINT)&gTestConfig.LogDir );
	brsstrcat( (UDINT)&gLogFileName, (UDINT)"/" );
	brsstrcat( (UDINT)&gLogFileName, (UDINT)&gTestConfig.CpuName );
	brsstrcat( (UDINT)&gLogFileName, (UDINT)".xml" );
	
	/************************************************************************************/
	/* Initialisierung für den Testablauf-Steuerung, darf nur im Init aufgerufen werden */
	/************************************************************************************/
	GPI_SeqInit_0.Enable = 1;
	GPI_SeqInit_0.MaxCountSequence = gTestConfig.AdditionalSettings.MaxCntTestcases;	// Anzahl der max. Testfälle im Config-File
	GPI_SeqInit_0.MaxFileSize = 10000;			// max. Filegröße in [Byte]
	GPI_SeqInit(&GPI_SeqInit_0);
	/* Logeintrag bei Fehler */
	if(GPI_SeqInit_0.Status != 0)
		GPI_ArLogWriteEntryEx( gFrameworkLoggerIdent, arEVENTLOG_SEVERITY_ERROR, GPI_SeqInit_0.Status, (UDINT)"FrameworkInit", (UDINT)"GPI_SeqInit error", 0); 	
	/* Fehlerauswertung der Funktion erst im zyklischen Teil */	
	/************************************************************************************/
	/* Ident auf die globale Variable kopieren, damit andere Tasks darauf zugreifen 	*/
	/*	können -> Registrierung der Testscases 											*/
	/************************************************************************************/	
	gGPI_TestSequenceIdent = GPI_SeqInit_0.Ident;
	/* Fehlerauswertung der Funktion erst im zyklischen Teil */ 
}

void _CYCLIC ProgramCyclic(void)
{
	/************************************************************************************/
	/* zyklische den Ident auf die globale Variable kopieren 							*/
	/************************************************************************************/
	gGPI_TestSequenceIdent 	= GPI_SeqInit_0.Ident;
	gFrameworkLoggerIdent 	= GPI_ArLogCreate_0.ident;		
}
