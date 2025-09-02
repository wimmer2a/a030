/********************************************************************
 * Programm: TestcaseSample_AnsiC
 * Datei: TestcaseSample_AnsiC.c
 * Autor: GPI
 * Erstellt: 27.10.2021
 ********************************************************************
 * Versionshistory:
 * ------------------------------------------------------------------
 * x.xx.x	| user			|
 *			|				|
 * 			|				|
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif


/********************************************************************************/
/* Initialisierung																*/
/********************************************************************************/
void _INIT Program_Init( void )
{
	/********************************************************/
	/* Testsettings											*/
	/********************************************************/
	/* Name des Tests */
	brsstrcpy( (UDINT)&TestControl.Settings.Name, "TestcaseSample" );	// MANUAL CONFIGURATION
	/* Test darf Parallel gestartet werden */
	TestControl.Settings.bParallelUsePossible = 0;						// MANUAL CONFIGURATION
	/********************************************************/
	
	/******************************************************************************/
	/* Initialisation of REATAIN-Variables, which are controlled by GPI-Framework */
	/* the value of the variables are saved in a file, in front of a Reboot, 	  */
	/* executed by GPI-Framework or an testcase start / end 					  */
	/* The values are not saved during 											  */
	/*	-> page fault															  */
	/*	-> powerfail triggered by user											  */
	/*	-> restart triggered by user 											  */
	/******************************************************************************/
	Status = GPI_RetainAddVar( gRetainVar.Ident, (UDINT)"TestcaseSa:TestControl.Status.ActCntRepeat"); 		// MANUAL CONFIGURATION (insert your correct Taskname)
	
	/********************************************************/
	/* Test registrieren									*/
	/********************************************************/
	/* Test am System anmelden */
	GPI_SeqRegTestCase_0.Enable = 1;
	GPI_SeqRegTestCase_0.Ident =  gGPI_TestSequenceIdent;
	GPI_SeqRegTestCase_0.pCaseData = (UDINT)&TestControl;
	GPI_SeqRegTestCase_0.DataLen = sizeof(TestControl);
	GPI_SeqRegTestCase_0.bOverwriteExist = gTestConfig.TestCase.bOverWriteExisting;
	GPI_SeqRegTestCase(&GPI_SeqRegTestCase_0);
}

/********************************************************************************/
/* Zyklischer Teil																*/
/********************************************************************************/
void _CYCLIC Program_Cyclic( void )
{

	GPI_SeqTestCaseControl_0.Enable = 1;
	GPI_SeqTestCaseControl_0.Ident = gGPI_TestSequenceIdent;
	GPI_SeqTestCaseControl_0.RegIdent = GPI_SeqRegTestCase_0.RegIdent;
	brsstrcpy( (UDINT)&GPI_SeqTestCaseControl_0.Version, (UDINT)"V1.0" );
	GPI_SeqTestCaseControl(&GPI_SeqTestCaseControl_0);
	
/*##################################################################*/
/* START of DESCRIPITON PART , EDIT or DELETE the following section	*/	
/*##################################################################*/
	
	/* Functionblock is ok */
	if( GPI_SeqTestCaseControl_0.Status == 0 )
	{
		/* Start command is set -> Start the Testroutine */
		if( GPI_SeqTestCaseControl_0.Command.bStart == 1 )
		{
			/* Test Routine is started */
			// GPI_SeqTestCaseControl_0.State.bRunning = 1;
			
			// if GPI_SeqTestCaseControl_0.State.bRunning is set to 1, 
			// the GPI_SeqTestCaseControl_0.Command.bStart will be cleared, and the testcase is ready for a other command
	
			// START YOUR TESTCODE/ROUTINE
			// is the testroutine completed/finished, set GPI_SeqTestCaseControl_0.State.bRunning to 0 and GPI_SeqTestCaseControl_0.State.bFinished to 1
			
		}
		/* reset command is set -> Reset the Testroutine */
		else if( GPI_SeqTestCaseControl_0.Command.bReset == 1 )
		{
			// RESET YOUR TESTCODE/ROUTINE (counter / step variables / ... )
			// e.g.
			// StepVar = 0;
			// Counter = 0;
			
			// when your reset routine is done, set the bTestIsReseted to 1
			// e.g. at this point
			// GPI_SeqTestCaseControl_0.State.bReseted = 1;	
			// if GPI_SeqTestCaseControl_0.State.bReseted is set to 1, 
			// the GPI_SeqTestCaseControl_0.Command.bReset will be cleared, and the testcase is ready for a other command
		}
		/* Stop command is set -> Stop the Testroutine */
		else if( GPI_SeqTestCaseControl_0.Command.bStop == 1 )
		{	
			// the testcase is called for the last time (basically like a normal test finished, but an error stop) 
			
			// STOP/CANCEL YOUR TESTCODE/ROUTINE (if possible)
			// STOP/CANCEL YOUR TESTCODE/ROUTINE (if possible)
		
			// is the testroutine stopped/canceled, set GPI_SeqTestCaseControl_0.State.bRunning to 0 and GPI_SeqTestCaseControl_0.State.bFinished to 1,
			// the GPI_SeqTestCaseControl_0.Command.bStop will be cleared, and the testcase is ready for a other command
		
		}
		/* Pause command is set -> Pause the Testroutine */
		else if( GPI_SeqTestCaseControl_0.Command.bPause == 1 )
		{	
			// PAUSE YOUR TESTCODE/ROUTINE (if possible)
			// PAUSE YOUR TESTCODE/ROUTINE (if possible)
		
			// interrupt your testroutine (if possible) as long as GPI_SeqTestCaseControl_0.Command.bPause is set
			// if you paused your test, set GPI_SeqTestCaseControl_0.State.bPaused to 1, as long as you paused the test
		}
	}
	
/*##################################################################*/
/* END of DESCRIPITON PART											*/	
/*##################################################################*/

/*##############################################################*/
/* START of SAMPLE CODE, EDIT or DELETE the following section	*/	
/*##############################################################*/

	/* Functionblock is ok */
	if( GPI_SeqTestCaseControl_0.Status == 0 )
	{
		switch( StepNo )
		{
			/* wait for test start */
			case 0:
				
				/* Start command is set -> Start the Testroutine */
				if( GPI_SeqTestCaseControl_0.Command.bStart == 1 )
				{
					/* Test Routine is started */
					GPI_SeqTestCaseControl_0.State.bRunning = 1;
					
					/* next step */
					StepNo = 1;
				}
				break;
		
			/*  addition test */
			case 1:
				
				Var1 = 2;
				
				/* Logging is possible */
				if( GPI_SeqTestCaseControl_0.bLoggingReady == 1 )
				{
					if (Var1 == 2 )
					{
						/* result is correct - create entry in logfile */
						GPI_SeqTestCaseControl_0.Logging.Type = InfoLog;
						/* Text */
						brsstrcpy( (UDINT)&GPI_SeqTestCaseControl_0.Logging.Text, (UDINT)"Value = 2 is correct -> PASS");
					}
					else
					{
						/* result is wrong - create entry in logfile */
						GPI_SeqTestCaseControl_0.Logging.Type = ErrorLog;
						/* Text */
						brsstrcpy( (UDINT)&GPI_SeqTestCaseControl_0.Logging.Text, (UDINT)"Value != 2 is wrong -> FAIL");
					}
					/* change trigger value */
					GPI_SeqTestCaseControl_0.Logging.WriteTrigger++;

				}
				
				/* Test Routine is finished */
				GPI_SeqTestCaseControl_0.State.bRunning = 0;
				GPI_SeqTestCaseControl_0.State.bFinished = 1;
				
				/* goto start case */
				StepNo = 0;
							
				break;
				
		}
	}
		
/*##############################################################*/
/* END of SAMPLE CODE											*/	
/*##############################################################*/
		
}
