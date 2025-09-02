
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
void GPI_SeqGetTestCase(struct GPI_SeqGetTestCase* inst)
{

	TestSequenceIntern_typ 	*pIntern;
	
	TestSequenceInternRegTstCase_typ *pRegTestCase;
	TestSequenceData_typ	*pActTestData;
	TestSequenceData_typ	TempData;
	UDINT	i;

	/* Ausgänge zurücksetzen */
	inst->pCaseData = 0;
	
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
		
	/* Device überprüfen */
	if( inst->pData == 0 )
	{
		inst->Status = errGPI_TEST_SEQ_DATA_POINTER;	
		return;
	}
				
	/* Länge der Daten überprüfen */
	if( inst->len != sizeof(TestSequenceData_typ) )
	{
		inst->Status = errGPI_TEST_SEQ_DATA_LENGHT;	
		return;
	}		
	
	/* Pointer auf interne Struktur legen */
	pIntern = (TestSequenceIntern_typ*)inst->Ident;
	
	/* sind überhaupt Daten von einem ausgelesenen File vorhanden? */
	if( pIntern->CntTestCase != 0 )
	{
		/* Index überprüfen */
		if( inst->Index < pIntern->CntTestCase )
		{
			/* Daten vom internen Speicher auf die übergebene Adresse kopieren */
			brsmemcpy(  (UDINT)inst->pData, 
						(UDINT)(pIntern->StartAdrTestSequnce + ( inst->Index * sizeof( TestSequenceData_typ) )), 
						sizeof( TestSequenceData_typ) );
					
			/* bereits registrierte Tests durchsuchen und diesen Testdaten zurückliefern */
			for(i=0;i<pIntern->CntRegTestCase; i++ )
			{
				/* Pointer auf den gespeichertern TestCase */
				pRegTestCase = (TestSequenceInternRegTstCase_typ*)(pIntern->StartAdrRegTestCases + i*sizeof( TestSequenceInternRegTstCase_typ));
				/* Pointer auf die gesuchten Data legen */
				pActTestData = (TestSequenceData_typ*)inst->pData;
					
				/* Testnamen vergleichen */
				if( brsstrcmp( (UDINT)&pRegTestCase->Name, (UDINT)&pActTestData->Name  ) == 0 ) 
				{
					/* Pointer auf die lokale Struktur zur Testcase-Steuerung zurückgeben */
					inst->pCaseData = pRegTestCase->pData;
					break;
				}
			}
			
			/* Daten sind kopiert ->Status = 0*/
			inst->Status = 0;	
		}
		else
		{
			/* Index ist zu groß */
			inst->Status = errGPI_TEST_SEQ_WRONG_INDEX;	
		}
	}
	/* sind Testcases überhaupt registriert? */
	else if( pIntern->CntRegTestCase != 0 )
	{
		/* Index überprüfen */
		if( inst->Index < pIntern->CntRegTestCase )
		{		
			/* Pointer auf den gespeichertern TestCase */
			pRegTestCase = (TestSequenceInternRegTstCase_typ*)(pIntern->StartAdrRegTestCases + inst->Index*sizeof( TestSequenceInternRegTstCase_typ));

			/* Name des Test und Wiederholungen zurücggeben */
			brsstrcpy( (UDINT)&TempData.Name, (UDINT)&pRegTestCase->Name );
			TempData.RepeatCnt = 0;		// immer Null, da hier nur auf die Registrierungsdaten zurückgegriffen wird
			brsmemcpy( (UDINT)inst->pData, (UDINT)&TempData, sizeof( TestSequenceData_typ) );
						
			/* Pointer auf die lokale Struktur zur Testcase-Steuerung zurückgeben */
			inst->pCaseData = pRegTestCase->pData;			
			/* Daten sind kopiert ->Status = 0 */
			inst->Status = 0;	
		}
		else
		{
			/* Index ist zu groß */
			inst->Status = errGPI_TEST_SEQ_WRONG_INDEX;	
		}
	}
	else
	{
		/* es sind keine Daten vorhanden */
		inst->Status = errGPI_TEST_SEQ_NO_DATA;	
	}
}
