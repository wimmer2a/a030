(********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_ARLog
 * File: GPI_ARLog.fun
 * Author: GPI
 ********************************************************************
 * Functions and function blocks of library GPI_ARLog
 ********************************************************************)

FUNCTION_BLOCK DeleteArLog (*Logger löschen*) (*$GROUP=User*)
	VAR_INPUT
		enable : {REDUND_UNREPLICABLE} BOOL;
		ArLogSystem : {REDUND_UNREPLICABLE} BOOL;
		ArLogUser : {REDUND_UNREPLICABLE} BOOL;
		ArLogSafety : {REDUND_UNREPLICABLE} BOOL;
		ArLogFieldbus : {REDUND_UNREPLICABLE} BOOL;
		ArLogRedundancy : {REDUND_UNREPLICABLE} BOOL;
		ArLogMapp : {REDUND_UNREPLICABLE} BOOL;
		ArLogGmc : {REDUND_UNREPLICABLE} BOOL;
		ArLogConnectivity : {REDUND_UNREPLICABLE} BOOL;
		ArLogTextSystem : {REDUND_UNREPLICABLE} BOOL;
		ArLogUnitSystem : {REDUND_UNREPLICABLE} BOOL;
		ArLogAccessSecurity : {REDUND_UNREPLICABLE} BOOL;
		ArLogFirewall : {REDUND_UNREPLICABLE} BOOL;
		ArLogMotion : {REDUND_UNREPLICABLE} BOOL;
		ArLogVisualisation : {REDUND_UNREPLICABLE} BOOL;
		ArLogDiag : {REDUND_UNREPLICABLE} BOOL;
	END_VAR
	VAR_OUTPUT
		status : {REDUND_UNREPLICABLE} UINT;
	END_VAR
	VAR
		Step : {REDUND_UNREPLICABLE} INTERN_STEP_typ;
		i : USINT;
	END_VAR
END_FUNCTION_BLOCK

{REDUND_UNREPLICABLE} FUNCTION_BLOCK GPI_ArLogCreate (*eigenen Logger erzeugen ( nur im InitUp verwenden )*) (*$GROUP=User,$CAT=User,$GROUPICON=User.png,$CATICON=User.png*)
	VAR_INPUT
		enable : {REDUND_UNREPLICABLE} BOOL;
		pName : {REDUND_UNREPLICABLE} UDINT;
		BufferSizePerTaskClass : {REDUND_UNREPLICABLE} UDINT;
	END_VAR
	VAR_OUTPUT
		status : {REDUND_UNREPLICABLE} DINT;
		ident : {REDUND_UNREPLICABLE} UDINT;
	END_VAR
END_FUNCTION_BLOCK

FUNCTION GPI_ArLogWriteEntryEx : UINT
	VAR_INPUT
		Ident : UDINT;
		LogLevel : UDINT;
		ErrorNo : UINT;
		pEnteredBy : UDINT;
		pText : UDINT;
		DateTime : DATE_AND_TIME;
	END_VAR
END_FUNCTION

FUNCTION GPI_ArLogWriteEntry : UINT
	VAR_INPUT
		Ident : UDINT;
		LogLevel : UDINT;
		ErrorNo : UINT;
		pText : UDINT;
		DateTime : DATE_AND_TIME;
	END_VAR
END_FUNCTION

FUNCTION GPI_ArLogBufferEmpty : UINT
	VAR_INPUT
		Ident : UDINT;
	END_VAR
END_FUNCTION

{REDUND_UNREPLICABLE} FUNCTION_BLOCK GPI_ArLogCyclic
	VAR_INPUT
		enable : {REDUND_UNREPLICABLE} BOOL;
		Ident : {REDUND_UNREPLICABLE} UDINT;
	END_VAR
	VAR_OUTPUT
		status : {REDUND_UNREPLICABLE} UINT;
	END_VAR
END_FUNCTION_BLOCK
