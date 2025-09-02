
TYPE
	result_typ : 	STRUCT 
		averageValue : DINT;
		description : STRING[80];
		cpuLoadSet : UDINT;
		cpuLoadCurrent : UDINT;
		measureValue : ARRAY[0..MAX_PAGE_CYCLES]OF DINT;
	END_STRUCT;
END_TYPE
