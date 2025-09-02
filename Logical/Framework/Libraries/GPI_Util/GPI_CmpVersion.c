
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_Util.h"
	#include "GPI_Util_Intern.h"

#ifdef __cplusplus
	};
#endif

/* TODO: Add your comment here */
UINT GPI_CmpVersion( UDINT pVersionString1, UDINT pVersionString2, USINT Format)
{
	/*
	
	 0 ... Versionen sind gleich
	 1 ... Version1 ist größer
	 2 ... Version2 ist größer
	
	 alles andere ist Fehler
	 
	*/
	
	UINT	Status = 0;
	
	Runtime_typ	Runtime;
	
	InternSeperatorList_typ 	SeperatorList;
	InternVersionPart_typ 		Version1_Parts,
								Version2_Parts;
	
	/* Nullpointer Überprüfung*/
	if( (pVersionString1 == 0) || (pVersionString2 == 0) )	
		return errGPI_UTIL_INVALID_POINTER;

	brsmemset( (UDINT)&SeperatorList, 0, sizeof(SeperatorList) );
	brsmemset( (UDINT)&Version1_Parts, 0, sizeof(Version1_Parts) );
	brsmemset( (UDINT)&Version2_Parts, 0, sizeof(Version2_Parts) );
	
	/* welches Format wird verwendet? */	
	switch( Format )
	{
		/* Automation Runtime */
		case GPI_UTIL_FORMAT_AR:
				

			
			SeperatorList.Seperator[0] = ' '; // Leerzeichen
			SeperatorList.Seperator[1] = '.'; // Punkt:

				
			brsmemset( (UDINT)&Runtime, 0, sizeof(Runtime) );
			
			Status = PartVersionString( pVersionString1, &SeperatorList, &Version1_Parts);
			
			/* Version konnte erfolgreich zerlegt werden */
			if( Status == 0 )
			{
	//							AR z.B	   B 4.34.4		
	//					Runtime.Letter	---| | |  |
	//					Runtime.Major	-----| |  |
	//					Runtime.Minor	-------|  |
	//					Runtime.Build	----------|
	
				/* Kontrolle, ob der Syntax der übergebenen Versionen stimmt */
				if( ( (Version1_Parts.CntElements == 3) || (Version1_Parts.CntElements == 4) ) &&
					(Version1_Parts.Element[0].bIsChar == 1) &&
					(Version1_Parts.Element[1].bIsNumber == 1) &&
					(Version1_Parts.Element[2].bIsNumber == 1) &&
					(Version1_Parts.Element[3].bIsChar == 0) ) 				// optional: BuildNummer -> es darf auf jeden Fall keine Buchstabe sein
				{ 
					Status = PartVersionString( pVersionString2, &SeperatorList, &Version2_Parts);
				
					/* Version konnte erfolgreich zerlegt werden */
					if( Status == 0)
					{
						/* Kontrolle, ob der Syntax der übergebenen Versionen stimmt */
						if( ( (Version2_Parts.CntElements == 3) || (Version2_Parts.CntElements == 4) ) &&
							(Version2_Parts.Element[0].bIsChar == 1) &&
							(Version2_Parts.Element[1].bIsNumber == 1) &&
							(Version2_Parts.Element[2].bIsNumber == 1) &&
							(Version2_Parts.Element[3].bIsChar == 0) )		// optional: BuildNummer -> es darf auf jeden Fall keine Buchstabe sein
						{ 
							/* Versionen vergleichen -> zuerst das 2te Element ( AR x 4.x )*/
							if( brsatoi( (UDINT)&Version1_Parts.Element[1].VersionPart) ==  brsatoi( (UDINT)&Version2_Parts.Element[1].VersionPart) )
							{
								/* Major Versionslinie ist die gleiche -> Minor Version vergleichen (AR x x.10*/
								if( brsatoi( (UDINT)&Version1_Parts.Element[2].VersionPart) == brsatoi( (UDINT)&Version2_Parts.Element[2].VersionPart) )
								{
									/* Minor Versionslinie ist die gleiche -> Buchstabe vergleichen (AR V x.xx */
									/* Es darf nur ein Buchstabe vorhanden sein, das zweite Zeichen muss eine Nullterminierung sein */
									if( (Version1_Parts.Element[0].VersionPart[1] == 0) && (Version2_Parts.Element[0].VersionPart[1] == 0) )	
									{
										/* Buchstaben sind die gleichen -> Buildnummer vergleichen */
										if( Version1_Parts.Element[0].VersionPart[0] == Version2_Parts.Element[0].VersionPart[0] )
										{
											/* Buildnummer sind gleich -> die beiden Versionen sind die Gleichen*/
											if( brsatoi( (UDINT)&Version1_Parts.Element[3].VersionPart) ==  brsatoi( (UDINT)&Version2_Parts.Element[3].VersionPart) )
											{
												Status = GPI_UTIL_RESULT_VERSION_EQUAL;									
											}
											/* Version2 ist größer als Version1 */
											else if( brsatoi( (UDINT)&Version1_Parts.Element[3].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[3].VersionPart) )
											{
												Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
											}
											/* Version1 ist größer als Version2 */
											else
											{
												Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
											}									
										}
										/* Version2 ist größer als Version1 */
										else if( Version1_Parts.Element[0].VersionPart[0] < Version2_Parts.Element[0].VersionPart[0] )
										{
											Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
										}
										/* Version1 ist größer als Version2 */
										else
										{
											Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
										}									
									}
									else
									{
										/* Version1 besitzt den Syntaxfehler */
										if( Version1_Parts.Element[0].VersionPart[1] != 0 )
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
								else if( brsatoi( (UDINT)&Version1_Parts.Element[2].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[2].VersionPart) )
								{
									Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
								}
								/* Version1 ist größer als Version2 */
								else
								{
									Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
								}
							}
							/* Version2 ist größer als Version1 */
							else if( brsatoi( (UDINT)&Version1_Parts.Element[1].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[1].VersionPart) )
							{
								Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
							}
							/* Version1 ist größer als Version2 */
							else
							{
								Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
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
						/* Formatfehler */
					//	Status = errGPI_UTIL_INTERNAL_ERROR;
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
				/* Formatfehler */
				//Status = errGPI_UTIL_INTERNAL_ERROR;
			}			
			break;

		/* mapp-Versionen */
		case GPI_UTIL_FORMAT_MAPP:
		case GPI_UTIL_FORMAT_AS_6:
		case GPI_UTIL_FORMAT_AR_6:
			
			SeperatorList.Seperator[0] = '.'; // Punkt:
							
			Status = PartVersionString( pVersionString1, &SeperatorList, &Version1_Parts);
			
			/* Version konnte erfolgreich zerlegt werden */
			if( Status == 0 )
			{
	//						 z.B	   5.4.0.x		
	//					Mapp.Major	---| | | |
	//					Mapp.Minor	-----| | |
	//					Mapp.Bugfix	-------| |
	//					Mapp.Build	---------|
	
				/* Kontrolle, ob der Syntax der übergebenen Versionen stimmt */
				if( (Version1_Parts.CntElements == 4) &&
					(Version1_Parts.Element[0].bIsNumber == 1) &&
					(Version1_Parts.Element[1].bIsNumber == 1) &&
					(Version1_Parts.Element[2].bIsNumber == 1) )
				{ 
					Status = PartVersionString( pVersionString2, &SeperatorList, &Version2_Parts);
				
					/* Version konnte erfolgreich zerlegt werden */
					if( Status == 0)
					{
						/* Kontrolle, ob der Syntax der übergebenen Versionen stimmt */
						if( (Version2_Parts.CntElements == 4) &&
							(Version2_Parts.Element[0].bIsNumber == 1) &&
							(Version2_Parts.Element[1].bIsNumber == 1) &&
							(Version2_Parts.Element[2].bIsNumber == 1) )
						{ 
							/* Major Versio Versionslinie -> zuerst das 1te Element (z.B. 5.x.x.x )*/
							if( brsatoi( (UDINT)&Version1_Parts.Element[0].VersionPart) ==  brsatoi( (UDINT)&Version2_Parts.Element[0].VersionPart) )
							{
								/* Major Versionslinie ist die gleiche -> Minor Version vergleichen (z.B. x.4.x.x ) */
								if( brsatoi( (UDINT)&Version1_Parts.Element[1].VersionPart) == brsatoi( (UDINT)&Version2_Parts.Element[1].VersionPart) )
								{
									/* Minor Versionslinie ist die gleiche -> BugfixVersion vergleichen (z.B. x.x.0.x ) */
									if( brsatoi( (UDINT)&Version1_Parts.Element[2].VersionPart) == brsatoi( (UDINT)&Version2_Parts.Element[2].VersionPart) )	
									{
										/* Minor Versionslinie ist die gleiche -> Buildnummer vergleichen (z.B. x.x.x.4 )*/
										if( (Version1_Parts.Element[3].bIsNumber == 1) && (Version2_Parts.Element[3].bIsNumber == 1) )
										{
											if( brsatoi( (UDINT)&Version1_Parts.Element[3].VersionPart) ==  brsatoi( (UDINT)&Version2_Parts.Element[3].VersionPart) )
											{
												/*  Buildnummer sind gleich -> die beiden Versionen sind die Gleichen */
												Status = GPI_UTIL_RESULT_VERSION_EQUAL;									
											}
											/* Version2 ist größer als Version1 */
											else if( brsatoi( (UDINT)&Version1_Parts.Element[3].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[3].VersionPart) )
											{
												Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
											}
											/* Version1 ist größer als Version2 */
											else
											{
												Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
											}
										}
										/* es ist keine Buildnummer vorhanden */
										else
										{
											/* die beiden Versionen sind die Gleichen */
											Status = GPI_UTIL_RESULT_VERSION_EQUAL;									
										}
									}
									/* Version2 ist größer als Version1 */
									else if( brsatoi( (UDINT)&Version1_Parts.Element[2].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[2].VersionPart) )
									{
										Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
									}
									/* Version1 ist größer als Version2 */
									else
									{
										Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
									}
								}
								/* Version2 ist größer als Version1 */
								else if( brsatoi( (UDINT)&Version1_Parts.Element[1].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[1].VersionPart) )
								{
									Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
								}
								/* Version1 ist größer als Version2 */
								else
								{
									Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
								}
							}
							/* Version2 ist größer als Version1 */
							else if( brsatoi( (UDINT)&Version1_Parts.Element[0].VersionPart) < brsatoi( (UDINT)&Version2_Parts.Element[0].VersionPart) )
							{
								Status = GPI_UTIL_RESULT_VERSION2_HIGHER;
							}
							/* Version1 ist größer als Version2 */
							else
							{
								Status = GPI_UTIL_RESULT_VERSION1_HIGHER;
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
						/* Formatfehler */
					//	Status = errGPI_UTIL_INTERNAL_ERROR;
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
				/* Formatfehler */
				//Status = errGPI_UTIL_INTERNAL_ERROR;
			}			
			break;			
			
			
			
			
				
		default:
			return errGPI_UTIL_FORMAT_NOT_SUPPORTED;
	}	
			
	return Status;		

}
