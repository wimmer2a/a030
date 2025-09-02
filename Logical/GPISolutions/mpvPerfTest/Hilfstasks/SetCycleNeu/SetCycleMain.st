(********************************************************************
 * COPYRIGHT -- Bernecker + Rainer
 ********************************************************************
 * Program: gMpvPerfTest.T_PageChange.SetCycle
 * File: setCycleCyclic.st
 * Author: vogls
 * Created: June 17, 2016
 ********************************************************************
 * Implementation of program gMpvPerfTest.T_PageChange.SetCycle
 * For 100ms Task Class
  
 * Achtung:
	Variablen maxloopCnt_Limit, D_part, P_part manuell festlegen,
	damit der Task auf der entsprechenden CPU funktioniert.
	ca.: P_part = 10 x D_part
	
	APC910:		P_Part = 500,	D_Part = 50,	maxloopCnt_Limit = 1000000;
	APC2100:	P_Part = 500,	D_Part = 50,	maxloopCnt_Limit =  500000;
	X20CP1583:	P_Part = 100,	D_Part = 10,	maxloopCnt_Limit =  100000;

 ********************************************************************)

PROGRAM _INIT

	gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt := 1000;
	gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad := 0;
	IdleRate := 100;
	
	gMpvPerfTest.T_PageChange.SetCycle.D_Part	:= 5;
	gMpvPerfTest.T_PageChange.SetCycle.P_Part	:= 50;
	gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit := 500000;
		
	LogIdleShow_0.enable	:= TRUE;
	LogIdleShow_0.measurementLevel	:= 10;  //10
	LogIdleShow_0.measurementPeriod	:= 100;
	
	//IF APC910
	IF ModuleID = 55002 THEN
		gMpvPerfTest.T_PageChange.SetCycle.D_Part := 200;
		gMpvPerfTest.T_PageChange.SetCycle.P_Part := 2000;
		gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit := 12000000;
	//IF APC2100
	ELSIF ModuleID = 58817 THEN
		gMpvPerfTest.T_PageChange.SetCycle.D_Part := 200;
		gMpvPerfTest.T_PageChange.SetCycle.P_Part := 2000;
		gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit := 5000000;
	//IF X20CP1583
	ELSIF ModuleID = 54363 THEN
		gMpvPerfTest.T_PageChange.SetCycle.D_Part := 50;
		gMpvPerfTest.T_PageChange.SetCycle.P_Part := 500;
		gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit := 1000000;
	//IF X20CP1381
	ELSIF ModuleID = 58205 THEN
		gMpvPerfTest.T_PageChange.SetCycle.D_Part := 5;
		gMpvPerfTest.T_PageChange.SetCycle.P_Part := 50;
		gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit := 100000;	
	//IF X20CP1585
	ELSIF ModuleID = 50094 THEN
		gMpvPerfTest.T_PageChange.SetCycle.D_Part := 50;
		gMpvPerfTest.T_PageChange.SetCycle.P_Part := 500;
		gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit := 2000000;	//3000000		
	END_IF;	
	
END_PROGRAM


PROGRAM _CYCLIC
	
	(*** maximum set cpu load should be 90% ***)
	IF gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad > 90 THEN
 		gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad := 90;
	END_IF;	
	
	IF ModuleID = 58205 AND gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad > 11 THEN
		gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad := 11;
	END_IF
		
	(*** get Idle Time and calculate cpu load ***)	
	LogIdleShow_0();
	IF LogIdleShow_0.status <> 65535 THEN
		IdleRate := LogIdleShow_0.idleRate;
	END_IF;	
	gMpvPerfTest.T_PageChange.SetCycle.CPULoad := 100 - IdleRate;

	//regulate CPU Usage with improvised PD controller
	Diff := (100 - IdleRate) - gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad;
	gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt	:= REAL_TO_UDINT( gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt - ( Diff * gMpvPerfTest.T_PageChange.SetCycle.P_Part + (Diff - Diff_old)/0.1 * gMpvPerfTest.T_PageChange.SetCycle.D_Part));
	Diff_old := Diff;
	
	(*** check special cases ***)
	IF gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad = 0 THEN
		gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt := 1;
	ELSIF gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt > gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit THEN
		IF gMpvPerfTest.T_PageChange.SetCycle.SetCPULoad <= 11 THEN
			gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt := 1;
		ELSE
			gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt	:= gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt_limit - 1;
		END_IF
	END_IF;

	// generate cpu load with FOR loop
	FOR loopCnt := 0 TO gMpvPerfTest.T_PageChange.SetCycle.maxloopCnt DO
		clcVar := clcVar + 0.001;
	END_FOR;
	
END_PROGRAM
