#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif


#ifdef __cplusplus
	};
#endif

#include "GPI_Access.h"

// Benötigten Speicher allokieren
void GPI_Access_Init(struct GPI_Access_Init* inst)
{

	UDINT				NeededSize = 0;
	
	InternalGPI_Access_typ 	*pIntern;
	
		
	// Speicher allokieren
	inst->status = TMP_alloc( sizeof(InternalGPI_Access_typ), (void**)&inst->ident); 

	// wenn der Speicher reserviert wurde, Speicher reseten
	if( inst->ident != 0 )
	{
		brsmemset( inst->ident, 0, NeededSize);
		
		// Pointer auf den Internen Speicher legen
		pIntern = (InternalGPI_Access_typ*)inst->ident;
		
		if( inst->bCreateLogger == 1)
		{
			pIntern->GPI_ArLogCreate_0.enable = 1;
			pIntern->GPI_ArLogCreate_0.pName = (UDINT)"GPI_Acc";
			pIntern->GPI_ArLogCreate_0.BufferSizePerTaskClass = 10000;
			GPI_ArLogCreate(&pIntern->GPI_ArLogCreate_0);	
			
			if( pIntern->GPI_ArLogCreate_0.status == 0 )
				pIntern->LogIdent = pIntern->GPI_ArLogCreate_0.ident;
			else
				inst->status = pIntern->GPI_ArLogCreate_0.status;
		}
	}
}