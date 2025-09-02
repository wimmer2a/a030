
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
void GPI_SeqRegTestCase(struct GPI_SeqRegTestCase* inst)
{
		
	TestSequenceIntern_typ 				*pIntern;
	TestSeqTestCase_typ					*pTestCaseData;
	TestSequenceInternRegTstCase_typ	*pRegTestCase;
	
	UDINT 	i=0;
	
	/* Enable = 1 */
	if( inst->Enable == 0  )
	{
		inst->Status = 65334;
		return;
	}
	else
	{
		inst->Status = 65535;
	}
	
	/* Ident überprüfen */
	if( inst->Ident == 0 )
	{
		inst->Status = errGPI_TEST_SEQ_IDENT;	
		return;
	}
	/* wurden Daten übergeben */
	if( inst->pCaseData == 0 )
	{
		inst->Status = errGPI_TEST_SEQ_DATA_POINTER;	
		return;
	}
						
	/* Länge der Daten überprüfen */
	if( inst->DataLen != sizeof(TestSeqTestCase_typ) )
	{
		inst->Status = errGPI_TEST_SEQ_DATA_LENGHT;	
		return;
	}		
	
	/* Pointer auf interne Struktur legen */
	pIntern = (TestSequenceIntern_typ*)inst->Ident;	
	
	/* Pointer auf die übergebenen Data legen */
	pTestCaseData = (TestSeqTestCase_typ*)inst->pCaseData;
	
	/* Ident auf zurücksetzen */
	inst->RegIdent = 0;
	
	/* bereits registrierte Tests durchsuchen, ob es diesen Test schon einmal gibt */
	for(i=0;i<pIntern->CntRegTestCase; i++ )
	{
		/* Pointer auf den gespeichertern TestCase */
		pRegTestCase = (TestSequenceInternRegTstCase_typ*)(pIntern->StartAdrRegTestCases + i*sizeof( TestSequenceInternRegTstCase_typ));
	
		/* Testnamen vergleichen */
		if( brsstrcmp( (UDINT)&pRegTestCase->Name, (UDINT)&pTestCaseData->Settings.Name) == 0 ) 
		{
			/* soll ein existierender Testcase überschrieben werden? */
			if( inst->bOverwriteExist == 1)
			{
				/* Name in die Liste kopieren */
				brsstrcpy( (UDINT)&pRegTestCase->Name, (UDINT)&pTestCaseData->Settings.Name);
				/* Paralleler Betrieb möglich */
				pRegTestCase->bParallelUsePossible = pTestCaseData->Settings.bParallelUsePossible;
				/* Adresse der Daten-/Kontrollstruktur in die Liste kopieren */
				pRegTestCase->pData = inst->pCaseData;
				/* interner Index zurückgeben */
				inst->Index = i;
				/* interner Speicherbereich zurückgeben */
				inst->RegIdent = (UDINT)pRegTestCase;
				/* der Test wurde ersetzt */
				inst->Status = warnGPI_TEST_SEQ_TEST_REPLACED;
				return;
			}
			else
			{
				/* den Test gibt es bereits -> Fehler */
				inst->Status = errGPI_TEST_SEQ_TEST_ALREADY_REG;
				return;
			}
		}
	}
	
	/* sind bereits die Anzahl der max. möglichen Testcases registriert? */
	if( pIntern->CntRegTestCase >= pIntern->MaxCountSequence)
	{
		/* Status setzen */
		inst->Status = errGPI_TEST_SEQ_MAX_NUM_REG;	
	}
	else
	{
		/* der Test wurde noch nicht registiert -> in die Liste eintragen */
		
		/* Pointer auf nächsten freien Platz legen */
		pRegTestCase = (TestSequenceInternRegTstCase_typ*)( pIntern->StartAdrRegTestCases + 
														    pIntern->CntRegTestCase * sizeof( TestSequenceInternRegTstCase_typ));
		/* Name in die Liste kopieren */
		brsstrcpy( (UDINT)&pRegTestCase->Name, (UDINT)&pTestCaseData->Settings.Name);
		/* Paralleler Betrieb möglich */
		pRegTestCase->bParallelUsePossible = pTestCaseData->Settings.bParallelUsePossible;
		/* Adresse der Daten-/Kontrollstruktur in die Liste kopieren */
		pRegTestCase->pData = inst->pCaseData;

		/* interner Index zurückgeben */
		inst->Index = pIntern->CntRegTestCase;
		/* interner Speicherbereich zurückgeben */
		inst->RegIdent = (UDINT)pRegTestCase;

		/* Counter erhöhen */
		pIntern->CntRegTestCase++;
		
		/* Status setzen */
		inst->Status = 0;
	}
	
}
