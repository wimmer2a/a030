
TYPE
	mpvClient_typ : 	STRUCT 
		name : STRING[80];
		page : ARRAY[0..PAGES_MAX]OF page_typ;
		testMe : BOOL;
		ioAlias : USINT;
		sensor : UINT;
		stressLevel : ARRAY[0..2]OF USINT;
	END_STRUCT;
	page_typ : 	STRUCT 
		name : STRING[80];
		buttonCoords : ARRAY[0..1]OF STRING[80];
		testMe : BOOL;
		class : STRING[80];
		result : result_typ;
	END_STRUCT;
	result_typ : 	STRUCT 
		averageValue : DINT;
		cpuLoad : UDINT;
		measureValue : ARRAY[0..PAGE_CYCLES_MAX]OF DINT;
	END_STRUCT;
	stressLevel_typ : 	STRUCT 
		testMe : BOOL;
		level : USINT;
		mpvClient : ARRAY[0..CLIENTS_MAX]OF mpvClient_typ;
	END_STRUCT;
	testInfo_typ : 	STRUCT 
		AS_Version : STRING[80];
		AR_Version : STRING[80];
		MappView_Version : STRING[80];
		Project_TFS_Changeset : STRING[80];
		T50_Image_Version : STRING[80];
		T30_Image_Version : STRING[80];
		MP7150_Image_Version : STRING[80];
		MP7151_Image_Version : STRING[80];
		PPC_Windows_Version : STRING[80];
		PPC_Chrome_Version : STRING[80];
		Testcase_Version : STRING[80];
	END_STRUCT;
END_TYPE
