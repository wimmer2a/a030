/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: Log_intern.h
 * Author: user
 * Created: October 23, 2007
 *******************************************************************/

#include <bur/plctypes.h>
#include <fileio.h>
#include "GPI_logger.h"
		
#define	ERR_LOG_NO_ERROR			(0)




#define ERR_LOG_BUSY				(65535)

#define NUM_TASK_CLASSES	(8)

#define	FILE_WRITE_BUFFER		(1000)

#define LOG_SUMMARY_BUFFER_SIZE (200)

#define CLOSE_MARK_PASS		"PClose"
#define	CLOSE_MARK_FAIL		"FClose"
#define	CLOSE_MARK_LEN		(6)

enum{
		WAIT = 0,
		CREATE_FILE_ENTRY,
		FILE_WRITE,
		OPEN_FILE,
		CREATE_FILE,
		READ_FILE,
		CREATE_FILE_ENTRY_NAME,
		CREATE_FILE_ENTRY_RESULT,
		CREATE_FILE_ENTRY_FINISH,
};

enum{	
	LOG_TASK_CLASS_1 = 0,
	LOG_TASK_CLASS_2,
	LOG_TASK_CLASS_3,
	LOG_TASK_CLASS_4,
	LOG_TASK_CLASS_5,
	LOG_TASK_CLASS_6,
	LOG_TASK_CLASS_7,
	LOG_TASK_CLASS_8,
};

typedef struct
{
	USINT	No;
	STRING	Text[80];
}STEP_INTERN_typ;

typedef struct
{
	UDINT	AdrNewEntry;
	UDINT	AdrLastWriteEntry;
	UDINT	AdrLastEntryForRestart;
	UDINT	BufferStartAdr;
	UDINT	BufferEndAdr;
}LOG_TASK_CLASS_typ;

typedef struct FILE_WRITE_typ
{
	UDINT			AdrFileWriteBuffer;
	STEP_INTERN_typ	Step;
	UDINT			Time;
	USINT			TaskClass;
	BOOL			TestCaseFailed;
	BOOL			TestFailed;
	BOOL			TestcaseIsOpen;
	BOOL			Close;
	FileWrite_typ	LogFileWrite;
}FILE_WRITE_typ;

typedef struct NEW_LOG_FILE_typ
{
	STEP_INTERN_typ		Step;
	FileCreate_typ		LogFileCreate;
	FileDelete_typ		LogFileDelete;	
	FileWrite_typ		LogFileWrite;	
}NEW_LOG_FILE_typ;

typedef struct OPEN_LOG_FILE_typ
{
	STEP_INTERN_typ		Step;
	FileOpen_typ		LogFileOpen;
	FileRead_typ		LogFileRead;
	FileWrite_typ		LogFileWrite;
}OPEN_LOG_FILE_typ;

typedef struct
{
	USINT				Pos;
	MONITOR_typ			Data;
}LOG_MONITOR_typ;

typedef struct
{
	UDINT				FileIdent;
	UDINT				FileOffset;
	BOOL				bTestcaseIsOpen;
	UDINT				BufferFullErrorCnt;
	STRING				InternalLogEntry[160];
	NEW_LOG_FILE_typ	NewFile;	
	OPEN_LOG_FILE_typ	OpenFile;	
	FILE_WRITE_typ		Write;
	FileClose_typ		FileClose_0;
	LOG_MONITOR_typ		Monitor;
	LOG_TASK_CLASS_typ	TaskClass[NUM_TASK_CLASSES];
	UDINT				Adr_gRebootTime;
	UDINT				Len_gRebootTime;
}LOG_HEADER_typ;

typedef struct
{
	USINT				Step;
	FileClose_typ		FileClose_0;
	FileOpen_typ		FileOpen_0;
	FileWrite_typ		FileWrite_0;
	FileRead_typ		FileRead_0;
	USINT				TestCaseName[50];
	USINT				TestCaseResult;
	USINT				TmpBuffer[LOG_SUMMARY_BUFFER_SIZE];
	USINT				WriteBuffer[LOG_SUMMARY_BUFFER_SIZE];
	UDINT				FileOffset;
	BOOL				Close;
}SUMMARY_HEADER_typ;

typedef struct
{
	USINT			EntryType;
	DATE_AND_TIME	DateTime;
}BUFFER_DATA_typ;

