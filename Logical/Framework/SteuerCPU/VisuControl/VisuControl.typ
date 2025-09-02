
TYPE
	Visu_typ : 	STRUCT 
		StatusDataPointLockFrameStartRun : UINT;
		StatusDataPointShowHelp : UINT;
		StatusDataPointExternalControl : UINT;
		StartPage : VisuStartPage_typ;
		MainPage : VisuMainPage_typ;
		ConfigPage : VisuConfigPage_typ;
		LockLayer : VisuLockLayer_typ;
	END_STRUCT;
	VisuStartPage_typ : 	STRUCT 
		StatusDataPointTimePercent : UINT;
		StatusDataPointMappViewLink : UINT;
		MappViewLinkTestNetwork : STRING[120];
	END_STRUCT;
	VisuMPDetailFrameInitInstall_typ : 	STRUCT 
		InitInstallStatusDatapoint : UINT;
		InstallButtonStatusDatapoint : UINT;
	END_STRUCT;
	VisuMPDetailFrameCopyResult_typ : 	STRUCT 
		ButtonStatusDatapoint : UINT;
	END_STRUCT;
	VisuMainTestSettings_typ : 	STRUCT 
		TestSystem : VisuMainTestSettingsSystem_typ;
		TestCpu : VisuMainTestSettingsCpu_typ;
	END_STRUCT;
	VisuMainTestSettingsSystem_typ : 	STRUCT 
		StatusDataPointActValue : UINT;
		StatusDataPointSetValue : UINT;
	END_STRUCT;
	VisuMainTestSettingsCpu_typ : 	STRUCT 
		StatusDataPoint : UINT;
	END_STRUCT;
	VisuMainPage_typ : 	STRUCT 
		bHideUnselectedCpuSetup : BOOL;
		bOldHideUnselectedCpuSetup : BOOL;
		Button : VisuMainPageButton_typ;
		DetailFrame : VisuMainPageDetailFrame_typ;
		CpuFrame : ARRAY[0..MAX_IDX_TEST_CPU]OF VisuMainPageCpuFrame_typ;
		TestSettingsOverview : VisuMainTestSettings_typ;
	END_STRUCT;
	VisuMainPageDetailFrame_typ : 	STRUCT 
		bBack : BOOL;
		StatusDatapoint : UINT;
		bPrevious : BOOL;
		PreviousButtonStatusDatapoint : UINT;
		bNext : BOOL;
		NextButtonStatusDatapoint : UINT;
		InitInstall : VisuMPDetailFrameInitInstall_typ;
		SetupDropDown : VisuMainPageDetailFrameSetup_typ;
		Sdm : VisuMainPageDetailFrameSdm_typ;
		CopyResults : VisuMPDetailFrameCopyResult_typ;
	END_STRUCT;
	VisuMainPageDetailFrameSetup_typ : 	STRUCT 
		SetupNameList : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF STRING[80];
		SetupCnt : UINT;
		SetupStatusDatapoint : UINT;
	END_STRUCT;
	VisuMainPageDetailFrameSdm_typ : 	STRUCT 
		bShow : BOOL;
		ButtonStatusDatapoint : UINT;
		StatusDatapoint : UINT;
		Change_URL : STRING[80];
		Current_URL : STRING[160];
	END_STRUCT;
	VisuMainPageCpuFrame_typ : 	STRUCT 
		bDetail : BOOL;
		StatusDatapoint : UINT;
	END_STRUCT;
	VisuMainPageButton_typ : 	STRUCT 
		Start : UINT;
		Cancel : UINT;
		Pause : UINT;
		Stop : UINT;
	END_STRUCT;
	VisuLockLayer_typ : 	STRUCT 
		bEnable : BOOL;
		LockTime_ms : UDINT;
		StatusDatapoint : UINT;
		Login : VisuLockLayerLogin_typ;
	END_STRUCT;
	VisuLockLayerLogin_typ : 	STRUCT 
		Password : STRING[80];
		StatusDatapoint : UINT;
		bPasswordEntered : BOOL;
		bClose : BOOL;
	END_STRUCT;
	VisuConfigPage_typ : 	STRUCT 
		TestCpuFrame : ARRAY[0..4]OF VisuConfigPageFrame_typ;
		TestSystemFrame : ARRAY[0..4]OF VisuConfigPageFrame_typ;
		TestCpu : VisuConfigPageTestSystemMode_typ;
		TestSystem : VisuConfigPageTestSystemMode_typ;
	END_STRUCT;
	VisuConfigPageTestSystemMode_typ : 	STRUCT 
		DropdownStatusDataPoint : UINT;
		RepeatCnt : UDINT;
		Duration : UDINT;
	END_STRUCT;
	VisuConfigPageFrame_typ : 	STRUCT 
		StatusDatapoint : UINT;
	END_STRUCT;
	mappViewData_typ : 	STRUCT 
		NetworkOverView : mappViewDataNetworkOverview_typ;
		Users : mappViewDataUsers_typ;
		StatusBar : mappViewDataStatusBar_typ;
		NavBar : mappViewDataNavBar_typ;
		OverViewContent : mappViewDataOverViewContent_typ;
		IO_Content : mappViewDataIO_Content_typ;
		TestConfig_Content : mappViewDataTestCfg_Content_typ;
		Diagnose : mappViewDataDiag_typ;
	END_STRUCT;
	mappViewData_RowType_enum : 
		(
		CPU := 0,
		Setup := 1
		);
	mappViewDataUsers_typ : 	STRUCT 
		Active : USINT;
		Detail : ARRAY[0..3]OF mappViewDataUsersDetail_typ := [(Cnt:=0,Name:="Anonymous"),(Cnt:=0,Name:="TestUser"),(),()];
	END_STRUCT;
	mappViewDataUsersDetail_typ : 	STRUCT 
		Name : WSTRING[80];
		Cnt : USINT;
	END_STRUCT;
	mappViewDataTestCfg_Content_typ : 	STRUCT 
		ReapatsVisible : USINT;
		Repeats : UDINT;
		RepeatsUnitText : STRING[80];
		Mode : USINT;
		ModeText : ARRAY[0..4]OF STRING[80];
		ImageIdx : USINT;
		bTestStart : BOOL;
		TableConfig : STRING[500];
	END_STRUCT;
	mappViewDataNavBar_typ : 	STRUCT 
		TestConfigButtonVisible : USINT;
	END_STRUCT;
	mappViewDataStatusBar_typ : 	STRUCT 
		StartButtonVisible : USINT;
		StopButtonVisible : USINT;
		PauseButtonVisble : USINT;
		ClientInfo : ARRAY[0..4]OF mappViewDataStatusBarClient_typ;
		bLoginEnabled : USINT;
		bAutoLogoutEnabled : BOOL;
		bEnableExpertLogin : BOOL;
	END_STRUCT;
	mappViewDataStatusBarClient_typ : 	STRUCT 
		ipAddress : WSTRING[15];
		isValid : BOOL;
		userId : WSTRING[80];
		slotId : SINT;
		screenResolution : WSTRING[32];
		languageId : WSTRING[2];
	END_STRUCT;
	mappViewDataOverViewContent_typ : 	STRUCT 
		Enable : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF USINT;
		Do : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF USINT;
		CpuNames : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[80];
		OnlineState : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF USINT;
		AsVersion : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[20];
		ArVersion : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[10];
		VariousInfoHeader : STRING[20];
		VariousInfo : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[20];
		TestCounter : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[80];
		Recount : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[10];
		ControlStep : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[80];
		ActState : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF USINT;
		ActTestCase : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF STRING[80];
		TableConfig : STRING[5000];
		SelectedRow : USINT;
		SelectedColumn : USINT;
		RowCounter : USINT;
		RowType : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF mappViewData_RowType_enum;
		CpuIdx : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF USINT;
		SetupIdx : ARRAY[0..MAX_IDX_MAPPVIEW_OVERVIEW_LIST]OF USINT;
		ClickEnable : USINT;
		ClickOnOff : USINT;
		ClickDetails : USINT;
		TestModeText : STRING[40];
		HideUnselected : USINT;
		DetailDialog : mappViewDataOverViewDContent_typ;
	END_STRUCT;
	mappViewDataOverViewDContent_typ : 	STRUCT 
		FrameworkState : STRING[80];
		FrameworkStateActTestcase : STRING[80];
		SetTestCaseCnt : UDINT;
		ActTestCaseCnt : UDINT;
		bSdmButtonEnable : BOOL;
	END_STRUCT;
	mappViewDataNetworkOverview_typ : 	STRUCT 
		TableConfig : STRING[5000];
		HideUnpingable : USINT;
	END_STRUCT;
	mappViewDataIO_Content_typ : 	STRUCT 
		DIO : mappViewDataIO_Content_DIO_typ;
		Cpu : mappViewDataIO_Content_CPU_typ;
	END_STRUCT;
	mappViewDataIO_Content_Man_typ : 	STRUCT 
		IOTypeList : ARRAY[0..CNT_TEST_CPU]OF STRING[80];
		RowCounter : USINT;
	END_STRUCT;
	mappViewDataIO_Content_DIO_typ : 	STRUCT 
		Do : ARRAY[0..MAX_IDX_TEST_IO]OF USINT;
		Names : ARRAY[0..MAX_IDX_TEST_IO]OF STRING[80];
		IOType : ARRAY[0..MAX_IDX_TEST_IO]OF STRING[80];
		GrpIdx : ARRAY[0..MAX_IDX_TEST_IO]OF USINT;
		TableConfig : STRING[160];
		SelectedRow : USINT;
		SelectedColumn : USINT;
		RowCounter : USINT;
		ClickOnOff : USINT;
		Manual : mappViewDataIO_Content_Man_typ;
	END_STRUCT;
	mappViewDataIO_Content_CPU_typ : 	STRUCT 
		Do : ARRAY[0..MAX_IDX_TEST_CPU]OF USINT;
		Names : ARRAY[0..MAX_IDX_TEST_CPU]OF STRING[80];
		OnlineState : ARRAY[0..MAX_IDX_TEST_CPU]OF USINT;
		VariousInfo : ARRAY[0..MAX_IDX_TEST_CPU]OF STRING[20];
		TableConfig : STRING[160];
		SelectedRow : USINT;
		SelectedColumn : USINT;
		RowCounter : USINT;
		ClickOnOff : USINT;
	END_STRUCT;
	mappViewDataDiag_typ : {REDUND_UNREPLICABLE} 	STRUCT 
		Step : REFERENCE TO Step_typ;
		FinishStep : REFERENCE TO Step_typ;
	END_STRUCT;
	Manual_IO_typ : 	STRUCT 
		IO_Idx : USINT;
		Old_IO : BOOL;
		x : UINT;
		y : UINT;
	END_STRUCT;
	DrawBox_TouchKoordinaten_typ : 	STRUCT 
		x : UINT;
		y : UINT;
		Width : UINT;
		Height : UINT;
	END_STRUCT;
	DrawBox_NextPrevButton_typ : 	STRUCT 
		bEnabled : {REDUND_UNREPLICABLE} BOOL;
		x : {REDUND_UNREPLICABLE} UINT;
		y : {REDUND_UNREPLICABLE} UINT;
		Width : {REDUND_UNREPLICABLE} UINT;
		Height : {REDUND_UNREPLICABLE} UINT;
		BitmapIdx : {REDUND_UNREPLICABLE} UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
	END_STRUCT;
	DrawBoxNetwork_Text_typ : 	STRUCT 
		Gap : UINT;
		IpLen : UINT;
		DescriptionLen : UINT;
		OfflineTimeLen : UINT;
	END_STRUCT;
	DrawBoxNetwork_StateBmp_typ : 	STRUCT 
		OnBitmapIndex : UINT;
		OffBitmapIndex : UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxNetwork_Internal_typ : 	STRUCT 
		Step : Step_typ;
		x1 : UINT;
		StartLine_y1 : UINT;
		Text_y : UINT;
		VariousInfoIdx : USINT;
		RowCount : USINT;
		bFirstDraw : BOOL;
		Idx : UINT;
		StartIdx : UINT;
	END_STRUCT;
	DrawBoxNetwork_General_typ : 	STRUCT 
		Path : STRING[160];
		x_StartPosition : UINT;
		y_StartPosition : UINT;
		Width : UDINT;
		Height : UDINT;
		RowHeight : UINT;
		LineColor : UINT;
		BackColor1 : UINT;
		BackColor2 : UINT;
		MaxRowPerColumn : USINT;
		RowWidth : UINT;
		bShowButton : BOOL;
	END_STRUCT;
	DrawBoxNetwork_FrameBmp_typ : 	STRUCT 
		LeftBitmapIndex : UINT;
		LeftBitmapHeight : UINT;
		LeftBitmapWidth : UINT;
		RightBitmapIndex : UINT;
		RightBitmapHeight : UINT;
		RightBitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxNetworkPage_typ : 	STRUCT 
		General : DrawBoxNetwork_General_typ;
		FrameHeader : DrawBoxNetwork_FrameBmp_typ;
		OnlineState : DrawBoxNetwork_StateBmp_typ;
		Text : DrawBoxNetwork_Text_typ;
		NextButton : {REDUND_UNREPLICABLE} DrawBox_NextPrevButton_typ;
		PrevButton : {REDUND_UNREPLICABLE} DrawBox_NextPrevButton_typ;
		Intern : DrawBoxNetwork_Internal_typ;
	END_STRUCT;
	DrawBoxMP_Touch_typ : 	STRUCT 
		EnableSetup : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF DrawBox_TouchKoordinaten_typ;
		Enable : DrawBox_TouchKoordinaten_typ;
		Do : DrawBox_TouchKoordinaten_typ;
		DetailFrame : DrawBox_TouchKoordinaten_typ;
	END_STRUCT;
	DrawBoxMP_Text_typ : 	STRUCT 
		Gap : UINT;
		CpuNameLen : UINT;
		VariousInfoLen : UINT;
		TestcaseNameLen : UINT;
		TestcaseCountLen : UINT;
		TestsystemCountLen : UINT;
		FrameworkStateLen : UINT;
		TestCpuControlStepLen : UINT;
	END_STRUCT;
	DrawBoxMP_StateBmp_typ : 	STRUCT 
		FinishFailBitmapIndex : UINT;
		FinishPassBitmapIndex : UINT;
		BusyFailBitmapIndex : UINT;
		BusyPassBitmapIndex : UINT;
		WaitBitmapIndex : UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxMP_OldStates_typ : 	STRUCT 
		bEnable : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF BOOL;
		bDo : BOOL;
		OnlineState : CPU_ONLINE_STATE;
		VariousInfo : STRING[80];
		ActTestCase : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF STRING[80];
		TestcaseCount : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF STRING[20];
		ActTestCnt : UDINT;
		ActTestSystemCnt : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF UDINT;
		bTestFailed : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF BOOL;
		FrameworkStateString : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF STRING[80];
		ControlStep : STRING[80];
		bBusy : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF BOOL;
		bFinished : ARRAY[0..MAX_IDX_TEST_CPU_SETUP]OF BOOL;
	END_STRUCT;
	DrawBoxMP_Internal_typ : 	STRUCT 
		Step : Step_typ;
		x1 : UINT;
		StartLine_y1 : UINT;
		Text_y : UINT;
		VariousInfoIdx : USINT;
		RowCount : USINT;
		bFirstDraw : BOOL;
		StartCpuIdx : USINT;
		EndCpuIdx : USINT;
		NeededRow : ARRAY[0..MAX_IDX_TEST_CPU]OF USINT;
	END_STRUCT;
	DrawBoxMP_General_typ : 	STRUCT 
		Path : STRING[160];
		x_StartPosition : UINT;
		y_StartPosition : UINT;
		Width : UDINT;
		Height : UDINT;
		RowHeight : UINT;
		LineColor : UINT;
		BackColor1 : UINT;
		BackColor2 : UINT;
		MaxRowPerColumn : USINT;
		RowWidth : UINT;
		bShowButton : BOOL;
	END_STRUCT;
	DrawBoxMP_FrameBmp_typ : 	STRUCT 
		LeftBitmapIndex : UINT;
		LeftBitmapHeight : UINT;
		LeftBitmapWidth : UINT;
		RightBitmapIndex : UINT;
		RightBitmapHeight : UINT;
		RightBitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxMP_EnableBmp_typ : 	STRUCT 
		EnabledBitmapIndex : UINT;
		DisabledBitmapIndex : UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxMP_DoStateBmp_typ : 	STRUCT 
		OnBitmapIndex : UINT;
		OffBitmapIndex : UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxMP_CpuStateBmp_typ : 	STRUCT 
		OfflineBitmapIndex : UINT;
		PingBitmapIndex : UINT;
		RunBitmapIndex : UINT;
		VersionErrorBitmapIndex : UINT;
		ReconnErrorBitmapIndex : UINT;
		InstallBitmapIndex : UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxMainPage_typ : 	STRUCT 
		General : DrawBoxMP_General_typ;
		FrameHeader : DrawBoxMP_FrameBmp_typ;
		Text : DrawBoxMP_Text_typ;
		TestEnable : DrawBoxMP_EnableBmp_typ;
		DoState : DrawBoxMP_DoStateBmp_typ;
		CpuState : DrawBoxMP_CpuStateBmp_typ;
		TestState : DrawBoxMP_StateBmp_typ;
		OldStates : ARRAY[0..MAX_IDX_TEST_CPU]OF DrawBoxMP_OldStates_typ;
		TouchCoor : ARRAY[0..MAX_IDX_TEST_CPU]OF DrawBoxMP_Touch_typ;
		NextButton : {REDUND_UNREPLICABLE} DrawBox_NextPrevButton_typ;
		PrevButton : {REDUND_UNREPLICABLE} DrawBox_NextPrevButton_typ;
		Intern : DrawBoxMP_Internal_typ;
	END_STRUCT;
	DrawBoxIO_Touch_typ : 	STRUCT 
		Do : DrawBox_TouchKoordinaten_typ;
	END_STRUCT;
	DrawBoxIO_Text_typ : 	STRUCT 
		Gap : UINT;
		IoDescriptionLen : UINT;
		IoType : UINT;
		IoIndex : UINT;
	END_STRUCT;
	DrawBoxIO_OldStates_typ : 	STRUCT 
		bDi : BOOL;
		bDo : BOOL;
	END_STRUCT;
	DrawBoxIO_Internal_typ : 	STRUCT 
		Step : Step_typ;
		x1 : UINT;
		StartLine_y1 : UINT;
		Text_y : UINT;
		VariousInfoIdx : USINT;
		RowCount : USINT;
		bFirstDraw : BOOL;
		Idx : UINT;
	END_STRUCT;
	DrawBoxIO_General_typ : 	STRUCT 
		Path : STRING[160];
		x_StartPosition : UINT;
		y_StartPosition : UINT;
		Width : UDINT;
		Height : UDINT;
		RowHeight : UINT;
		LineColor : UINT;
		BackColor1 : UINT;
		BackColor2 : UINT;
		MaxRowPerColumn : USINT;
		RowWidth : UINT;
		bShowButton : BOOL;
	END_STRUCT;
	DrawBoxIO_FrameBmp_typ : 	STRUCT 
		LeftBitmapIndex : UINT;
		LeftBitmapHeight : UINT;
		LeftBitmapWidth : UINT;
		RightBitmapIndex : UINT;
		RightBitmapHeight : UINT;
		RightBitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxIO_DoStateBmp_typ : 	STRUCT 
		OnPlusDiBitmapIndex : UINT;
		OffPlusDiBitmapIndex : UINT;
		OnBitmapIndex : UINT;
		OffBitmapIndex : UINT;
		BitmapHeight : UINT;
		BitmapWidth : UINT;
		BitmapGap : UINT;
	END_STRUCT;
	DrawBoxIOPage_typ : 	STRUCT 
		General : DrawBoxIO_General_typ;
		FrameHeader : DrawBoxIO_FrameBmp_typ;
		Text : DrawBoxIO_Text_typ;
		DoState : DrawBoxIO_DoStateBmp_typ;
		OldStates : ARRAY[0..MAX_IDX_TEST_IO]OF DrawBoxIO_OldStates_typ;
		TouchCoor : ARRAY[0..MAX_IDX_TEST_IO]OF DrawBoxIO_Touch_typ;
		NextButton : {REDUND_UNREPLICABLE} DrawBox_NextPrevButton_typ;
		PrevButton : {REDUND_UNREPLICABLE} DrawBox_NextPrevButton_typ;
		Intern : DrawBoxIO_Internal_typ;
	END_STRUCT;
END_TYPE
