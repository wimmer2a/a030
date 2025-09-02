
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_WAIT = 0,
	STEP_CHECK_REQUEST_TYPE,
	STEP_SEARCH_SINGLE_DATA,
	STEP_CHECK_CMD_DATA,
	STEP_WORK_CMD,
	STEP_SEND_REPONSE,
	
	
	
	STEP_ERROR = 250,
};

// Kommando Enum
enum{
	SWITCH_ALL_OFF = 0,
	SWITCH_CPU,
	SWITCH_IO,
	CHANGE_TESTSETUP,
	START_TEST,
	CANCEL_TEST,
	PAUSE_TEST,
	GET_TEST_STATE,
	ENABLE_EXTERNAL_CTRL,
	DISABLE_EXTERNAL_CTRL,
	GET_RESULT_PATH,
	FINISHED,


};

void  ExternalControlHttpRequest(void)
{	

	brsstrcpy( (UDINT)&ResponseHeader.contentType, (UDINT)"text/plain"); 	

	
	httpService_0.enable = 1;
//	httpService_0.send = ;			// wird an anderer Stelle gesetzt
//	httpService_0.abort = ;			// wird derzeit nicht benutzt
	httpService_0.option = httpOPTION_HTTP_11 + httpOPTION_SERVICE_TYPE_NAME;
	httpService_0.pServiceName = (UDINT)"ExternalControl";
	httpService_0.pUri = (UDINT)&RequestedUri;
	httpService_0.uriSize = sizeof(RequestedUri);
	httpService_0.pRequestHeader = (UDINT)&RequestHeader;
	httpService_0.pRequestData = (UDINT)&RequestHeaderData;
	httpService_0.requestDataSize = sizeof(RequestHeaderData);
	httpService_0.pResponseHeader = (UDINT)&ResponseHeader;
	httpService_0.pResponseData = (UDINT)&ResponseData;				// wird derzeit nicht benutzt
	httpService_0.responseDataLen = brsstrlen( (UDINT)&ResponseData );
	httpService_0.pStatistics = (UDINT)&Statistics;
	httpService_0.pStruct = 0;
	httpService(&httpService_0);	
	
	if( (httpService_0.status != httpERR_SYSTEM) && // Warnung, falls mit "abort" geantwortet wurde
		(httpService_0.status != 65535) && 			// Busy
		(httpService_0.status != 0) )				// kein Fehler
	{
		// unerwarteter Fehler liegt an

		// TODO
	}
	
		
	/************************************************************/
	/* Schrittkette												*/
	/************************************************************/				
	switch( HttpStep.No )
	{
		/************************************************************/
		/* auf neue Anfrage warten									*/
		/************************************************************/
		case STEP_WAIT:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&HttpStep.Text, (UDINT)"STEP_WAIT"); 	
			
			// eine unbeantwortete Anfrage liegt an
			if( Statistics.requestCounter != Statistics.responseCounter )
			{
				brsmemset((UDINT)&ResponseData, 0, sizeof(ResponseData) );
				// Flag zurücksetzen
				httpService_0.send = 0;
				// ResponseCounter merken
				OldResponseCnt = Statistics.responseCounter;
				// nächster Schritt
				HttpStep.No = STEP_CHECK_REQUEST_TYPE;
			}
			break;
	
		/************************************************************/
		/* Anfrage anpassen (POST oder GET)							*/
		/************************************************************/
		case STEP_CHECK_REQUEST_TYPE:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&HttpStep.Text, (UDINT)"STEP_CHECK_REQUEST_TYPE"); 	
			
			// POST
			if( brsstrlen( (UDINT)&RequestHeaderData ) != 0 )
			{
				// String umkopieren
				brsstrcpy( (UDINT)&ParameterList, (UDINT)&RequestHeaderData);
				// nächster Schritt
				HttpStep.No = STEP_SEARCH_SINGLE_DATA;						
			}
			else if( brsstrlen( (UDINT)&RequestedUri ) > brsstrlen((UDINT)httpService_0.pServiceName) )
			{
				// String umkopieren
				brsmemset( (UDINT)&ParameterList, 0, sizeof(ParameterList));	
				// ServiceName löschen, damit nur die Daten übrig bleiben		
				brsmemcpy( (UDINT)&ParameterList, 
							(UDINT)&RequestedUri + brsstrlen((UDINT)httpService_0.pServiceName) + 1,
							brsstrlen((UDINT)&RequestedUri)- brsstrlen((UDINT)httpService_0.pServiceName) - 1);
													
				// nächster Schritt
				HttpStep.No = STEP_SEARCH_SINGLE_DATA;
			}
			else
			{
				// Fehler -> keine Parameter vorhanden
				// nächster Schritt
				HttpStep.No = STEP_ERROR;
			}	
			break;
			
		/************************************************************/
		/* Einzelne Parameter parsen								*/
		/************************************************************/
		case STEP_SEARCH_SINGLE_DATA:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&HttpStep.Text, (UDINT)"STEP_SEARCH_SINGLE_DATA"); 	
			
			// Werte zurücksetzen 
			LastParStartIdx = 0;
			LastParValueStartIdx = 0;
			AdrParameterList = (UDINT)&ParameterList;
			brsmemset( (UDINT)&ParName, 0, sizeof(ParName) );
			brsmemset( (UDINT)&ParValue, 0, sizeof(ParValue) );
			brsmemset( (UDINT)&ReceivedData, 0, sizeof(ReceivedData) );

			brsstrcpy( (UDINT)&Description, (UDINT)"new http command -> " );
			brsstrcat( (UDINT)&Description, (UDINT)&ParameterList );
			// Loggereintrag
			GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)&Description, 0);
			
			// nächster Schritt vorsetzen (bei Fehler wird der Schritt umgesetzt)
			HttpStep.No = STEP_CHECK_CMD_DATA;			
			
			// ganzen String durchsuchen
			for( i=0; i<brsstrlen( (UDINT)&ParameterList)+1; i++)
			{
				pUsint = (USINT*)&ParameterList;
				pUsint = pUsint+i;
				
				// Trennzeichen zwischen den Parametern
				if( (*pUsint == '&') || (*pUsint == 0) )
				{
					LastParStartIdx = i+1;
					
					// Parametervalue umkopieren
					brsmemcpy( 	(UDINT)&ParValue, 
								(UDINT)(AdrParameterList + LastParValueStartIdx),
								i - LastParValueStartIdx);
					
					// Welcher Parameter ist übertragen worden?( case-sesitive)
					if( brsstrcmp( (UDINT)&ParName, (UDINT)"Version") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.Version, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"User") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.User, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"Cmd") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.Cmd, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"CpuName") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.CpuName, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"IoName") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.IoName, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"SetupName") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.SetupName, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"Repeat") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.RepeatMode, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"RepeatCnt") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.RepeatCnt, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"CmdData0") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.CmdData0, (UDINT)&ParValue);
					}
					else if( brsstrcmp( (UDINT)&ParName, (UDINT)"CmdData1") == 0 )
					{
						brsstrcpy( (UDINT)&ReceivedData.CmdData1, (UDINT)&ParValue);
					}
					else
					{
						brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"400 Bad Request unknown parameter");
						brsstrcpy( (UDINT)&ResponseData, (UDINT)"Bad Request parameter -");
						brsstrcat( (UDINT)&ResponseData,  (UDINT)&ParName);
						brsstrcat( (UDINT)&ResponseData, (UDINT)" is not supported");
						// nächster Schritt
						HttpStep.No = STEP_SEND_REPONSE;
						break;
	
					}
					brsmemset( (UDINT)&ParName, 0, sizeof(ParName) );
					brsmemset( (UDINT)&ParValue, 0, sizeof(ParValue) );
				}
				else if( *pUsint == '=')
				{
					// Parameter umkopieren
					brsmemcpy( 	(UDINT)&ParName, 
								(UDINT)(AdrParameterList + LastParStartIdx),
								i - LastParStartIdx);
								
					//Offset der ParameterWerts merken
					LastParValueStartIdx = i+1;
				}
			}
			

			break;
		
		/************************************************************/
		/* Sind alle benötigeten Daten für ein Kommando vorhanden?	*/
		/************************************************************/
		case STEP_CHECK_CMD_DATA:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&HttpStep.Text, (UDINT)"STEP_CHECK_CMD_DATA"); 	

			// Step vorsetzen, damit nur im Fehlerfall der Step geändert werden muss
			HttpStep.No = STEP_WORK_CMD;
			// Response Nachricht vorsetzen, damit nur im Fehlerfall die Nachricht geändert werden muss
			brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 OK");
			brsstrcpy( (UDINT)&ResponseData, (UDINT)"OK command successfully finished ");
			
			// Version der Kommandodaten
			if( (brsstrlen( (UDINT)&ReceivedData.Version) == 0) || 
				(brsstrcmp( (UDINT)&ReceivedData.Version, (UDINT)"0") == 0) )
			{
				// ------> Status des Tests ermittlen, keine Name erforderlich, jeder darf den Status ermitteln	
				if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"GET_TEST_STATE") == 0 ) 
				{
					ReceivedData.CmdStep = GET_TEST_STATE;	
				}
				// ------> Pfad zum zuletzt abgelegten Ergebnis-Files
				else if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"GET_RESULT_PATH") == 0 ) 
				{
					ReceivedData.CmdStep = GET_RESULT_PATH;	
				}
				// Benutzer übergeben? -> alle Kommandos, wo eine Name notwendig ist
				else if( brsstrlen( (UDINT)&ReceivedData.User) != 0 ) 
				{
					// ist ExternalControl überhaupt verfügbar?
					if( (ExternalControl.bActivateExternControl == 0) ||
						( (ExternalControl.bActivateExternControl == 1) && (brsstrcmp( (UDINT)&ExternalControl.UserName,(UDINT)&ReceivedData.User) == 0)) )
					{
						// Wird das Kommando überhaupt unterstützt (String in Zahlenwert umwandeln)
						//-------------------------------
						// ------> alles ausschalten
						//-------------------------------
						if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_ALL_OFF") == 0 )
						{
							ReceivedData.CmdStep = SWITCH_ALL_OFF;
						}
						//-------------------------------
						// ------> Bestimmte CPU schalten
						//-------------------------------
						else if( (brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_ON_CPU") == 0) ||
								 (brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_OFF_CPU") == 0) )
						{
							// Kommandoschrittkette setzen
							ReceivedData.CmdStep = SWITCH_CPU;		

							// benötigte KommandoDaten überprüfen
							if( (brsstrlen( (UDINT)&ReceivedData.CmdData0) == 0) && (brsstrlen( (UDINT)&ReceivedData.CpuName) == 0) )
							{	// Fehler im Request-String -> Fehler zurücksenden
								brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
								
								brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR Cmd=");
								brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.Cmd);
								brsstrcat( (UDINT)&ResponseData, (UDINT)" need parameter CpuName or CmdData0");
								// nächster Schritt
								HttpStep.No = STEP_SEND_REPONSE;
							}
							// es ist ein Cpu-Name vorhanden
							else if( brsstrlen( (UDINT)&ReceivedData.CpuName) != 0 )
							{	
								// Variable vorbesetzen
								ReceivedData.CmdData0Value = 65535;
								
								for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
								{
									if( brsstrcmp( (UDINT)&ExternalControl.Cpu[i].Name, (UDINT)&ReceivedData.CpuName) == 0 )
									{
										ReceivedData.CmdData0Value = i;
										break;
									}
								}
								
								if( ReceivedData.CmdData0Value == 65535 )
								{
									// Fehler im Request-String -> Fehler zurücksenden
									brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
									
									brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CpuName=");
									brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CpuName);
									brsstrcat( (UDINT)&ResponseData, (UDINT)" not found");
									// nächster Schritt
									HttpStep.No = STEP_SEND_REPONSE;
								}
							}
							// es muss ein Index vorhanden sein
							else
							{	
								// String in Zahlenwert umwandeln
								ReceivedData.CmdData0Value = brsatoi( (UDINT)&ReceivedData.CmdData0 );
								// ist der Wert im richtigen Bereich (nicht außerhalb des Arrays)
								if( (ReceivedData.CmdData0Value < 0) && (ReceivedData.CmdData0Value > sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0])) )
								{
									// Fehler im Request-String -> Fehler zurücksenden
									brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
									
									brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CmdData0=");
									brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CmdData0);
									brsstrcat( (UDINT)&ResponseData, (UDINT)"wrong value range");
									// nächster Schritt
									HttpStep.No = STEP_SEND_REPONSE;
								}
							}
						}
						//-------------------------------
						// ------> bestimmten IO schalten	
						//-------------------------------
						else if( (brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_ON_IO") == 0) ||
								 (brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_OFF_IO") == 0) )
						{
							ReceivedData.CmdStep = SWITCH_IO;		
						
							// benötigte KommandoDaten überprüfen
							if( (brsstrlen( (UDINT)&ReceivedData.CmdData0) == 0) && (brsstrlen( (UDINT)&ReceivedData.IoName) == 0) )
							{	// Fehler im Request-String -> Fehler zurücksenden
								brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");

								brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR Cmd=");
								brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.Cmd);
								brsstrcat( (UDINT)&ResponseData, (UDINT)" need parameter IoName or CmdData0");
								// nächster Schritt
								HttpStep.No = STEP_SEND_REPONSE;
							}
							// es ist ein IO-Name vorhanden
							else if( brsstrlen( (UDINT)&ReceivedData.IoName) != 0 )
							{	
								// Variable vorbesetzen
								ReceivedData.CmdData0Value = 65535;
								
								for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]); i++)
								{
									if( brsstrcmp( (UDINT)&ExternalControl.IO[i].Name, (UDINT)&ReceivedData.IoName) == 0 )
									{
										ReceivedData.CmdData0Value = i;
										break;
									}
								}
								
								if( ReceivedData.CmdData0Value == 65535 )
								{
									// Fehler im Request-String -> Fehler zurücksenden
									brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
									
									brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR IoName=");
									brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.IoName);
									brsstrcat( (UDINT)&ResponseData, (UDINT)" not found");
									// nächster Schritt
									HttpStep.No = STEP_SEND_REPONSE;
								}
							}
							// es miuss ein Index vorhanden sein
							else
							{	
								// String in Zahlenwert umwandeln
								ReceivedData.CmdData0Value = brsatoi( (UDINT)&ReceivedData.CmdData0 );
								// ist der Wert im richtigen Bereich (nicht außerhalb des Arrays)
								if( (ReceivedData.CmdData0Value < 0) && (ReceivedData.CmdData0Value > sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0])) )
								{
									// Fehler im Request-String -> Fehler zurücksenden
									brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
	
									brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CmdData0=");
									brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CmdData0);
									brsstrcat( (UDINT)&ResponseData, (UDINT)"wrong value range");
									// nächster Schritt
									HttpStep.No = STEP_SEND_REPONSE;
								}
							}
						}
						//-------------------------------
						// ------> Setup auswählen	
						//-------------------------------
						else if( (brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"ENABLE_TEST_CPU") == 0) ||
								 (brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"DISABLE_TEST_CPU") == 0) )
						{
							ReceivedData.CmdStep = CHANGE_TESTSETUP;		
						
							// benötigte KommandoDaten überprüfen(SetupAngabe optional)
							if( (brsstrlen( (UDINT)&ReceivedData.CmdData0) == 0) && (brsstrlen( (UDINT)&ReceivedData.CpuName) == 0) )
							{	// Fehler im Request-String -> Fehler zurücksenden
								brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
							
								brsstrcpy( (UDINT)&ResponseData, (UDINT)"Cmd=");
								brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.Cmd);
								brsstrcat( (UDINT)&ResponseData, (UDINT)" need CpuName or CmdData0");
								// nächster Schritt
								HttpStep.No = STEP_SEND_REPONSE;
							}
							// es ist ein Cpu-Name vorhanden
							else if( brsstrlen( (UDINT)&ReceivedData.CpuName) != 0 )
							{	
								// Variable vorbesetzen
								ReceivedData.CmdData0Value = 65535;
								
								for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]); i++)
								{
									if( brsstrcmp( (UDINT)&ExternalControl.Cpu[i].Name, (UDINT)&ReceivedData.CpuName) == 0 )
									{
										ReceivedData.CmdData0Value = i;
										break;
									}
								}
								
								if( ReceivedData.CmdData0Value == 65535 )
								{
									// Fehler im Request-String -> Fehler zurücksenden
									brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
									
									brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CpuName=");
									brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CpuName);
									brsstrcat( (UDINT)&ResponseData, (UDINT)" not found");
									// nächster Schritt
									HttpStep.No = STEP_SEND_REPONSE;
								}
							}
							// es muss ein Index vorhanden sein
							else
							{	
								// String in Zahlenwert umwandeln
								ReceivedData.CmdData0Value = brsatoi( (UDINT)&ReceivedData.CmdData0 );
								// ist der Wert im richtigen Bereich (nicht außerhalb des Arrays)
								if( (ReceivedData.CmdData0Value < 0) && (ReceivedData.CmdData0Value > sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0])) )
								{
									// Fehler im Request-String -> Fehler zurücksenden
									brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");

									brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CmdData0=");
									brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CmdData0);
									brsstrcat( (UDINT)&ResponseData, (UDINT)"wrong value range");
									// nächster Schritt
									HttpStep.No = STEP_SEND_REPONSE;
								}
							}
						}
						// ------> Test starten	
						else if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"START_TEST") == 0 )
							ReceivedData.CmdStep = START_TEST;		
						// ------> Test abbrechen
						else if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"CANCEL_TEST") == 0 ) 
							ReceivedData.CmdStep = CANCEL_TEST;		
						// ------> Test pausieren
						else if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"PAUSE_TEST") == 0 ) 
							ReceivedData.CmdStep = PAUSE_TEST;		
						// ------> ExternalControl aktivieren
						else if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"ENABLE_EXTERNAL_CTRL") == 0 ) 
							ReceivedData.CmdStep = ENABLE_EXTERNAL_CTRL;	
						// ------> ExternalControl wieder deaktivieren
						else if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"DISABLE_EXTERNAL_CTRL") == 0 ) 
							ReceivedData.CmdStep = DISABLE_EXTERNAL_CTRL;	
						// ------> Kommando wird nicht unterstützt	
						else
						{
							// Fehler im Request-String -> Fehler zurücksenden
							brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
							
							brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR Cmd=");
							brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.Cmd);
							brsstrcat( (UDINT)&ResponseData, (UDINT)" not supported");
							// nächster Schritt
							HttpStep.No = STEP_SEND_REPONSE;
						}
					}
					else
					{
						// Fehler im Request-String -> Fehler zurücksenden
						brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
		
						brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR service used by an other user (");
						brsstrcat( (UDINT)&ResponseData, (UDINT)&ExternalControl.UserName);
						brsstrcat( (UDINT)&ResponseData, (UDINT)") access denied");
						// nächster Schritt
						HttpStep.No = STEP_SEND_REPONSE;
					}
				}
				else
				{
					// Fehler im Request-String -> Fehler zurücksenden
					brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
					
					brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR User is missing");
					// nächster Schritt
					HttpStep.No = STEP_SEND_REPONSE;
				}
			}
			else
			{
				// Fehler im Request-String -> Fehler zurücksenden
				brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");

				brsstrcpy( (UDINT)&ResponseData, (UDINT)"Version=");
				brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.Version);
				brsstrcat( (UDINT)&ResponseData, (UDINT)" not supported");
				// nächster Schritt
				HttpStep.No = STEP_SEND_REPONSE;
			}
			break;
			
		/************************************************************/
		/* Kommando bearbeiten										*/
		/************************************************************/
		case STEP_WORK_CMD:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&HttpStep.Text, (UDINT)"STEP_WORK_CMD"); 	
			
			if( (ReceivedData.CmdStep != FINISHED ) &&
				(ReceivedData.CmdStep != GET_TEST_STATE ) &&
				(ReceivedData.CmdStep != GET_RESULT_PATH ) )
			{
				// ExternalControl aktivieren
				ExternalControl.bActivateExternControl = 1;
				brsstrcpy( (UDINT)&ExternalControl.UserName, (UDINT)&ReceivedData.User);
			}
			
			switch( ReceivedData.CmdStep)
			{
				// alle IOs und CPUs ausschalten
				case SWITCH_ALL_OFF:
					
					for( i=0; i<sizeof(ExternalControl.Cpu)/sizeof(ExternalControl.Cpu[0]);i++)
						ExternalControl.Cpu[i].Manual.bDo = 0;
						
					for( i=0; i<sizeof(ExternalControl.IO)/sizeof(ExternalControl.IO[0]);i++)
						ExternalControl.IO[i].Manual.bDo = 0;
				
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
						
				case SWITCH_CPU:
					if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_ON_CPU") == 0 )
						ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Manual.bDo = 1;
					else
						ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Manual.bDo = 0;
						
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
					
				case SWITCH_IO:
					if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"SWITCH_ON_IO") == 0 )
						ExternalControl.IO[ ReceivedData.CmdData0Value ].Manual.bDo = 1;
					else						
						ExternalControl.IO[ ReceivedData.CmdData0Value ].Manual.bDo = 0;
						
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;

				case CHANGE_TESTSETUP:
					// nächster Schritt vorbesetzen, damit nur im Fehlerfall geändert werden muss
					ReceivedData.CmdStep = FINISHED;
				
					// es ist ein optionaler IO-Index vorhanden
					if( brsstrlen( (UDINT)&ReceivedData.CmdData1) != 0 )
					{
						// String in Zahlenwert umwandeln
						ReceivedData.CmdData1Value = brsatoi( (UDINT)&ReceivedData.CmdData1 );
						// ist der Wert im richtigen Bereich (nicht außerhalb des Arrays)
						if( (ReceivedData.CmdData1Value < 0) && (ReceivedData.CmdData1Value > sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[0])) )
						{
							// Fehler im Request-String -> Fehler zurücksenden
							brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
							
							brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CmdData1=");
							brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CmdData1);
							brsstrcat( (UDINT)&ResponseData, (UDINT)"wrong value range");
							// nächster Schritt
							HttpStep.No = STEP_SEND_REPONSE;
						}
						else
						{
							if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"ENABLE_TEST_CPU") == 0 )				
								ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ ReceivedData.CmdData1Value ].bEnable = 1;
							else
								ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ ReceivedData.CmdData1Value ].bEnable = 0;
						}					
					}
					// es ist ein optionaler IO-Name vorhanden
					else if( brsstrlen( (UDINT)&ReceivedData.IoName) != 0 )
					{	
						// Variable vorbesetzen
						ReceivedData.CmdData1Value = 65535;
						
						for( i=0; i<sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[i]); i++)
						{
							if( brsstrcmp( (UDINT)&ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[i].Name, (UDINT)&ReceivedData.CpuName) == 0 )
							{
								ReceivedData.CmdData1Value = i;
								break;
							}
						}
						
						if( ReceivedData.CmdData1Value == 65535 )
						{
							// Fehler im Request-String -> Fehler zurücksenden
							brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
				
							brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR CpuName=");
							brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.CpuName);
							brsstrcat( (UDINT)&ResponseData, (UDINT)" not found");
							// nächster Schritt
							HttpStep.No = STEP_SEND_REPONSE;
						}
						else
						{
							if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"ENABLE_TEST_CPU") == 0 )				
								ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ ReceivedData.CmdData1Value ].bEnable = 1;
							else
								ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ ReceivedData.CmdData1Value ].bEnable = 0;
						}
					}
					// es ist kein Index angegeben -> alle Setups verwenden
					else
					{
						for( i=0; i<sizeof(ExternalControl.Cpu[0].Setup)/sizeof(ExternalControl.Cpu[0].Setup[i]); i++)
						{
							if( brsstrlen( (UDINT)&ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[i].Name ) != 0 )
							{
								if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"ENABLE_TEST_CPU") == 0 )				
									ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ i ].bEnable = 1;
								else
									ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ i ].bEnable = 0;
							}
							// erstes Setup ohne Namen -> trotzdem einschalten
							else if( i == 0 )
							{
								if( brsstrcmp( (UDINT)&ReceivedData.Cmd, (UDINT)"ENABLE_TEST_CPU") == 0 )				
									ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ i ].bEnable = 1;
								else
									ExternalControl.Cpu[ ReceivedData.CmdData0Value ].Setup[ i ].bEnable = 0;
							}
						}
					}	
					break;
					
				case START_TEST:
				
					// es ist ein optionaler Parameter vorhanden
					if( brsstrlen( (UDINT)&ReceivedData.RepeatCnt) != 0 )
					{
						// Zahlenwert übernehmen
						ExternalControl.GlobalTestConfig.TestCpu.RepeatCnt = brsatoi( (UDINT)&ReceivedData.RepeatCnt );
						ExternalControl.GlobalTestConfig.TestSystem.RepeatCnt = brsatoi( (UDINT)&ReceivedData.RepeatCnt );					
					}
					else
					{
						// default 1 eintragen
						ExternalControl.GlobalTestConfig.TestCpu.RepeatCnt = 1;
						ExternalControl.GlobalTestConfig.TestSystem.RepeatCnt = 1;					
					}
				
					// ist ein TestModus eintragen
					if( brsstrlen( (UDINT)&ReceivedData.RepeatMode) != 0 )
					{	

						if( brsstrcmp( (UDINT)&ReceivedData.RepeatMode, (UDINT)"Multi") == 0 )
						{					
							ExternalControl.GlobalTestConfig.TestCpu.bRepeat = 1;
							ExternalControl.GlobalTestConfig.TestCpu.bDuration = 0;
							
							ExternalControl.GlobalTestConfig.TestSystem.bRepeat = 1;
							ExternalControl.GlobalTestConfig.TestSystem.bDuration = 0;
							ExternalControl.GlobalTestConfig.TestSystem.bEndless = 0;
						}						
						else if( brsstrcmp( (UDINT)&ReceivedData.RepeatMode, (UDINT)"Single") == 0 )
						{					
							ExternalControl.GlobalTestConfig.TestCpu.bRepeat = 0;
							ExternalControl.GlobalTestConfig.TestCpu.bDuration = 0;
							
							ExternalControl.GlobalTestConfig.TestSystem.bRepeat = 0;
							ExternalControl.GlobalTestConfig.TestSystem.bDuration = 0;
							ExternalControl.GlobalTestConfig.TestSystem.bEndless = 0;
						}						
						else
						{
							// Fehler im Request-String -> Fehler zurücksenden
							brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 ERROR");
							
							brsstrcpy( (UDINT)&ResponseData, (UDINT)"ERROR RepeatMode=");
							brsstrcat( (UDINT)&ResponseData, (UDINT)&ReceivedData.RepeatMode);
							brsstrcat( (UDINT)&ResponseData, (UDINT)" not supported");
							// nächster Schritt
							HttpStep.No = STEP_SEND_REPONSE;
						}
					}
					// Default Single
					else
					{
						ExternalControl.GlobalTestConfig.TestCpu.bRepeat = 0;
						ExternalControl.GlobalTestConfig.TestCpu.bDuration = 0;
						
						ExternalControl.GlobalTestConfig.TestSystem.bRepeat = 0;
						ExternalControl.GlobalTestConfig.TestSystem.bDuration = 0;
						ExternalControl.GlobalTestConfig.TestSystem.bEndless = 0;
					}
					
					ExternalControl.Cmd.bStart = 1;
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
					
				case CANCEL_TEST:
					ExternalControl.Cmd.bCancel = 1;
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
					
				case PAUSE_TEST:				
					ExternalControl.Cmd.bPause = !ExternalControl.Cmd.bPause;
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
					
				case GET_TEST_STATE:				
					if( ExternalControl.Status.bBusy == 1)
					{
						brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 OK");
					
						brsstrcpy( (UDINT)&ResponseData, (UDINT)"OK Busy");
					}
//					else if( ExternalControl.Status.bError == 1)
//					{
//						brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 OK");
//
//						brsstrcpy( (UDINT)&ResponseData, (UDINT)"OK Error");
//					}
					else 
					{
						brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 OK");
						
						brsstrcpy( (UDINT)&ResponseData, (UDINT)"OK Finished");
					}		
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;

				case DISABLE_EXTERNAL_CTRL:
					// ExternalControl deaktivieren
					ExternalControl.bActivateExternControl = 0;
					brsstrcpy( (UDINT)&ExternalControl.UserName, (UDINT)"");
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
					
				case ENABLE_EXTERNAL_CTRL:
					// ExternalControl aktivieren
					ExternalControl.bActivateExternControl = 1;
					brsstrcpy( (UDINT)&ExternalControl.UserName, (UDINT)&ReceivedData.User);
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;

				case GET_RESULT_PATH:
					// Ergebnisfile 
					brsstrcpy( (UDINT)&ResponseHeader.status, (UDINT)"200 OK");
				
					brsstrcpy( (UDINT)&ResponseData, (UDINT)&ExternalControl.Result.Path);
					
					// nächster Schritt
					ReceivedData.CmdStep = FINISHED;
					break;
																			
				case FINISHED:
					// nächster Schritt
					HttpStep.No = STEP_SEND_REPONSE;
					break;	
			}
		
			break;
	
			
			
		/************************************************************/
		/* Response schicken										*/
		/************************************************************/
		case STEP_SEND_REPONSE:			
			/* Schritt-Text */
			brsstrcpy( (UDINT)&HttpStep.Text, (UDINT)"STEP_SEND_REPONSE"); 	
		
			brsstrcpy( (UDINT)&ResponseHeader.protocol, (UDINT)"HTTP/1.1");
			// Antwort an http-Client zurücksenden
			httpService_0.send = 1;
			
			if( OldResponseCnt != Statistics.responseCounter )
			{
				// nächster Schritt
				HttpStep.No = STEP_WAIT;
			}			
			break;	
				
	}
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
}

