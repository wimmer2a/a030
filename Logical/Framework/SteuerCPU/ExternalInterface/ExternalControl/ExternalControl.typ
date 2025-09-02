
TYPE
	ReceiveData_typ : 	STRUCT 
		Version : STRING[80];
		User : STRING[80];
		Cmd : STRING[80];
		CpuName : STRING[80];
		IoName : STRING[80];
		SetupName : STRING[80];
		RepeatCnt : STRING[80];
		RepeatMode : STRING[80];
		CmdData0 : STRING[80];
		CmdData0Value : DINT;
		CmdData1 : STRING[80];
		CmdData1Value : DINT;
		CmdStep : USINT;
	END_STRUCT;
END_TYPE
