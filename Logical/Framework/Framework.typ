
TYPE
	CmdFromMaster_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Data : {REDUND_UNREPLICABLE} CpuCmdToClientData_typ;
		Status : {REDUND_UNREPLICABLE} CpuCmdToClientStatus_typ;
	END_STRUCT;
	CmdToMaster_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bSend : {REDUND_UNREPLICABLE} BOOL;
		UsedSendProtocol : {REDUND_UNREPLICABLE} CpuCmdFromClient_CmdType_Enum;
		Data : {REDUND_UNREPLICABLE} CpuCmdFromClientData_typ;
		Status : {REDUND_UNREPLICABLE} CpuCmdFromClientStatus_typ;
	END_STRUCT;
	ColdRestart_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bRestart : {REDUND_UNREPLICABLE} BOOL;
		FailTestRunCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestCnt : {REDUND_UNREPLICABLE} UDINT;
		OldRebootTime : {REDUND_UNREPLICABLE} UDINT;
		MinRebootTime : {REDUND_UNREPLICABLE} UDINT;
		MaxRebootTime : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	ConfigMail_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, test resultmail is used*)
		bGetServerCredentials : {REDUND_UNREPLICABLE} BOOL;
		ServerIP : {REDUND_UNREPLICABLE} STRING[20] := ''; (*IP address of the mail server*)
		ServerHostName : {REDUND_UNREPLICABLE} STRING[160] := 'extmail.br-automation.com'; (*hostname of the mail server*)
		Receiver : {REDUND_UNREPLICABLE} ARRAY[0..3]OF STRING[80] := ['max.mustermann@br-automation.com','','','']; (*mail addresslist of receiver*)
		Sender : {REDUND_UNREPLICABLE} STRING[160] := 'Axxx_TestName@br-automation.com'; (*obsolet: sender name (now iit will be created automatically)*)
	END_STRUCT;
	ConfigMasterAddIOAnalogCurve_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, support point is used*)
		SetValue : {REDUND_UNREPLICABLE} REAL := 0; (*convert value, e.g. +10 [V]*)
		OutputValue : {REDUND_UNREPLICABLE} INT := 0; (*hardware value .e.g.32767*)
	END_STRUCT;
	ConfigMasterAddIOAnalogStart_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, setting is used*)
		SetValue : {REDUND_UNREPLICABLE} REAL := 0; (*setvalue at test start/stop*)
	END_STRUCT;
	ConfigMasterAddIOAnalog_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, analog IO is used*)
		Description : {REDUND_UNREPLICABLE} STRING[80] := 'Example Voltage Output'; (*Description of IO, used or logging*)
		iOutput : {REDUND_UNREPLICABLE} INT; (*variable connected to HW*)
		ActValue : {REDUND_UNREPLICABLE} REAL; (*iOutput, converted with curve support points*)
		UnitText : {REDUND_UNREPLICABLE} STRING[20] := '[V]'; (*unit text of ActValue, uesd for logging*)
		Curve : {REDUND_UNREPLICABLE} ARRAY[0..4]OF ConfigMasterAddIOAnalogCurve_typ; (*curve support points*)
		TestStart : {REDUND_UNREPLICABLE} ConfigMasterAddIOAnalogStart_typ; (*behavior at test start*)
		TestStop : {REDUND_UNREPLICABLE} ConfigMasterAddIOAnalogStart_typ; (*behavior at test stop*)
		CpuName : {REDUND_UNREPLICABLE} STRING[20] := ''; (*name of the test CPU, when used as an exclusive IO*)
		AliasIdxFromCpu : {REDUND_UNREPLICABLE} USINT := 0; (*Index of IO, used for commands from TestCPU*)
	END_STRUCT;
	ConfigMasterAdditionalIO_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Analog : {REDUND_UNREPLICABLE} ARRAY[0..CNT_TEST_ADD_ANALOG_IO]OF ConfigMasterAddIOAnalog_typ;
	END_STRUCT;
	ConfigMasterConnection_typ : {REDUND_UNREPLICABLE} 	STRUCT  (*automatic reboot of the test CPU in the event of a loss of communication after restarting via the command interface*)
		bAutoRebootAfterTimeOut : {REDUND_UNREPLICABLE} BOOL := TRUE; (*activate the reboot connection monitoring*)
		AutoRebootCnt : {REDUND_UNREPLICABLE} USINT := 2; (*number of attempts after a reboot failure before testing the TestCPU is canceled*)
		MaxCntAutoReboot : {REDUND_UNREPLICABLE} UDINT := 10; (*maximum number of attempts in the entire test course before the test of the TestCPU is canceled*)
		TimeOut_ms : {REDUND_UNREPLICABLE} UDINT := 120000; (*connection timout [ms], default 2min*)
	END_STRUCT;
	ConfigMasterCpc_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		IpAddress : {REDUND_UNREPLICABLE} STRING[20]; (*IP Address of the CPC (specify either ip or host)*)
		HostName : {REDUND_UNREPLICABLE} STRING[160] := 'CPCxx.brtst.net'; (*Hostname of the CPC(specify either ip or host)*)
		If : {REDUND_UNREPLICABLE} STRING[20] := 'IF2'; (*Interface of the ControlCPU, via which the CPC can be reached*)
		SendInterval_s : {REDUND_UNREPLICABLE} UDINT := 5; (*send interval to the CPC [s]*)
	END_STRUCT;
	ConfigMasterCpuInstallMode_enum : 
		(
		UndefinedMode := 0,
		ARwin,
		ARemb,
		Hypervisor
		);
	ConfigMasterFrameworkBoot_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bAutoOn : {REDUND_UNREPLICABLE} BOOL := 0; (*if TRUE, automatically switch on during Framework boot( bootup ControlCPU)*)
	END_STRUCT;
	ConfigMasterIOCpuSetupConf_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, Configuration Installation for this setup is enabled*)
		InstallTimeOut_s : {REDUND_UNREPLICABLE} UDINT := 600; (*Timeout, how long it may take the configuration installation(Rebuild-Transfer-InitInstall)[s]*)
	END_STRUCT;
	ConfigMasterIOCpuSetupInit_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Mode : {REDUND_UNREPLICABLE} ConfigMasterCpuInstallMode_enum; (*Installationmode. e.g. ARwin, ARemb, ARhyp*)
		IP_ImageServer : {REDUND_UNREPLICABLE} STRING[20] := 'xxx.xxx.xxx.xxx'; (*IP address of the image server*)
		HostName_ImageServer : {REDUND_UNREPLICABLE} STRING[160] := ''; (*hostname of the image server*)
		ImagePath : {REDUND_UNREPLICABLE} STRING[80] := ''; (*path of the image e.g. CP01\\ARwin_Image*)
		ImageCopyTimeOut_s : {REDUND_UNREPLICABLE} UDINT := 600; (*Timeout, how long it may take the copy of the image from server to TestCPU[s]*)
		ImageBootTimeOut_s : {REDUND_UNREPLICABLE} UDINT := 600; (*Timeout, how long it may take the to boot the new image (TestCPU is in Run)[s]*)
		IoIndex_BootStick : {REDUND_UNREPLICABLE} USINT; (*IO-index of the USB-BootStick*)
	END_STRUCT;
	ConfigMasterIOCpuSetup_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, Installation of a new automation studio configuration or a new image is enabled*)
		bEnableDefaultValue : {REDUND_UNREPLICABLE} BOOL := FALSE; (*this setup will be activated, if externalcommand load the default settings*)
		Name : {REDUND_UNREPLICABLE} STRING[25] := ''; (*Name of the setup (must corespond with AS configurationname -> CPU name + setup name = AS configuration name)*)
		InitInstall : {REDUND_UNREPLICABLE} ConfigMasterIOCpuSetupInit_typ; (*configuration parameter for image installation*)
		ConfigInstall : {REDUND_UNREPLICABLE} ConfigMasterIOCpuSetupConf_typ; (*configuration parameter for AS configuration installation*)
	END_STRUCT;
	ConfigMasterIOCpu_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bDo : {REDUND_UNREPLICABLE} BOOL; (*variable connected to HW*)
		bDoStatus : {REDUND_UNREPLICABLE} BOOL; (*optional: DO status, connected to HW*)
		CpuName : {REDUND_UNREPLICABLE} STRING[30] := ''; (*name of the TestCPU, used for communication, visualisation and documentation*)
		Description : {REDUND_UNREPLICABLE} STRING[40] := ''; (*description of the TestCPU, used for documentation*)
		Setup : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF ConfigMasterIOCpuSetup_typ;
		FrameworkStartUp : {REDUND_UNREPLICABLE} ConfigMasterFrameworkBoot_typ;
	END_STRUCT;
	ConfigMasterIoTestStartStop_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bAutoOn : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, automatically switch on*)
		bAutoOff : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, automatically switch off*)
	END_STRUCT;
	ConfigMasterIO_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, IO is used*)
		Name : {REDUND_UNREPLICABLE} STRING[30] := ''; (*name of the IO, used for identification*)
		Description : {REDUND_UNREPLICABLE} STRING[80] := ''; (*description of the IO, used for visualisation and documentation*)
		IpAddr : {REDUND_UNREPLICABLE} STRING[15] := ''; (*optional: IP address of the IO (e.g. an other CPU is used as test remote station)*)
		bInverted : {REDUND_UNREPLICABLE} BOOL := FALSE; (*optional: if TRUE, HW-IO is inverted*)
		bDo : {REDUND_UNREPLICABLE} BOOL; (*variable connected to HW*)
		bDoStatus : {REDUND_UNREPLICABLE} BOOL; (*optional: DO status, connected to HW*)
		bDi : {REDUND_UNREPLICABLE} BOOL; (*optional: DI status of USB-boot stick*)
		TestStart : {REDUND_UNREPLICABLE} ConfigMasterIoTestStartStop_typ;
		TestEnd : {REDUND_UNREPLICABLE} ConfigMasterIoTestStartStop_typ;
		bRebootAfterTestCpuChange : {REDUND_UNREPLICABLE} BOOL := FALSE; (*optional: Powerfail of this IO, if the CPU/Setup is changed (not possible with parallel run)*)
		CpuName : {REDUND_UNREPLICABLE} STRING[20] := ''; (*optional: Name of a TestCPU, only this TestCPU can switch this IO to the ControlCPU by command (exclusive IO, no global IO)*)
		AliasIdxFromCpu : {REDUND_UNREPLICABLE} USINT := 0; (*Index of IO, used for commands from TestCPU*)
		FrameworkStartUp : {REDUND_UNREPLICABLE} ConfigMasterFrameworkBoot_typ;
	END_STRUCT;
	ConfigMasterMemCheck_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		MinMemSizePerCpu : {REDUND_UNREPLICABLE} UDINT := 0; (*optional: if >0, minimum free memory on the ControlCPU at logging file partion ( e.g. F:\ Results)  for each enabled TestCPU [Byte]*)
	END_STRUCT;
	ConfigMasterParallelRun_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, parallel operation is activated (more than oneTestCPU can be switched on in parallel)*)
		SwitchOnDelay_ms : {REDUND_UNREPLICABLE} UDINT := 500; (*time delay when switching several IOs one after the other [ms]*)
	END_STRUCT;
	ConfigMasterResultFile_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bGetServerCredentials : {REDUND_UNREPLICABLE} BOOL;
		DevLinkParameter : {REDUND_UNREPLICABLE} STRING[160] := ''; (*Devlink parameter to a device, where test result file can be stored*)
		MailPath : {REDUND_UNREPLICABLE} STRING[160] := ''; (*path to the test result file, which is insert in the test result mail*)
	END_STRUCT;
	ConfigMasterSimulation_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, ARsim program parts are activated(only for testing)*)
	END_STRUCT;
	ConfigMasterVisuIoPage_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bHideIoType : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the IO type (global exclusive) on the IO page is not displayed (only VC)*)
		bHideIoIndex : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the IO index on the IO page is not displayed (only VC)*)
	END_STRUCT;
	ConfigMasterVisuLock_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := TRUE; (*if TRUE, the display will be locked automatically after a time with no touch operation*)
		LockTime_ms : {REDUND_UNREPLICABLE} UDINT := 300000; (*after this time with no touch operation, the display will be locked [ms]*)
		Password : {REDUND_UNREPLICABLE} STRING[80] := '123'; (*unlock password*)
	END_STRUCT;
	ConfigMasterVisuMainPage_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bHideDoState : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the DO state on the home page is not displayed (only VC)*)
		bHideVariousInfo : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the information about AR/AS on the home page is not displayed (only VC)*)
		bHideTestcaseName : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the testcase name on the home page is not displayed (only VC)*)
		bHideTestcaseCnt : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the testcase count on the home page is not displayed (only VC)*)
		bHideTestSystemCnt : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the testsystem count on the home page is not displayed (only VC)*)
		bHideTestState : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the test state on the home page is not displayed (only VC)*)
		bHideFrameworkState : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the framework state on the home page is not displayed (only VC)*)
		bShowTestCpuControlStep : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, the framework state will be replaced with the step name (only VC)*)
	END_STRUCT;
	ConfigMasterVisuPlatform_enum : 
		(
		Platform_VC := 0,
		PlatForm_mappView
		);
	ConfigMasterVisu_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		UsedPlatform : {REDUND_UNREPLICABLE} ConfigMasterVisuPlatform_enum := Platform_VC; (*which platform is used( VC or mappView)*)
		VisuName : {REDUND_UNREPLICABLE} STRING[20] := 'Visu_T'; (*name of the VC-visu *)
		Lock : {REDUND_UNREPLICABLE} ConfigMasterVisuLock_typ;
		MainPage : {REDUND_UNREPLICABLE} ConfigMasterVisuMainPage_typ;
		IoPage : {REDUND_UNREPLICABLE} ConfigMasterVisuIoPage_typ;
	END_STRUCT;
	ConfigMasterCredentialsSvr_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Host : {REDUND_UNREPLICABLE} STRING[80];
	END_STRUCT;
	ConfigMaster_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestSystemName : {REDUND_UNREPLICABLE} STRING[160] := 'Axxx_TemplateName'; (*name of the testsystem*)
		TestNetworkIf : {REDUND_UNREPLICABLE} STRING[20] := 'IF2'; (*Interface of the ControlCPU, via which the TestCPU can be reached*)
		FileDeviceName : {REDUND_UNREPLICABLE} STRING[20] := 'root'; (*symbolic name of the filedevice for logging*)
		FileDeviceParameter : {REDUND_UNREPLICABLE} STRING[160] := '/DEVICE=F:\\'; (*devlink parameters*)
		LogDir : {REDUND_UNREPLICABLE} STRING[20] := 'Results'; (*name of the Results directory*)
		bEnablePowerManager : {REDUND_UNREPLICABLE} BOOL := 0; (*enable/disable PowerManager Mode -> enable = 1, no teststart possible*)
		ParallelRun : {REDUND_UNREPLICABLE} ConfigMasterParallelRun_typ;
		Connection : {REDUND_UNREPLICABLE} ConfigMasterConnection_typ;
		CredentialsServer : {REDUND_UNREPLICABLE} ConfigMasterCredentialsSvr_typ;
		Mail : {REDUND_UNREPLICABLE} ConfigMail_typ;
		MemCheck : {REDUND_UNREPLICABLE} ConfigMasterMemCheck_typ;
		Visu : {REDUND_UNREPLICABLE} ConfigMasterVisu_typ;
		Cpu : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU]OF ConfigMasterIOCpu_typ;
		IO : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_IO]OF ConfigMasterIO_typ;
		AdditionalIO : {REDUND_UNREPLICABLE} ConfigMasterAdditionalIO_typ;
		Cpc : {REDUND_UNREPLICABLE} ConfigMasterCpc_typ;
		ResultFile : {REDUND_UNREPLICABLE} ConfigMasterResultFile_typ;
		DefaultTestSettings : {REDUND_UNREPLICABLE} VisuTestSettings_typ;
		Simulation : {REDUND_UNREPLICABLE} ConfigMasterSimulation_typ;
	END_STRUCT;
	ConfigMemCheck_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		MinMemSize : {REDUND_UNREPLICABLE} UDINT := 0; (*optional: if >0, minimum free memory on the TestCPU at logging file partion ( e.g. F:\ Results) [Byte]*)
	END_STRUCT;
	ConfigSlaveAddSettings_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		MaxCntTestcases : {REDUND_UNREPLICABLE} UINT := 50; (*maximal number of testcases *)
	END_STRUCT;
	ConfigSlaveSimulation_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL := FALSE; (*if TRUE, ARsim program parts are activated(only for testing)*)
		CpuSimID : {REDUND_UNREPLICABLE} USINT := 0; (*ID (only for testing)*)
	END_STRUCT;
	ConfigSlaveTestcases_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bOverWriteExisting : {REDUND_UNREPLICABLE} BOOL := TRUE; (*if TRUE, existing testcases are overwitten*)
		bParallelRun : {REDUND_UNREPLICABLE} BOOL; (*if TRUE, testcases are allowed to run parallel (more as one testcase can be active)*)
	END_STRUCT;
	ConfigSlave_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestNetworkIf : {REDUND_UNREPLICABLE} STRING[20] := 'IF2'; (*Interface of the TestCPU, via which the ControlCPU can be reached*)
		MasterIP : {REDUND_UNREPLICABLE} STRING[20] := ''; (*IP address of the ControlCPU*)
		MasterHostName : {REDUND_UNREPLICABLE} STRING[160] := ''; (*hostname of the ControlCPU e.g. "Axxx_ControlCPU.brtst.net"*)
		CpuName : {REDUND_UNREPLICABLE} STRING[40] := 'CPxx_Template'; (*name of the TestCPU*)
		FileDeviceName : {REDUND_UNREPLICABLE} STRING[20] := 'root'; (*symbolic name of the filedevice for logging*)
		FileDeviceParameter : {REDUND_UNREPLICABLE} STRING[160] := '/DEVICE=F:\\'; (*devlink parameters*)
		LogDir : {REDUND_UNREPLICABLE} STRING[20] := 'LogFiles'; (*name of the logfile directory*)
		bIgnoreRetainError : {REDUND_UNREPLICABLE} BOOL := FALSE;
		TestCase : {REDUND_UNREPLICABLE} ConfigSlaveTestcases_typ;
		MemCheck : {REDUND_UNREPLICABLE} ConfigMemCheck_typ;
		Simulation : {REDUND_UNREPLICABLE} ConfigSlaveSimulation_typ;
		AdditionalSettings : {REDUND_UNREPLICABLE} ConfigSlaveAddSettings_typ;
		bIsSupportCpu : {REDUND_UNREPLICABLE} BOOL := FALSE; (*this cpu is only a support cpu (no TestCPU)*)
	END_STRUCT;
	CpcInfo_V1_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Version : {REDUND_UNREPLICABLE} USINT;
	END_STRUCT;
	CpcInfo_V2_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Version : {REDUND_UNREPLICABLE} USINT;
		FrameworkData : {REDUND_UNREPLICABLE} ARRAY[0..7]OF USINT;
		StatusText : {REDUND_UNREPLICABLE} STRING[80];
	END_STRUCT;
	CpuCheckReconnection_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bStart : {REDUND_UNREPLICABLE} BOOL;
		bReconnectFailed : {REDUND_UNREPLICABLE} BOOL;
		Cnt : {REDUND_UNREPLICABLE} USINT;
		OverAllCnt : {REDUND_UNREPLICABLE} UDINT;
		TON_0 : {REDUND_UNREPLICABLE} TON;
	END_STRUCT;
	CpuCmdFromClientData_Cmd_Enum : 
		(
		WAIT_NO_CMD := 0,
		POWERFAIL_CPU,
		WARMRESTART_CPU,
		COLDRESTART_CPU,
		SW_ALL_IO_OFF,
		SW_ALL_IO_ON,
		SW_ALL_IO_POWERFAIL,
		GLOBAL_IO_SW_ALL_OFF,
		GLOBAL_IO_SW_ALL_ON,
		GLOBAL_IO_SW_ALL_POWERFAIL,
		GLOBAL_IO_SW_SINGLE_OFF,
		GLOBAL_IO_SW_SINGLE_ON,
		GLOBAL_IO_SW_SINGLE_POWERFAIL,
		EXCLUSIVE_IO_SW_ALL_OFF,
		EXCLUSIVE_IO_SW_ALL_ON,
		EXCLUSIVE_IO_SW_ALL_POWERFAIL,
		EXCLUSIVE_IO_SW_SINGLE_OFF,
		EXCLUSIVE_IO_SW_SINGLE_ON,
		EXCLUSIVE_IO_SW_SINGLE_POWERFAIL,
		TESTSYSTEM_POWERFAIL,
		GLOBAL_ANALOG_IO_GET_VALUE,
		GLOBAL_ANALOG_IO_SET_VALUE,
		EXCLUSIVE_ANALOG_IO_GET_VALUE,
		EXCLUSIVE_ANALOG_IO_SET_VALUE,
		GET_MASTER_ACTUAL_DATE_AND_TIME,
		SUPPORT_CPU_GET_RESULTS,
		SUPPORT_CPU_RESET_ALL
		);
	CpuCmdFromClientData_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Cmd : {REDUND_UNREPLICABLE} CpuCmdFromClientData_Cmd_Enum;
		CmdData : {REDUND_UNREPLICABLE} ARRAY[0..1]OF UDINT;
		CmdDataReal : {REDUND_UNREPLICABLE} ARRAY[0..1]OF REAL;
		InternalID : {REDUND_UNREPLICABLE} USINT;
	END_STRUCT;
	CpuCmdFromClientStatusData_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ActAnalogValue : {REDUND_UNREPLICABLE} REAL;
		ActDateTime : {REDUND_UNREPLICABLE} DATE_AND_TIME;
	END_STRUCT;
	CpuCmdFromClientStatus_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ActCmd : {REDUND_UNREPLICABLE} CpuCmdToClientData_Cmd_Enum;
		ReceiveCmdData : {REDUND_UNREPLICABLE} CpuCmdFromClientStatusData_typ;
		InternalID : {REDUND_UNREPLICABLE} USINT;
		bBusy : {REDUND_UNREPLICABLE} BOOL;
		bError : {REDUND_UNREPLICABLE} BOOL;
		bTimeOut : {REDUND_UNREPLICABLE} BOOL;
		bFinished : {REDUND_UNREPLICABLE} BOOL;
		bReseted : {REDUND_UNREPLICABLE} BOOL;
		bRunning : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	CpuCmdFromClient_CmdType_Enum : 
		(
		UDP_CMD,
		ICN_CMD
		);
	CpuCmdFromClient_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Type : {REDUND_UNREPLICABLE} CpuCmdFromClient_CmdType_Enum;
		Data : {REDUND_UNREPLICABLE} CpuCmdFromClientData_typ;
		Status : {REDUND_UNREPLICABLE} CpuCmdFromClientStatus_typ;
	END_STRUCT;
	CpuCmdToClientData_Cmd_Enum : 
		(
		NO_CMD := 0,
		RESET,
		START_SINGLE,
		START_MULTI,
		START_DURATION,
		PAUSE,
		CANCEL,
		COPY_RESULT,
		RESET_WITHOUT_CON_CHECK
		);
	CpuCmdToClientData_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Cmd : {REDUND_UNREPLICABLE} CpuCmdToClientData_Cmd_Enum;
		CmdData : {REDUND_UNREPLICABLE} ARRAY[0..1]OF UDINT;
		InternalID : {REDUND_UNREPLICABLE} USINT;
	END_STRUCT;
	CpuCmdToClientStatus_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ActCmd : {REDUND_UNREPLICABLE} CpuCmdToClientData_Cmd_Enum;
		InternalID : {REDUND_UNREPLICABLE} USINT;
		bBusy : {REDUND_UNREPLICABLE} BOOL;
		bError : {REDUND_UNREPLICABLE} BOOL;
		bTimeOut : {REDUND_UNREPLICABLE} BOOL;
		bFinished : {REDUND_UNREPLICABLE} BOOL;
		bReseted : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	CpuCmdToClient_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bSend : {REDUND_UNREPLICABLE} BOOL;
		Data : {REDUND_UNREPLICABLE} CpuCmdToClientData_typ;
		Status : {REDUND_UNREPLICABLE} CpuCmdToClientStatus_typ;
	END_STRUCT;
	CpuInternConfigInstall_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Step : {REDUND_UNREPLICABLE} Step_typ;
		Ton_0 : {REDUND_UNREPLICABLE} TON;
	END_STRUCT;
	CpuInternInitInstall_ARwin_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		IoIndex : {REDUND_UNREPLICABLE} UINT;
	END_STRUCT;
	CpuInternInitInstall_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Step : {REDUND_UNREPLICABLE} Step_typ;
		ARwin : {REDUND_UNREPLICABLE} CpuInternInitInstall_ARwin_typ;
		Ton_0 : {REDUND_UNREPLICABLE} TON;
		UpdSendCnt : {REDUND_UNREPLICABLE} USINT;
		UDPanswer : {REDUND_UNREPLICABLE} STRING[80];
		UdpOpen_0 : {REDUND_UNREPLICABLE} UdpOpen;
		UdpSend_0 : {REDUND_UNREPLICABLE} UdpSend;
		UdpRecv_0 : {REDUND_UNREPLICABLE} UdpRecv;
		UdpClose_0 : {REDUND_UNREPLICABLE} UdpClose;
	END_STRUCT;
	CpuIntern_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bResetNextSetup : {REDUND_UNREPLICABLE} BOOL;
		DestinationName : {REDUND_UNREPLICABLE} STRING[80];
		SourceName : {REDUND_UNREPLICABLE} STRING[80];
		DirRename_0 : {REDUND_UNREPLICABLE} DirRename;
		CmdStep : {REDUND_UNREPLICABLE} Step_typ;
		TON_0 : {REDUND_UNREPLICABLE} TON;
		TON_RestartDelay : {REDUND_UNREPLICABLE} TON;
		OldUdpAlivePackageID : {REDUND_UNREPLICABLE} USINT;
		InitInstall : {REDUND_UNREPLICABLE} CpuInternInitInstall_typ;
		ConfigInstall : {REDUND_UNREPLICABLE} CpuInternConfigInstall_typ;
		StartDT : {REDUND_UNREPLICABLE} DATE_AND_TIME;
		EndDT : {REDUND_UNREPLICABLE} DATE_AND_TIME;
		IoIdx : {REDUND_UNREPLICABLE} UINT;
	END_STRUCT;
	CpuManualModeInitInstall_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		SelectedSetup : {REDUND_UNREPLICABLE} USINT;
		bStart : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	CpuManualModeResultsLogs_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bCopyActResults : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	CpuManualMode_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		InitInstall : {REDUND_UNREPLICABLE} CpuManualModeInitInstall_typ;
		ResultLogs : {REDUND_UNREPLICABLE} CpuManualModeResultsLogs_typ;
	END_STRUCT;
	CpuStatus_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ArVersion : {REDUND_UNREPLICABLE} STRING[10];
		AsVersion : {REDUND_UNREPLICABLE} STRING[20];
		CpuType : {REDUND_UNREPLICABLE} STRING[30];
		FrameworkVersion : {REDUND_UNREPLICABLE} STRING[20];
		OnlineState : {REDUND_UNREPLICABLE} CPU_ONLINE_STATE;
		ActTestCnt : {REDUND_UNREPLICABLE} UDINT;
		bTestStarted : {REDUND_UNREPLICABLE} BOOL;
		Test : {REDUND_UNREPLICABLE} UdpAliveTest_V2_typ;
		User : {REDUND_UNREPLICABLE} UdpAliveUser_V2_typ;
	END_STRUCT;
	CpuTestSettingSetup_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL;
		bEndless : {REDUND_UNREPLICABLE} UINT;
		RepeatCnt : {REDUND_UNREPLICABLE} UDINT;
		Duration_h : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	CpuTestSetting_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Setup : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF CpuTestSettingSetup_typ;
	END_STRUCT;
	CPU_ONLINE_STATE : 
		(
		OFFLINE := 0,
		PING := 1,
		RUN := 2,
		VERSION_ERROR := 3,
		RECONNECTION_ERROR := 4,
		INSTALLATION := 5
		);
	CPU_TEST_STATE : 
		(
		INIT := 0,
		WAIT,
		SETUP,
		TEST_IN_PROGRESS,
		COMPLETE_TEST,
		FINISH,
		CANCELED,
		ERROR,
		CONNECTION_TIMEOUT,
		TEST_IN_PAUSE,
		INSTALL
		);
	Cpu_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		IpAddr : {REDUND_UNREPLICABLE} STRING[20];
		TestSettings : {REDUND_UNREPLICABLE} CpuTestSetting_typ;
		CmdToClient : {REDUND_UNREPLICABLE} CpuCmdToClient_typ;
		CmdFromClient : {REDUND_UNREPLICABLE} CpuCmdFromClient_typ;
		Status : {REDUND_UNREPLICABLE} CpuStatus_typ;
		CheckReconnection : {REDUND_UNREPLICABLE} CpuCheckReconnection_typ;
		Intern : {REDUND_UNREPLICABLE} CpuIntern_typ;
		ManualMode : {REDUND_UNREPLICABLE} CpuManualMode_typ;
	END_STRUCT;
	ExternControl_Cmd_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bStart : {REDUND_UNREPLICABLE} BOOL;
		bCancel : {REDUND_UNREPLICABLE} BOOL;
		bPause : {REDUND_UNREPLICABLE} BOOL;
		bStopEndless : {REDUND_UNREPLICABLE} BOOL;
		bLoadDefault : {REDUND_UNREPLICABLE} BOOL;
		bSwitchAllOff : {REDUND_UNREPLICABLE} BOOL;
		bDeleteRetainVar : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	ExternControl_CpSetup_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEnable : {REDUND_UNREPLICABLE} BOOL;
		Name : {REDUND_UNREPLICABLE} STRING[25];
	END_STRUCT;
	ExternControl_Cpu_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Name : {REDUND_UNREPLICABLE} STRING[40];
		Setup : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF ExternControl_CpSetup_typ;
		Manual : {REDUND_UNREPLICABLE} ExternControl_ManualIO_typ;
		OnlineState : {REDUND_UNREPLICABLE} CPU_ONLINE_STATE;
		TestState : {REDUND_UNREPLICABLE} CPU_TEST_STATE;
	END_STRUCT;
	ExternControl_InstallScript_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Data : {REDUND_UNREPLICABLE} ExternCon_InstallScript_Cmd_typ;
		Status : {REDUND_UNREPLICABLE} ExternCon_InstallScript_Stat_typ;
	END_STRUCT;
	ExternControl_Mail_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Adress : {REDUND_UNREPLICABLE} ARRAY[0..3]OF STRING[80];
	END_STRUCT;
	ExternControl_ManualIO_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bDo : {REDUND_UNREPLICABLE} BOOL;
		bDoStatus : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	ExternControl_Manual_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Name : {REDUND_UNREPLICABLE} STRING[40];
		Manual : {REDUND_UNREPLICABLE} ExternControl_ManualIO_typ;
	END_STRUCT;
	ExternControl_Result_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Path : {REDUND_UNREPLICABLE} STRING[160];
		FileName : {REDUND_UNREPLICABLE} STRING[80];
	END_STRUCT;
	ExternControl_Status_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bInitDone : {REDUND_UNREPLICABLE} BOOL;
		bBusy : {REDUND_UNREPLICABLE} BOOL;
		bFinish : {REDUND_UNREPLICABLE} BOOL;
		bError : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	ExternControl_TestConfCpu_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bRepeat : {REDUND_UNREPLICABLE} BOOL;
		bDuration : {REDUND_UNREPLICABLE} BOOL;
		RepeatCnt : {REDUND_UNREPLICABLE} UDINT;
		Duration_h : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	ExternControl_TestConfig_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bMotionFrameWorkIsUsed : {REDUND_UNREPLICABLE} BOOL;
		TestCpu : {REDUND_UNREPLICABLE} ExternControl_TestConfCpu_typ;
		TestSystem : {REDUND_UNREPLICABLE} ExternControl_TestConfSystem_typ;
	END_STRUCT;
	ExternControl_TestConfSystem_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEndless : {REDUND_UNREPLICABLE} BOOL;
		bRepeat : {REDUND_UNREPLICABLE} BOOL;
		bDuration : {REDUND_UNREPLICABLE} BOOL;
		RepeatCnt : {REDUND_UNREPLICABLE} UDINT;
		Duration_h : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	ExternControl_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bActivateExternControl : {REDUND_UNREPLICABLE} BOOL;
		UserName : {REDUND_UNREPLICABLE} STRING[80];
		InterfaceVersion : {REDUND_UNREPLICABLE} USINT;
		GlobalTestConfig : {REDUND_UNREPLICABLE} ExternControl_TestConfig_typ;
		Cpu : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU]OF ExternControl_Cpu_typ;
		Cmd : {REDUND_UNREPLICABLE} ExternControl_Cmd_typ;
		InstallScript : {REDUND_UNREPLICABLE} ExternControl_InstallScript_typ;
		Status : {REDUND_UNREPLICABLE} ExternControl_Status_typ;
		IO : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_IO]OF ExternControl_Manual_typ;
		AdditionalMail : {REDUND_UNREPLICABLE} ExternControl_Mail_typ;
		Result : {REDUND_UNREPLICABLE} ExternControl_Result_typ;
	END_STRUCT;
	ExternCon_InstallScript_Cmd_enum : 
		(
		SCRIPT_NO_CMD := 0,
		INSTALL_CONFIG := 1,
		COPY_LOGFILES := 10
		);
	ExternCon_InstallScript_Cmd_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Cmd : {REDUND_UNREPLICABLE} ExternCon_InstallScript_Cmd_enum;
		CmdDataString : {REDUND_UNREPLICABLE} STRING[80];
	END_STRUCT;
	ExternCon_InstallScript_Stat_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bBusy : {REDUND_UNREPLICABLE} BOOL;
		bFinished : {REDUND_UNREPLICABLE} BOOL;
		bError : {REDUND_UNREPLICABLE} BOOL;
		ErrorText : {REDUND_UNREPLICABLE} STRING[160];
	END_STRUCT;
	iCN_CmdToMaster_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bActive : {REDUND_UNREPLICABLE} BOOL;
		bNewCmd : {REDUND_UNREPLICABLE} BOOL;
		IpAddr : {REDUND_UNREPLICABLE} ARRAY[0..19]OF USINT;
		Data : {REDUND_UNREPLICABLE} ARRAY[0..29]OF USINT;
		Status : {REDUND_UNREPLICABLE} ARRAY[0..29]OF USINT;
	END_STRUCT;
	MANUAL_MODE_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bSwitchAllOn : {REDUND_UNREPLICABLE} BOOL;
		bSwitchAllOff : {REDUND_UNREPLICABLE} BOOL;
		bTransferMode : {REDUND_UNREPLICABLE} BOOL;
		bSwitchAllIOsOff : {REDUND_UNREPLICABLE} BOOL;
		bSwitchAllIOsOn : {REDUND_UNREPLICABLE} BOOL;
		bSwitchAllCPUsOff : {REDUND_UNREPLICABLE} BOOL;
		bSwitchAllCPUsOn : {REDUND_UNREPLICABLE} BOOL;
		SelectedGroupName : {REDUND_UNREPLICABLE} STRING[80];
		SelectedGroupIdx : {REDUND_UNREPLICABLE} USINT;
		bSwitchIOGroupOff : {REDUND_UNREPLICABLE} BOOL;
		bSwitchIOGroupOn : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	NetworkOverview_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bScanCycleFinished : {REDUND_UNREPLICABLE} BOOL;
		IpSegment : {REDUND_UNREPLICABLE} STRING[15];
		MasterCpuIF : {REDUND_UNREPLICABLE} USINT;
		Station : {REDUND_UNREPLICABLE} ARRAY[0..255]OF NetworkStation_typ;
	END_STRUCT;
	NetworkStation_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		OnlineState : {REDUND_UNREPLICABLE} CPU_ONLINE_STATE;
		CpuIndex : {REDUND_UNREPLICABLE} UINT;
		IoIndex : {REDUND_UNREPLICABLE} UINT;
		bCpc : {REDUND_UNREPLICABLE} BOOL;
		PingCnt : {REDUND_UNREPLICABLE} USINT;
		LastPing : {REDUND_UNREPLICABLE} DATE_AND_TIME;
	END_STRUCT;
	Step_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Text : {REDUND_UNREPLICABLE} STRING[160];
		No : {REDUND_UNREPLICABLE} USINT;
	END_STRUCT;
	TestControl_Cmd_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bStart : {REDUND_UNREPLICABLE} BOOL;
		bPause : {REDUND_UNREPLICABLE} BOOL;
		bStop : {REDUND_UNREPLICABLE} BOOL;
		bCancel : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	TestControl_Setting_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		bEndless : {REDUND_UNREPLICABLE} BOOL;
		Duration_h : {REDUND_UNREPLICABLE} UDINT;
		RepeatCnt : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	TestControl_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Cmd : {REDUND_UNREPLICABLE} TestControl_Cmd_typ;
		Setting : {REDUND_UNREPLICABLE} TestControl_Setting_typ;
	END_STRUCT;
	UdpAliveCpu_V0_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Name : {REDUND_UNREPLICABLE} STRING[40];
		ArVersion : {REDUND_UNREPLICABLE} STRING[10];
		AsVersion : {REDUND_UNREPLICABLE} STRING[20];
		CpuType : {REDUND_UNREPLICABLE} STRING[30];
		ActCnt : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	UdpAliveCpu_V1_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Name : {REDUND_UNREPLICABLE} STRING[40];
		ArVersion : {REDUND_UNREPLICABLE} STRING[10];
		AsVersion : {REDUND_UNREPLICABLE} STRING[20];
		CpuType : {REDUND_UNREPLICABLE} STRING[30];
		ActCnt : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	UdpAliveCpu_V2_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Name : {REDUND_UNREPLICABLE} STRING[40];
		ArVersion : {REDUND_UNREPLICABLE} STRING[10];
		AsVersion : {REDUND_UNREPLICABLE} STRING[20];
		CpuType : {REDUND_UNREPLICABLE} STRING[30];
		ActCnt : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	UdpAliveCpu_V4_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Name : {REDUND_UNREPLICABLE} STRING[40];
		ArVersion : {REDUND_UNREPLICABLE} STRING[10];
		AsVersion : {REDUND_UNREPLICABLE} STRING[20];
		CpuType : {REDUND_UNREPLICABLE} STRING[30];
		ActCnt : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	UdpAliveData_V0_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Cpu : {REDUND_UNREPLICABLE} UdpAliveCpu_V0_typ;
		Test : {REDUND_UNREPLICABLE} UdpAliveTest_V0_typ;
		User : {REDUND_UNREPLICABLE} UdpAliveUser_V0_typ;
	END_STRUCT;
	UdpAliveData_V1_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		FrameworkData : {REDUND_UNREPLICABLE} ARRAY[0..FRAMEWORK_DATA_SIZE]OF USINT;
		FrameworkVersion : {REDUND_UNREPLICABLE} STRING[20];
		Cpu : {REDUND_UNREPLICABLE} UdpAliveCpu_V1_typ;
		Test : {REDUND_UNREPLICABLE} UdpAliveTest_V1_typ;
		User : {REDUND_UNREPLICABLE} UdpAliveUser_V1_typ;
	END_STRUCT;
	UdpAliveData_V2_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		FrameworkData : {REDUND_UNREPLICABLE} ARRAY[0..FRAMEWORK_DATA_SIZE]OF USINT;
		FrameworkVersion : {REDUND_UNREPLICABLE} STRING[20];
		Cpu : {REDUND_UNREPLICABLE} UdpAliveCpu_V2_typ;
		Test : {REDUND_UNREPLICABLE} UdpAliveTest_V2_typ;
		User : {REDUND_UNREPLICABLE} UdpAliveUser_V2_typ;
	END_STRUCT;
	UdpAliveData_V4_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		FrameworkData : {REDUND_UNREPLICABLE} ARRAY[0..FRAMEWORK_DATA_SIZE]OF USINT;
		FrameworkVersion : {REDUND_UNREPLICABLE} STRING[20];
		Cpu : {REDUND_UNREPLICABLE} UdpAliveCpu_V4_typ;
		Test : {REDUND_UNREPLICABLE} UdpAliveTest_V4_typ;
		User : {REDUND_UNREPLICABLE} UdpAliveUser_V4_typ;
	END_STRUCT;
	UdpAliveTestSetup_V1_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ActTestCase : {REDUND_UNREPLICABLE} STRING[40];
		ActTestCaseStep : {REDUND_UNREPLICABLE} STRING[80];
		SetTestCaseCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestCaseCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestSystemCnt : {REDUND_UNREPLICABLE} UDINT;
		bTestFailed : {REDUND_UNREPLICABLE} BOOL;
		bFinished : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	UdpAliveTestSetup_V2_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ActTestCase : {REDUND_UNREPLICABLE} STRING[40];
		SetTestCaseCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestCaseCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestSystemCnt : {REDUND_UNREPLICABLE} UDINT;
		bTestFailed : {REDUND_UNREPLICABLE} BOOL;
		bFinished : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	UdpAliveTestSetup_V4_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ActTestCase : {REDUND_UNREPLICABLE} STRING[40];
		SetTestCaseCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestCaseCnt : {REDUND_UNREPLICABLE} UDINT;
		ActTestSystemCnt : {REDUND_UNREPLICABLE} UDINT;
		bTestFailed : {REDUND_UNREPLICABLE} BOOL;
		bFinished : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	UdpAliveTest_V0_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestState : {REDUND_UNREPLICABLE} CPU_TEST_STATE;
		ControlStep : {REDUND_UNREPLICABLE} STRING[80];
		ActTestCase : {REDUND_UNREPLICABLE} STRING[40];
		ActTestCaseStep : {REDUND_UNREPLICABLE} STRING[80];
		SetCnt : {REDUND_UNREPLICABLE} UDINT;
		ActCnt : {REDUND_UNREPLICABLE} UDINT;
		bTestFailed : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	UdpAliveTest_V1_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestState : {REDUND_UNREPLICABLE} CPU_TEST_STATE;
		ControlStep : {REDUND_UNREPLICABLE} STRING[80];
		ActiveSetupIdx : {REDUND_UNREPLICABLE} UINT;
		Setup : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF UdpAliveTestSetup_V1_typ;
	END_STRUCT;
	UdpAliveTest_V2_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestState : {REDUND_UNREPLICABLE} CPU_TEST_STATE;
		ControlStep : {REDUND_UNREPLICABLE} STRING[80];
		ActiveSetupIdx : {REDUND_UNREPLICABLE} UINT;
		ActTestCaseStep : {REDUND_UNREPLICABLE} STRING[160];
		Setup : {REDUND_UNREPLICABLE} ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF UdpAliveTestSetup_V2_typ;
	END_STRUCT;
	UdpAliveTest_V4_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestState : {REDUND_UNREPLICABLE} CPU_TEST_STATE;
		ControlStep : {REDUND_UNREPLICABLE} STRING[80];
		ActiveSetupIdx : {REDUND_UNREPLICABLE} UINT;
		ActTestCaseStep : {REDUND_UNREPLICABLE} STRING[160];
		Setup : {REDUND_UNREPLICABLE} UdpAliveTestSetup_V4_typ;
	END_STRUCT;
	UdpAliveUser_V0_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Text : {REDUND_UNREPLICABLE} STRING[40];
	END_STRUCT;
	UdpAliveUser_V1_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Text : {REDUND_UNREPLICABLE} STRING[40];
	END_STRUCT;
	UdpAliveUser_V2_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Text : {REDUND_UNREPLICABLE} STRING[40];
	END_STRUCT;
	UdpAliveUser_V4_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Text : {REDUND_UNREPLICABLE} STRING[40];
	END_STRUCT;
	Visualisation_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		ChangePage : {REDUND_UNREPLICABLE} UINT;
		ActPage : {REDUND_UNREPLICABLE} VisuPageNumber_Enum;
		TestSettings : {REDUND_UNREPLICABLE} VisuTestSettings_typ;
		bExternalControlActivated : {REDUND_UNREPLICABLE} BOOL;
	END_STRUCT;
	VisuPageNumber_Enum : 
		(
		PAGE_START := 0,
		PAGE_MAIN := 10,
		PAGE_MAIN_DYNAMIC := 11,
		PAGE_TEST_CONFIG := 20,
		PAGE_MANUAL_IO := 30,
		PAGE_MANUAL_IO_DYNAMIC := 31,
		PAGE_NETWORK_OVERVIEW := 40,
		PAGE_SDM := 61,
		PAGE_SYSTEM := 60
		);
	VisuTestCpu_enum : 
		(
		OneCycle := 0,
		MultiCycle,
		Duration
		);
	VisuTestCpu_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Mode : {REDUND_UNREPLICABLE} VisuTestCpu_enum;
		Repeats : {REDUND_UNREPLICABLE} UDINT;
		Duration_h : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
	VisuTestSettings_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		TestSystem : {REDUND_UNREPLICABLE} VisuTestSystem_typ;
		TestCpu : {REDUND_UNREPLICABLE} VisuTestCpu_typ;
	END_STRUCT;
	VisuTestSystem_enum : 
		(
		SINGLE := 0,
		MULTI,
		ENDLESS,
		DURATION
		);
	VisuTestSystem_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Mode : {REDUND_UNREPLICABLE} VisuTestSystem_enum;
		Repeats : {REDUND_UNREPLICABLE} UDINT;
		Duration_h : {REDUND_UNREPLICABLE} UDINT;
	END_STRUCT;
END_TYPE
