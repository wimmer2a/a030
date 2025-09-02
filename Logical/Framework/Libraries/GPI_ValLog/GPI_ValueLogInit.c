
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif

#include "GPI_ValLog.h"

#ifdef __cplusplus
	};
#endif
/* Initialisierung für eine Wertetabelle */
void GPI_ValueLogInit(struct GPI_ValueLogInit* inst)
{

	UINT TmpStatus;
	UDINT *TmpIdent = 0;

	inst->Status = 65535;
	
	/* ist eine "passende" Buffergröße übergeben? */
	if( inst->BufferSize < 1000 )
	{
		inst->Status = errGPI_VALUE_LOG_BUFFERSIZE;
		return;
	}
	
	/* ist das enable = 1 */
	if( inst->bEnable == 1)
	{
		/* Speicher reservieren */
		TmpStatus = TMP_alloc( sizeof( ValueLogIntern_typ ) + inst->BufferSize, (void**)&TmpIdent);
		/* Status überprüfen */
		if( TmpStatus == 0 )
		{
			/* keine Fehler aufgetreten -> Pointer des reservierten Speichers zurückgeben */
			inst->Ident = (UDINT)TmpIdent;
			/* reservierten Speicher mit 0 initialisieren */ 
			brsmemset( (UDINT)inst->Ident, 0, sizeof( ValueLogIntern_typ ));
			/* kein Fehler */
			inst->Status = 0;	
		}
		else
		{
			/* Fehler aufgetreten -> Status zurückgeben */
			inst->Status = TmpStatus;
		}

	}
	else
	{
		inst->Status = 65534;
	}
}
