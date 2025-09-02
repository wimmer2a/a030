
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

enum{
	STEP_FIRST_RUN = 0,
	STEP_DRAW_CONTENT,
	
	
	
	
};

void DrawboxNetworkPage(void)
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
            StatusAttach = VA_Attach(1,VcHandle,0,(UDINT)&DrawBoxNetworkOverview.General.Path);
           
		    if(StatusAttach == 0)        
            {
            
				switch( DrawBoxNetworkOverview.Intern.Step.No )
				{
					/********************************************************/
					/* Erster Aufruf der Seite 								*/
					/********************************************************/
					case STEP_FIRST_RUN:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxNetworkOverview.Intern.Step.Text, (UDINT)"STEP_FIRST_RUN");
					    
						/* Drawbox Breite ermitteln */
						if( DrawBoxNetworkOverview.General.Width == 0)
			                Status = VA_GetDisplayInfo(1,VcHandle,1,(UDINT)&DrawBoxNetworkOverview.General.Width );
							
		                /* Drawbox Höhe ermitteln*/
						if( DrawBoxNetworkOverview.General.Height == 0)
		              		Status = VA_GetDisplayInfo(1,VcHandle,2,(UDINT)&DrawBoxNetworkOverview.General.Height);
						
						/* Zeilenanzahl berechnen */	
						DrawBoxNetworkOverview.General.MaxRowPerColumn = (DrawBoxNetworkOverview.General.Height - DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight)/ DrawBoxNetworkOverview.General.RowHeight;
						
						/* Zeilenbreite berechnen */
						DrawBoxNetworkOverview.General.RowWidth = 0;							
						/* IP Adresse */
						DrawBoxNetworkOverview.General.RowWidth += DrawBoxNetworkOverview.Text.Gap + DrawBoxNetworkOverview.Text.IpLen;
						/* DO Status */
						DrawBoxNetworkOverview.General.RowWidth += DrawBoxNetworkOverview.OnlineState.BitmapGap * 2 + DrawBoxNetworkOverview.OnlineState.BitmapWidth;
						/* Beschreibung */
						DrawBoxNetworkOverview.General.RowWidth += DrawBoxNetworkOverview.Text.Gap + DrawBoxNetworkOverview.Text.DescriptionLen;
						/* Offline Time */
						DrawBoxNetworkOverview.General.RowWidth += DrawBoxNetworkOverview.Text.Gap + DrawBoxNetworkOverview.Text.OfflineTimeLen;

						CntIp = 0;
						/* Schleife über alle Netzwerkteilnehmer */
						for( i=0; i<sizeof(gNetworkOverview.Station)/sizeof(gNetworkOverview.Station[0]); i++)
						{
							/* wie lange ist der letzte Ping her? */
							LastPing_min = DiffDT( DTGetTime_0.DT1, gNetworkOverview.Station[i].LastPing);
							LastPing_min = LastPing_min / 60;
							/* seit wann ist die IP nicht mehr erreichbar? */
							if( LastPing_min < 90) 
								/* ermittlen, wieviele IP's angezeigt werden */
								CntIp++;
						}						
											
						/* wird die Drawbox zu klein, um alle IPs auf einmal anzuzeigen? */
						if( DrawBoxNetworkOverview.General.MaxRowPerColumn * (DrawBoxNetworkOverview.General.Width / DrawBoxNetworkOverview.General.RowWidth) < CntIp)
						{ 
							/* Umschaltbutton anzeigen */
							DrawBoxNetworkOverview.General.bShowButton = 1;
							/* Eine Zeile weniger anzeigen */
							DrawBoxNetworkOverview.General.MaxRowPerColumn = DrawBoxNetworkOverview.General.MaxRowPerColumn - 1;
						}
						
						/* FrameHeader zusammensetzen */
						Status = VA_DrawBitmap( 1, VcHandle, DrawBoxNetworkOverview.FrameHeader.LeftBitmapIndex, 0, 0);
					
						/* wieviele Zeilen können nebeneinander gezeichnet werden? */
						for( ColumnCnt=1; ColumnCnt < (DrawBoxNetworkOverview.General.Width / DrawBoxNetworkOverview.General.RowWidth);  ColumnCnt++)
						{
								if( CntIp/DrawBoxNetworkOverview.General.MaxRowPerColumn + 1  == ColumnCnt)
									break;
						}
														
						/* den rechten Teil des Frames zusammensetzen */
						for(x1=10;; )
						{
							Status = VA_DrawBitmap( 1, VcHandle, DrawBoxNetworkOverview.FrameHeader.RightBitmapIndex, x1, 0);
						
							/* hat das bmp nochmal Platz?*/
							if( x1 + DrawBoxNetworkOverview.FrameHeader.RightBitmapWidth > ( DrawBoxNetworkOverview.General.RowWidth * ColumnCnt - DrawBoxNetworkOverview.FrameHeader.RightBitmapWidth) )
							{
								Status = VA_DrawBitmap( 1, VcHandle, DrawBoxNetworkOverview.FrameHeader.RightBitmapIndex,DrawBoxNetworkOverview.General.RowWidth * ColumnCnt - DrawBoxNetworkOverview.FrameHeader.RightBitmapWidth, 0);
								break;
							}
							else
								x1 += DrawBoxNetworkOverview.FrameHeader.RightBitmapWidth - 10;
						}
						
						/* Überschrift erstellen */
						for(i=0;i<(DrawBoxNetworkOverview.General.Width / DrawBoxNetworkOverview.General.RowWidth); i++)
						{
							/* muss Spalte angezeigt werden? */
							if( i * DrawBoxNetworkOverview.General.MaxRowPerColumn > CntIp )
								break;
							/* X-Koordinate zurücksetzen */
							DrawBoxNetworkOverview.Intern.x1 = i*DrawBoxNetworkOverview.General.RowWidth;						
							/* IP-Adresse */
							DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.Gap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, (DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "IP");													  
							DrawBoxNetworkOverview.Intern.x1 +=  DrawBoxNetworkOverview.Text.IpLen;
							/* Online-Status */
							DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.OnlineState.BitmapGap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, (DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "State");													  
							DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.OnlineState.BitmapGap + DrawBoxNetworkOverview.OnlineState.BitmapWidth;
							/* Beschreibung */
							DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.Gap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, (DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Description");													  
							DrawBoxNetworkOverview.Intern.x1 +=  DrawBoxNetworkOverview.Text.DescriptionLen;
							/* Offline Zeit  */
							DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.Gap;
							Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, (DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight -9)/2, 0, 7, "Offline");													  
							DrawBoxNetworkOverview.Intern.x1 +=  DrawBoxNetworkOverview.Text.OfflineTimeLen;
						}
						/* Inhalt der Drawbox löschen */
						Status = VA_Rect( 1, 
										  VcHandle, 
										  0, 
										  DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight, 
										  DrawBoxNetworkOverview.General.Width, 
										  DrawBoxNetworkOverview.General.Height, 			
										  DrawBoxNetworkOverview.General.BackColor2, 
										  DrawBoxNetworkOverview.General.BackColor2);
						
						/* Flag setzen */				  
						DrawBoxNetworkOverview.Intern.bFirstDraw = 1;
						/* nächster Schritt */
						DrawBoxNetworkOverview.Intern.Step.No = STEP_DRAW_CONTENT;
						//break;			keine BREAK!!!!!
				
					/********************************************************/
					/* Inhalt zeichnen 										*/
					/********************************************************/
					case STEP_DRAW_CONTENT:
						/* Schrittext */
						brsstrcpy( (UDINT)&DrawBoxNetworkOverview.Intern.Step.Text, (UDINT)"STEP_DRAW_CONTENT");
						
						if( gNetworkOverview.bScanCycleFinished == 1 )
						{
							/* Flag zurücksetzen */
							gNetworkOverview.bScanCycleFinished = 0;
							/* Liste neu Zeichnen */
							DrawBoxNetworkOverview.Intern.Step.No = STEP_FIRST_RUN;
							break;
						}
						
						/* ist der Touch gedrückt worden? */
						if( (Touch.status == 1) && (Touch.status != OldTouch.status) )
						{								
							/* ist die Visu gesperrt? */
							if( Visu.LockLayer.StatusDatapoint == 1) 
							{
								/* Schleife über alle IOs */
								for( i=DrawBoxNetworkOverview.General.MaxRowPerColumn * ColumnCnt * DrawBoxNetworkOverview.Intern.Idx ; i<sizeof(gMasterConfig.IO)/sizeof(gMasterConfig.IO[0]); i++)
								{	
																																									
									/* Previous-Button gedrückt? */
									if( (DrawBoxNetworkOverview.PrevButton.bEnabled == 1) &&
										(Touch.x >= DrawBoxNetworkOverview.General.x_StartPosition + DrawBoxNetworkOverview.PrevButton.x) && (Touch.x <= DrawBoxNetworkOverview.General.x_StartPosition + DrawBoxNetworkOverview.PrevButton.x + DrawBoxNetworkOverview.PrevButton.Width) &&
										(Touch.y >= DrawBoxNetworkOverview.General.y_StartPosition + DrawBoxNetworkOverview.PrevButton.y) && (Touch.y <= DrawBoxNetworkOverview.General.y_StartPosition + DrawBoxNetworkOverview.PrevButton.y + DrawBoxNetworkOverview.PrevButton.Height) )
									{
											/* Umblättern */
											DrawBoxNetworkOverview.Intern.Idx--;
											/* Liste neu Zeichnen */
											DrawBoxNetworkOverview.Intern.Step.No = STEP_FIRST_RUN;
											break;
									}
									
									/* next-Button gedrückt? */
									if( (DrawBoxNetworkOverview.NextButton.bEnabled == 1) &&
										(Touch.x >= DrawBoxNetworkOverview.General.x_StartPosition + DrawBoxNetworkOverview.NextButton.x) && (Touch.x <= DrawBoxNetworkOverview.General.x_StartPosition + DrawBoxNetworkOverview.NextButton.x + DrawBoxNetworkOverview.NextButton.Width) &&
										(Touch.y >= DrawBoxNetworkOverview.General.y_StartPosition + DrawBoxNetworkOverview.NextButton.y) && (Touch.y <= DrawBoxNetworkOverview.General.y_StartPosition + DrawBoxNetworkOverview.NextButton.y + DrawBoxNetworkOverview.NextButton.Height) )
									{
											/* Umblättern */
											DrawBoxNetworkOverview.Intern.Idx++;
											/* Liste neu Zeichnen */
											DrawBoxNetworkOverview.Intern.Step.No = STEP_FIRST_RUN;
											break;
									}
								}
							}										
						}
						
						/* Daten zurücksetzen */
						DrawBoxNetworkOverview.Intern.RowCount = 0;
						DrawBoxNetworkOverview.Intern.StartIdx = 0;
																		  
						/* Schleife über alle Netzwerkteilnehmer */
						for( i=0; i<sizeof(gNetworkOverview.Station)/sizeof(gNetworkOverview.Station[0]); i++)
						{
							/* wie lange ist der letzte Ping her? */
							LastPing_min = DiffDT( DTGetTime_0.DT1, gNetworkOverview.Station[i].LastPing);
							LastPing_min = LastPing_min / 60;
						
							/* muss die IP angezeigt werden? */
							if( LastPing_min < 90 )
							{
								/* ab welchem Index muss angezeigt werden */
								if( DrawBoxNetworkOverview.Intern.StartIdx < DrawBoxNetworkOverview.General.MaxRowPerColumn * ColumnCnt * DrawBoxNetworkOverview.Intern.Idx)
								{	
									DrawBoxNetworkOverview.Intern.StartIdx++;
								}									
								else if( DrawBoxNetworkOverview.Intern.RowCount < DrawBoxNetworkOverview.General.MaxRowPerColumn * ColumnCnt ) 
								{
									/* Y-Koordinate für den Text berechnen */
									DrawBoxNetworkOverview.Intern.Text_y = DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight + (DrawBoxNetworkOverview.General.RowHeight -9)/2 + (DrawBoxNetworkOverview.Intern.RowCount%DrawBoxNetworkOverview.General.MaxRowPerColumn) * DrawBoxNetworkOverview.General.RowHeight;
									/* Y-Koordinate für den Startpunkt der Linien berechnen */
									DrawBoxNetworkOverview.Intern.StartLine_y1 = DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight + (DrawBoxNetworkOverview.Intern.RowCount%DrawBoxNetworkOverview.General.MaxRowPerColumn) * DrawBoxNetworkOverview.General.RowHeight;
									/* X-Koordinate zurücksetzen */
									TmpValue = (DrawBoxNetworkOverview.Intern.RowCount/DrawBoxNetworkOverview.General.MaxRowPerColumn);
									DrawBoxNetworkOverview.Intern.x1 = DrawBoxNetworkOverview.General.RowWidth * TmpValue;
																		
									/* Zeilenfarbe auswählen */
									if( (DrawBoxNetworkOverview.Intern.RowCount%DrawBoxNetworkOverview.General.MaxRowPerColumn)%2 == 1 )
										BackColor = DrawBoxNetworkOverview.General.BackColor1;
									else
										BackColor = DrawBoxNetworkOverview.General.BackColor2;
									
									/* nur einmal rauszeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1 )
									{
										/* Hintergrund der Reihe zeichnen */
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxNetworkOverview.Intern.x1, 
														  DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight + (DrawBoxNetworkOverview.Intern.RowCount%DrawBoxNetworkOverview.General.MaxRowPerColumn) * DrawBoxNetworkOverview.General.RowHeight + 1, 
														  DrawBoxNetworkOverview.General.RowWidth, 
														  DrawBoxNetworkOverview.General.RowHeight, 			
														  BackColor, 
														  BackColor);
			
										/* Senkrechte Linie */
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxNetworkOverview.Intern.x1, 
														  DrawBoxNetworkOverview.Intern.StartLine_y1, 
														  1, 
														  DrawBoxNetworkOverview.General.RowHeight, 
														  DrawBoxNetworkOverview.General.LineColor, 
														  DrawBoxNetworkOverview.General.LineColor);
									}
	
									/****************************************************************/
									/* IP-Adresse ausgeben											*/
									/****************************************************************/
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.Gap;
							
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1)
									{	
										brsstrcpy( (UDINT)&DisplayedIp, (UDINT)&gNetworkOverview.IpSegment );
										brsitoa( i, (UDINT)&TmpString);
										brsstrcat( (UDINT)&DisplayedIp, (UDINT)&TmpString);								
																					
										Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, DrawBoxNetworkOverview.Intern.Text_y, 0, BackColor, (char*)&DisplayedIp);													  
									}				  
									/* Senkrechte Linie */
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.IpLen;
									
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1)
									{		
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxNetworkOverview.Intern.x1, 
														  DrawBoxNetworkOverview.Intern.StartLine_y1, 
														  0, 
														  DrawBoxNetworkOverview.General.RowHeight, 
														  DrawBoxNetworkOverview.General.LineColor, 
														  DrawBoxNetworkOverview.General.LineColor);													  
									}								
																						
									/****************************************************************/
									/* Zustand des Netzwerkteilnehmer								*/
									/****************************************************************/
									/* DO-State Bitmap berechnen */				  
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.OnlineState.BitmapGap;
									/* muss das Bitmap erneut ausgegeben werden? */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1 )
									{
										y1 = DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight + (DrawBoxNetworkOverview.General.RowHeight - DrawBoxNetworkOverview.OnlineState.BitmapHeight)/2 + (DrawBoxNetworkOverview.Intern.RowCount%DrawBoxNetworkOverview.General.MaxRowPerColumn) * DrawBoxNetworkOverview.General.RowHeight;																							
	
										/* richtiges Bitmap anzeigen */
										if( gNetworkOverview.Station[i].OnlineState == OFFLINE )
											Status = VA_DrawBitmap( 1, VcHandle, DrawBoxNetworkOverview.OnlineState.OffBitmapIndex, DrawBoxNetworkOverview.Intern.x1, y1);
										else
											Status = VA_DrawBitmap( 1, VcHandle, DrawBoxNetworkOverview.OnlineState.OnBitmapIndex, DrawBoxNetworkOverview.Intern.x1, y1);
									}
									
									/* Senkrechte Linie */
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.OnlineState.BitmapWidth + DrawBoxNetworkOverview.OnlineState.BitmapGap;
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1 ) 
									{											
										Status = VA_Rect( 1, 
													  VcHandle, 
													  DrawBoxNetworkOverview.Intern.x1, 
													  DrawBoxNetworkOverview.Intern.StartLine_y1, 
													  0, 
													  DrawBoxNetworkOverview.General.RowHeight, 
													  DrawBoxNetworkOverview.General.LineColor, 
													  DrawBoxNetworkOverview.General.LineColor);
									}													  
											  
									/****************************************************************/
									/* Beschreibung ausgeben										*/
									/****************************************************************/
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.Gap;
							
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1)
									{													

										if( gNetworkOverview.MasterCpuIF == i )																						
										{
											brsstrcpy( (UDINT)&DisplayedName, (UDINT)"MasterCPU IF");	
										}
										else if( gNetworkOverview.Station[i].CpuIndex != 65535 )
										{
											/* CPU Namen ausgeben */
											brsstrcpy( (UDINT)&DisplayedName, (UDINT)&gMasterConfig.Cpu[ gNetworkOverview.Station[i].CpuIndex ].CpuName);
										}
										else if( gNetworkOverview.Station[i].IoIndex != 65535 )
										{
											/* IO Namen ausgeben */
											brsstrcpy( (UDINT)&DisplayedName, (UDINT)&gMasterConfig.IO[ gNetworkOverview.Station[i].IoIndex ].Name);
										}
										else if( gNetworkOverview.Station[i].bCpc == 1 )
										{
											/* CPC ausgeben */
											brsstrcpy( (UDINT)&DisplayedName, (UDINT)"CPC");
										}
										else
										{
											brsstrcpy( (UDINT)&DisplayedName, (UDINT)"unknown");
										}

										Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, DrawBoxNetworkOverview.Intern.Text_y, 0, BackColor, (char*)&DisplayedName);
									}				  
									/* Senkrechte Linie */
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.DescriptionLen;
									
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1)
									{		
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxNetworkOverview.Intern.x1, 
														  DrawBoxNetworkOverview.Intern.StartLine_y1, 
														  0, 
														  DrawBoxNetworkOverview.General.RowHeight, 
														  DrawBoxNetworkOverview.General.LineColor, 
														  DrawBoxNetworkOverview.General.LineColor);													  
									}
								
									/****************************************************************/
									/*Offlinezeit ausgeben											*/
									/****************************************************************/
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.Gap;
							
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1)
									{													

										/* Zeitstring zusammensetzen im Format 0:00h */
										if( LastPing_min/60 == 0)
											brsstrcpy( (UDINT)&LastPingTimeString, (UDINT)"0");
										else 
										{
											brsitoa( LastPing_min/60, (UDINT)&TmpString);	
											brsstrcpy(	(UDINT)&LastPingTimeString,	(UDINT)&TmpString);	
										}	
										brsstrcat( (UDINT)&LastPingTimeString, (UDINT)":");
											
										if( LastPing_min%60 < 10)
											brsstrcat( (UDINT)&LastPingTimeString, (UDINT)"0");
	
										brsitoa( LastPing_min%60, (UDINT)&TmpString);	
										brsstrcat(	(UDINT)&LastPingTimeString,	(UDINT)&TmpString);
										brsstrcat( (UDINT)&LastPingTimeString, (UDINT)"h");	

										Status = VA_Textout(1, VcHandle, 0, DrawBoxNetworkOverview.Intern.x1, DrawBoxNetworkOverview.Intern.Text_y, 0, BackColor, (char*)&LastPingTimeString);
									}				  
									/* Senkrechte Linie */
									DrawBoxNetworkOverview.Intern.x1 += DrawBoxNetworkOverview.Text.OfflineTimeLen;
									
									/* Linie nur einmal zeichnen */
									if( DrawBoxNetworkOverview.Intern.bFirstDraw == 1)
									{		
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxNetworkOverview.Intern.x1, 
														  DrawBoxNetworkOverview.Intern.StartLine_y1, 
														  0, 
														  DrawBoxNetworkOverview.General.RowHeight, 
														  DrawBoxNetworkOverview.General.LineColor, 
														  DrawBoxNetworkOverview.General.LineColor);													  
									
										/* Waagrechte Linie */															
										y1 = DrawBoxNetworkOverview.FrameHeader.RightBitmapHeight + DrawBoxNetworkOverview.General.RowHeight + (DrawBoxNetworkOverview.Intern.RowCount%DrawBoxNetworkOverview.General.MaxRowPerColumn) * DrawBoxNetworkOverview.General.RowHeight;
										Status = VA_Rect( 1, 
														  VcHandle, 
														  DrawBoxNetworkOverview.General.RowWidth * TmpValue, 
														  y1, 
														  DrawBoxNetworkOverview.General.RowWidth, 
														  1, 
														  DrawBoxNetworkOverview.General.LineColor, 
														  DrawBoxNetworkOverview.General.LineColor);
									}									
									
									DrawBoxNetworkOverview.Intern.RowCount++;																					  
								}
							}
						}			  
							  			
					/* müssen die UmschaltButton auch angezeigt werden? */
					if( (DrawBoxNetworkOverview.General.bShowButton == 1) && (DrawBoxNetworkOverview.Intern.bFirstDraw == 1) ) 
					{
						/* kann noch zurückgeblättert werden*/
						if( DrawBoxNetworkOverview.Intern.Idx != 0)
						{
							/* Button wird angezeigt */
							DrawBoxNetworkOverview.PrevButton.bEnabled = 1;
							
							/* Koordinaten berechnen */
							DrawBoxNetworkOverview.PrevButton.x = DrawBoxNetworkOverview.General.Width/2 - (DrawBoxNetworkOverview.PrevButton.BitmapWidth * 5) - 10;
							DrawBoxNetworkOverview.PrevButton.y = DrawBoxNetworkOverview.FrameHeader.LeftBitmapHeight + DrawBoxNetworkOverview.General.RowHeight * DrawBoxNetworkOverview.General.MaxRowPerColumn+2;
							DrawBoxNetworkOverview.PrevButton.Width = DrawBoxNetworkOverview.PrevButton.BitmapWidth * 5;
							DrawBoxNetworkOverview.PrevButton.Height = DrawBoxNetworkOverview.PrevButton.BitmapHeight;									
																
							Status = VA_Rect( 1, 
											  VcHandle, 
											  DrawBoxNetworkOverview.PrevButton.x, 
											  DrawBoxNetworkOverview.PrevButton.y, 
											  DrawBoxNetworkOverview.PrevButton.Width, 
											  DrawBoxNetworkOverview.PrevButton.Height, 			
											  DrawBoxNetworkOverview.General.BackColor1, 
											  DrawBoxNetworkOverview.General.BackColor1);	
					
							Status = VA_Textout( 1, 
												 VcHandle, 
												 0, 
												 DrawBoxNetworkOverview.PrevButton.x + DrawBoxNetworkOverview.PrevButton.BitmapWidth*2, 
												 DrawBoxNetworkOverview.PrevButton.y + (DrawBoxNetworkOverview.PrevButton.BitmapHeight-9)/2, 
												 0, 
												 DrawBoxNetworkOverview.General.BackColor1, 
												 "previous");	
		  
							Status = VA_DrawBitmap( 1, 
													VcHandle, 
													DrawBoxNetworkOverview.PrevButton.BitmapIdx,  
													DrawBoxNetworkOverview.PrevButton.x, 
											  		DrawBoxNetworkOverview.PrevButton.y);
						}
						else
						{
							/* Button wird nicht angezeigt */
							DrawBoxNetworkOverview.PrevButton.bEnabled = 0;
						}								
						
						/* kann noch weitergeblättert werden? */					  
						if( (DrawBoxNetworkOverview.Intern.Idx+1) * DrawBoxNetworkOverview.General.MaxRowPerColumn * (DrawBoxNetworkOverview.General.Width / DrawBoxNetworkOverview.General.RowWidth) < CntIp )
						{													  
							/* Button wird angezeigt */
							DrawBoxNetworkOverview.NextButton.bEnabled = 1;
				
							/* Koordinaten des Buttons berechnen */
							DrawBoxNetworkOverview.NextButton.x = DrawBoxNetworkOverview.General.Width/2 + 10;
							DrawBoxNetworkOverview.NextButton.y = DrawBoxNetworkOverview.FrameHeader.LeftBitmapHeight + DrawBoxNetworkOverview.General.RowHeight * DrawBoxNetworkOverview.General.MaxRowPerColumn+2;
							DrawBoxNetworkOverview.NextButton.Width = DrawBoxNetworkOverview.NextButton.BitmapWidth * 5;
							DrawBoxNetworkOverview.NextButton.Height = DrawBoxNetworkOverview.NextButton.BitmapHeight;
							
							Status = VA_Rect( 1, 
											  VcHandle, 
											  DrawBoxNetworkOverview.NextButton.x, 
											  DrawBoxNetworkOverview.NextButton.y, 
											  DrawBoxNetworkOverview.NextButton.Width, 
											  DrawBoxNetworkOverview.NextButton.Height, 			
											  DrawBoxNetworkOverview.General.BackColor1, 
											  DrawBoxNetworkOverview.General.BackColor1);			
											  					
							Status = VA_DrawBitmap( 1, 
													VcHandle, 
													DrawBoxNetworkOverview.NextButton.BitmapIdx,  
													DrawBoxNetworkOverview.NextButton.x + DrawBoxNetworkOverview.NextButton.Width - DrawBoxNetworkOverview.NextButton.BitmapWidth, 
											  		DrawBoxNetworkOverview.NextButton.y);
							Status = VA_Textout( 1, 
												 VcHandle, 
												 0, 
												 DrawBoxNetworkOverview.NextButton.x + DrawBoxNetworkOverview.NextButton.BitmapWidth, 
												 DrawBoxNetworkOverview.NextButton.y + (DrawBoxNetworkOverview.NextButton.BitmapHeight-9)/2, 
												 0, 
												 DrawBoxNetworkOverview.General.BackColor1, 
												 "next");
						}
						else
						{
							/* Button wird nciht angezeigt */
							DrawBoxNetworkOverview.NextButton.bEnabled = 0;
						}								
					}
											
					/*Detach DrawBox Control*/
					VA_Detach(1,VcHandle);
				}
            }
			/* die Liste wurde gezeichnet */
			DrawBoxNetworkOverview.Intern.bFirstDraw = 0;					  
			
			/* Visu-Zugriff wieder freigeben */
            VA_Srelease(1,VcHandle);
        }
    }
}
