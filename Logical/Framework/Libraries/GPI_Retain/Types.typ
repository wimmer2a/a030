
TYPE
	GPI_RetainVar_intern_Step_typ : 	STRUCT 
		Text : STRING[80];
		No : USINT;
	END_STRUCT;
	GPI_RetainVar_intern_WR_List_typ : 	STRUCT 
		StartAdr : UDINT;
		CntElement : UINT;
		ElementSize : UINT;
	END_STRUCT;
	GPI_RetainVar_intern_Write_typ : 	STRUCT 
		Step : GPI_RetainVar_intern_Step_typ;
		FileDelete_0 : FileDelete;
		FileCreate_0 : FileCreate;
		FileWrite_0 : FileWrite;
		FileClose_0 : FileClose;
		WriteBufferOffset : UDINT;
		FileBuffer : ARRAY[0..GPI_RETAIN_INTERNAL_FILEBUFFER]OF USINT;
		bVarNameFound : BOOL;
		VarNameList : GPI_RetainVar_intern_WR_List_typ;
	END_STRUCT;
	GPI_RetainVar_intern_Read_typ : 	STRUCT 
		Step : GPI_RetainVar_intern_Step_typ;
		FileOpen_0 : FileOpen;
		FileRead_0 : FileRead;
		FileClose_0 : FileClose;
		FileBuffer : ARRAY[0..GPI_RETAIN_INTERNAL_FILEBUFFER]OF USINT;
		StartIndex : UDINT;
	END_STRUCT;
	GPI_RetainVar_intern_VarList_typ : 	STRUCT 
		PvName : STRING[160];
		Address : UDINT;
	END_STRUCT;
	GPI_RetainVar_intern_typ : 	STRUCT 
		Write : GPI_RetainVar_intern_Write_typ;
		Read : GPI_RetainVar_intern_Read_typ;
		VarList : GPI_RetainVar_intern_VarList_typ;
	END_STRUCT;
	GPI_RetainVar_Status_typ : 	STRUCT 
		bReadOk : BOOL;
	END_STRUCT;
	GPI_RetainVar_typ : 	STRUCT 
		Ident : UDINT;
		FileName : STRING[80];
		VarName : ARRAY[0..GPI_RETAIN_MAX_VAR_CNT]OF STRING[80];
		VarCnt : USINT;
		Status : GPI_RetainVar_Status_typ;
	END_STRUCT;
END_TYPE
