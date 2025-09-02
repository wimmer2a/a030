(********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_ARLog
 * File: GPI_ARLog.typ
 * Author: GPI
 * Created: June 20, 2013
 ********************************************************************
 * Data types of library GPI_ARLog
 ********************************************************************)

TYPE
	INTERN_STEP_typ : 	STRUCT 
		No : UINT;
		Text : STRING[80];
	END_STRUCT;
	INTERN_DELETE_AR_LOG_typ : 	STRUCT 
		DirInfo_0 : DirInfo;
		DevLink_0 : DevLink;
		FileDelete_0 : FileDelete;
		DevUnlink_0 : DevUnlink;
		DevCnt : USINT;
		DeviceStr : ARRAY[0..7]OF STRING[80];
		Logger : ARRAY[0..19]OF INTERN_DELETE_AR_LOGNAME_typ;
	END_STRUCT;
	INTERN_DELETE_AR_LOGNAME_typ : 	STRUCT 
		bDelete : BOOL;
		FileName : STRING[80];
	END_STRUCT;
END_TYPE
