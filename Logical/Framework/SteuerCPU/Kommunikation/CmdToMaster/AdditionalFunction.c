
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

UINT GetLinearCurveValue( REAL SetValue, ConfigMasterAddIOAnalog_typ *pAnalogIO )
{
	REAL	x0, x1, y0, y1, xset, yset;
	USINT	CurvePointIdx;
	
	/* Suchen, in welchem Geradensegment der Setvalue steckt */
	for(CurvePointIdx = 0; CurvePointIdx<((sizeof(gMasterConfig.AdditionalIO.Analog[0].Curve )/sizeof(gMasterConfig.AdditionalIO.Analog[0].Curve[0]))-1); CurvePointIdx++) 
	{
		/* ist ein Geradensegment konfiguriert (muss aus 2 Punkten bestehen) */
		if( (pAnalogIO->Curve[ CurvePointIdx ].bEnable == 1 ) &&
			(pAnalogIO->Curve[ CurvePointIdx + 1 ].bEnable == 1 ) )
		{
			/* Positive Steigung der Gerade */
			if( (SetValue >= pAnalogIO->Curve[ CurvePointIdx ].SetValue) && 
				(SetValue < pAnalogIO->Curve[ CurvePointIdx + 1 ].SetValue) )
			{
				/* Startwert der Gerade = Startwert des Outputs*/
				pAnalogIO->iOutput = pAnalogIO->Curve[ CurvePointIdx ].OutputValue;	
				/* Steigung der Gerade muss nach hinzuaddiert werden */
				/*
					@
					|
				y1	+	-	-	-	-	-	*
					|					*								   x set - x0 
					|				*		|					  y set = ------------ *(y1 - y0) + y0
			y set	+			*							 			     x1 - x0 
					|		*				|
					|	*					
				y0	+------------+----------+--->
					x0			x set		x1
				*/
				
				x0 = pAnalogIO->Curve[ CurvePointIdx ].SetValue;
				y0 = pAnalogIO->Curve[ CurvePointIdx ].OutputValue;
				x1 = pAnalogIO->Curve[ CurvePointIdx + 1 ].SetValue;
				y1 = pAnalogIO->Curve[ CurvePointIdx + 1 ].OutputValue;
				xset = SetValue;
				
				yset = ( (xset - x0)/(x1 - x0) ) * (y1 - y0);
				
				/* Wert zusammensetzen */
				pAnalogIO->iOutput = pAnalogIO->iOutput + yset;
				/* gesetzten Wert umkopieren */
				pAnalogIO->ActValue = SetValue;
				
				return 0;
			}
		}
	}
	return 1;
}
