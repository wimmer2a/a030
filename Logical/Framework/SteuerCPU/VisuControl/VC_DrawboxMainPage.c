#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_FIRST_RUN = 0,
	STEP_CLEAR_CONTENT,
	STEP_DRAW_CONTENT,
	
	
	
	
};

void DrawMainPageStandardRow();
void DrawMainPageConfigRow();

void DrawboxMainPage(void)
{
	UINT NeededRowCnt = 0;
	UINT TmpCnt = 0;

	/* Zeitgeber für die Textumschaltung bei Various Infomations*/
	TON_VariousInfo.IN = 1;
	TON_VariousInfo.PT = 5000;
	TON(&TON_VariousInfo);
	
	/* Timer abgelaufen? */
	if( TON_VariousInfo.Q == 1)
	{	
		/* nächste Info anzeigen */												
		DrawBoxMainPage.Intern.VariousInfoIdx++;
		
		/* Timer zurücksetzen */
		TON_VariousInfo.IN = 0;
		TON(&TON_VariousInfo);
	}			
	/* kann auf die Visu zugegriffen werden? */
	if( bVcReady == 1 )
	{
    	/* Zugriff auf die Visu */
		Status = VA_Saccess(1,VcHandle);
        if( Status == 0 )
        {
			Status = VA_GetTouchAction( 1, VcHandle, 1, (UDINT)&Touch);

            /* Zugriff auf die Drawbox */
            StatusAttach = VA_Attach(1,VcHandle,0,(UDINT)&DrawBoxMainPage.General.Path);
         
			/* Hat sich die Einstellung geändert? */
			if( Visu.MainPage.bHideUnselectedCpuSetup != Visu.MainPage.bOldHideUnselectedCpuSetup )
			{

				/* Touchkoordinaten löschen */
				brsmemset( (UDINT)&DrawBoxMainPage.TouchCoor, 0, sizeof(DrawBoxMainPage.TouchCoor));

				/* ermittlen, wieviele Zeilen benötigt werden */
				MaxNeededRowCnt = 0;
				/* Schleife über alle CPUs */
				for( i=0; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
				{	
					/* ist die CPU konfiguriert? */
					if(brsstrlen((UDINT)&gMasterConfig.Cpu[i].CpuName) != 0) 
					{
						TmpCnt = 0;
						bMultiSetup = 0;
						/* alle konfigurierten Setups durchgehen */
						for(j=0; j<sizeof(gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
						{
							if( (gMasterConfig.Cpu[i].Setup[j].bEnable == 1) || (j == 0) )
								TmpCnt++;
						}
						/* wenn mehr als eine Konfiguration angzeigt werden muss -> eine zeile zusätzlich berechnen */
						if(TmpCnt > 1)
							bMultiSetup = 1;						
						
						TmpCnt = 0;
						/* alle konfigurierten Setups durchgehen */
						for(j=0; j<sizeof(gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
						{
							/* Pointer auf die richtigen Cpu-Daten legen */
							pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
							
							/* CPU ist enabled */
							if( pCpuData->TestSettings.Setup[j].bEnable == 1)
							{
								TmpCnt++;
							}
							/* Setup ist disabled aber konfiguriert? */
							else if( (gMasterConfig.Cpu[i].Setup[j].bEnable == 1) || ( (j == 0) && (bMultiSetup == 0) )	)
							{
								if( Visu.MainPage.bHideUnselectedCpuSetup == 0)
								{
									TmpCnt++;
								}
							}
						}
						
						if( (bMultiSetup == 1) && (TmpCnt >= 1) )
							TmpCnt++;							
					}
					DrawBoxMainPage.Intern.NeededRow[i] = TmpCnt;
					MaxNeededRowCnt += TmpCnt;
				}
				
				/* Schrittkette zurücksetzen */
				DrawBoxMainPage.Intern.Step.No = STEP_FIRST_RUN;
				/* StartIndex zurücksetzen */
				DrawBoxMainPage.Intern.StartCpuIdx = 0;
			}			
			
			  
		    if(StatusAttach == 0)        
            {
            
				switch( DrawBoxMainPage.Intern.Step.No )
				{
					/********************************************************/
					/* Erster Aufruf der Seite 								*/
					/********************************************************/
					case STEP_FIRST_RUN:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxMainPage.Intern.Step.Text, (UDINT)"STEP_FIRST_RUN");
					    
						/* Drawbox Breite ermitteln */
						if( DrawBoxMainPage.General.Width == 0)
			                Status = VA_GetDisplayInfo(1,VcHandle,1,(UDINT)&DrawBoxMainPage.General.Width );
							
		                /* Drawbox Höhe ermitteln*/
						if( DrawBoxMainPage.General.Height == 0)
		              		Status = VA_GetDisplayInfo(1,VcHandle,2,(UDINT)&DrawBoxMainPage.General.Height);
						
						/* Zeilenanzahl berechnen */	
						DrawBoxMainPage.General.MaxRowPerColumn = (DrawBoxMainPage.General.Height - DrawBoxMainPage.FrameHeader.RightBitmapHeight)/ DrawBoxMainPage.General.RowHeight;
						
						/* Zeilenbreite berechnen */
						DrawBoxMainPage.General.RowWidth = 0;							
						/* Testenable */
						DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.TestEnable.BitmapGap * 2 + DrawBoxMainPage.TestEnable.BitmapWidth;
						/* DO Status  */
						if( gMasterConfig.Visu.MainPage.bHideDoState == 0 )
							DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.DoState.BitmapGap * 2 + DrawBoxMainPage.DoState.BitmapWidth;
						/* CPU Name */
						DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.CpuNameLen;
						/* OnlineState */
						DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.CpuState.BitmapGap * 2 + DrawBoxMainPage.CpuState.BitmapWidth;
						/* AR/AS */
						if( gMasterConfig.Visu.MainPage.bHideVariousInfo == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.VariousInfoLen)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.VariousInfoLen;
							else
								gMasterConfig.Visu.MainPage.bHideVariousInfo = 1;
						}
						/* Testcasename */
						if( gMasterConfig.Visu.MainPage.bHideTestcaseName == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestcaseNameLen)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestcaseNameLen;
							else
								gMasterConfig.Visu.MainPage.bHideTestcaseName = 1;
						}
						/* Testcasecount */
						if( gMasterConfig.Visu.MainPage.bHideTestcaseCnt == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestcaseCountLen)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestcaseCountLen;
							else
								gMasterConfig.Visu.MainPage.bHideTestcaseCnt = 1;
						}
						/* Testsystemcount */
						if( gMasterConfig.Visu.MainPage.bHideTestSystemCnt == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestsystemCountLen)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestsystemCountLen;
							else
								gMasterConfig.Visu.MainPage.bHideTestSystemCnt = 1;
						}
						/* Test Status  */
						if( gMasterConfig.Visu.MainPage.bHideTestState == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.TestState.BitmapGap * 2 + DrawBoxMainPage.TestState.BitmapWidth)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.TestState.BitmapGap * 2 + DrawBoxMainPage.TestState.BitmapWidth;				
							else
								gMasterConfig.Visu.MainPage.bHideTestState = 1;
						}
						/* Frameworkstate */
						if( gMasterConfig.Visu.MainPage.bHideFrameworkState == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.FrameworkStateLen)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.FrameworkStateLen;
							else
								gMasterConfig.Visu.MainPage.bHideFrameworkState = 1;
						}
						/* TextCPU Control Step */
						if( gMasterConfig.Visu.MainPage.bShowTestCpuControlStep == 1 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxMainPage.General.Width > DrawBoxMainPage.General.RowWidth + DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestCpuControlStepLen)
								DrawBoxMainPage.General.RowWidth += DrawBoxMainPage.Text.Gap + DrawBoxMainPage.Text.TestCpuControlStepLen;
							else
								gMasterConfig.Visu.MainPage.bShowTestCpuControlStep = 0;
						}	
						
										
						/* wird die Drawbox zu klein, um alle CPUs auf einmal anzuzeigen? */
						if( DrawBoxMainPage.General.MaxRowPerColumn * (DrawBoxMainPage.General.Width / DrawBoxMainPage.General.RowWidth) < MaxNeededRowCnt)
						{ 
							/* Umschaltbutton anzeigen */
							DrawBoxMainPage.General.bShowButton = 1;
							/* Eine Zeile weniger anzeigen */
							DrawBoxMainPage.General.MaxRowPerColumn = DrawBoxMainPage.General.MaxRowPerColumn - 1;
						}
						
						/* FrameHeader zusammensetzen */
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.FrameHeader.LeftBitmapIndex, 0, 0);
					
						/* wieviele Zeilen können nebeneinander gezeichnet werden? */
						for( ColumnCnt=1; ColumnCnt < (DrawBoxMainPage.General.Width / DrawBoxMainPage.General.RowWidth);  ColumnCnt++)
						{
								if( MaxNeededRowCnt/DrawBoxMainPage.General.MaxRowPerColumn + 1  == ColumnCnt)
									break;
						}
														
						/* den rechten Teil des Frames zusammensetzen */
						for(x1=10;; )
						{
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.FrameHeader.RightBitmapIndex, x1, 0);
						
							/* hat das bmp nochmal Platz?*/
							if( x1 + DrawBoxMainPage.FrameHeader.RightBitmapWidth > ( DrawBoxMainPage.General.RowWidth * ColumnCnt - DrawBoxMainPage.FrameHeader.RightBitmapWidth) )
							{
								Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.FrameHeader.RightBitmapIndex,DrawBoxMainPage.General.RowWidth * ColumnCnt - DrawBoxMainPage.FrameHeader.RightBitmapWidth, 0);
								break;
							}
							else
								x1 += DrawBoxMainPage.FrameHeader.RightBitmapWidth - 10;
						}
						
						/* Überschrift erstellen */
						for(i=0;i<(DrawBoxMainPage.General.Width / DrawBoxMainPage.General.RowWidth); i++)
						{
							/* muss Spalte angezeigt werden? */
							if( i * DrawBoxMainPage.General.MaxRowPerColumn > MaxNeededRowCnt )
								break;
							/* X-Koordinate zurücksetzen */
							DrawBoxMainPage.Intern.x1 = i*DrawBoxMainPage.General.RowWidth;						
							/* Testenable */
							DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestEnable.BitmapGap;
					//		Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, DrawBoxMainPage.General.BackColor1, "Enable");													  
							DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestEnable.BitmapGap + DrawBoxMainPage.TestEnable.BitmapWidth;
							/* DO Status  */
//							if( gMasterConfig.Visu.MainPage.bHideDoState == 0 )
//							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.DoState.BitmapGap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "DO");													  
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.DoState.BitmapGap + DrawBoxMainPage.DoState.BitmapWidth;
//							}
							/* CPU Name */
							DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "CPU Name");													  
							DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.CpuNameLen;
							/* OnlineState */
							DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.CpuState.BitmapGap * 2 + DrawBoxMainPage.CpuState.BitmapWidth;
							/* AR/AS */
							if( gMasterConfig.Visu.MainPage.bHideVariousInfo == 0 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Versions");
								DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.VariousInfoLen;
							}
							/* Testcasename */
							if( gMasterConfig.Visu.MainPage.bHideTestcaseName == 0 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0,7, "act. Testcase");
								DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.TestcaseNameLen;
							}							
							/* Testcasecount */
							if( gMasterConfig.Visu.MainPage.bHideTestcaseCnt == 0 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Testcounter");
								DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.TestcaseCountLen;
							}									
							/* TestSystem */
							if( gMasterConfig.Visu.MainPage.bHideTestSystemCnt == 0 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Recount");
								DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.TestsystemCountLen;
							}									
							/* TestStatus */
							if( gMasterConfig.Visu.MainPage.bHideTestState == 0 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestState.BitmapGap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0,  7, "State");													  
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestState.BitmapGap + DrawBoxMainPage.TestState.BitmapWidth;
							}									
							/* Framework Status */
							if( gMasterConfig.Visu.MainPage.bHideFrameworkState == 0 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Framework State");
								DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.FrameworkStateLen;
							}									
							/* TestCpu CotrolStep */
							if( gMasterConfig.Visu.MainPage.bShowTestCpuControlStep == 1 )
							{
								DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, (DrawBoxMainPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "TestCpu Step");
								DrawBoxMainPage.Intern.x1 +=  DrawBoxMainPage.Text.TestCpuControlStepLen;
							}									
						}
						
						/* nächster Schritt */
						DrawBoxMainPage.Intern.Step.No = STEP_CLEAR_CONTENT;
						//break;			keine BREAK!!!!!
						
					/********************************************************/
					/* Inhalt löschen 										*/
					/********************************************************/
					case STEP_CLEAR_CONTENT:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxMainPage.Intern.Step.Text, (UDINT)"STEP_CLEAR_CONTENT");						
						/* Inhalt der Drawbox löschen */
						Status = VA_Rect( 1, 
										  VcHandle, 
										  0, 
										  DrawBoxMainPage.FrameHeader.RightBitmapHeight, 
										  DrawBoxMainPage.General.Width, 
										  DrawBoxMainPage.General.Height, 			
										  DrawBoxMainPage.General.BackColor2, 
										  DrawBoxMainPage.General.BackColor2);
						
						/* Flag setzen */				  
						DrawBoxMainPage.Intern.bFirstDraw = 1;
						/* nächster Schritt */
						DrawBoxMainPage.Intern.Step.No = STEP_DRAW_CONTENT;
						//break;			keine BREAK!!!!!
				
					/********************************************************/
					/* Inhalt zeichnen 										*/
					/********************************************************/
					case STEP_DRAW_CONTENT:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxMainPage.Intern.Step.Text, (UDINT)"STEP_DRAW_CONTENT");
						
						/* ist der Touch gedrückt worden? */
						if( (Touch.status == 1) && (Touch.status != OldTouch.status) )
						{								
							/* ist die Visu gesperrt? oder der Detailframe wird nicht angezeigt*/
							if( (Visu.LockLayer.StatusDatapoint == 1) && (Visu.MainPage.DetailFrame.StatusDatapoint == 1) ) 
							{
								/* Schleife über alle CPUs */
								for( i=DrawBoxMainPage.Intern.StartCpuIdx; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
								{	
									/* Pointer auf die richtigen Cpu-Daten legen */
									pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
									
									/* ist ein Test am Start oder ist die externe Kontrolle aktiv? */
									if( (gTestControl.Cmd.bStart == 0) && (gVisualisation.bExternalControlActivated == 0) )
									{
										/* wurde auf Enable gedrückt */
										if( (Touch.x >= DrawBoxMainPage.TouchCoor[i].Enable.x) && (Touch.x <= DrawBoxMainPage.TouchCoor[i].Enable.x + DrawBoxMainPage.TouchCoor[i].Enable.Width) &&
											(Touch.y >= DrawBoxMainPage.TouchCoor[i].Enable.y) && (Touch.y <= DrawBoxMainPage.TouchCoor[i].Enable.y + DrawBoxMainPage.TouchCoor[i].Enable.Height) )
										{
											/* Enable wechseln */
											for(x=0; x<sizeof(pCpuData->TestSettings.Setup)/sizeof(pCpuData->TestSettings.Setup[0]); x++)
											{
												/* Enable wechseln */
												pCpuData->TestSettings.Setup[x].bEnable = !pCpuData->TestSettings.Setup[x].bEnable;
												/* neu Ausgabe triggern */
												brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].TestcaseCount[x], (UDINT)"");
												DrawBoxMainPage.OldStates[i].ActTestCnt += 1;
												DrawBoxMainPage.OldStates[i].ActTestSystemCnt[x] += 1;
												DrawBoxMainPage.OldStates[i].bTestFailed[x] = !DrawBoxMainPage.OldStates[i].bTestFailed[x];
												brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].FrameworkStateString[x], (UDINT)"");
												break;
											}
											/* Ausblenden aktiv */
											if( Visu.MainPage.bHideUnselectedCpuSetup == 1 )
											{
												/* es wird eine Zeile weniger angezeigt */
												DrawBoxMainPage.Intern.NeededRow[i]--;
												/* Touchkoordinaten löschen */
												brsmemset( (UDINT)&DrawBoxMainPage.TouchCoor, 0, sizeof(DrawBoxMainPage.TouchCoor));
													
												/* Liste neu Zeichnen */
												DrawBoxMainPage.Intern.Step.No = STEP_CLEAR_CONTENT;
												break;
											}
										}

										for(x=0; x<sizeof(pCpuData->TestSettings.Setup)/sizeof(pCpuData->TestSettings.Setup[0]); x++)
										{
											/* wurde auf Enable gedrückt -> Setups sind vorhanden */
											if( (DrawBoxMainPage.TouchCoor[i].EnableSetup[x].x != 0) &&
												(Touch.x >= DrawBoxMainPage.TouchCoor[i].EnableSetup[x].x) && 
												(Touch.x <= DrawBoxMainPage.TouchCoor[i].EnableSetup[x].x + DrawBoxMainPage.TouchCoor[i].EnableSetup[x].Width) &&
												(Touch.y >= DrawBoxMainPage.TouchCoor[i].EnableSetup[x].y) && 
												(Touch.y <= DrawBoxMainPage.TouchCoor[i].EnableSetup[x].y + DrawBoxMainPage.TouchCoor[i].EnableSetup[x].Height) )
											{
												/* Enable wechseln */
												pCpuData->TestSettings.Setup[x].bEnable = !pCpuData->TestSettings.Setup[x].bEnable;
												/* neu Ausgabe triggern */
												DrawBoxMainPage.OldStates[i].ActTestSystemCnt[x] += 1;
												brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].TestcaseCount[x], (UDINT)"");
												DrawBoxMainPage.OldStates[i].bTestFailed[x] = !DrawBoxMainPage.OldStates[i].bTestFailed[x];
												brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].FrameworkStateString[x], (UDINT)"");
												/* Ausblenden aktiv */
												if( Visu.MainPage.bHideUnselectedCpuSetup == 1 )
												{
													/* Touchkoordinaten löschen */
													brsmemset( (UDINT)&DrawBoxMainPage.TouchCoor, 0, sizeof(DrawBoxMainPage.TouchCoor));
													/* Liste neu Zeichnen */
													DrawBoxMainPage.Intern.Step.No = STEP_CLEAR_CONTENT;
												}
												break;
											}
										}
										if( DrawBoxMainPage.Intern.Step.No == STEP_CLEAR_CONTENT )
										{
											/* es wird eine Zeile weniger angezeigt */
											if( DrawBoxMainPage.Intern.NeededRow[i] == 2 ) 
												DrawBoxMainPage.Intern.NeededRow[i] = 0;
											else
												DrawBoxMainPage.Intern.NeededRow[i]--;
											break;
										}
										
										/* wird das DO angezeigt? */
										if( gMasterConfig.Visu.MainPage.bHideDoState == 0 )
										{
											/* wurde auf DO gedrückt */
											if( (Touch.x >= DrawBoxMainPage.TouchCoor[i].Do.x) && (Touch.x <= DrawBoxMainPage.TouchCoor[i].Do.x + DrawBoxMainPage.TouchCoor[i].Do.Width) &&
												(Touch.y >= DrawBoxMainPage.TouchCoor[i].Do.y) && (Touch.y <= DrawBoxMainPage.TouchCoor[i].Do.y + DrawBoxMainPage.TouchCoor[i].Do.Height) )
											{
												/* Ausgang schalten */
												gMasterConfig.Cpu[i].bDo = !gMasterConfig.Cpu[i].bDo;
												break;
											}
										}
									}																																										

									/* wurde auf DetailFrame gedrückt */
									if( (Touch.x >= DrawBoxMainPage.TouchCoor[i].DetailFrame.x) && (Touch.x <= DrawBoxMainPage.TouchCoor[i].DetailFrame.x + DrawBoxMainPage.TouchCoor[i].DetailFrame.Width) &&
										(Touch.y >= DrawBoxMainPage.TouchCoor[i].DetailFrame.y) && (Touch.y <= DrawBoxMainPage.TouchCoor[i].DetailFrame.y + DrawBoxMainPage.TouchCoor[i].DetailFrame.Height) )
									{
										/* Details öffnen */
										Visu.MainPage.CpuFrame[i].bDetail = 1;
										break;
									}
							
									/* Previous-Button gedrückt? */
									if( (DrawBoxMainPage.PrevButton.bEnabled == 1) &&
										(Touch.x >= DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.PrevButton.x) && (Touch.x <= DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.PrevButton.x + DrawBoxMainPage.PrevButton.Width) &&
										(Touch.y >= DrawBoxMainPage.General.y_StartPosition + DrawBoxMainPage.PrevButton.y) && (Touch.y <= DrawBoxMainPage.General.y_StartPosition + DrawBoxMainPage.PrevButton.y + DrawBoxMainPage.PrevButton.Height) )
									{
										/* Touchkoordinaten löschen */
										brsmemset( (UDINT)&DrawBoxMainPage.TouchCoor, 0, sizeof(DrawBoxMainPage.TouchCoor));
										/* Umblättern */
										NeededRowCnt = 0;
										/* Schleife über alle CPUs */
										for( i=DrawBoxMainPage.Intern.StartCpuIdx; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i--)
										{	
											/* ist die CPU konfiguriert? */
											if(brsstrlen((UDINT)&gMasterConfig.Cpu[i].CpuName) != 0) 
											{
												/* hat die nächste CPU noch Platz? */
												if( DrawBoxMainPage.General.MaxRowPerColumn >= NeededRowCnt + DrawBoxMainPage.Intern.NeededRow[i] )
												{
													NeededRowCnt += DrawBoxMainPage.Intern.NeededRow[i];
												}
												else
												{
													DrawBoxMainPage.Intern.StartCpuIdx = i;
													break;
												}
											}
										}	
										
										/* Liste neu Zeichnen */
										DrawBoxMainPage.Intern.Step.No = STEP_CLEAR_CONTENT;
										break;
									}
									
									/* next-Button gedrückt? */
									if( (DrawBoxMainPage.NextButton.bEnabled == 1) &&
										(Touch.x >= DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.NextButton.x) && (Touch.x <= DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.NextButton.x + DrawBoxMainPage.NextButton.Width) &&
										(Touch.y >= DrawBoxMainPage.General.y_StartPosition + DrawBoxMainPage.NextButton.y) && (Touch.y <= DrawBoxMainPage.General.y_StartPosition + DrawBoxMainPage.NextButton.y + DrawBoxMainPage.NextButton.Height) )
									{
										/* Touchkoordinaten löschen */
										brsmemset( (UDINT)&DrawBoxMainPage.TouchCoor, 0, sizeof(DrawBoxMainPage.TouchCoor));
										/* Umblättern */
										NeededRowCnt = 0;
										/* Schleife über alle CPUs */
										for( i=DrawBoxMainPage.Intern.StartCpuIdx; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
										{	
											/* ist die CPU konfiguriert? */
											if(brsstrlen((UDINT)&gMasterConfig.Cpu[i].CpuName) != 0) 
											{
												/* hat die nächste CPU noch Platz? */
												if( DrawBoxMainPage.General.MaxRowPerColumn >= NeededRowCnt + DrawBoxMainPage.Intern.NeededRow[i] )
												{
													NeededRowCnt += DrawBoxMainPage.Intern.NeededRow[i];
												}
												else
												{
													DrawBoxMainPage.Intern.StartCpuIdx = i;
													break;
												}
											}
										}											
										/* Liste neu Zeichnen */
										DrawBoxMainPage.Intern.Step.No = STEP_CLEAR_CONTENT;
										break;
									}
								}
							}										
						}
						
						/* Daten zurücksetzen */
						DrawBoxMainPage.Intern.RowCount = 0;
							
						for(i=DrawBoxMainPage.Intern.StartCpuIdx; i<sizeof(gMasterConfig.Cpu)/sizeof(gMasterConfig.Cpu[0]); i++)
						{
							/* Pointer auf die richtigen Cpu-Daten legen */
							pCpuData = (Cpu_typ*)(gCpuDataAdr + sizeof(Cpu_typ)*i);
						
							/* muss die CPU angezeigt werden? */
							if( (brsstrlen((UDINT)&gMasterConfig.Cpu[i].CpuName) != 0) && 
								( (Visu.MainPage.bHideUnselectedCpuSetup == 0) || 
								  ( (Visu.MainPage.bHideUnselectedCpuSetup == 1) && (DrawBoxMainPage.Intern.NeededRow[i]!= 0)) ) ) 
							{
								/* CPU hat noch Platz? */
								if( DrawBoxMainPage.Intern.RowCount + DrawBoxMainPage.Intern.NeededRow[i] <= DrawBoxMainPage.General.MaxRowPerColumn )
								{
									j=0;
									/* es wird immer die Standardzeile benötigt */
									DrawMainPageStandardRow();
									/* Zeilencounter erhöhen */
									DrawBoxMainPage.Intern.RowCount++;	

									/* es werden mehrere Zeilen benötigt */
									if( DrawBoxMainPage.Intern.NeededRow[i] > 1 )
									{
										/* Schleife über alle Konfigurationen */
										for( j=0; j<sizeof(gMasterConfig.Cpu[0].Setup)/sizeof(gMasterConfig.Cpu[0].Setup[0]); j++)
										{														
											/* ist eine Konfiguration vohanden */	
											if( gMasterConfig.Cpu[i].Setup[j].bEnable == 1) 
											{	
												if( (Visu.MainPage.bHideUnselectedCpuSetup == 0) ||
													( (Visu.MainPage.bHideUnselectedCpuSetup == 1) && (pCpuData->TestSettings.Setup[j].bEnable == 1) ) )
												{
						
													DrawMainPageConfigRow();
													/* Zeilencounter erhöhen */
													DrawBoxMainPage.Intern.RowCount++;	
												}
											}
										}
									}								
								}
								else
								{
									/* EndIndex merken */
									DrawBoxMainPage.Intern.EndCpuIdx = i;
									break;			  
								}
							}
						}
						/* kann noch weiter geblättert werden? */
						if( (DrawBoxMainPage.Intern.RowCount < DrawBoxMainPage.General.MaxRowPerColumn) && 
							(DrawBoxMainPage.Intern.EndCpuIdx == DrawBoxMainPage.Intern.StartCpuIdx) )
						{
							DrawBoxMainPage.Intern.EndCpuIdx = MAX_IDX_TEST_CPU; 
						}
												  			
						/* müssen die UmschaltButton auch angezeigt werden? */
						if( (DrawBoxMainPage.General.bShowButton == 1) && (DrawBoxMainPage.Intern.bFirstDraw == 1) ) 
						{
							/* kann noch zurückgeblättert werden*/
							if( DrawBoxMainPage.Intern.StartCpuIdx != 0)
							{
								/* Button wird angezeigt */
								DrawBoxMainPage.PrevButton.bEnabled = 1;
								
								/* Koordinaten berechnen */
								DrawBoxMainPage.PrevButton.x = DrawBoxMainPage.General.Width/2 - (DrawBoxMainPage.PrevButton.BitmapWidth * 5) - 10;
								DrawBoxMainPage.PrevButton.y = DrawBoxMainPage.FrameHeader.LeftBitmapHeight + DrawBoxMainPage.General.RowHeight * DrawBoxMainPage.General.MaxRowPerColumn+2;
								DrawBoxMainPage.PrevButton.Width = DrawBoxMainPage.PrevButton.BitmapWidth * 5;
								DrawBoxMainPage.PrevButton.Height = DrawBoxMainPage.PrevButton.BitmapHeight;									
																	
								Status = VA_Rect( 1, 
												  VcHandle, 
												  DrawBoxMainPage.PrevButton.x, 
												  DrawBoxMainPage.PrevButton.y, 
												  DrawBoxMainPage.PrevButton.Width, 
												  DrawBoxMainPage.PrevButton.Height, 			
												  DrawBoxMainPage.General.BackColor1, 
												  DrawBoxMainPage.General.BackColor1);	
						
								Status = VA_Textout( 1, 
													 VcHandle, 
													 0, 
													 DrawBoxMainPage.PrevButton.x + DrawBoxMainPage.PrevButton.BitmapWidth*2, 
													 DrawBoxMainPage.PrevButton.y + (DrawBoxMainPage.PrevButton.BitmapHeight-9)/2, 
													 0, 
													 DrawBoxMainPage.General.BackColor1, 
													 "previous");	
			  
								Status = VA_DrawBitmap( 1, 
														VcHandle, 
														DrawBoxMainPage.PrevButton.BitmapIdx,  
														DrawBoxMainPage.PrevButton.x, 
												  		DrawBoxMainPage.PrevButton.y);
							}
							else
							{
								/* Button wird nicht angezeigt */
								DrawBoxMainPage.PrevButton.bEnabled = 0;
							}								
							
							/* kann noch weitergeblättert werden? */					  
							if( (DrawBoxMainPage.Intern.NeededRow[ DrawBoxMainPage.Intern.EndCpuIdx ] != 0) && (DrawBoxMainPage.Intern.EndCpuIdx != MAX_IDX_TEST_CPU) )
							{													  
								/* Button wird angezeigt */
								DrawBoxMainPage.NextButton.bEnabled = 1;
					
								/* Koordinaten des Buttons berechnen */
								DrawBoxMainPage.NextButton.x = DrawBoxMainPage.General.Width/2 + 10;
								DrawBoxMainPage.NextButton.y = DrawBoxMainPage.FrameHeader.LeftBitmapHeight + DrawBoxMainPage.General.RowHeight * DrawBoxMainPage.General.MaxRowPerColumn+2;
								DrawBoxMainPage.NextButton.Width = DrawBoxMainPage.NextButton.BitmapWidth * 5;
								DrawBoxMainPage.NextButton.Height = DrawBoxMainPage.NextButton.BitmapHeight;
								
								Status = VA_Rect( 1, 
												  VcHandle, 
												  DrawBoxMainPage.NextButton.x, 
												  DrawBoxMainPage.NextButton.y, 
												  DrawBoxMainPage.NextButton.Width, 
												  DrawBoxMainPage.NextButton.Height, 			
												  DrawBoxMainPage.General.BackColor1, 
												  DrawBoxMainPage.General.BackColor1);			
												  					
								Status = VA_DrawBitmap( 1, 
														VcHandle, 
														DrawBoxMainPage.NextButton.BitmapIdx,  
														DrawBoxMainPage.NextButton.x + DrawBoxMainPage.NextButton.Width - DrawBoxMainPage.NextButton.BitmapWidth, 
												  		DrawBoxMainPage.NextButton.y);
								Status = VA_Textout( 1, 
													 VcHandle, 
													 0, 
													 DrawBoxMainPage.NextButton.x + DrawBoxMainPage.NextButton.BitmapWidth, 
													 DrawBoxMainPage.NextButton.y + (DrawBoxMainPage.NextButton.BitmapHeight-9)/2, 
													 0, 
													 DrawBoxMainPage.General.BackColor1, 
													 "next");
							}
							else
							{
								/* Button wird nicht angezeigt */
								DrawBoxMainPage.NextButton.bEnabled = 0;
							}								
						}
												
						/*Detach DrawBox Control*/
						VA_Detach(1,VcHandle);
					}
	            }
				/* die Liste wurde gezeichnet */
				DrawBoxMainPage.Intern.bFirstDraw = 0;		
				/* */
				 Visu.MainPage.bOldHideUnselectedCpuSetup = Visu.MainPage.bHideUnselectedCpuSetup;
							  
			
			/* Visu-Zugriff wieder freigeben */
            VA_Srelease(1,VcHandle);
        }
    }
}

/************************************************************************/
/* Main Page:Standardzeile ausgeben										*/
/************************************************************************/
void DrawMainPageStandardRow()
{
	/* Y-Koordinate für den Text berechnen */
	DrawBoxMainPage.Intern.Text_y = DrawBoxMainPage.FrameHeader.RightBitmapHeight + 
									(DrawBoxMainPage.General.RowHeight -9)/2 + 
									(DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
	/* Y-Koordinate für den Startpunkt der Linien berechnen */
	DrawBoxMainPage.Intern.StartLine_y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + 
										  (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
	/* X-Koordinate zurücksetzen */
	TmpValue =  (DrawBoxMainPage.Intern.RowCount/DrawBoxMainPage.General.MaxRowPerColumn);
	DrawBoxMainPage.Intern.x1 = DrawBoxMainPage.General.RowWidth * TmpValue;
								
	/* Zeilenfarbe auswählen */
	if( (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn)%2 == 1 )
		BackColor = DrawBoxMainPage.General.BackColor1;
	else
		BackColor = DrawBoxMainPage.General.BackColor2;
	
	/* nur einmal rauszeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1 )
	{
		/* Hintergrund der Reihe zeichnen */
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight + 1, 
						  DrawBoxMainPage.General.RowWidth, 
						  DrawBoxMainPage.General.RowHeight, 			
						  BackColor, 
						  BackColor);

		/* Senkrechte Linie */
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  1, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	}
	/****************************************************************/
	/* Ist die CPU für den Testlauf ausgewählt 						*/
	/****************************************************************/
	/* Test-Enable Bitmap berechnen */				  
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestEnable.BitmapGap;
	/* muss das Bitmap erneut ausgegeben werden? */
	if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
		( (pCpuData->TestSettings.Setup[j].bEnable != DrawBoxMainPage.OldStates[i].bEnable[j]) && (DrawBoxMainPage.Intern.NeededRow[i] == 1) ) )
	{															
		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.TestEnable.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
	
		if( DrawBoxMainPage.Intern.NeededRow[i] == 1)
		{
			/* Koordinaten merken */
			DrawBoxMainPage.TouchCoor[i].Enable.x = DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.Intern.x1;
			DrawBoxMainPage.TouchCoor[i].Enable.y = DrawBoxMainPage.General.y_StartPosition + y1;
			DrawBoxMainPage.TouchCoor[i].Enable.Width = DrawBoxMainPage.TestEnable.BitmapWidth;
			DrawBoxMainPage.TouchCoor[i].Enable.Height = DrawBoxMainPage.TestEnable.BitmapHeight;

			/* richtiges Bitmap anzeigen */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
				Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestEnable.EnabledBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
			else
				Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestEnable.DisabledBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
				
			/* aktuellen Status merken */
			DrawBoxMainPage.OldStates[i].bEnable[j] = pCpuData->TestSettings.Setup[j].bEnable;
		}
	}
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestEnable.BitmapWidth + DrawBoxMainPage.TestEnable.BitmapGap;
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1 ) 
	{
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	}
	
	/****************************************************************/
	/* Zustand des digitalen Ausgangs								*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideDoState == 0)
	{
		/* DO-State Bitmap berechnen */				  
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.DoState.BitmapGap;
		/* muss das Bitmap erneut ausgegeben werden? */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (gMasterConfig.Cpu[i].bDo != DrawBoxMainPage.OldStates[i].bDo ) )
		{
			y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.DoState.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;																							
		
			/* Koordinaten merken */
			DrawBoxMainPage.TouchCoor[i].Do.x = DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.Intern.x1;
			DrawBoxMainPage.TouchCoor[i].Do.y = DrawBoxMainPage.General.y_StartPosition + y1;
			DrawBoxMainPage.TouchCoor[i].Do.Width = DrawBoxMainPage.DoState.BitmapWidth;
			DrawBoxMainPage.TouchCoor[i].Do.Height = DrawBoxMainPage.DoState.BitmapHeight;

			/* altes Bitmap löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  y1, 
						  	  DrawBoxMainPage.DoState.BitmapWidth, 
						 	  DrawBoxMainPage.DoState.BitmapHeight, 			
						      BackColor, 
						  	  BackColor);			
			
			/* richtiges Bitmap anzeigen */
			if( gMasterConfig.Cpu[i].bDo == 1)
				Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.DoState.OnBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
			else
				Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.DoState.OffBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
			
			/* aktuellen Status merken */
			DrawBoxMainPage.OldStates[i].bDo = gMasterConfig.Cpu[i].bDo;											
		}
		
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.DoState.BitmapWidth + DrawBoxMainPage.DoState.BitmapGap;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1 ) 
		{											
			Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
		}													  
	}
				  
	/****************************************************************/
	/* CPU-Namen ausgeben											*/
	/****************************************************************/
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;

	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{		
		/* Koordinaten merken */
		DrawBoxMainPage.TouchCoor[i].DetailFrame.x = DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.Intern.x1;
		DrawBoxMainPage.TouchCoor[i].DetailFrame.y = DrawBoxMainPage.General.y_StartPosition + DrawBoxMainPage.Intern.StartLine_y1;
		DrawBoxMainPage.TouchCoor[i].DetailFrame.Width = DrawBoxMainPage.Text.CpuNameLen - DrawBoxMainPage.Text.Gap;
		DrawBoxMainPage.TouchCoor[i].DetailFrame.Height = DrawBoxMainPage.General.RowHeight;
		
		Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&gMasterConfig.Cpu[i].CpuName);
	}				  
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.CpuNameLen;
	
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{		
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);													  
	}
	
	/****************************************************************/
	/* Onlinestatus ausgeben 										*/
	/****************************************************************/
	/* Bitmap berechnen */				  
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.CpuState.BitmapGap;

	/* muss das Bitmap gezeichnet werden */
	if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (pCpuData->Status.OnlineState != DrawBoxMainPage.OldStates[i].OnlineState) )
	{		
		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.CpuState.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;

		/* altes Bitmap löschen  */
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
					  	  y1, 
					  	  DrawBoxMainPage.CpuState.BitmapWidth, 
					 	  DrawBoxMainPage.CpuState.BitmapHeight, 			
					      BackColor, 
					  	  BackColor);			

		/* richtiges Bitmap anzeigen */
		if( pCpuData->Status.OnlineState == RUN )
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.CpuState.RunBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
		else if( pCpuData->Status.OnlineState == PING )
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.CpuState.PingBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
		else if( pCpuData->Status.OnlineState == VERSION_ERROR )
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.CpuState.VersionErrorBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
		else if( pCpuData->Status.OnlineState == RECONNECTION_ERROR )
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.CpuState.ReconnErrorBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
		else if( pCpuData->Status.OnlineState == INSTALLATION )
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.CpuState.InstallBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
		else
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.CpuState.OfflineBitmapIndex, DrawBoxMainPage.Intern.x1, y1);	

		/* aktuellen Status merken */
		DrawBoxMainPage.OldStates[i].OnlineState = pCpuData->Status.OnlineState;
	}
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.CpuState.BitmapWidth + DrawBoxMainPage.CpuState.BitmapGap;
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{	
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	}											  
					  													  				  					 
	/****************************************************************/
	/* Diverse Informationen										*/
	/****************************************************************/
	/* AR/AS Version ausgeben */
	if( gMasterConfig.Visu.MainPage.bHideVariousInfo == 0)
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
	
		/* die Diversen Texte durchschalten */
		switch(DrawBoxMainPage.Intern.VariousInfoIdx)
		{
			case 0:
				if( brsstrlen( (UDINT)&pCpuData->Status.ArVersion) != 0 )
				{
					brsstrcpy( (UDINT)&VariousText, (UDINT)"AR ");
					brsstrcat( (UDINT)&VariousText, (UDINT)&pCpuData->Status.ArVersion);
				}
				else
					brsstrcpy( (UDINT)&VariousText, (UDINT)"");
					
				break;
			case 1:	
				if( brsstrlen( (UDINT)&pCpuData->Status.ArVersion) != 0 )
				{
					brsstrcpy( (UDINT)&VariousText, (UDINT)"AS ");
					brsstrcat( (UDINT)&VariousText, (UDINT)&pCpuData->Status.AsVersion);
				}
				else
					brsstrcpy( (UDINT)&VariousText, (UDINT)"");
					
				break;
			
			default:	
				DrawBoxMainPage.Intern.VariousInfoIdx = 0;
				brsstrcpy( (UDINT)&VariousText, (UDINT)"AR ");
				brsstrcat( (UDINT)&VariousText, (UDINT)&pCpuData->Status.ArVersion);
				break;
		}
								
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&VariousText,(UDINT)&DrawBoxMainPage.OldStates[i].VariousInfo) != 0) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.VariousInfoLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);
			Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&VariousText);													  
			/* aktuellen Text merken */
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].VariousInfo, (UDINT)&VariousText );
		}				  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.VariousInfoLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}
	}												  

	/****************************************************************/
	/* aktuelle Testcasenamen ausgeben 								*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestcaseName == 0 )
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
		
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.NeededRow[i] == 1) &&
			( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
			  (brsstrcmp((UDINT)&pCpuData->Status.Test.Setup[j].ActTestCase, (UDINT)&DrawBoxMainPage.OldStates[i].ActTestCase[j]) != 0) ) )
		{			
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestcaseNameLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);		
			
			Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&pCpuData->Status.Test.Setup[j].ActTestCase);
			/* aktuellen Text merken */
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].ActTestCase[j], (UDINT)&pCpuData->Status.Test.Setup[j].ActTestCase );
		}
			  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestcaseNameLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}											  
	}			  													  
	/****************************************************************/
	/* aktuelle Testcasezahlen ausgeben 							*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestcaseCnt == 0 )
	{
		/* aktuellen Testcase ausgeben */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
		
		brsmemset( (UDINT)&TestcaseCount, 0, sizeof(TestcaseCount) );
		brsitoa( pCpuData->Status.Test.Setup[j].ActTestCaseCnt, (UDINT)&TmpString);		
		for( x=brsstrlen((UDINT)&TmpString);x<4;x++)
				brsstrcat( (UDINT)&TestcaseCount, (UDINT)"   ");
				
		brsstrcat( (UDINT)&TestcaseCount, (UDINT)&TmpString);
		brsstrcat( (UDINT)&TestcaseCount, (UDINT)" / ");
		brsitoa( pCpuData->Status.Test.Setup[j].SetTestCaseCnt, (UDINT)&TmpString);
		brsstrcat( (UDINT)&TestcaseCount, (UDINT)&TmpString);												
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.NeededRow[i] == 1) && 
			( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
			  (brsstrcmp((UDINT)&TestcaseCount, (UDINT)&DrawBoxMainPage.OldStates[i].TestcaseCount[j]) != 0) ) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestcaseCountLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);		
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&TestcaseCount);	
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].TestcaseCount[j], (UDINT)&TestcaseCount);		  
		}
				  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestcaseCountLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}												  
	}
	/****************************************************************/
	/* aktuellen Durchlaufzähler des TestSystem ausgeben 			*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestSystemCnt == 0 )
	{														  																							  
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;						
	
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.NeededRow[i] == 1) &&
			( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
			  (pCpuData->Status.ActTestCnt != DrawBoxMainPage.OldStates[i].ActTestCnt) ) )
		{												
			brsitoa( pCpuData->Status.ActTestCnt, (UDINT)&TmpString);
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestsystemCountLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);		
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&TmpString);	
			/* aktuellen Wert merken */
			DrawBoxMainPage.OldStates[i].ActTestCnt = pCpuData->Status.ActTestCnt;
		}
			  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestsystemCountLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}
	}						
					  
	/****************************************************************/
	/* aktuellen Status des TestSystem ausgeben 					*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestState == 0 )
	{	
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestState.BitmapGap;
		
		/* muss das Bitmap gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
			(pCpuData->Status.Test.Setup[j].bTestFailed != DrawBoxMainPage.OldStates[i].bTestFailed[j]) || 
			(pCpuData->Status.Test.Setup[j].bFinished != DrawBoxMainPage.OldStates[i].bFinished[j])||
			(pCpuData->CmdToClient.Status.bBusy != DrawBoxMainPage.OldStates[i].bBusy[j]) )
		{												
			y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.TestState.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;																							
		
			/* altes Bitmap löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  y1, 
						  	  DrawBoxMainPage.TestState.BitmapWidth, 
						 	  DrawBoxMainPage.TestState.BitmapHeight, 			
						      BackColor, 
						  	  BackColor);

			/* richtiges Bitmap anzeigen */
			if( DrawBoxMainPage.Intern.NeededRow[i] == 1 ) 
			{
				if( pCpuData->TestSettings.Setup[j].bEnable == 1 ) 
				{
					/* Test ist beendet */
					 if( pCpuData->Status.Test.Setup[j].bFinished == 1 )
					{
						/* es ist ein Fehler aufgetreten -> Fail-BMP */
						if( pCpuData->Status.Test.Setup[j].bTestFailed == 1 )
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.FinishFailBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
						else
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.FinishPassBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
					}
					/* Test ist am laufen */
					else if( pCpuData->Status.bTestStarted == 1 )
					{
						/* es ist ein Fehler aufgetreten -> Fail-BMP */
						if( pCpuData->Status.Test.Setup[j].bTestFailed == 1 )
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.BusyFailBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
						else
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.BusyPassBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
					}

					/* Test ist noch nicht gestartet worden */
					else
					{
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.WaitBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
					}
				}
				/* aktuellen Wert merken */
				DrawBoxMainPage.OldStates[i].bTestFailed[j] = pCpuData->Status.Test.Setup[j].bTestFailed;		
				DrawBoxMainPage.OldStates[i].bFinished[j] = pCpuData->Status.Test.Setup[j].bFinished;
				DrawBoxMainPage.OldStates[i].bBusy[j] = pCpuData->CmdToClient.Status.bBusy;
			}
		}
						
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestState.BitmapWidth + DrawBoxMainPage.TestState.BitmapGap;

		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}											  
	}				  
					  
	/****************************************************************/
	/* Framework Status 											*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideFrameworkState == 0)
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
	
			
		/* die Diversen Texte durchschalten */
		switch( pCpuData->Status.Test.TestState )
		{
			case CANCELED:			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"test cancel"); break;
			case COMPLETE_TEST:		brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"completing test..."); break;
			case CONNECTION_TIMEOUT:brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"connection timeout..."); break;
			case ERROR:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"error"); break;
			case FINISH:			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"finish"); break;
			case SETUP:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"resetting..."); break;
			case TEST_IN_PAUSE:		brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"pause"); break;
			case TEST_IN_PROGRESS:	brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"test in progress..."); break;
			case WAIT:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"wait"); break;
			case INSTALL:			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"installation..."); break;
			
			default:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)""); break;	
		}
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.NeededRow[i] == 1) && 
			( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
			  (brsstrcmp((UDINT)&FrameworkStateString,(UDINT)&DrawBoxMainPage.OldStates[i].FrameworkStateString[j]) != 0) ) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.FrameworkStateLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( (pCpuData->TestSettings.Setup[j].bEnable == 1) || ( DrawBoxMainPage.Intern.NeededRow[i] > 1) )
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&FrameworkStateString);													  
			/* aktuellen Text merken */
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].FrameworkStateString[j], (UDINT)&FrameworkStateString );
		}				  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.FrameworkStateLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}
	}
			  													  													  										
	/****************************************************************/
	/* aktuellen TestCpu ControlStep ausgeben 						*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bShowTestCpuControlStep == 1 )
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
		
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)&DrawBoxMainPage.OldStates[i].ControlStep) != 0) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestCpuControlStepLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);		
			
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( (pCpuData->TestSettings.Setup[j].bEnable == 1) || ( DrawBoxMainPage.Intern.NeededRow[i] > 1) )
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&pCpuData->Status.Test.ControlStep);
			/* aktuellen Text merken */
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].ControlStep, (UDINT)&pCpuData->Status.Test.ControlStep );
		}
			  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestCpuControlStepLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}											  
	}	
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{	
		/* Senkrechte Linie */										
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  1, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	
	/* Waagrechte Linie */															
		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + DrawBoxMainPage.General.RowHeight + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.General.RowWidth * TmpValue, 
						  y1, 
						  DrawBoxMainPage.General.RowWidth, 
						  1, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);




	}
}


/************************************************************************/
/* Main Page:Config-Zeile ausgeben										*/
/************************************************************************/
void DrawMainPageConfigRow()
{
	/* Y-Koordinate für den Text berechnen */
	DrawBoxMainPage.Intern.Text_y = DrawBoxMainPage.FrameHeader.RightBitmapHeight + 
									(DrawBoxMainPage.General.RowHeight -9)/2 + 
									(DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
	/* Y-Koordinate für den Startpunkt der Linien berechnen */
	DrawBoxMainPage.Intern.StartLine_y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + 
										  (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
	/* X-Koordinate zurücksetzen */
	TmpValue =  (DrawBoxMainPage.Intern.RowCount/DrawBoxMainPage.General.MaxRowPerColumn);
	DrawBoxMainPage.Intern.x1 = DrawBoxMainPage.General.RowWidth * TmpValue;
								
	/* Zeilenfarbe auswählen */
	if( (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn)%2 == 1 )
		BackColor = DrawBoxMainPage.General.BackColor1;
	else
		BackColor = DrawBoxMainPage.General.BackColor2;
	
	/* nur einmal rauszeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1 )
	{
		/* Hintergrund der Reihe zeichnen */
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight + 1, 
						  DrawBoxMainPage.General.RowWidth, 
						  DrawBoxMainPage.General.RowHeight, 			
						  BackColor, 
						  BackColor);

		/* Senkrechte Linie */
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  1, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	}
	/****************************************************************/
	/* Ist die CPU für den Testlauf ausgewählt 						*/
	/****************************************************************/
	/* Test-Enable Bitmap berechnen */				  
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestEnable.BitmapGap;
	/* muss das Bitmap erneut ausgegeben werden? */
	if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (pCpuData->TestSettings.Setup[j].bEnable != DrawBoxMainPage.OldStates[i].bEnable[j]) )
	{															
		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.TestEnable.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
		/* Koordinaten merken */
		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].x = DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.Intern.x1;
		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].y = DrawBoxMainPage.General.y_StartPosition + y1;
		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].Width = DrawBoxMainPage.TestEnable.BitmapWidth;
		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].Height = DrawBoxMainPage.TestEnable.BitmapHeight;

		/* richtiges Bitmap anzeigen */
		if( pCpuData->TestSettings.Setup[j].bEnable == 1)
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestEnable.EnabledBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
		else
			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestEnable.DisabledBitmapIndex, DrawBoxMainPage.Intern.x1, y1);

		/* aktuellen Status merken */
		DrawBoxMainPage.OldStates[i].bEnable[j] = pCpuData->TestSettings.Setup[j].bEnable;	
		/* Konfigurations-finish Bitmap aktualisieren */
		DrawBoxMainPage.OldStates[i].bFinished[j] = !DrawBoxMainPage.OldStates[i].bFinished[j];										

	}
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestEnable.BitmapWidth + DrawBoxMainPage.TestEnable.BitmapGap;
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1 ) 
	{
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	}
	
	/****************************************************************/
	/* Konfiguration ausgewählt? 									*/
	/****************************************************************/

	/* DO-State Bitmap berechnen */				  
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.DoState.BitmapGap;
	/* muss das Bitmap erneut ausgegeben werden? */
	if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (pCpuData->TestSettings.Setup[j].bEnable != DrawBoxMainPage.OldStates[i].bEnable[j]) )
	{
//		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.DoState.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;																							
//	
//		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].x = DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.Intern.x1;
//		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].y = DrawBoxMainPage.General.y_StartPosition + y1;
//		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].Width = DrawBoxMainPage.TestEnable.BitmapWidth;
//		DrawBoxMainPage.TouchCoor[i].EnableSetup[j].Height = DrawBoxMainPage.TestEnable.BitmapHeight;
//
//		/* richtiges Bitmap anzeigen */
//		if( pCpuData->TestSettings.Setup[j].bEnable == 1)
//			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestEnable.EnabledBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
//		else
//			Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestEnable.DisabledBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
//			
//		/* aktuellen Status merken */
//		DrawBoxMainPage.OldStates[i].bEnable[j] = pCpuData->TestSettings.Setup[j].bEnable;	
//		/* Konfigurations-finish Bitmap aktualisieren */
//		DrawBoxMainPage.OldStates[i].bFinished[j] = !DrawBoxMainPage.OldStates[i].bFinished[j];										
	}
	
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.DoState.BitmapWidth + DrawBoxMainPage.DoState.BitmapGap;
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1 ) 
	{											
		Status = VA_Rect( 1, 
					  VcHandle, 
					  DrawBoxMainPage.Intern.x1, 
					  DrawBoxMainPage.Intern.StartLine_y1, 
					  0, 
					  DrawBoxMainPage.General.RowHeight, 
					  DrawBoxMainPage.General.LineColor, 
					  DrawBoxMainPage.General.LineColor);
	}													  
				  
	/****************************************************************/
	/* Konfigurations-Namen ausgeben								*/
	/****************************************************************/
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;

	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{		
		/* Koordinaten merken */
//		DrawBoxMainPage.TouchCoor[i].DetailFrame.x = DrawBoxMainPage.General.x_StartPosition + DrawBoxMainPage.Intern.x1;
//		DrawBoxMainPage.TouchCoor[i].DetailFrame.y = DrawBoxMainPage.General.y_StartPosition + DrawBoxMainPage.Intern.StartLine_y1;
//		DrawBoxMainPage.TouchCoor[i].DetailFrame.Width = DrawBoxMainPage.Text.CpuNameLen - DrawBoxMainPage.Text.Gap;
//		DrawBoxMainPage.TouchCoor[i].DetailFrame.Height = DrawBoxMainPage.General.RowHeight;
		
		Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&gMasterConfig.Cpu[i].Setup[j].Name);
	}				  
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.CpuNameLen;
	
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{		
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);													  
	}
	
	/****************************************************************/
	/* Testablaufstatus ausgeben	 								*/
	/****************************************************************/
	/* Bitmap berechnen */				  
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.CpuState.BitmapGap;

	/* muss das Bitmap gezeichnet werden */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1 )
	{		
		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.CpuState.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;																							

		/* Bitmap löschen */
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
					  	  y1, 
					  	  DrawBoxMainPage.CpuState.BitmapWidth, 
					  	  DrawBoxMainPage.CpuState.BitmapHeight, 
					      BackColor, 
					  	  BackColor);
						  
		/* richtiges Bitmap anzeigen */
		if(pCpuData->TestSettings.Setup[j].bEnable == 1 )
		{
//			if( pCpuData->Status.Test.Setup[j].bFinished == 1 )
//				Status = VA_DrawBitmap( 1, VcHandle, 7, DrawBoxMainPage.Intern.x1, y1);
//			else 
//				Status = VA_DrawBitmap( 1, VcHandle, 6, DrawBoxMainPage.Intern.x1, y1);
		}
		/* aktuellen Status merken */
//		DrawBoxMainPage.OldStates[i].bFinished[j] = pCpuData->Status.Test.Setup[j].bFinished;
	}
	/* Senkrechte Linie */
	DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.CpuState.BitmapWidth + DrawBoxMainPage.CpuState.BitmapGap;
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{	
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  0, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	}											  
					  													  				  					 
	/****************************************************************/
	/* Diverse Informationen										*/
	/****************************************************************/
	/* AR/AS Version ausgeben */
	if( gMasterConfig.Visu.MainPage.bHideVariousInfo == 0)
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
	
		/* die Diversen Texte durchschalten */
		switch(DrawBoxMainPage.Intern.VariousInfoIdx)
		{
			case 0:
				brsstrcpy( (UDINT)&VariousText, (UDINT)"AR ");
				brsstrcat( (UDINT)&VariousText, (UDINT)&pCpuData->Status.ArVersion);
				break;
			case 1:
				brsstrcpy( (UDINT)&VariousText, (UDINT)"AS ");
				brsstrcat( (UDINT)&VariousText, (UDINT)&pCpuData->Status.AsVersion);
				break;
			
			default:	
				DrawBoxMainPage.Intern.VariousInfoIdx = 0;
				brsstrcpy( (UDINT)&VariousText, (UDINT)"AR ");
				brsstrcat( (UDINT)&VariousText, (UDINT)&pCpuData->Status.ArVersion);
				break;
		}
								
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&VariousText,(UDINT)&DrawBoxMainPage.OldStates[i].VariousInfo) != 0) )
		{												
			/* alten Text löschen  */
//			Status = VA_Rect( 1, 
//							  VcHandle, 
//							  DrawBoxMainPage.Intern.x1, 
//						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
//						  	  DrawBoxMainPage.Text.VariousInfoLen - 2, 
//						 	  DrawBoxMainPage.General.RowHeight - 2, 			
//						      BackColor, 
//						  	  BackColor);
//			Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&VariousText);													  
//			/* aktuellen Text merken */
//			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].VariousInfo, (UDINT)&VariousText );
		}				  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.VariousInfoLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}
	}												  

	/****************************************************************/
	/* aktuelle Testcasenamen ausgeben 								*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestcaseName == 0 )
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
		
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&pCpuData->Status.Test.Setup[j].ActTestCase, (UDINT)&DrawBoxMainPage.OldStates[i].ActTestCase[j]) != 0) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestcaseNameLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);		
			
			Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&pCpuData->Status.Test.Setup[j].ActTestCase);
			/* aktuellen Text merken */
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].ActTestCase[j], (UDINT)&pCpuData->Status.Test.Setup[j].ActTestCase );
		}
			  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestcaseNameLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}											  
	}			  													  
	/****************************************************************/
	/* aktuelle Testcasezahlen ausgeben 							*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestcaseCnt == 0 )
	{
		/* aktuellen Testcase ausgeben */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
		
		brsmemset( (UDINT)&TestcaseCount, 0, sizeof(TestcaseCount) );
		brsitoa( pCpuData->Status.Test.Setup[j].ActTestCaseCnt, (UDINT)&TmpString);		
		for( x=brsstrlen((UDINT)&TmpString);x<4;x++)
				brsstrcat( (UDINT)&TestcaseCount, (UDINT)"   ");
				
		brsstrcat( (UDINT)&TestcaseCount, (UDINT)&TmpString);
		brsstrcat( (UDINT)&TestcaseCount, (UDINT)" / ");
		brsitoa( pCpuData->Status.Test.Setup[j].SetTestCaseCnt, (UDINT)&TmpString);
		brsstrcat( (UDINT)&TestcaseCount, (UDINT)&TmpString);												
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&TestcaseCount, (UDINT)&DrawBoxMainPage.OldStates[i].TestcaseCount[j]) != 0) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestcaseCountLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
					  		  BackColor);				
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
			{
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&TestcaseCount);	
			}	  
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].TestcaseCount[j], (UDINT)&TestcaseCount);
		}
				  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestcaseCountLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}												  
	}
	/****************************************************************/
	/* aktuellen Durchlaufzähler des TestSystem ausgeben 			*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestSystemCnt == 0 )
	{														  																							  
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;						
	
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (pCpuData->Status.Test.Setup[j].ActTestSystemCnt != DrawBoxMainPage.OldStates[i].ActTestSystemCnt[j]) )
		{												

			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.TestsystemCountLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);
								  
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
			{					  
				brsitoa( pCpuData->Status.Test.Setup[j].ActTestSystemCnt, (UDINT)&TmpString);
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&TmpString);	
			}
			/* aktuellen Wert merken */
			DrawBoxMainPage.OldStates[i].ActTestSystemCnt[j] = pCpuData->Status.Test.Setup[j].ActTestSystemCnt;
			
		}

		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestsystemCountLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}
	}						
					  
	/****************************************************************/
	/* aktuellen Status des Tests auf der CPU ausgeben	 			*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideTestState == 0 )
	{	
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestState.BitmapGap;
		
		/* muss das Bitmap gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || 
			(pCpuData->Status.Test.Setup[j].bTestFailed != DrawBoxMainPage.OldStates[i].bTestFailed[j]) || 
			(pCpuData->Status.Test.Setup[j].bFinished != DrawBoxMainPage.OldStates[i].bFinished[j])||
			(pCpuData->CmdToClient.Status.bBusy != DrawBoxMainPage.OldStates[i].bBusy[j]) )
		{												
			y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + (DrawBoxMainPage.General.RowHeight - DrawBoxMainPage.TestState.BitmapHeight)/2 + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;																							
			/* altes Bitmap löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  y1, 
						  	  DrawBoxMainPage.TestState.BitmapWidth, 
						 	  DrawBoxMainPage.TestState.BitmapHeight, 			
						      BackColor, 
						  	  BackColor);
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
			{
				/* Test ist beendet */
				if( pCpuData->Status.Test.Setup[j].bFinished == 1 )
				{
					/* es ist ein Fehler aufgetreten -> Fail-BMP */
					if( pCpuData->Status.Test.Setup[j].bTestFailed == 1 )
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.FinishFailBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
					else
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.FinishPassBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
				}
				/* Test ist am laufen */
				else if( (pCpuData->Status.bTestStarted == 1) && 
					( (pCpuData->CmdToClient.Data.CmdData[1] == j) ||
					  ( (pCpuData->Status.Test.ActiveSetupIdx == j) && (pCpuData->CmdToClient.Data.CmdData[1] == 255)) ) )
				{
					/* es ist ein Fehler aufgetreten -> Fail-BMP */
					if( pCpuData->Status.Test.Setup[j].bTestFailed == 1 )
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.BusyFailBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
					else
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.BusyPassBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
				}
				/* Test ist noch nicht gestartet worden */
				else
				{
					Status = VA_DrawBitmap( 1, VcHandle, DrawBoxMainPage.TestState.WaitBitmapIndex, DrawBoxMainPage.Intern.x1, y1);
				}
			}
			/* aktuellen Wert merken */
			DrawBoxMainPage.OldStates[i].bTestFailed[j] = pCpuData->Status.Test.Setup[j].bTestFailed;		
			DrawBoxMainPage.OldStates[i].bFinished[j] = pCpuData->Status.Test.Setup[j].bFinished;
			DrawBoxMainPage.OldStates[i].bBusy[j] = pCpuData->CmdToClient.Status.bBusy;
		}
						
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.TestState.BitmapWidth + DrawBoxMainPage.TestState.BitmapGap;

		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}											  
	}				  
					  
	/****************************************************************/
	/* Framework Status 											*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bHideFrameworkState == 0)
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
	
		if( pCpuData->Status.Test.Setup[j].bFinished == 1 )
		{
			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"setup finished");
		}
		else 
		{
			/* Setup suchen, welches gerade aktiv ist */
			for(x=0; x < sizeof(pCpuData->Status.Test.Setup)/sizeof(pCpuData->Status.Test.Setup[x]); x++)
			{
				if( (pCpuData->TestSettings.Setup[x].bEnable == 1) && (pCpuData->Status.Test.Setup[x].bFinished == 0) )
					break;
			}
			
			if( x == j)
			{
				/* die Diversen Texte durchschalten */
				switch( pCpuData->Status.Test.TestState )
				{
					case CANCELED:			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"test cancel"); break;
					case COMPLETE_TEST:		brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"completing test..."); break;
					case CONNECTION_TIMEOUT:brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"connection timeout..."); break;
					case ERROR:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"error"); break;
					case FINISH:			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"finish"); break;
					case SETUP:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"resetting..."); break;
					case TEST_IN_PAUSE:		brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"pause"); break;
					case TEST_IN_PROGRESS:	brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"test in progress..."); break;
					case WAIT:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"wait"); break;
					case INSTALL:			brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"installation..."); break;
					
					default:				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)""); break;	
				}
			}
			else
				brsstrcpy( (UDINT)&FrameworkStateString, (UDINT)"");						
		}
								
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&FrameworkStateString,(UDINT)&DrawBoxMainPage.OldStates[i].FrameworkStateString[j]) != 0) )
		{												
			/* alten Text löschen  */
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
						  	  DrawBoxMainPage.Text.FrameworkStateLen - 2, 
						 	  DrawBoxMainPage.General.RowHeight - 2, 			
						      BackColor, 
						  	  BackColor);
			/* nur ausgeben, falls das Setup ausgewählt wurde */
			if( pCpuData->TestSettings.Setup[j].bEnable == 1)
			{
				Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&FrameworkStateString);
			}
			/* aktuellen Text merken */
			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].FrameworkStateString[j], (UDINT)&FrameworkStateString );
			
		}				  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.FrameworkStateLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}
	}
			  													  													  										
	/****************************************************************/
	/* aktuellen TestCpu ControlStep ausgeben 						*/
	/****************************************************************/
	if( gMasterConfig.Visu.MainPage.bShowTestCpuControlStep == 1 )
	{
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.Gap;
		
		/* muss das Text gezeichnet werden */
		if( (DrawBoxMainPage.Intern.bFirstDraw == 1) || (brsstrcmp((UDINT)&pCpuData->Status.Test.ControlStep, (UDINT)&DrawBoxMainPage.OldStates[i].ControlStep) != 0) )
		{												
//			/* alten Text löschen  */
//			Status = VA_Rect( 1, 
//							  VcHandle, 
//							  DrawBoxMainPage.Intern.x1, 
//						  	  DrawBoxMainPage.Intern.StartLine_y1 + 1, 
//						  	  DrawBoxMainPage.Text.TestCpuControlStepLen - 2, 
//						 	  DrawBoxMainPage.General.RowHeight - 2, 			
//						      BackColor, 
//						  	  BackColor);		
//			
//	//		Status = VA_Textout(1, VcHandle, 0, DrawBoxMainPage.Intern.x1, DrawBoxMainPage.Intern.Text_y, 0, BackColor, (char*)&pCpuData->Status.Test.ControlStep);
//			/* aktuellen Text merken */
//			brsstrcpy( (UDINT)&DrawBoxMainPage.OldStates[i].ControlStep, (UDINT)&pCpuData->Status.Test.ControlStep );
		}
			  
		/* Senkrechte Linie */
		DrawBoxMainPage.Intern.x1 += DrawBoxMainPage.Text.TestCpuControlStepLen;
		/* Linie nur einmal zeichnen */
		if( DrawBoxMainPage.Intern.bFirstDraw == 1)
		{	
			Status = VA_Rect( 1, 
							  VcHandle, 
							  DrawBoxMainPage.Intern.x1, 
							  DrawBoxMainPage.Intern.StartLine_y1, 
							  0, 
							  DrawBoxMainPage.General.RowHeight, 
							  DrawBoxMainPage.General.LineColor, 
							  DrawBoxMainPage.General.LineColor);
		}											  
	}	
	/* Linie nur einmal zeichnen */
	if( DrawBoxMainPage.Intern.bFirstDraw == 1)
	{	
		/* Senkrechte Linie */										
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.Intern.x1, 
						  DrawBoxMainPage.Intern.StartLine_y1, 
						  1, 
						  DrawBoxMainPage.General.RowHeight, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);
	
	/* Waagrechte Linie */															
		y1 = DrawBoxMainPage.FrameHeader.RightBitmapHeight + DrawBoxMainPage.General.RowHeight + (DrawBoxMainPage.Intern.RowCount%DrawBoxMainPage.General.MaxRowPerColumn) * DrawBoxMainPage.General.RowHeight;
		Status = VA_Rect( 1, 
						  VcHandle, 
						  DrawBoxMainPage.General.RowWidth * TmpValue, 
						  y1, 
						  DrawBoxMainPage.General.RowWidth, 
						  1, 
						  DrawBoxMainPage.General.LineColor, 
						  DrawBoxMainPage.General.LineColor);




	}
}

