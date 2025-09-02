/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: TestLogMonitor.c
 * Author: user
 * Created: April 25, 2012
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_Logger.h"
#include "Log_intern.h"


UDINT TestLogMonitor(UDINT Ident)
{

	LOG_HEADER_typ		*pHeader;


	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		return 0;
	}	
	
	/* Header holen */
	pHeader = (LOG_HEADER_typ*)Ident;

	return (UDINT)&pHeader->Monitor.Data.Text[0];
	
}
