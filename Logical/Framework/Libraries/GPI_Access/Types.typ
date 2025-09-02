
TYPE
	InternalGPI_Access_typ : 	STRUCT 
		httpService_0 : httpService;
		RequestedUri : STRING[260];
		ReceivedData : ReceiveDataSingle_typ;
		ResponseHeader : httpResponseHeader_t;
		ResponseData : STRING[260];
		RequestHeader : httpRequestHeader_t;
		RequestHeaderData : STRING[120];
		Statistics : httpStatistics_t;
		FubStatus : UINT;
		Step : HttpStep_typ;
		OldResponseCnt : UDINT;
		ParameterList : STRING[260];
		Description : STRING[160];
		DevLink_0 : DevLink;
		FileOpen_0 : FileOpen;
		FileReadEx_0 : FileReadEx;
		FileBuffer : ARRAY[0..999]OF USINT;
		FileClose_0 : FileClose;
		UserData : ARRAY[0..4]OF InternalGPI_Access_Svr_User_typ;
		httpClient_0 : httpClient;
		RequestData : STRING[260];
		LogIdent : UDINT;
		GPI_ArLogCreate_0 : GPI_ArLogCreate;
		GPI_ArLogCyclic_0 : GPI_ArLogCyclic;
		httpDecodeUrl_0 : httpDecodeUrl;
		httpEncodeUrl_0 : httpEncodeUrl;
		CfgGetDnsMode_0 : CfgGetDnsMode;
		SmtpSend_0 : SmtpSend;
	END_STRUCT;
	InternalGPI_Access_Svr_User_typ : 	STRUCT 
		Type : STRING[120];
		User : STRING[120];
		Password : STRING[120];
		Par1 : STRING[120];
		Par2 : STRING[120];
	END_STRUCT;
	AccessUser_enum : 
		(
		MailServer := 0,
		sSIT_Results
		);
	ServerIpHost_typ : 	STRUCT 
		IP : STRING[20];
		Host : STRING[80];
	END_STRUCT;
	ReceiveDataSingle_typ : 	STRUCT 
		Version : STRING[80];
		User : STRING[80];
		Password : STRING[80];
		Cmd : STRING[80];
		Par1 : STRING[80];
		Par2 : STRING[80];
	END_STRUCT;
	HttpStep_typ : 	STRUCT 
		No : UINT;
		Text : STRING[80];
	END_STRUCT;
END_TYPE
