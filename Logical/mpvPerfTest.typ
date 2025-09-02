
TYPE
	gmpvPerfTest_typ : 	STRUCT 
		T_PageChangeNew : gmpvPerfTest_T_PageChangeNew_typ;
	END_STRUCT;
	T_PageChangeNew_stresslevel : 	STRUCT 
		level : USINT;
		testMe : BOOL;
	END_STRUCT;
	gmpvPerfTest_T_PageChangeNew_typ : 	STRUCT 
		PAGE_CYCLES : USINT;
		stresslevel : ARRAY[0..2]OF T_PageChangeNew_stresslevel;
		Client_testMe : ARRAY[0..19]OF BOOL;
		ServerIsClient : BOOL;
	END_STRUCT;
END_TYPE
