
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_TstSeq.h"

#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void GPI_SeqSetLogFileData(struct GPI_SeqSetLogFileData* inst)
{
	TestSequenceIntern_typ 	*pIntern;
	
	/* Enable = 1 */
	if( inst->Enable == 0  )
	{
		inst->Status = 65334;
		return;
	}
	else
	{
		inst->Status = 0;
	}

	/* Ident überprüfen */
	if( inst->Ident == 0 ) 
	{
		inst->Status = errGPI_TEST_SEQ_IDENT;	
		return;
	}
	
	/* Pointer auf interne Struktur legen */
	pIntern = (TestSequenceIntern_typ*)inst->Ident;
		
	/* Logfiledaten merken */
	brsstrcpy( (UDINT)&pIntern->LogFile.DeviceName, (UDINT)&inst->Data.DeviceName);
	brsstrcpy( (UDINT)&pIntern->LogFile.Name, (UDINT)&inst->Data.Name);
	pIntern->LogFile.LogIdent = inst->Data.LogIdent;
	/* kein Fehler */
	inst->Status = 0;	


}

