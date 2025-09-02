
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
UINT GPI_RetainAddVar( UDINT pIdent, UDINT pNewVar)
{

	UINT	Status = 0, 
			i = 0;
	
	STRING	ErrorText[32];
	
	UDINT	PvAdr, PvLen;
	
	GPI_RetainVar_intern_typ 	*pIntern;
	GPI_RetainVar_typ			*pVarNameList;
	
	

	/* ist ein Pointer übergeben? */
	if( pIdent == 0 )
	{
		brsstrcpy( (UDINT)&ErrorText, (UDINT)"GPI_RetainAddVar: pIdent = 0");
		ERRxfatal(errGPI_RETAIN_IDENT, 0, (char*)&ErrorText);			// Ersetzen, FUB fällt mit AS6.0 weg
		
		
	//	Status = errGPI_RETAIN_IDENT;
	}
	/* Länge des übergebenen Strings prüfen */
	else if( brsstrlen( pNewVar) > sizeof(pVarNameList->VarName[0]) )
	{
//		Status = errGPI_RETAIN_VARNAME_TO_LONG;
		ERRxfatal(errGPI_RETAIN_VARNAME_TO_LONG, 0,"GPI_RetainAddVar: VarName too long");			// Ersetzen, FUB fällt mit AS6.0 weg
	}			
	else
	{
		/* Variable überprüfen */
		Status = PV_xgetadr( (char*)pNewVar, &PvAdr, &PvLen);
		
		/* Variable wurde gefunden -> String ist OK */
		if( Status == 0)
		{
			/* Zugriff auf interne Struktur */
			pIntern = (GPI_RetainVar_intern_typ*)pIdent;
			
			/* Zugriff auf Variablenliste ( lokale/globale Variable vom Typ "GPI_RetainVar_typ" )*/
			pVarNameList = (GPI_RetainVar_typ*)pIntern->VarList.Address;
						
			for(i=0; i<sizeof(pVarNameList->VarName)/sizeof(pVarNameList->VarName[0]); i++)
			{
				if(brsstrlen( (UDINT)pVarNameList->VarName[i]) == 0) 
					break;
					
				if( i >= ((sizeof(pVarNameList->VarName)/sizeof(pVarNameList->VarName[0])) - 1) ) 
					ERRxfatal(10101,i,"GPI_RetainAddVar:VarNamelist too small");		// Ersetzen, FUB fällt mit AS6.0 weg
			}
			brsstrcpy( (UDINT)&pVarNameList->VarName[i], pNewVar);
		}
		else
		{
			ERRxfatal(errGPI_RETAIN_NO_VARNAME_FOUND, 0,"GPI_RetainAddVar: Variable not found");		// Ersetzen, FUB fällt mit AS6.0 weg
		
		}
	}

	return Status;
}
