
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_TstSeq.h"
	
#ifdef __cplusplus
	};
#endif

enum{
	STEP_OPEN_FILE = 0,
	STEP_READ_FILE,
	STEP_CLOSE_FILE,
	STEP_CREATE_XML_MEM_READER,
	STEP_READ_XML_NODE,
	STEP_READ_XML_ATTRIBUTE,
	STEP_CLOSE_XML_MEM_READER,
	
};



/* TODO: Add your comment here */
void GPI_SeqReadFile(struct GPI_SeqReadFile* inst)
{
	TestSequenceIntern_typ 	*pIntern;
	TestSequenceInternRegTstCase_typ	*pRegTestCase;
	BOOL	bFound;
	UDINT	i;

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
	if( inst->pDevice == 0 )
	{
		inst->Status = errGPI_TEST_SEQ_FILEDEVICE;	
		return;
	}		
	/* FileName überprüfen */
	if( inst->pFileName == 0 )
	{
		inst->Status = errGPI_TEST_SEQ_FILENAME;	
		return;
	}

	/* Pointer auf interne Struktur legen */
	pIntern = (TestSequenceIntern_typ*)inst->Ident;
	
	/************************************************/
	/* Schrittkette									*/
	/************************************************/
	switch( pIntern->StepReadFile.No )
	{
		/********************************************************************/
		/* File öffnen														*/
		/********************************************************************/
		case STEP_OPEN_FILE:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_OPEN_FILE");
		
			/* Ausgänge beim Neustart des FUBs zurücksetzen */
			inst->CntUnknownAttribute = 0;
			inst->CntTestCase = pIntern->CntTestCase = 0;
			
			pIntern->FileOpen_0.enable = 1;
			pIntern->FileOpen_0.pDevice = inst->pDevice;
			pIntern->FileOpen_0.pFile = inst->pFileName;
			pIntern->FileOpen_0.mode = fiREAD_ONLY;
			FileOpen(&pIntern->FileOpen_0);
			
			/* File wurde geöffnet */
			if( pIntern->FileOpen_0.status == 0 )
			{
				if( pIntern->FileOpen_0.filelen > pIntern->MaxFileSize )
				{
					/* Schrittkette zurücksetzen */
					pIntern->StepReadFile.No = 0;
					/* Fehler zurückmelden */
					inst->Status = errGPI_TEST_SEQ_FILEBUFFERSIZE;
				}
				else
				{
					/* FileBuffer vom vorherigen File löschen */
					brsmemset( (UDINT)pIntern->StartAdrFileBuffer, 0, pIntern->MaxFileSize);
					/* alte Testsequence vom vorherigen File löschen */
					brsmemset( (UDINT)pIntern->StartAdrTestSequnce, 0, sizeof( TestSequenceData_typ)* pIntern->MaxCountSequence);
							
					/* nächster Schritt */
					pIntern->StepReadFile.No = STEP_READ_FILE;
				}
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileOpen_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileOpen_0.status;								
			}	
			break;		
	
		/********************************************************************/
		/* File auslesen													*/
		/********************************************************************/
		case STEP_READ_FILE:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_READ_FILE");
	
			pIntern->FileRead_0.enable = 1;
			pIntern->FileRead_0.ident = pIntern->FileOpen_0.ident;
			pIntern->FileRead_0.offset = 0;
			pIntern->FileRead_0.pDest = pIntern->StartAdrFileBuffer;
			pIntern->FileRead_0.len = pIntern->FileOpen_0.filelen;
			FileRead(&pIntern->FileRead_0);			
							
			/* File wurde geöffnet */
			if( pIntern->FileRead_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepReadFile.No = STEP_CLOSE_FILE;				
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileRead_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileRead_0.status;								
			}	
			break;	
				
		/********************************************************************/
		/* File schließen													*/
		/********************************************************************/
		case STEP_CLOSE_FILE:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_CLOSE_FILE");
			
			pIntern->FileClose_0.enable = 1;
			pIntern->FileClose_0.ident = pIntern->FileOpen_0.ident;
			FileClose(&pIntern->FileClose_0);
						
			/* File wurde geschlossen */
			if( pIntern->FileClose_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepReadFile.No = STEP_CREATE_XML_MEM_READER;				
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->FileClose_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->FileClose_0.status;								
			}	
			break;
							
		/********************************************************************/
		/* XML MemoryReader erstellen										*/
		/********************************************************************/
		case STEP_CREATE_XML_MEM_READER:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_CREATE_XML_MEM_READER");
			
			pIntern->xmlCreateMemoryReader_0.enable = 1;
			pIntern->xmlCreateMemoryReader_0.pXmlMemory = pIntern->StartAdrFileBuffer;
			pIntern->xmlCreateMemoryReader_0.memorySize = pIntern->FileOpen_0.filelen;
			xmlCreateMemoryReader(&pIntern->xmlCreateMemoryReader_0);			
			
			/* Reader wurde erstellt */
			if( pIntern->xmlCreateMemoryReader_0.status == 0 )
			{
				/* nächster Schritt */
				pIntern->StepReadFile.No = STEP_READ_XML_NODE;				
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->xmlCreateMemoryReader_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->xmlCreateMemoryReader_0.status;								
			}	
			break;
								
		/********************************************************************/
		/* XML-Knoten auslesen												*/
		/********************************************************************/
		case STEP_READ_XML_NODE:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_READ_XML_NODE");			
			
			pIntern->xmlReadNextNode_0.enable = 1;
			pIntern->xmlReadNextNode_0.ident = pIntern->xmlCreateMemoryReader_0.ident;
			pIntern->xmlReadNextNode_0.forceRead = 0;
			pIntern->xmlReadNextNode_0.skipSubtree = 0;
			pIntern->xmlReadNextNode_0.pName = (UDINT)&pIntern->NodeName;
			pIntern->xmlReadNextNode_0.nameSize = sizeof(pIntern->NodeName);
			pIntern->xmlReadNextNode_0.pValue = (UDINT)&pIntern->NodeValue;
			pIntern->xmlReadNextNode_0.valueSize = sizeof(pIntern->NodeValue);
			xmlReadNextNode(&pIntern->xmlReadNextNode_0);
			
			/* Knoten wurde gelesen */
			if( pIntern->xmlReadNextNode_0.status == 0 )
			{
			
				/* wurde ein neuer Knoten gefunden */
				if( pIntern->xmlReadNextNode_0.nodeType == xmlNODE_TYPE_ELEMENT )
				{
					/* Welcher Knoten wurde gefunden */
					switch( pIntern->XmlNode )
					{
						/********************************************************************/	
						case root:
							/* welcher Knoten wurde im File gefunden? */
							if( brsstrcmp( (UDINT)&pIntern->NodeName, (UDINT)"TestSequence") == 0 )
							{
								/* es wurde der TestSequence Knoten gefunden */
								pIntern->XmlNode = TestSequence;
							}	
							else
							{
								/* alle anderen auf der Root-Ebene werden ignoriert */							
							}
							break;
							
						/********************************************************************/	
						/*  Knoten  <TestSequence>  										*/
						/********************************************************************/	
						case TestSequence:
							/* welcher Knoten wurde im File gefunden? */
							if( brsstrcmp( (UDINT)&pIntern->NodeName, (UDINT)"Test") == 0 )
							{
								/* es wurde der Test Knoten gefunden -> Attribute des Knoten auslesen */
								if( pIntern->xmlReadNextNode_0.attributeCount != 0 )
								{
									/* Zähler zurücksetzen */
									pIntern->IdxCnt = 0;
									/* nächster Schritt */
									pIntern->StepReadFile.No = STEP_READ_XML_ATTRIBUTE;
								}
								else
								{
									/* der <Test  ...  /> muss Attribute haben */
									/* Schrittkette zurücksetzen */
									pIntern->StepReadFile.No = 0;
									/* Fehler zurückmelden */
									inst->Status = errGPI_TEST_SEQ_XML_FORMAT;								
								}
							}	
							else
							{
								/* hier darf (derzeit) KEIN anderer Knoten geöffnet werden */							
						
								/* Schrittkette zurücksetzen */
								pIntern->StepReadFile.No = 0;
								/* Fehler zurückmelden */
								inst->Status = errGPI_TEST_SEQ_XML_FORMAT;
							}
							break;	
					}
				}
				/* es wurde ein Knoten geschlossen */
				else if( pIntern->xmlReadNextNode_0.nodeType == xmlNODE_TYPE_ENDELEMENT )
				{				
					/* Wo befinden wir uns? */
					switch( pIntern->XmlNode )
					{
						case root:
							/* hier kann kein Knoten gschlossen werden */							
					
							/* Schrittkette zurücksetzen */
							pIntern->StepReadFile.No = 0;
							/* Fehler zurückmelden */
							inst->Status = errGPI_TEST_SEQ_XML_FORMAT;		
							break;
						
						/*  </TestSequence>  */		
						case TestSequence:
							/* welcher Knoten wurde im File gefunden? */
							if( brsstrcmp( (UDINT)&pIntern->NodeName, (UDINT)"TestSequence") == 0 ) 
							{
								/* es wurde der TestSequence Knoten geschlossen */
								pIntern->XmlNode = root;
							}
							else if( brsstrcmp( (UDINT)&pIntern->NodeName, (UDINT)"Test") == 0 )	
							{
								/* nichts tun*/
							}
							else
							{
								/* hier darf KEIN anderer Knoten gschlossen werden */							
						
								/* Schrittkette zurücksetzen */
								pIntern->StepReadFile.No = 0;
								/* Fehler zurückmelden */
								inst->Status = errGPI_TEST_SEQ_XML_FORMAT;									
							}
							break;
					}

				}
				/* Nächsten Knoten auslesen */
				else
				{
					/* nächster Schritt */
					pIntern->StepReadFile.No = STEP_READ_XML_NODE;		
				 }
			}
			/* es sind keine weiteren Knoten vorhanden */
			else if( pIntern->xmlReadNextNode_0.status == xmlERR_NO_FURTHER_XML_NODE )
			{
					/* nächster Schritt */
					pIntern->StepReadFile.No = STEP_CLOSE_XML_MEM_READER;
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->xmlReadNextNode_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->xmlReadNextNode_0.status;								
			}	
			break;			
			
		/********************************************************************/
		/* XML-Attribute auslesen											*/
		/********************************************************************/
		case STEP_READ_XML_ATTRIBUTE:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_READ_XML_ATTRIBUTE");			
			
			pIntern->xmlReadAttributeNr_0.enable = 1;
			pIntern->xmlReadAttributeNr_0.ident = pIntern->xmlCreateMemoryReader_0.ident;
			pIntern->xmlReadAttributeNr_0.index = pIntern->IdxCnt;
			pIntern->xmlReadAttributeNr_0.pName = (UDINT)&pIntern->AttrName;
			pIntern->xmlReadAttributeNr_0.nameSize = sizeof(pIntern->AttrName);
			pIntern->xmlReadAttributeNr_0.pValue = (UDINT)&pIntern->AttrValue;
			pIntern->xmlReadAttributeNr_0.valueSize = sizeof(pIntern->AttrValue);
			xmlReadAttributeNr(&pIntern->xmlReadAttributeNr_0);
			
			/* es wurde ein Attribute ausgelesen */
			if( pIntern->xmlReadAttributeNr_0.status == 0 )
			{
				/* !!!! unbekannte Attribute werden ignoriert !!!! */
				
				/* welches Attribut wurde gefunden */
				if( brsstrcmp( (UDINT)&pIntern->AttrName, (UDINT)"Name" ) == 0 )
				{
					/* Daten umkopieren */
					brsstrcpy( (UDINT)&pIntern->TestSequenceData.Name, (UDINT)&pIntern->AttrValue);
				}
				else if( brsstrcmp( (UDINT)&pIntern->AttrName, (UDINT)"Repeat" ) == 0 )
				{
					/* Daten umkopieren */
					pIntern->TestSequenceData.RepeatCnt = brsatoi( (UDINT)&pIntern->AttrValue);
				}
				else
				{
					/* unbekanntes Attribut -> Counter erhöhen */
					inst->CntUnknownAttribute++;
				}
			
				/* nächstes Attribut*/
				pIntern->IdxCnt++;
	
				/* sind noch weiter Attribute vorhanden? */
				if( pIntern->IdxCnt < pIntern->xmlReadNextNode_0.attributeCount )
				{
					/* nächster Schritt */
					pIntern->StepReadFile.No = STEP_READ_XML_ATTRIBUTE;
				}
				else
				{
					/* es wurden alle Attribute ausgelesen -> ist ein TestName vorhanden? */
					if( brsstrlen( (UDINT)pIntern->TestSequenceData.Name ) != 0 )
					{
						/* kann der Knoten noch gespeichert werden? */
						if( pIntern->MaxCountSequence <= pIntern->CntTestCase )
						{
							/* Schrittkette zurücksetzen */
							pIntern->StepReadFile.No = 0;
							/* Fehler zurückmelden */
							inst->Status = errGPI_TEST_SEQ_BUFFER;	// MaxCntSequence beim Init erhöhen 							
						}						
						else
						{
							bFound = 0;
							/* ist der Testcase überhaupt vorhanden(registriert)? */
							for(i=0;i<pIntern->CntRegTestCase; i++ )
							{
								/* Pointer auf den gespeichertern TestCase */
								pRegTestCase = (TestSequenceInternRegTstCase_typ*)(pIntern->StartAdrRegTestCases + i*sizeof( TestSequenceInternRegTstCase_typ));
							
								/* Testnamen vergleichen */
								if( brsstrcmp( (UDINT)&pRegTestCase->Name, (UDINT)&pIntern->TestSequenceData.Name) == 0 ) 
								{
									bFound = 1;
									/* Daten in den internen Speicher umkopieren */
									brsmemcpy( (UDINT)(pIntern->StartAdrTestSequnce + (sizeof(TestSequenceData_typ) * pIntern->CntTestCase) ), 
											   (UDINT)&pIntern->TestSequenceData, 
											   sizeof(pIntern->TestSequenceData)); 
									/* TestCounter erhöhen */
									pIntern->CntTestCase++;
									inst->CntTestCase = pIntern->CntTestCase;								
									break;
								
								}
							}
							/* wurden der Testcase nicht gefunden? */							
							if( bFound != 1 )
							{
								/* Schrittkette zurücksetzen */
								pIntern->StepReadFile.No = 0;
								/* Fehler zurückmelden */
								inst->Status = errGPI_TEST_SEQ_TEST_NOT_FOUND;
								return;
							}
						}						
					}
					else
					{
						/* es ist keine Name vorhanden -> die Daten können keinem Test zugeordnet werden */
					}
					
					
					/* nächster Schritt */
					pIntern->StepReadFile.No = STEP_READ_XML_NODE;
				}				
			}
			/* es ist eine anderer Fehler aufgetreten */
			else if( pIntern->xmlReadAttributeNr_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->xmlReadAttributeNr_0.status;								
			}	
			break;
			
		/********************************************************************/
		/* XML MemoryReader schließen										*/
		/********************************************************************/
		case STEP_CLOSE_XML_MEM_READER:
			brsstrcpy( (UDINT)&pIntern->StepReadFile.Text, (UDINT)"STEP_CLOSE_XML_MEM_READER");			
			
			pIntern->xmlCloseMemoryReader_0.enable = 1;
			pIntern->xmlCloseMemoryReader_0.ident = pIntern->xmlCreateMemoryReader_0.ident;
			xmlCloseMemoryReader(&pIntern->xmlCloseMemoryReader_0);
			
			/* Reader wurde geschlossen */
			if( pIntern->xmlCloseMemoryReader_0.status != 65535 )
			{
				/* Schrittkette zurücksetzen */
				pIntern->StepReadFile.No = 0;
				/* Fehler zurückmelden */
				inst->Status = pIntern->xmlCreateMemoryReader_0.status;								
			}	
			break;						
			
	}
}
