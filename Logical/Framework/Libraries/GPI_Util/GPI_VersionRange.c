
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "GPI_Util.h"
#ifdef __cplusplus
	};
#endif

/* TODO: Add your comment here */
UINT GPI_VersionRange( UDINT pVersionString, UDINT pMinVersionString,UDINT pMaxVersionString, USINT Format)
{

	UINT 	Status = 0,
			MinVersionResult = 0,
			MaxVersionResult = 0,
			InputCheckResult = 0;
		
	// MinVersion <= Version <= MaxVersion
			
	/* Nullpointer Überprüfung*/
	if( (pVersionString == 0) || (pMinVersionString == 0) || (pMaxVersionString == 0) )	
		return errGPI_UTIL_INVALID_POINTER;		
		
	// ist MaxVersion auch größer als MinVersion	
	InputCheckResult = GPI_CmpVersion(pMinVersionString, pMaxVersionString, Format);		
	
	if( InputCheckResult != GPI_UTIL_RESULT_VERSION2_HIGHER )
		return errGPI_UTIL_VERSION_MISSMATCH;
	
		
	MinVersionResult = GPI_CmpVersion(pVersionString, pMinVersionString, Format);		
	
	/* Version ist gleich der Mindestversion -> wir sind im Bereich */
	if( MinVersionResult == GPI_UTIL_RESULT_VERSION_EQUAL ) 
	{
		Status = GPI_UTIL_RESULT_VERSION_IN_RANGE;	
	}
	/* Mindestversion ist größer als Vergleichsversion -> wir sind unterhalb des gewünschten Bereichs */
	else if( MinVersionResult == GPI_UTIL_RESULT_VERSION2_HIGHER )
	{
		Status = GPI_UTIL_RESULT_VER_BELOW_MIN;		
	}
	/* wir sind oberhalb der Mindestversion -> MaxVersion kontrollieren */
	else if( MinVersionResult == GPI_UTIL_RESULT_VERSION1_HIGHER )
	{
		MaxVersionResult = GPI_CmpVersion(pVersionString, pMaxVersionString, Format);		
	
		/* Vergleichsversion ist gleich der Maxversion -> wir sind im Bereich */
		if( MaxVersionResult == GPI_UTIL_RESULT_VERSION_EQUAL ) 
		{
			Status = GPI_UTIL_RESULT_VERSION_IN_RANGE;	
		}
		/* Maxversion ist kleiner als Vergleichsversion -> wir sind oberhalb des gewünschten Bereichs */
		else if( MaxVersionResult == GPI_UTIL_RESULT_VERSION1_HIGHER )
		{
			Status = GPI_UTIL_RESULT_VER_ABOVE_MAX;		
		}
		/* Maxversion ist größer -> wir sind im Bereich */		
		else if( MaxVersionResult == GPI_UTIL_RESULT_VERSION2_HIGHER )
		{
			Status = GPI_UTIL_RESULT_VERSION_IN_RANGE;	
		}
		/* Rückgabewert ist eine Fehlernummer */
		else
		{
			Status = MaxVersionResult;
		}		
	}
	/* Rückgabewert ist eine Fehlernummer */
	else
	{
		Status = MinVersionResult;
	}	
		
	return Status;		

}
