/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: GetTestResult.c
 * Author: user
 * Created: June 03, 2014

 ********************************************************************/

#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif

	#include "GPI_Logger.h"
	#include "log_intern.h"

#ifdef __cplusplus
	};
#endif

/* Testergebnis ermitteln */
UINT GetTestResult(unsigned long Ident)
{
	UINT				Status = 0;
	LOG_HEADER_typ		*pHeader;

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( Ident == 0 )
	{
		Status =  ERR_LOG_NULL_PTR;
	}	
	else
	{
		/* Header holen */
		pHeader = (LOG_HEADER_typ*)Ident;
	
		if( pHeader->Write.TestFailed == 0 )
		{
			/* Test ist gutgegangen */
			Status = TEST_STATE_PASSED;
		}
		else
		{
			/* Test ist fehlgeschlagen */
			Status = TEST_STATE_FAILED;
		}
	}
		
	return Status;
}
