/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Program: Config_Template
 * File: Config_Template.c
 * Author: user
 ********************************************************************
 * Implementation of program Config_Template
 ********************************************************************/

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT SystemConfigInit(void)
{
	/******************************************************************************************/
	/* IF, ueber welche das Testnetzwerk erreichbar ist,zB IF2(Ethernet) oder IF3 (Powerlink) */
	/******************************************************************************************/
//	brsstrcpy( (UDINT)&gTestConfig.TestNetworkIf, (UDINT)"IF2" );						// Default: IF2 -> otherwise configure this parameter manually
	/* IP-Adresse des Masters */
//	brsstrcpy( (UDINT)&gTestConfig.MasterIP, (UDINT)"xxx.xxx.xxx.xxx" );				// configure this parameter manually
	brsstrcpy( (UDINT)&gTestConfig.MasterHostName, (UDINT)"" );							// configure this parameter manually
	/* eindeutiger Name der TestCPU zur Identifikationen am Master */
	brsstrcpy( (UDINT)&gTestConfig.CpuName, (UDINT)"xxxxx" );							// configure this parameter manually
			
	/*******************************************************************************************/
	/* Filedevice auf dieser CPU, auf welchem alle Daten gespeichert werden (root-Verzeichnis) */
	/*******************************************************************************************/
//	brsstrcpy( (UDINT)&gTestConfig.FileDeviceName, (UDINT)"root" );						// Default: root -> otherwise configure this parameter manually
//	brsstrcpy( (UDINT)&gTestConfig.FileDeviceParameter, (UDINT)"/DEVICE=F:\\" );		// Default: /DEVICE=F:\\ -> otherwise configure this parameter manually
	/* Ordner, in welchem die durch den Test erstellte Files liegen sollten */
//	brsstrcpy( (UDINT)&gTestConfig.LogDir, (UDINT)"LogFiles" );							// Default: LogFiles -> otherwise configure this parameter manually
		
	/************************************************************************************************************************/
	/* Verhalten der Testcases																								*/
	/************************************************************************************************************************/
	/* Testcases sollen bereits registriert Tests ersetzten ( hilfreich bei der Testerstellung) */
//	gTestConfig.TestCase.bOverWriteExisting = 0;									// Default: 1 -> otherwise configure this parameter manually
	/* Testcases duerfen parallel gestartet werden */
//	gTestConfig.TestCase.bParallelRun = 1;											// Default: 0 -> otherwise configure this parameter manually
	
	/************************************************************************************************************************/
	/* Freier Speicher auf der CF 																							*/
	/************************************************************************************************************************/
	/* Mindestgroesse des freien Speicher(Byte) auf der CF bzw am Filedevice (gTestConfig.FileDeviceParameter) 
		0 -> Abfrage deaktiviert */
//	gTestConfig.MemCheck.MinMemSize = 10000000;										// Default: 0 -> otherwise configure this parameter manually

	/************************************************************************************************************************/
	/* Anzahl Testcases																										*/
	/************************************************************************************************************************/
	/* Anzahl verschiedener Testcases auf der TestCPU */
//	gTestConfig.AdditionalSettings.MaxCntTestcases = 50;							// Default: 50 -> otherwise configure this parameter manually

	/************************************************************************************************************************/
	/* TestCPU ist nur SupportCPU																							*/
	/************************************************************************************************************************/
//	gTestConfig.bIsSupportCpu = 0;													// Default: 0 -> otherwise configure this parameter manually




#ifdef SAMPLE_CODE

	/* Der nachfolgende Codeblock soll zeigen, wie man versionsabhaengige Grenzwerte realisieren kann */
	
	/* Runtime Version ermitteln */
	GetRuntimeVersion( (UDINT)&gInfoStruct.Version);	
	
	if( GPI_CmpActAR((UDINT)"6.0.0.999") == GPI_UTIL_RESULT_ACT_AR_LOWER )
	{
		gMemoryTest.T_FreeMem.Config.DRAM.MaxMemSize = 101547464;							//0...keine Pruefung
		gMemoryTest.T_FreeMem.Config.DRAM.MaxMemSizeTolerance = 1;
		gMemoryTest.T_FreeMem.Config.DRAM.InitialMeasurement.SetValueUsedMem = 57286956; 	//0...keine Pruefung
		gMemoryTest.T_FreeMem.Config.DRAM.InitialMeasurement.Tolerance = 2;
		gMemoryTest.T_FreeMem.Config.DRAM.CyclicMeasurement.SetValueUsedMem = 64020604;		//0...keine Pruefung 
		gMemoryTest.T_FreeMem.Config.DRAM.CyclicMeasurement.Tolerance = 2;
	}
	else if( GPI_VersionRange((UDINT)&gInfoStruct.Version, (UDINT)"6.0.1.0", (UDINT)"6.0.99.0", GPI_UTIL_FORMAT_AR_6) == GPI_UTIL_RESULT_VERSION_IN_RANGE )
	{
		gMemoryTest.T_FreeMem.Config.DRAM.MaxMemSize = 134217728;							//0...keine Pruefung
		gMemoryTest.T_FreeMem.Config.DRAM.MaxMemSizeTolerance = 1;
		gMemoryTest.T_FreeMem.Config.DRAM.InitialMeasurement.SetValueUsedMem = 105641040; 	//0...keine Pruefung
		gMemoryTest.T_FreeMem.Config.DRAM.InitialMeasurement.Tolerance = 5;
		gMemoryTest.T_FreeMem.Config.DRAM.CyclicMeasurement.SetValueUsedMem = 106465616;  	//0...keine Pruefung 
		gMemoryTest.T_FreeMem.Config.DRAM.CyclicMeasurement.Tolerance = 5;
	}
	else
	{
		gMemoryTest.T_FreeMem.Config.DRAM.MaxMemSize = 601547464;							//0...keine Pruefung
		gMemoryTest.T_FreeMem.Config.DRAM.MaxMemSizeTolerance = 1;
		gMemoryTest.T_FreeMem.Config.DRAM.InitialMeasurement.SetValueUsedMem = 2209012;	 	//0...keine Pruefung
		gMemoryTest.T_FreeMem.Config.DRAM.InitialMeasurement.Tolerance = 2;
		gMemoryTest.T_FreeMem.Config.DRAM.CyclicMeasurement.SetValueUsedMem = 1714868;  	//0...keine Pruefung 
		gMemoryTest.T_FreeMem.Config.DRAM.CyclicMeasurement.Tolerance = 2;
	}

#endif	
					
}

void _CYCLIC SystemConfigCyclic(void)
{
	/* TODO: Add code here */
}

void _EXIT SystemConfigExit(void)
{
	/* TODO: Add code here */
}
