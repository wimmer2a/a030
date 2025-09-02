#include <bur/plctypes.h>
#include "GPI_ARLog.h"
#include "GPI_ArLogIntern.h"

/********************************************************************
 * Funktion: GPI_ArLogBufferEmpty()
 * Beschreibung:
 *
 ********************************************************************/
UINT GPI_ArLogBufferEmpty( UDINT Ident )
{	
	UINT						Status = 1;
	GPI_ARLOG_HEADER_typ		*pHeader;
	GPI_ARLOG_TASK_CLASS_typ	*pTaskClass;
	USINT						i;

	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( Ident == 0 )
	{
		return errGPI_ARLOG_IDENT_INVALID;
	}	
	/* Header holen */
	pHeader = (GPI_ARLOG_HEADER_typ*)Ident;
	
	/* alle Speicher überprüfen, ob sie noch Daten enthalten */
	for( i = 0 ;i < NUM_TASK_CLASSES; i++ )
	{
		pTaskClass = &pHeader->TaskClass[i];
		/* ist noch ein Eintrag vorhanden */
		if( pTaskClass->AdrLastWriteEntry != pTaskClass->AdrNewEntry)		
		{
			Status = 0;
			break;
		}
	}
		
	return Status;		
}
