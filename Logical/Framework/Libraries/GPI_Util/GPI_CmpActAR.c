
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_Util.h"
	#include "GPI_Util_Intern.h"
	#include "brsystem.h"
	
#ifdef __cplusplus
	};
#endif

/* TODO: Add your comment here */
UINT GPI_CmpActAR( UDINT pVersionString)
{
	/*
	
	 0 ... Versionen sind gleich
	 1 ... Version1 ist größer
	 2 ... Version2 ist größer
	
	 alles andere ist Fehler
	 
	*/	
	UINT	Status = 0;
	STRING	ActArVersion[20];
	STRING	TmpString[10];
	
	Runtime_typ	Runtime;
	
	InternSeperatorList_typ 	SeperatorList;
	InternVersionPart_typ 		Version_Parts,
								ActArVersion_Parts;
	
	/* Nullpointer Überprüfung*/
	if( pVersionString == 0)	
		return errGPI_UTIL_INVALID_POINTER;

	brsmemset( (UDINT)&SeperatorList, 0, sizeof(SeperatorList) );
	brsmemset( (UDINT)&Version_Parts, 0, sizeof(Version_Parts) );
	brsmemset( (UDINT)&ActArVersion_Parts, 0, sizeof(ActArVersion_Parts) );
							
	SeperatorList.Seperator[0] = ' '; // Leerzeichen
	SeperatorList.Seperator[1] = '.'; // Punkt:


	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( pVersionString == 0 ) 
	{
		return errGPI_UTIL_INVALID_POINTER;	
	}
			
	
	brsitoa( OSVersionMajor(), (UDINT)&TmpString );
	brsstrcpy( (UDINT)&ActArVersion, (UDINT)&TmpString);
	brsstrcat( (UDINT)&ActArVersion, (UDINT)".");
	
	brsitoa( OSVersionMinor(), (UDINT)&TmpString );
	brsstrcat( (UDINT)&ActArVersion, (UDINT)&TmpString);
	brsstrcat( (UDINT)&ActArVersion, (UDINT)".");
	
	brsitoa( OSVersionPatch(), (UDINT)&TmpString );
	brsstrcat( (UDINT)&ActArVersion, (UDINT)&TmpString);
	brsstrcat( (UDINT)&ActArVersion, (UDINT)".");
	
	brsitoa( OSVersionBuild(), (UDINT)&TmpString );
	brsstrcat( (UDINT)&ActArVersion, (UDINT)&TmpString);
	
	
		
	brsmemset( (UDINT)&Runtime, 0, sizeof(Runtime) );
	
	Status = PartVersionString( pVersionString, &SeperatorList, &Version_Parts);
	
	/* Version konnte erfolgreich zerlegt werden */
	if( Status == 0 )
	{
//							AR z.B	   B 4.34.4		
//					Runtime.Letter	---| | |  |
//					Runtime.Major	-----| |  |
//					Runtime.Minor	-------|  |
//					Runtime.Build	----------|

		/* Kontrolle, ob der Syntax der übergebenen Versionen stimmt */
		if( ( (Version_Parts.CntElements == 3) || (Version_Parts.CntElements == 4) ) &&
			(Version_Parts.Element[0].bIsNumber == 1) &&
			(Version_Parts.Element[1].bIsNumber == 1) &&
			(Version_Parts.Element[2].bIsNumber == 1) &&
			(Version_Parts.Element[3].bIsChar == 0) ) 				// optional: BuildNummer -> es darf auf jeden Fall keine Buchstabe sein
		{ 
			Status = PartVersionString( (UDINT)&ActArVersion, &SeperatorList, &ActArVersion_Parts);
		
			/* Version konnte erfolgreich zerlegt werden */
			if( Status == 0)
			{
				/* Kontrolle, ob der Syntax der übergebenen Versionen stimmt */
				if( ( (ActArVersion_Parts.CntElements == 3) || (ActArVersion_Parts.CntElements == 4) ) &&
					(ActArVersion_Parts.Element[0].bIsNumber == 1) &&
					(ActArVersion_Parts.Element[1].bIsNumber == 1) &&
					(ActArVersion_Parts.Element[2].bIsNumber == 1) &&
					(ActArVersion_Parts.Element[3].bIsChar == 0) )		// optional: BuildNummer -> es darf auf jeden Fall keine Buchstabe sein
				{ 
					/* Versionen vergleichen -> zuerst das 2te Element ( AR x 4.x )*/
					if( brsatoi( (UDINT)&Version_Parts.Element[1].VersionPart) ==  brsatoi( (UDINT)&ActArVersion_Parts.Element[1].VersionPart) )
					{
						/* Major Versionslinie ist die gleiche -> Minor Version vergleichen (AR x x.10*/
						if( brsatoi( (UDINT)&Version_Parts.Element[2].VersionPart) == brsatoi( (UDINT)&ActArVersion_Parts.Element[2].VersionPart) )
						{
							/* Minor Versionslinie ist die gleiche -> Buchstabe vergleichen (AR V x.xx */
							/* Es darf nur ein Buchstabe vorhanden sein, das zweite Zeichen muss eine Nullterminierung sein */
							if( (Version_Parts.Element[0].VersionPart[1] == 0) && (ActArVersion_Parts.Element[0].VersionPart[1] == 0) )	
							{
								/* Buchstaben sind die gleichen -> Buildnummer vergleichen */
								if( Version_Parts.Element[0].VersionPart[0] == ActArVersion_Parts.Element[0].VersionPart[0] )
								{
									/* Buildnummer sind gleich -> die beiden Versionen sind die Gleichen*/
									if( brsatoi( (UDINT)&Version_Parts.Element[3].VersionPart) ==  brsatoi( (UDINT)&ActArVersion_Parts.Element[3].VersionPart) )
									{
										Status = GPI_UTIL_RESULT_VERSION_EQUAL;									
									}
									/* Version2 ist größer als Version1 */
									else if( brsatoi( (UDINT)&Version_Parts.Element[3].VersionPart) < brsatoi( (UDINT)&ActArVersion_Parts.Element[3].VersionPart) )
									{
										Status = GPI_UTIL_RESULT_ACT_AR_HIGHER;
									}
									/* Version1 ist größer als Version2 */
									else
									{
										Status = GPI_UTIL_RESULT_ACT_AR_LOWER;
									}									
								}
								/* Version2 ist größer als Version1 */
								else if( Version_Parts.Element[0].VersionPart[0] < ActArVersion_Parts.Element[0].VersionPart[0] )
								{
									Status = GPI_UTIL_RESULT_ACT_AR_HIGHER;
								}
								/* Version1 ist größer als Version2 */
								else
								{
									Status = GPI_UTIL_RESULT_ACT_AR_LOWER;
								}									
							}
							else
							{
								/* Version1 besitzt den Syntaxfehler */
								if( Version_Parts.Element[0].VersionPart[1] != 0 )
								{
									/* Formatfehler */
									Status = errGPI_UTIL_INVALID_SYNTAX_IN1;
								}
								else
								{
									/* Formatfehler */
									Status = errGPI_UTIL_INVALID_SYNTAX_IN2;
								}
								
							}
						}
						/* Version2 ist größer als Version1 */
						else if( brsatoi( (UDINT)&Version_Parts.Element[2].VersionPart) < brsatoi( (UDINT)&ActArVersion_Parts.Element[2].VersionPart) )
						{
							Status = GPI_UTIL_RESULT_ACT_AR_HIGHER;
						}
						/* Version1 ist größer als Version2 */
						else
						{
							Status = GPI_UTIL_RESULT_ACT_AR_LOWER;
						}
					}
					/* Version2 ist größer als Version1 */
					else if( brsatoi( (UDINT)&Version_Parts.Element[1].VersionPart) < brsatoi( (UDINT)&ActArVersion_Parts.Element[1].VersionPart) )
					{
						Status = GPI_UTIL_RESULT_ACT_AR_HIGHER;
					}
					/* Version1 ist größer als Version2 */
					else
					{
						Status = GPI_UTIL_RESULT_ACT_AR_LOWER;
					}
				}
				else
				{
					/* Formatfehler */
					Status = errGPI_UTIL_INVALID_SYNTAX_IN2;
				}
			}
			else
			{
				/* Formatfehler -> PartVersionString() lieferte Fehler zurück */
			}
		}
		else
		{
			/* Formatfehler */
			Status = errGPI_UTIL_INVALID_SYNTAX_IN1;
		}				
	}
	else
	{
		/* Formatfehler -> PartVersionString() lieferte Fehler zurück */
	}			

	return Status;		

		

}
