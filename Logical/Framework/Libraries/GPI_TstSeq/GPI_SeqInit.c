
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
void GPI_SeqInit(struct GPI_SeqInit* inst)
{

	UINT TmpStatus;
	UDINT *TmpIdent = 0;
	TestSequenceIntern_typ	*pIntern;

	inst->Status = 65535;
	
	/* ist eine "passende" Buffergröße übergeben? */
	if( inst->MaxFileSize < 1000 )
	{
		inst->Status = errGPI_TEST_SEQ_BUFFERSIZE;
		return;
	}
	
	/* ist das enable = 1 */
	if( inst->Enable == 1)
	{
		/* Speicher reservieren */
		TmpStatus = TMP_alloc( sizeof( TestSequenceIntern_typ ) 						 		// Datenbereich für interne Struktur
								+ sizeof( TestSequenceInternRegTstCase_typ )* inst->MaxCountSequence 	// Liste der verfügbaren(regestrierten) Testfällen
								+ sizeof( TestSequenceData_typ)* inst->MaxCountSequence 		// Liste mit den TestSequence
								+ inst->MaxFileSize,									 		// Speicherbereich für FileRead
							  (void**)&TmpIdent);
		/* Status überprüfen */
		if( TmpStatus == 0 )
		{
			/* keine Fehler aufgetreten -> Pointer des reservierten Speichers zurückgeben */
			inst->Ident = (UDINT)TmpIdent;
			/* reservierten Speicher mit 0 initialisieren */ 
			brsmemset( (UDINT)inst->Ident, 0, sizeof( TestSequenceIntern_typ ) 						 		// Datenbereich für interne Struktur
											+ sizeof( TestSequenceInternRegTstCase_typ )* inst->MaxCountSequence 	// Liste der verfügbaren(regestrierten) Testfällen
											+ sizeof( TestSequenceData_typ)* inst->MaxCountSequence 		// Liste mit den TestSequence
											+ inst->MaxFileSize );									 		// Speicherbereich für FileRead);
			/* Pointer auf interne Struktur legen */
			pIntern = (TestSequenceIntern_typ*)inst->Ident;
			/* Daten speichern, damit der reservierte Speicher leichter zu überwachen ist */
			pIntern->MaxFileSize = inst->MaxFileSize;
			pIntern->MaxCountSequence = inst->MaxCountSequence;
			/* Start-Adressen der verschiedenene Speicherbereichen merken */
			pIntern->StartAdrRegTestCases = inst->Ident + sizeof( TestSequenceIntern_typ );
			pIntern->StartAdrTestSequnce = pIntern->StartAdrRegTestCases + sizeof(pIntern->TestSequenceData.Name)* inst->MaxCountSequence;
			pIntern->StartAdrFileBuffer = pIntern->StartAdrTestSequnce + sizeof( TestSequenceData_typ)* inst->MaxCountSequence;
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

