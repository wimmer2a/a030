(**********************************************************************************
 * Copyright: Bernecker + Rainer
 * Author:    pertlw
 * Created:   March 31, 2016/3:05 PM 
 **********************************************************************************)
(**********************************************
Mainstructure
**********************************************)

TYPE
	StressMainType : 	STRUCT  (*Mainstructure*)
		IndexBinding : UDINT; (*index for the for loop to greate  changing variables for the Bindings*)
		Index : UDINT; (*index for the for loop the generate CPU usage*)
		MaxIndex : UDINT; (*maximal index for the for loop the generate CPU usage*)
		BindingArray : ARRAY[0..500]OF USINT; (*Arrary for creating Bindings*)
	END_STRUCT;
END_TYPE
