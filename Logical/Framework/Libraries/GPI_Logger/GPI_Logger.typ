
TYPE
	INFO_STRUCT_typ : 	STRUCT 
		AS_Version : STRING[20]; (*Studio Version*)
		AS_WorkingVersion : STRING[20]; (*Studio Version*)
		WindowsLanguage : STRING[40];
		WindowsVersion : STRING[40]; (*Windows Version*)
		XSL_FileName : STRING[80]; (*Name des XSL-Files*)
		Tester : STRING[80]; (*Name des Testers*)
		Description : STRING[320]; (*Kurzbeschreibung des Tests*)
		CPU_Type : STRING[80]; (*CPU Type*)
		Version : STRING[10]; (*Runtime Version*)
	END_STRUCT;
	LOG_OPTION_STRUCT_typ : 	STRUCT 
		pFaultSumIdent : UDINT; (*Ident von FaultSummaryInit*)
		pTestSumIdent : UDINT; (*Ident von TestSummaryInit*)
	END_STRUCT;
	MONITOR_typ : 	STRUCT 
		Text : ARRAY[0..6]OF STRING[120];
	END_STRUCT;
	RebootInitReason_Enum : 
		(
		UNKNOWN := -1,
		WARMSTART := 1,
		COLDSTART := 2,
		DOWNLOAD := 3
		);
	RebootTime_typ : 	STRUCT 
		DT_RunMode : UDINT;
		DT_Restart : UDINT;
		InitReason : RebootInitReason_Enum;
		RebootTime_s : UDINT;
		PowerfailCorrValue_ms : UDINT;
		RebootType : UINT;
	END_STRUCT;
	RebootType_Enum : 
		(
		REBOOT_UNKNOWN := 0,
		REBOOT_WARMSTART := 1,
		REBOOT_COLDSTART := 2,
		REBOOT_POWERFAIL := 3
		);
END_TYPE
