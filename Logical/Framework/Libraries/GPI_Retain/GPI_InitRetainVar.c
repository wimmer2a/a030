
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_Retain.h"
#ifdef __cplusplus
	};
	
#endif


/* Warm-/Kaltstart sicher Variablen schreiben */
UINT GPI_InitRetainVar( UDINT pPvNameVarList, UDINT pIdent)
{

	UDINT	Datalen, 
			DataAdr;


	UINT	Status = 0;
	
	UDINT 	*TmpIdent = 0, 
			*pInternIdent = 0;
	
	GPI_RetainVar_intern_typ *pIntern;
	
	/* ist ein Pointer übergeben? */
	if( pIdent == 0 )
	{
		Status = errGPI_RETAIN_IDENT;
	}
	else
	{
		/* Speicher reservieren */
		Status = TMP_alloc( sizeof( GPI_RetainVar_intern_typ) , (void**)&TmpIdent);
		/* Status überprüfen */
		if( Status == 0 )
		{
			/* Reservierten Speicher löschen */
			brsmemset( (UDINT)TmpIdent, 0, sizeof( GPI_RetainVar_intern_typ) );
		
			pInternIdent = (UDINT*)pIdent;
			/* keine Fehler aufgetreten -> Pointer des reservierten Speichers zurückgeben */
			*pInternIdent  = (UDINT)TmpIdent;	
			
			/* Pointer auf die Struktur legen */
			pIntern = (GPI_RetainVar_intern_typ*)TmpIdent;
			
			/* ÜBergebene Variable überprüfen*/
			Status = PV_xgetadr((char*)pPvNameVarList, &DataAdr, &Datalen);
			
			if( Status == 0 )
			{
				/* Passt die Größe zusammen? */
				if( Datalen == sizeof( GPI_RetainVar_typ) )
				{
					/* Name merken */
					brsstrcpy( (UDINT)&pIntern->VarList.PvName, pPvNameVarList);
					brsstrcat( (UDINT)&pIntern->VarList.PvName, (UDINT)".VarName");
					/* Adresse der Variable merken */
					 pIntern->VarList.Address = DataAdr;
				}
				else
				{
					Status = errGPI_RETAIN_PVLIST_LEN;
				}
			}
		}
	}

	return Status;
}
