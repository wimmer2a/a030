
FUNCTION ExportHwModuleList : UINT
	VAR_INPUT
		pFileName : UDINT;
		pDevice : UDINT;
		pStyleSheetFileName : UDINT;
		Option : UDINT;
	END_VAR
END_FUNCTION

FUNCTION ExportSwModuleList : UINT
	VAR_INPUT
		pFileName : UDINT;
		pDevice : UDINT;
		pStyleSheetFileName : UDINT;
		Option : UDINT;
	END_VAR
END_FUNCTION

FUNCTION GetCpuType : UINT (*CPU Type ermitteln*)
	VAR_INPUT
		pCpuType : UDINT;
	END_VAR
END_FUNCTION

FUNCTION GetRuntimeVersion : UINT (*Aktuelle Runtime Version ermittlen*)
	VAR_INPUT
		pVersionString : UDINT;
	END_VAR
END_FUNCTION

FUNCTION IsBufferEmpty : UINT (*Ist der Logbuffer leer? (ERR_LOG_BUFFER_NOT_EMPTY/ERR_LOG_BUFFER_EMPTY)*)
	VAR_INPUT
		Ident : UDINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogCyclic : UINT (*Zyklisches Behandlung des LogFile*)
	VAR_INPUT
		Ident : UDINT;
		pOption : UDINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogEntry : UINT (*Erstellt LogFile-Einträge*)
	VAR_INPUT
		Ident : UDINT;
		EntryType : USINT;
		pText : UDINT;
		DateTime : DATE_AND_TIME;
		TaskClass : USINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogOpenFile : UINT (*Erstellt ein neues Logfile*)
	VAR_INPUT
		pFileName : UDINT;
		pDevice : UDINT;
		Option : UDINT;
		Ident : UDINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogNewFile : UINT (*Erstellt ein neues Logfile*)
	VAR_INPUT
		pFileName : UDINT;
		pDevice : UDINT;
		pInfoStruct : UDINT;
		Option : UDINT;
		Ident : UDINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogInitialisation : UINT (*Allokiert den benötigten Speicher*)
	VAR_INPUT
		BufferSizePerTaskClass : UDINT;
		pIdent : UDINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogMonitor : UDINT
	VAR_INPUT
		Ident : UDINT;
	END_VAR
END_FUNCTION

FUNCTION TestLogFileClose : UINT (*File abschließen*)
	VAR_INPUT
		Ident : UDINT;
	END_VAR
END_FUNCTION

{REDUND_UNREPLICABLE} FUNCTION_BLOCK ModuleIDtoProductName (*Wandelt ModulID(UINT) in ModulBezeichnung(STRING) um *) (*$GROUP=User*)
	VAR_INPUT
		enable : {REDUND_UNREPLICABLE} BOOL;
		ModuleID : {REDUND_UNREPLICABLE} UINT;
	END_VAR
	VAR_OUTPUT
		status : {REDUND_UNREPLICABLE} UINT;
		ProductName : {REDUND_UNREPLICABLE} STRING[30];
	END_VAR
END_FUNCTION_BLOCK

FUNCTION GetTestResult : UINT (*Testergebnis ermitteln*) (*$GROUP=User*)
	VAR_INPUT
		Ident : UDINT;
	END_VAR
END_FUNCTION

FUNCTION IsFileClosed : UINT (*Ist da Logfile bereits geschlossen? (FileClose)*)
	VAR_INPUT
		pIdent : UDINT;
	END_VAR
END_FUNCTION

FUNCTION IsTestcaseOpen : UINT (*ist der Testcase geöffnet? (LOG_TYPE_TESTCASE_START)*) (*$GROUP=User,$CAT=User,$GROUPICON=User.png,$CATICON=User.png*)
	VAR_INPUT
		pIdent : UDINT;
	END_VAR
END_FUNCTION
