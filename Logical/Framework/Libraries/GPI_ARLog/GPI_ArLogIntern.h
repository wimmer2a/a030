/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_ARLog
 * File: GPI_ArLogIntern.h
 * Author: GPI
 * Created: August 7, 2016
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_ARLog.h"
		

#define NUM_TASK_CLASSES 8

typedef struct
{
	UDINT	AdrNewEntry;
	UDINT	AdrLastWriteEntry;
	UDINT	AdrLastEntryForRestart;
	UDINT	BufferStartAdr;
	UDINT	BufferEndAdr;
}GPI_ARLOG_TASK_CLASS_typ;

typedef struct
{
	ArEventLogIdentType			LogIdent;
	UDINT						AdrFileWriteBuffer;
	UDINT						Time;
	USINT						WriteTaskClass;
	BOOL						bWriteLoggerEntry;
	ArEventLogWrite_typ			ArEventLogWrite_0;
	GPI_ARLOG_TASK_CLASS_typ	TaskClass[NUM_TASK_CLASSES];
}GPI_ARLOG_HEADER_typ;



