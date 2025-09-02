
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_TstSeq.h"

#ifdef __cplusplus
	};
#endif



/* allen registrierten Testcases das Resetkommando geben */
void GPI_SeqResetTestCase(struct GPI_SeqResetTestCase* inst)
{
	TestSequenceIntern_typ 	*pIntern;
	
	TestSequenceInternRegTstCase_typ *pRegTestCase;
	TestSeqTestCase_typ 	*pTestControl;
	
	UDINT	i;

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
		
	/* alle registrierten Testcases Kommando senden */
	for(i=0;i<pIntern->CntRegTestCase; i++ )
	{
		/* Pointer auf den gespeichertern TestCase */
		pRegTestCase = (TestSequenceInternRegTstCase_typ*)(pIntern->StartAdrRegTestCases + i*sizeof( TestSequenceInternRegTstCase_typ));
		
		if( pRegTestCase->pData != 0 )
		{
			/* Pointer auf die Kommandostruktur legen */
			pTestControl = (TestSeqTestCase_typ*)pRegTestCase->pData;
			/* Kommando setzen */
			pTestControl->Cmd.bReset = 1;
		}
		else
		{
			/* dieser Fehler sollte nie auftreten, da in der Tabelle nur gültige Pointer stehen (sollten) */
			inst->Status = errGPI_TEST_SEQ_INTERNAL_ERROR;
			break;
		}
	}


	
	
	

}
