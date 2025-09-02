(*********************************************************************************
 * Copyright: Bernecker + Rainer
 * Author:    pertlw
 * Created:   March 31, 2016/3:05 PM 
 *********************************************************************************
		cyclic stress test task is used to generat plc usage
**********************************************************************************)

PROGRAM _CYCLIC
	StressMain;
	
	(*************************************
	**  FOR loop TO generate plc usage **
	(***************************************)
	

		FOR StressMain.Index := 0 TO StressMain.MaxIndex BY 1 DO
		// PLC usage
	END_FOR;	
	
	
		
	(***************************************)
	(*****for loop to genrate Bindings******)
	(***************************************)
	
	FOR StressMain.IndexBinding := 0 TO MAXBINDING DO
	 
		StressMain.BindingArray[StressMain.IndexBinding] := StressMain.BindingArray[StressMain.IndexBinding] + 1;

	END_FOR;
	
	 
END_PROGRAM
