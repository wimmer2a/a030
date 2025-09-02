/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: LogFile
 * File: LogFile.c
 * Author: GPI
 ********************************************************************/
 
#ifdef _DEFAULT_INCLUDES
 #include <AsDefault.h>
#endif
#include <bur/plc.h>
#include <bur/plctypes.h>
#include <GPI_Logger.h>
#include <astime.h>
			
						
/*******************************************************************/
/**** Initialisierung											****/
/*******************************************************************/
void _INIT UP ()
{
	/* C-Variablen */
	UDINT	Buffer = 30000;

	/************************************************************************************************************************/
	/* Logfile erstellen																									*/
	/************************************************************************************************************************/
	/************************************************************************************************************************/
	/* Eintragstypen																										*/
	/************************************************************************************************************************/
	/* LOG_TYPE_LOG_ENTRY(1)		... einfacher Logeintrag in einem Testfall, wenn er OK ist								*/
	/* LOG_TYPE_ERROR_ENTRY(2)		...	einfacher Logeintrag in einem Testfall, wenn er fehlgeschlagen ist					*/
	/* LOG_TYPE_TESTCASE_START(3)	... Beginn eines neuen Testfalles														*/	
	/* LOG_TYPE_TESTCASE_END(4)		... Ende eines Testfalles																*/
	/* LOG_TYPE_TEST_END(5)			... Ende des gesamten Testdurchlaufes													*/
	/* LOG_TYPE_CLOSE(6)			...	File schlie�en, um nach einen Restart wieder in diesem File weiter machen zu k�nnen */
	/************************************************************************************************************************/

	/* Buffer fuer Logfile initialisieren */
	InitLogStatus = TestLogInitialisation( Buffer, (UDINT)&LocalIdent);

	gLogIdent = LocalIdent;

}

/****************************************************************************************************************************/
/**** Zyklischen Teil																									 ****/
/****************************************************************************************************************************/
void _CYCLIC PROG()
{
	gLogIdent = LocalIdent;

	/************************************************************************************************************************/
	/* ist das Xml-Log-File erzeugt worden 																					*/
	/************************************************************************************************************************/
	if( gLogIdent != 0 )
	{
		/* Zyklische Funktion */
		Status = TestLogCyclic( gLogIdent, (UDINT)&LogOptions);
	}	
	/************************************************************************************************************************/
	/* Framework AR-Logger																									*/
	/************************************************************************************************************************/
	GPI_ArLogCyclic_0.enable = 1;
	GPI_ArLogCyclic_0.Ident = gFrameworkLoggerIdent;
	GPI_ArLogCyclic(&GPI_ArLogCyclic_0);
	
	GPI_ArLogCyclic_1.enable = 1;
	GPI_ArLogCyclic_1.Ident = gFrameworkLoggerExternCtrlIdent;
	GPI_ArLogCyclic(&GPI_ArLogCyclic_1);	
	
}


