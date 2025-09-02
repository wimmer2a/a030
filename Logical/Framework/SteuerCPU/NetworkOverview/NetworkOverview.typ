
TYPE
	NetworkOverviewData_typ : 	STRUCT 
		IpAddress : ARRAY[0..255]OF STRING[20];
		OnlineState : ARRAY[0..255]OF CPU_ONLINE_STATE;
		Description : ARRAY[0..255]OF STRING[80];
		LastPing_s : ARRAY[0..255]OF UDINT;
		Hostname : ARRAY[0..255]OF STRING[80];
	END_STRUCT;
END_TYPE
