PROGRAM _INIT

	//********************************************************
	// Testeinstellungen									
	//********************************************************
	// Name des Tests
	TestControl.Settings.Name := 'Testcase02' ;						// MANUAL CONFIGURATION
	// Test darf Parallel gestartet werden 
	TestControl.Settings.bParallelUsePossible := 0;					// MANUAL CONFIGURATION
	// aktuellen Schritttext der Schrittkette übergeben 
	TestControl.Status.pActStepText := ADR(Step.Text);
	//********************************************************

	//********************************************************
	// Test registrieren									
	//********************************************************
	// Test am System anmelden 
	GPI_SeqRegTestCase_0.Enable := 1;
	GPI_SeqRegTestCase_0.Ident := gGPI_TestSequenceIdent;
	GPI_SeqRegTestCase_0.pCaseData := ADR(TestControl);
	GPI_SeqRegTestCase_0.DataLen := SIZEOF(TestControl);
	GPI_SeqRegTestCase_0.bOverwriteExist := gTestConfig.TestCase.bOverWriteExisting;
	GPI_SeqRegTestCase_0;	

END_PROGRAM

PROGRAM _CYCLIC

	// aktuelle Zeit ermitteln
	DTGetTime_0(enable := 1);

	//****************************
	// Schrittkette 			
	//****************************
	CASE Step.No OF
		//************************************************
		// Initialisierung des Task hat funktioniert	
		//************************************************
		 STEP_CHECK_INIT:			
			// Schritt-Text
			Step.Text := 'STEP_CHECK_INIT'; 		
		
			//****************************************
			// hat die Registrierung funktioniert?
			//****************************************
			IF( GPI_SeqRegTestCase_0.Status <> 0 AND GPI_SeqRegTestCase_0.Status <> warnGPI_TEST_SEQ_TEST_REPLACED ) OR 
			  ( GPI_SeqRegTestCase_0.Status = warnGPI_TEST_SEQ_TEST_REPLACED AND gTestConfig.TestCase.bOverWriteExisting = 0 ) THEN
				// Fehlerflag setzen
				TestControl.Status.bError := 1;
				// nächster Schritt
				Step.No := STEP_ERROR;			
			ELSE			
				// nächster Schritt
				Step.No := STEP_WAIT;			
			END_IF
							
		//***************************************
		// auf Kommando warten		  			
		//***************************************
		STEP_WAIT:			
			// Schritt-Text
			Step.Text := 'STEP_WAIT'; 		
			
			//************************
			// Kommandos abfragen 	
			//************************
			// soll der Test laufen?
			IF TestControl.Cmd.bStart = 1 OR TestControl.Cmd.bStop = 1 THEN 
				// Test starten, Stati setzen
				TestControl.Status.bRunning := 1;
				TestControl.Status.bFinished := 0;
				TestControl.Status.bError := 0;
				// Nur Startkommando zurücksetzen
				TestControl.Cmd.bStart := 0;
				// nächster Schritt
				Step.No := STEP_OPEN_XML_LOG;
			// Test zurücksetzen
			ELSIF TestControl.Cmd.bReset = 1 THEN
				// Merker zurücksetzen

				// Kommando zurücksetzen
				TestControl.Cmd.bReset := 0;	
			END_IF
			
		//****************************************
		// XML-LOG File öffnen					
		//****************************************
		STEP_OPEN_XML_LOG:			
			// Schritt-Text
			Step.Text := 'STEP_OPEN_XML_LOG'; 		
			
			Status := TestLogOpenFile( ADR(gLogFileName), ADR(gTestConfig.FileDeviceName), 0, gLogIdent);
			
			// Status auswerten 
			IF  Status = 0 OR Status = ERR_LOG_FILE_ALREADY_OPEN OR Status = ERR_LOG_CLOSE_MARK_NOT_FOUND THEN	 // keine Fehler oder File ist bereits offen oder interner Fehler->trotzdem weitermachen
				// nächster Schritt
				Step.No := STEP_PREPARE_LOGGING;
			ELSIF Status <> 65535 THEN
				// nächster Schritt
				Step.No := STEP_ERROR;
			END_IF
				
		//****************************************
		// Loggging vorbereiten	
		//****************************************
		STEP_PREPARE_LOGGING:			
			// Schritt-Text
			Step.Text := 'STEP_PREPARE_LOGGING'; 		

			// Testcase starten
			TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_START, ADR(TestControl.Settings.Name), DTGetTime_0.DT1, TASK_CLASS_4);
				
			// Test soll gestoppt werden
			IF TestControl.Cmd.bStop = 1 THEN
				// Kommando zurücksetzen
				TestControl.Cmd.bStop := 0;
				// Logeintrag erstellen
		 		TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, ADR('Test stopped by user'), DTGetTime_0.DT1, TASK_CLASS_4);
				// nächster Schritt
				Step.No := STEP_TEST_COMPLETE_LOGFILE;
			ELSE
				// nächster Schritt
				Step.No := STEP_DO_YOUR_CODE_HERE;
			END_IF;
								
		//************************************************
		// Warten, bis alle Module aktiv sind
		//************************************************
		STEP_DO_YOUR_CODE_HERE:			
			// Schritt-Text
			Step.Text := 'STEP_DO_YOUR_CODE_HERE'; 		
		
			// hier kann gewartet werden, bis Testausgangssituation erreicht wurde, zB
			//	- alle Module "ModulOk = TRUE" liefern,
			//	- externe Geräte zurückgesetzt sind
			//	- alle benötigten Geräte eingeschalten sind
			
		
			TON_TimeOut.IN := 1;
			TON_TimeOut.PT := t#1000ms;
			TON_TimeOut;
			
			// nächster Schritt
			IF TON_TimeOut.Q = 1 THEN
				// nächster Schritt
				Step.No := STEP_TEST_COMPLETE_LOGFILE;	
			END_IF;					
					
		//***************************************************
		// Testdurchlauf ist beendet, Logeintrag erstellen
		//***************************************************
		STEP_TEST_COMPLETE_LOGFILE:
			// Schritt-Text
			Step.Text := 'STEP_TEST_COMPLETE_LOGFILE'; 		
			
			// Zusammenfassung ins XML-Logfile eintragen
			Description := 'Test finished';
			TestLogEntry( gLogIdent, LOG_TYPE_LOG_ENTRY, ADR(Description), 0, TASK_CLASS_4);
						
			// Testcase abschließen 				
			 TestLogEntry( gLogIdent, LOG_TYPE_TESTCASE_END, ADR(''), 0, TASK_CLASS_4);
			// Status setzen
			TestControl.Status.bRunning := 0;
			TestControl.Status.bFinished := 1;
			// Schrittkette wieder auf Start stellen
			Step.No := STEP_WAIT;		
	
		//*********************************************************************
		// FEHLERABBRUCH
		//*********************************************************************
		STEP_ERROR:
			// Schritt-Text
			Step.Text := 'STEP_ERROR'; 		
			
			// Status setzen 
			TestControl.Status.bRunning := 0;
			TestControl.Status.bError := 1;
			TestControl.Status.bFinished := 1;
			
	END_CASE;		 
END_PROGRAM

PROGRAM _EXIT
	(* Insert code here *)
	 
END_PROGRAM

