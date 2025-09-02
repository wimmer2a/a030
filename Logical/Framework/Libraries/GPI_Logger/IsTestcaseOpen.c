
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
/* ist der Testcase geöffnet? */
UINT IsTestcaseOpen(UDINT pIdent)
{
	UINT				Status = ERR_LOG_NO_ERROR;
	LOG_HEADER_typ		*pHeader;

	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( pIdent == 0 )
	{
		return ERR_LOG_NULL_PTR;
	}	
	
	/* Header holen */
	pHeader = (LOG_HEADER_typ*)pIdent;

	
	if( pHeader->bTestcaseIsOpen == 0)
	{
		/* Status setzen */
		Status = 0;
	}
	else
	{
		/* Status setzen */
		Status = 1;	
	}
	
	return Status;
}

