
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_Util.h"
	#include "GPI_Util_intern.h"

#ifdef __cplusplus
	};
#endif


UINT PartVersionString( UDINT pSourceString, InternSeperatorList_typ *pSeperatorList, InternVersionPart_typ *pVersionParts)
{

	BOOL	bSeperatorFound = 0;

	UINT 	Status = 0,
			VersionPartIndex = 0,
			CharPos = 0,
			i,
			j;
			
	USINT	*pUsint;	

	/* Pointer überprüfung */
	if( (pSourceString == 0) || (pSeperatorList == 0) || (pVersionParts == 0) ) 
		return errGPI_UTIL_INVALID_POINTER;
	
	
	/* Schleife über den ganzen SourceString */
	for( i=0; i<brsstrlen((UDINT)pSourceString); i++)
	{
		/* Zeichen ermitteln */
		pUsint = (USINT*)(pSourceString + i);
		
		/* Merker zurücksetzen */
		bSeperatorFound = 0;
		/* handelt es sich um einen Seperator? */
		for( j=0; j< sizeof(pSeperatorList->Seperator)/sizeof(pSeperatorList->Seperator[0]); j++)
		{
			if( *((USINT*)pUsint) == pSeperatorList->Seperator[j] )
				bSeperatorFound = 1;
		}

		/* Zeichen ist ein Seperator -> Zeichen auslassen und Elemente zurücksetzen */
		if( bSeperatorFound == 1)
		{
			/* wurde auf dem Element schon was geschrieben? */
			if( CharPos != 0 )
			{
				/* Zeichenposition zurücksetzen */
				CharPos = 0;
				/* Element weitersetzen */
				VersionPartIndex++;
			}
		}
		/* Handelt es sich um einen Buchstaben? */
		else if( ( ( *((USINT*)pUsint) >= 'A') && ( *((USINT*)pUsint) <= 'Z') ) || 	 //Groß Buchstabe
			( ( *((USINT*)pUsint) >= 'a') && ( *((USINT*)pUsint) <= 'z') ) ) 	 //Klein Buchstabe
	  	{
			/* Steht noch keine Ziffer auf diesem String? */
			if ( pVersionParts->Element[ VersionPartIndex ].bIsNumber == 0 )
			{
				/* handelt es sich um ein neues Element -> Zähler erhöhen */
				if( pVersionParts->Element[ VersionPartIndex ].bIsChar == 0 )
					pVersionParts->CntElements++;				
				/* als Text kennzeichnen */
				pVersionParts->Element[ VersionPartIndex ].bIsChar = 1;
				/* Zeichen übernehmen */
				pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ] = *pUsint;
				/* in Großbuchstaben umwandeln */
				if( pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ]  >= 97)
					pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ] -= 32;
				/* Platz weiterzählen */
				CharPos++;
			}
			else
			{
				/* in nächstes Element schreiben */
				VersionPartIndex++;
				/* Platz zurücksetzen */
				CharPos = 0;
				/* als Text kennzeichnen */
				pVersionParts->Element[ VersionPartIndex ].bIsChar = 1;
				/* es handelt sich um ein neues Element -> Zähler erhöhen */
				pVersionParts->CntElements++;				
				/* Zeichen übernehmen */
				pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ] = *pUsint;
				/* in Großbuchstaben umwandeln */
				if( pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ]  >= 97)
					pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ] -= 32;
				/* Platz weiterzählen */
				CharPos++;
			}
		}
		/* Handelt es sich um eine Ziffer? */		
		else if( ( *((USINT*)pUsint) >= '0') && ( *((USINT*)pUsint) <= '9') )  	 //Ziffern
	  	{
			/* Steht noch kein Text auf diesem String? */
			if ( pVersionParts->Element[ VersionPartIndex ].bIsChar == 0 )
			{
				/* handelt es sich um ein neues Element -> Zähler erhöhen */
				if( pVersionParts->Element[ VersionPartIndex ].bIsNumber == 0 )
					pVersionParts->CntElements++;
				/* als Text kennzeichnen */
				pVersionParts->Element[ VersionPartIndex ].bIsNumber = 1;
				/* Zeichen übernehmen */
				pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ] = *pUsint;
				/* Platz weiterzählen */
				CharPos++;
			}
			else
			{
				/* in nächstes Element schreiben */
				VersionPartIndex++;
				/* Platz zurücksetzen */
				CharPos = 0;
				/* als Zahl kennzeichnen */
				pVersionParts->Element[ VersionPartIndex ].bIsNumber = 1;
				/* es handelt sich um ein neues Element -> Zähler erhöhen */
				pVersionParts->CntElements++;				
				/* Zeichen übernehmen */
				pVersionParts->Element[ VersionPartIndex ].VersionPart[ CharPos ] = *pUsint;
				/* Platz weiterzählen */
				CharPos++;
			}
		}
		/* ungültiges Zeichen vorhanden */
		else
		{
			/* Sonderfall ' <no Upgrade.exe>' */
			if( brsstrcmp( (UDINT)pUsint, (UDINT)" <no Upgrade.exe>") == 0)
			{
				/* Auswertung abbrechen */
				pVersionParts->Element[ VersionPartIndex ].bIsChar = 0;
				pVersionParts->Element[ VersionPartIndex ].bIsNumber = 0;
			}
			else
			{
				Status = errGPI_UTIL_INVALID_CHARACTER;
			}
			break;
		}

		
		
			
	}



	return Status;
}
