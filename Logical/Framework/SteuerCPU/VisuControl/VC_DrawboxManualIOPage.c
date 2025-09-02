
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_FIRST_RUN = 0,
	STEP_DRAW_CONTENT,
	
	
	
	
};

void DrawboxManualIOPage(void)
{
	/* kann auf die Visu zugegriffen werden? */
	if( bVcReady == 1 )
	{
    	/* Zugriff auf die Visu */
		Status = VA_Saccess(1,VcHandle);
        if( Status == 0 )
        {
			Status = VA_GetTouchAction( 1, VcHandle, 1, (UDINT)&Touch);

            /* Zugriff auf die Drawbox */
            StatusAttach = VA_Attach(1,VcHandle,0,(UDINT)&DrawBoxIOPage.General.Path);
           
		    if(StatusAttach == 0)        
            {
            
				switch( DrawBoxIOPage.Intern.Step.No )
				{
					/********************************************************/
					/* Erster Aufruf der Seite 								*/
					/********************************************************/
					case STEP_FIRST_RUN:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxIOPage.Intern.Step.Text, (UDINT)"STEP_FIRST_RUN");
					    
						/* Drawbox Breite ermitteln */
						if( DrawBoxIOPage.General.Width == 0)
			                Status = VA_GetDisplayInfo(1,VcHandle,1,(UDINT)&DrawBoxIOPage.General.Width );
							
		                /* Drawbox Höhe ermitteln*/
						if( DrawBoxIOPage.General.Height == 0)
		              		Status = VA_GetDisplayInfo(1,VcHandle,2,(UDINT)&DrawBoxIOPage.General.Height);
						
						/* Zeilenanzahl berechnen */	
						DrawBoxIOPage.General.MaxRowPerColumn = (DrawBoxIOPage.General.Height - DrawBoxIOPage.FrameHeader.RightBitmapHeight)/ DrawBoxIOPage.General.RowHeight;
						
						/* Zeilenbreite berechnen */
						DrawBoxIOPage.General.RowWidth = 0;							
						/* DO Status  */
						DrawBoxIOPage.General.RowWidth += DrawBoxIOPage.DoState.BitmapGap * 2 + DrawBoxIOPage.DoState.BitmapWidth;
						/* IO Name */
						DrawBoxIOPage.General.RowWidth += DrawBoxIOPage.Text.Gap + DrawBoxIOPage.Text.IoDescriptionLen;
						/*IO-Type */
						if( gMasterConfig.Visu.IoPage.bHideIoType == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxIOPage.General.Width > DrawBoxIOPage.General.RowWidth + DrawBoxIOPage.Text.Gap + DrawBoxIOPage.Text.IoType)
								DrawBoxIOPage.General.RowWidth += DrawBoxIOPage.Text.Gap + DrawBoxIOPage.Text.IoType;
							else
								gMasterConfig.Visu.IoPage.bHideIoType = 1;
						}
						/* IO-Index */
						if( gMasterConfig.Visu.IoPage.bHideIoIndex == 0 )
						{
							/* hat noch alles in der Drawbox Platz? */
							if( DrawBoxIOPage.General.Width > DrawBoxIOPage.General.RowWidth + DrawBoxIOPage.Text.Gap + DrawBoxIOPage.Text.IoIndex)
								DrawBoxIOPage.General.RowWidth += DrawBoxIOPage.Text.Gap + DrawBoxIOPage.Text.IoIndex;
							else
								gMasterConfig.Visu.IoPage.bHideIoIndex = 1;
						}
					
						/* wird die Drawbox zu klein, um alle CPUs auf einmal anzuzeigen? */
						if( DrawBoxIOPage.General.MaxRowPerColumn * (DrawBoxIOPage.General.Width / DrawBoxIOPage.General.RowWidth) < ConfiguredIOs)
						{ 
							/* Umschaltbutton anzeigen */
							DrawBoxIOPage.General.bShowButton = 1;
							/* Eine Zeile weniger anzeigen */
							DrawBoxIOPage.General.MaxRowPerColumn = DrawBoxIOPage.General.MaxRowPerColumn - 1;
						}
						
						/* FrameHeader zusammensetzen */
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.FrameHeader.LeftBitmapIndex, 0, 0);
					
						/* wieviele Zeilen können nebeneinander gezeichnet werden? */
						for( ColumnCnt=1; ColumnCnt < (DrawBoxIOPage.General.Width / DrawBoxIOPage.General.RowWidth);  ColumnCnt++)
						{
								if( ConfiguredIOs/DrawBoxIOPage.General.MaxRowPerColumn + 1  == ColumnCnt)
									break;
						}
														
						/* den rechten Teil des Frames zusammensetzen */
						for(x1=10;; )
						{
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.FrameHeader.RightBitmapIndex, x1, 0);
						
							/* hat das bmp nochmal Platz?*/
							if( x1 + DrawBoxIOPage.FrameHeader.RightBitmapWidth > ( DrawBoxIOPage.General.RowWidth * ColumnCnt - DrawBoxIOPage.FrameHeader.RightBitmapWidth) )
							{
								Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.FrameHeader.RightBitmapIndex,DrawBoxIOPage.General.RowWidth * ColumnCnt - DrawBoxIOPage.FrameHeader.RightBitmapWidth, 0);
								break;
							}
							else
								x1 += DrawBoxIOPage.FrameHeader.RightBitmapWidth - 10;
						}
						
						/* Überschrift erstellen */
						for(i=0;i<(DrawBoxIOPage.General.Width / DrawBoxIOPage.General.RowWidth); i++)
						{
							/* muss Spalte angezeigt werden? */
							if( i * DrawBoxIOPage.General.MaxRowPerColumn > ConfiguredIOs )
								break;
							/* X-Koordinate zurücksetzen */
							DrawBoxIOPage.Intern.x1 = i*DrawBoxIOPage.General.RowWidth;						
							/* DO-Status */
							DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.DoState.BitmapGap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, (DrawBoxIOPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "DO");													  
							DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.DoState.BitmapGap + DrawBoxIOPage.DoState.BitmapWidth;
							/* IO Name */
							DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.Gap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, (DrawBoxIOPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "IO Name");													  
							DrawBoxIOPage.Intern.x1 +=  DrawBoxIOPage.Text.IoDescriptionLen;
							/* IO-Type */
							if( gMasterConfig.Visu.IoPage.bHideIoType == 0 )
							{
								DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, (DrawBoxIOPage.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Type");
								DrawBoxIOPage.Intern.x1 +=  DrawBoxIOPage.Text.IoType;
							}
							/* IO-Index */
							if( gMasterConfig.Visu.IoPage.bHideIoIndex == 0 )
							{
								DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.Gap;
								Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, (DrawBoxIOPage.FrameHeader.RightBitmapHeight -9)/2, 0,7, "Idx");
								DrawBoxIOPage.Intern.x1 +=  DrawBoxIOPage.Text.IoIndex;
							}							
						}
						/* Inhalt der Drawbox löschen */
						Status = VA_Rect( 1, 
										  VcHandle, 
										  0, 
										  DrawBoxIOPage.FrameHeader.RightBitmapHeight, 
										  DrawBoxIOPage.General.Width, 
										  DrawBoxIOPage.General.Height, 			
										  DrawBoxIOPage.General.BackColor2, 
										  DrawBoxIOPage.General.BackColor2);
						
						/* Flag setzen */				  
						DrawBoxIOPage.Intern.bFirstDraw = 1;
						/* nächster Schritt */
						DrawBoxIOPage.Intern.Step.No = STEP_DRAW_CONTENT;
						//break;			keine BREAK!!!!!
				
					/********************************************************/
					/* Inhalt zeichnen 										*/
					/********************************************************/
					case STEP_DRAW_CONTENT:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxIOPage.Intern.Step.Text, (UDINT)"STEP_DRAW_CONTENT");
						
						/* ist der Touch gedrückt worden? */
						if( (Touch.status == 1) && (Touch.status != OldTouch.status) )
						{								
							/* ist die Visu gesperrt? */
							if( Visu.LockLayer.StatusDatapoint == 1) 
							{
								/* Schleife über alle IOs */
								for( i=DrawBoxIOPage.General.MaxRowPerColumn * ColumnCnt * DrawBoxIOPage.Intern.Idx ; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++)
								{	
									/* ist ein Test am Start oder ist die externe Kontrolle aktiviert? */
									if( (gTestControl.Cmd.bStart == 0) && (gVisualisation.bExternalControlActivated == 0) )
									{
										/* wurde auf DO gedrückt */
										if( (Touch.x >= DrawBoxIOPage.TouchCoor[i].Do.x) && (Touch.x <= DrawBoxIOPage.TouchCoor[i].Do.x + DrawBoxIOPage.TouchCoor[i].Do.Width) &&
											(Touch.y >= DrawBoxIOPage.TouchCoor[i].Do.y) && (Touch.y <= DrawBoxIOPage.TouchCoor[i].Do.y + DrawBoxIOPage.TouchCoor[i].Do.Height) )
										{
											/* Ausgang schalten */
											gMasterConfig.IO[i].bDo = !gMasterConfig.IO[i].bDo;
											break;
										}
										
									}																																										
							
									/* Previous-Button gedrückt? */
									if( (DrawBoxIOPage.PrevButton.bEnabled == 1) &&
										(Touch.x >= DrawBoxIOPage.General.x_StartPosition + DrawBoxIOPage.PrevButton.x) && (Touch.x <= DrawBoxIOPage.General.x_StartPosition + DrawBoxIOPage.PrevButton.x + DrawBoxIOPage.PrevButton.Width) &&
										(Touch.y >= DrawBoxIOPage.General.y_StartPosition + DrawBoxIOPage.PrevButton.y) && (Touch.y <= DrawBoxIOPage.General.y_StartPosition + DrawBoxIOPage.PrevButton.y + DrawBoxIOPage.PrevButton.Height) )
									{
											/* Umblättern */
											DrawBoxIOPage.Intern.Idx--;
											/* Liste neu Zeichnen */
											DrawBoxIOPage.Intern.Step.No = STEP_FIRST_RUN;
											break;
									}
									
									/* next-Button gedrückt? */
									if( (DrawBoxIOPage.NextButton.bEnabled == 1) &&
										(Touch.x >= DrawBoxIOPage.General.x_StartPosition + DrawBoxIOPage.NextButton.x) && (Touch.x <= DrawBoxIOPage.General.x_StartPosition + DrawBoxIOPage.NextButton.x + DrawBoxIOPage.NextButton.Width) &&
										(Touch.y >= DrawBoxIOPage.General.y_StartPosition + DrawBoxIOPage.NextButton.y) && (Touch.y <= DrawBoxIOPage.General.y_StartPosition + DrawBoxIOPage.NextButton.y + DrawBoxIOPage.NextButton.Height) )
									{
											/* Umblättern */
											DrawBoxIOPage.Intern.Idx++;
											/* Liste neu Zeichnen */
											DrawBoxIOPage.Intern.Step.No = STEP_FIRST_RUN;
											break;
									}
								}
							}										
						}
						
						/* Daten zurücksetzen */
						DrawBoxIOPage.Intern.RowCount = 0;
																		  
						/* Schleife über IOs */
						for( i=DrawBoxIOPage.General.MaxRowPerColumn*(DrawBoxIOPage.General.Width/DrawBoxIOPage.General.RowWidth)*DrawBoxIOPage.Intern.Idx ; 
							 i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); 
							 i++)
						{
							/* muss der IO angezeigt werden? */
							if( (gMasterConfig.IO[i].bEnable == 1) && (DrawBoxIOPage.Intern.RowCount < DrawBoxIOPage.General.MaxRowPerColumn * ColumnCnt) )
							{
								/* Y-Koordinate für den Text berechnen */
								DrawBoxIOPage.Intern.Text_y = DrawBoxIOPage.FrameHeader.RightBitmapHeight + (DrawBoxIOPage.General.RowHeight -9)/2 + (DrawBoxIOPage.Intern.RowCount%DrawBoxIOPage.General.MaxRowPerColumn) * DrawBoxIOPage.General.RowHeight;
								/* Y-Koordinate für den Startpunkt der Linien berechnen */
								DrawBoxIOPage.Intern.StartLine_y1 = DrawBoxIOPage.FrameHeader.RightBitmapHeight + (DrawBoxIOPage.Intern.RowCount%DrawBoxIOPage.General.MaxRowPerColumn) * DrawBoxIOPage.General.RowHeight;
								/* X-Koordinate zurücksetzen */
								TmpValue =  (DrawBoxIOPage.Intern.RowCount/DrawBoxIOPage.General.MaxRowPerColumn);
								DrawBoxIOPage.Intern.x1 = DrawBoxIOPage.General.RowWidth * TmpValue;
																	
								/* Zeilenfarbe auswählen */
								if( (DrawBoxIOPage.Intern.RowCount%DrawBoxIOPage.General.MaxRowPerColumn)%2 == 1 )
									BackColor = DrawBoxIOPage.General.BackColor1;
								else
									BackColor = DrawBoxIOPage.General.BackColor2;
								
								/* nur einmal rauszeichnen */
								if( DrawBoxIOPage.Intern.bFirstDraw == 1 )
								{
									/* Hintergrund der Reihe zeichnen */
									Status = VA_Rect( 1, 
													  VcHandle, 
													  DrawBoxIOPage.Intern.x1, 
													  DrawBoxIOPage.FrameHeader.RightBitmapHeight + (DrawBoxIOPage.Intern.RowCount%DrawBoxIOPage.General.MaxRowPerColumn) * DrawBoxIOPage.General.RowHeight + 1, 
													  DrawBoxIOPage.General.RowWidth, 
													  DrawBoxIOPage.General.RowHeight, 			
													  BackColor, 
													  BackColor);
		
									/* Senkrechte Linie */
									Status = VA_Rect( 1, 
													  VcHandle, 
													  DrawBoxIOPage.Intern.x1, 
													  DrawBoxIOPage.Intern.StartLine_y1, 
													  1, 
													  DrawBoxIOPage.General.RowHeight, 
													  DrawBoxIOPage.General.LineColor, 
													  DrawBoxIOPage.General.LineColor);
								}
									
								/****************************************************************/
								/* Zustand des digitalen Ausgangs								*/
								/****************************************************************/
								/* DO-State Bitmap berechnen */				  
								DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.DoState.BitmapGap;
								/* muss das Bitmap erneut ausgegeben werden? */
								if( (DrawBoxIOPage.Intern.bFirstDraw == 1) || (gMasterConfig.IO[i].bDo != DrawBoxIOPage.OldStates[i].bDo ) || (gMasterConfig.IO[i].bDi != DrawBoxIOPage.OldStates[i].bDi))
								{
									y1 = DrawBoxIOPage.FrameHeader.RightBitmapHeight + (DrawBoxIOPage.General.RowHeight - DrawBoxIOPage.DoState.BitmapHeight)/2 + (DrawBoxIOPage.Intern.RowCount%DrawBoxIOPage.General.MaxRowPerColumn) * DrawBoxIOPage.General.RowHeight;																							
									/* Koordinaten merken */
									DrawBoxIOPage.TouchCoor[i].Do.x = DrawBoxIOPage.General.x_StartPosition + DrawBoxIOPage.Intern.x1;
									DrawBoxIOPage.TouchCoor[i].Do.y = DrawBoxIOPage.General.y_StartPosition + y1;
									DrawBoxIOPage.TouchCoor[i].Do.Width = DrawBoxIOPage.DoState.BitmapWidth;
									DrawBoxIOPage.TouchCoor[i].Do.Height = DrawBoxIOPage.DoState.BitmapHeight;
									
									Status = VA_Rect( 1, 
												  VcHandle, 
												  DrawBoxIOPage.Intern.x1, 
												  y1, 
												  DrawBoxIOPage.DoState.BitmapWidth+2, 
												  DrawBoxIOPage.DoState.BitmapHeight, 
												  BackColor, 
												  BackColor);
									

									/* richtiges Bitmap anzeigen */
									if( gMasterConfig.IO[i].bDo == 1)
									{	
										if (gMasterConfig.IO[i].bDi == 0)
											Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.DoState.OnBitmapIndex, DrawBoxIOPage.Intern.x1, y1);
										else
											Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.DoState.OnPlusDiBitmapIndex, DrawBoxIOPage.Intern.x1, y1);
									}
									else
									{
										if (gMasterConfig.IO[i].bDi == 0)
											Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.DoState.OffBitmapIndex, DrawBoxIOPage.Intern.x1, y1);
										else
											Status = VA_DrawBitmap( 1, VcHandle, DrawBoxIOPage.DoState.OffPlusDiBitmapIndex, DrawBoxIOPage.Intern.x1, y1);
									}
									
									/* aktuellen Status merken */
									DrawBoxIOPage.OldStates[i].bDo = gMasterConfig.IO[i].bDo;
									DrawBoxIOPage.OldStates[i].bDi = gMasterConfig.IO[i].bDi;
								}
								
								/* Senkrechte Linie */
								DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.DoState.BitmapWidth + DrawBoxIOPage.DoState.BitmapGap;
								/* Linie nur einmal zeichnen */
								if( DrawBoxIOPage.Intern.bFirstDraw == 1 ) 
								{											
									Status = VA_Rect( 1, 
												  VcHandle, 
												  DrawBoxIOPage.Intern.x1, 
												  DrawBoxIOPage.Intern.StartLine_y1, 
												  0, 
												  DrawBoxIOPage.General.RowHeight, 
												  DrawBoxIOPage.General.LineColor, 
												  DrawBoxIOPage.General.LineColor);
								}													  
							
											  
								/****************************************************************/
								/* IO-Namen ausgeben											*/
								/****************************************************************/
								DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.Gap;
						
								/* Linie nur einmal zeichnen */
								if( DrawBoxIOPage.Intern.bFirstDraw == 1)
								{													
									Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, DrawBoxIOPage.Intern.Text_y, 0, BackColor, (char*)&gMasterConfig.IO[i].Name);													  
								}				  
								/* Senkrechte Linie */
								DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.IoDescriptionLen;
								
								/* Linie nur einmal zeichnen */
								if( DrawBoxIOPage.Intern.bFirstDraw == 1)
								{		
									Status = VA_Rect( 1, 
													  VcHandle, 
													  DrawBoxIOPage.Intern.x1, 
													  DrawBoxIOPage.Intern.StartLine_y1, 
													  0, 
													  DrawBoxIOPage.General.RowHeight, 
													  DrawBoxIOPage.General.LineColor, 
													  DrawBoxIOPage.General.LineColor);													  
								}
																				  													  				  					 
								/****************************************************************/
								/* IO-Type														*/
								/****************************************************************/
								/* IO-Type ausgeben */
								if( gMasterConfig.Visu.IoPage.bHideIoType == 0)
								{
									DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.Gap;
															
									/* muss das Text gezeichnet werden */
									if( DrawBoxIOPage.Intern.bFirstDraw == 1 ) 
									{												
										if( brsstrlen( (UDINT)&gMasterConfig.IO[i].CpuName) != 0 )
											Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, DrawBoxIOPage.Intern.Text_y, 0, BackColor, (char*)&gMasterConfig.IO[i].CpuName);													  
										else
											Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, DrawBoxIOPage.Intern.Text_y, 0, BackColor, (char*)"global");													  
									}				  
									/* Senkrechte Linie */
									DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.IoType;
									/* Linie nur einmal zeichnen */
									if( DrawBoxIOPage.Intern.bFirstDraw == 1)
									{	
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxIOPage.Intern.x1, 
														  DrawBoxIOPage.Intern.StartLine_y1, 
														  0, 
														  DrawBoxIOPage.General.RowHeight, 
														  DrawBoxIOPage.General.LineColor, 
														  DrawBoxIOPage.General.LineColor);
									}
								}												  
  													  
								/****************************************************************/
								/* IO-Index														*/
								/****************************************************************/
								if( gMasterConfig.Visu.IoPage.bHideIoIndex == 0 )
								{
									/* aktuellen Testcase ausgeben */
									DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.Gap;
									
									brsitoa( gMasterConfig.IO[i].AliasIdxFromCpu, (UDINT)&IoIndex);		
																
									/* muss das Text gezeichnet werden */
									if( DrawBoxIOPage.Intern.bFirstDraw == 1 )
									{														
										Status = VA_Textout(1, VcHandle, 0, DrawBoxIOPage.Intern.x1, DrawBoxIOPage.Intern.Text_y, 0, BackColor, (char*)&IoIndex);	
									}
											  
									/* Senkrechte Linie */
									DrawBoxIOPage.Intern.x1 += DrawBoxIOPage.Text.IoIndex;
									/* Linie nur einmal zeichnen */
									if( DrawBoxIOPage.Intern.bFirstDraw == 1)
									{	
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxIOPage.Intern.x1, 
														  DrawBoxIOPage.Intern.StartLine_y1, 
														  0, 
														  DrawBoxIOPage.General.RowHeight, 
														  DrawBoxIOPage.General.LineColor, 
														  DrawBoxIOPage.General.LineColor);
									}												  
								}
																  
												  													  													  										
								/* Linie nur einmal zeichnen */
								if( DrawBoxIOPage.Intern.bFirstDraw == 1)
								{	
									/* Senkrechte Linie */										
									Status = VA_Rect( 1, 
													  VcHandle, 
													  DrawBoxIOPage.Intern.x1, 
													  DrawBoxIOPage.Intern.StartLine_y1, 
													  1, 
													  DrawBoxIOPage.General.RowHeight, 
													  DrawBoxIOPage.General.LineColor, 
													  DrawBoxIOPage.General.LineColor);
								
									/* Waagrechte Linie */															
									y1 = DrawBoxIOPage.FrameHeader.RightBitmapHeight + DrawBoxIOPage.General.RowHeight + (DrawBoxIOPage.Intern.RowCount%DrawBoxIOPage.General.MaxRowPerColumn) * DrawBoxIOPage.General.RowHeight;
									Status = VA_Rect( 1, 
													  VcHandle, 
													  DrawBoxIOPage.General.RowWidth * TmpValue, 
													  y1, 
													  DrawBoxIOPage.General.RowWidth, 
													  1, 
													  DrawBoxIOPage.General.LineColor, 
													  DrawBoxIOPage.General.LineColor);
									
								}
								DrawBoxIOPage.Intern.RowCount++;	
																											  
							}
						}			  
							  			
					/* müssen die UmschaltButton auch angezeigt werden? */
					if( (DrawBoxIOPage.General.bShowButton == 1) && (DrawBoxIOPage.Intern.bFirstDraw == 1) ) 
					{
						/* kann noch zurückgeblättert werden*/
						if( DrawBoxIOPage.Intern.Idx != 0)
						{
							/* Button wird angezeigt */
							DrawBoxIOPage.PrevButton.bEnabled = 1;
							
							/* Koordinaten berechnen */
							DrawBoxIOPage.PrevButton.x = DrawBoxIOPage.General.Width/2 - (DrawBoxIOPage.PrevButton.BitmapWidth * 5) - 10;
							DrawBoxIOPage.PrevButton.y = DrawBoxIOPage.FrameHeader.LeftBitmapHeight + DrawBoxIOPage.General.RowHeight * DrawBoxIOPage.General.MaxRowPerColumn+2;
							DrawBoxIOPage.PrevButton.Width = DrawBoxIOPage.PrevButton.BitmapWidth * 5;
							DrawBoxIOPage.PrevButton.Height = DrawBoxIOPage.PrevButton.BitmapHeight;									
																
							Status = VA_Rect( 1, 
											  VcHandle, 
											  DrawBoxIOPage.PrevButton.x, 
											  DrawBoxIOPage.PrevButton.y, 
											  DrawBoxIOPage.PrevButton.Width, 
											  DrawBoxIOPage.PrevButton.Height, 			
											  DrawBoxIOPage.General.BackColor1, 
											  DrawBoxIOPage.General.BackColor1);	
					
							Status = VA_Textout( 1, 
												 VcHandle, 
												 0, 
												 DrawBoxIOPage.PrevButton.x + DrawBoxIOPage.PrevButton.BitmapWidth*2, 
												 DrawBoxIOPage.PrevButton.y + (DrawBoxIOPage.PrevButton.BitmapHeight-9)/2, 
												 0, 
												 DrawBoxIOPage.General.BackColor1, 
												 "previous");	
		  
							Status = VA_DrawBitmap( 1, 
													VcHandle, 
													DrawBoxIOPage.PrevButton.BitmapIdx,  
													DrawBoxIOPage.PrevButton.x, 
											  		DrawBoxIOPage.PrevButton.y);
						}
						else
						{
							/* Button wird nicht angezeigt */
							DrawBoxIOPage.PrevButton.bEnabled = 0;
						}								
						
						/* kann noch weitergeblättert werden? */					  
						if( (DrawBoxIOPage.Intern.Idx+1) * DrawBoxIOPage.General.MaxRowPerColumn * (DrawBoxIOPage.General.Width / DrawBoxIOPage.General.RowWidth) < ConfiguredIOs )
						{													  
							/* Button wird angezeigt */
							DrawBoxIOPage.NextButton.bEnabled = 1;
				
							/* Koordinaten des Buttons berechnen */
							DrawBoxIOPage.NextButton.x = DrawBoxIOPage.General.Width/2 + 10;
							DrawBoxIOPage.NextButton.y = DrawBoxIOPage.FrameHeader.LeftBitmapHeight + DrawBoxIOPage.General.RowHeight * DrawBoxIOPage.General.MaxRowPerColumn+2;
							DrawBoxIOPage.NextButton.Width = DrawBoxIOPage.NextButton.BitmapWidth * 5;
							DrawBoxIOPage.NextButton.Height = DrawBoxIOPage.NextButton.BitmapHeight;
							
							Status = VA_Rect( 1, 
											  VcHandle, 
											  DrawBoxIOPage.NextButton.x, 
											  DrawBoxIOPage.NextButton.y, 
											  DrawBoxIOPage.NextButton.Width, 
											  DrawBoxIOPage.NextButton.Height, 			
											  DrawBoxIOPage.General.BackColor1, 
											  DrawBoxIOPage.General.BackColor1);			
											  					
							Status = VA_DrawBitmap( 1, 
													VcHandle, 
													DrawBoxIOPage.NextButton.BitmapIdx,  
													DrawBoxIOPage.NextButton.x + DrawBoxIOPage.NextButton.Width - DrawBoxIOPage.NextButton.BitmapWidth, 
											  		DrawBoxIOPage.NextButton.y);
							Status = VA_Textout( 1, 
												 VcHandle, 
												 0, 
												 DrawBoxIOPage.NextButton.x + DrawBoxIOPage.NextButton.BitmapWidth, 
												 DrawBoxIOPage.NextButton.y + (DrawBoxIOPage.NextButton.BitmapHeight-9)/2, 
												 0, 
												 DrawBoxIOPage.General.BackColor1, 
												 "next");
						}
						else
						{
							/* Button wird nciht angezeigt */
							DrawBoxIOPage.NextButton.bEnabled = 0;
						}								
					}
											
					/*Detach DrawBox Control*/
					VA_Detach(1,VcHandle);
				}
            }
			/* die Liste wurde gezeichnet */
			DrawBoxIOPage.Intern.bFirstDraw = 0;					  
			
			/* Visu-Zugriff wieder freigeben */
            VA_Srelease(1,VcHandle);
        }
    }
}
