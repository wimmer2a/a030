
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	for (i = 0; i <= 99; i++)
	{
		
			// Button -- show Buttons: enable TRUE, default: enable FALSE
			// PushButton
			// ToggleButton
			// ButtonBar
			// Momentary Pushbutton
			// LogoutButton
			// NavigationButton
			// RadialButtonBar
			for (k = 0; k <= 199; k++)
			{
				ShowButton[k] = 1;
			}
		
			// CheckBox -- all Checkboxes TRUE, default: FALSE
			check[i] = 1;
			
			// DateTimeInput -- DateInputDialog: input-Variable anhängen (DATE_AND_TIME)
			//dateInput[i] = 0;
			
			// LoginButton -- Passwort: "passwort123", Username: "admin"
			brsstrcpy( (UDINT)&password[i], (UDINT)"passwort123" );
			brsstrcpy( (UDINT)&username[i], (UDINT)"admin" );
			
			// DateTimeInput
			dateInput[i] = 1505117082;
			
			// NumericInput
			numIn[i] = 42;
			
			// Numeric Output
			numOut[i] = (i+1)*2;
			
			// ProgressBar -- Prozente anzeigen
			prBar[i] = 10+i + 3*(i+3);
			if (prBar[i] > 100)
			{
				prBar[i] = prBar[i] - 100;
			}		
			
			// TextInput -- input-Variable anhängen (string)
			brsstrcpy( (UDINT)&textIn[i], (UDINT)"Input" );
			brsitoa( (i+1), (UDINT)&itoaString);
			brsstrcat( (UDINT)&textIn[i], (UDINT)&itoaString );
			
			// TextOutput -- show OutputText: Output (i+1), default: default
			// TabControl
			// TableItem
			// TextPicker
			brsstrcpy( (UDINT)&Output[i], (UDINT)"Output " );
			brsitoa( (i+1), (UDINT)&itoaString);
			brsstrcat( (UDINT)&Output[i], (UDINT)&itoaString );
				
				
			// BarChart + BarChartItem - Werte anzeigen
			// LineChart - Ausgabe der Werte
			// BarChartThreshold
			// StackedBarChart
			barChrt[i] = 10+i + (3*i);		
			if (barChrt[i] > 400)
			{
				barChrt[i] = barChrt[i] - 400;
			}		
			if (barChrt[i] > 300)
			{
				barChrt[i] = barChrt[i] - 300;
			}		
			if (barChrt[i] > 200)
			{
				barChrt[i] = barChrt[i] - 200;
			}
			if (barChrt[i] > 100)
			{
				barChrt[i] = barChrt[i] - 100;
			}
			
			// BasicSlider
			bscSlider[i] = i + 3*(i+3);
			if (bscSlider[i] > 100)
			{
				bscSlider[i] = bscSlider[i] - 100;
			}
				
			// Dropdown Box -> String für 3 Auswahlmöglichkeiten
			// TextPicker
			brsstrcpy( (UDINT)&DropDown[i], (UDINT)"[{'value':'1','text':'Auswahl A'},{'value':'2','text':'Auswahl B'},{'value':'3','text':'Auswahl C'}]");
		
			// Linear Gauge -> Wert anzeigen auf Grafik
			linGauge[i] = (i+1)*2;
				
			// ListBox - String für 3 Auswahlmöglichkeiten
			brsstrcpy( (UDINT)&ListBoxStr[i], (UDINT)"[{'value':'1','text':'Auswahl A'},{'value':'2','text':'Auswahl B'},{'value':'3','text':'Auswahl C'}]" );
				
			// Radio Button -> all Checkboxes TRUE - default: false
			radioButt[i] = 1;
				
			// Password -> String mit Kombination
			// -> passwort123, siehe LoginButton
				
			// Radial Gauge -> Wert auf Grafik anzeigen
			radGauge[i] = i+2 + (i*10);
			if (radGauge[i] > 900)
			{
				radGauge[i] = radGauge[i] - 900;
			}
			if (radGauge[i] > 800)
			{
				radGauge[i] = radGauge[i] - 800;
			}
			if (radGauge[i] > 700)
			{
				radGauge[i] = radGauge[i] - 700;
			}
			if (radGauge[i] > 600)
			{
				radGauge[i] = radGauge[i] - 600;
			}
			if (radGauge[i] > 500)
			{
				radGauge[i] = radGauge[i] - 500;
			}
			if (radGauge[i] > 400)
			{
				radGauge[i] = radGauge[i] - 400;
			}
			if (radGauge[i] > 300)
			{
				radGauge[i] = radGauge[i] - 300;
			}
			if (radGauge[i] > 200)
			{
				radGauge[i] = radGauge[i] - 200;
			}
			if (radGauge[i] > 100)
			{
				radGauge[i] = radGauge[i] - 100;
			}
		
		
		
		
				
			// ToggleSwitch -> auf true switchen, default: false
			toggSwitch[i] = 1;
				
			// Timeline
			brsstrcpy( (UDINT)&TimeLineStr[i], (UDINT)&TimeLineStr[i] );
				
			// OnlineChart
			if( brsstrcmp( (UDINT)&gTestConfig.CpuName, (UDINT)"CP3_CP1381") == 0 )
				CPUtemp = CPUtemp1;
			else
				CPUtemp = 0;
				
			// ListBox
			if(i < 2)
			{
				brsstrcpy( (UDINT)&dataProvider[i], (UDINT)&dataProvider[i] );
			}
			//		dataProvider="[{'value':'Title1','text':'Style 1'},{'value':'Title2','text':'Style 2'},{'value':'Title3','text':'Style 3'}]"
			
			// Performance Output
			perfOut[i] = (i+1)*2;
				
			//PieChart -> Wert anzeigen lassen
			//RadialSlieder -> ebenfalls
			pieChart[i] = i+2 + (i*10);
			if (pieChart[i] >= 900)
			{
				pieChart[i] = pieChart[i] - 900;
			}
			if (pieChart[i] >= 800)
			{
				pieChart[i] = pieChart[i] - 800;
			}
			if (pieChart[i] >= 700)
			{
				pieChart[i] = pieChart[i] - 700;
			}
			if (pieChart[i] >= 600)
			{
				pieChart[i] = pieChart[i] - 600;
			}
			if (pieChart[i] >= 500)
			{
				pieChart[i] = pieChart[i] - 500;
			}
			if (pieChart[i] >= 400)
			{
				pieChart[i] = pieChart[i] - 400;
			}
			if (pieChart[i] >= 300)
			{
				pieChart[i] = pieChart[i] - 300;
			}
			if (pieChart[i] >= 200)
			{
				pieChart[i] = pieChart[i] - 200;
			}
			if (pieChart[i] >= 100)
			{
				pieChart[i] = pieChart[i] - 100;
			}
		
		
		
			//TableItemImageListe -> Numerisches Array für Anzeige von Images
			/*['Media/SVG/arrow.svg', 'Media/SVG/batman.svg', 'Media/SVG/flower.svg', 'Media/SVG/flower4.svg', 'Media/SVG/linux.svg',
			'Media/SVG/pinguin.svg', 'Media/SVG/trashcan.svg', 'Media/SVG/trashcan1.svg', 'Media/SVG/easter16.svg', 'Media/SVG/easter20.svg',
			'Media/SVG/easter13.svg', 'Media/SVG/selection7.svg', 'Media/SVG/weather48.svg', 'Media/SVG/weather63.svg', 'Media/SVG/candy1.svg',
			'Media/SVG/candy24.svg', 'Media/SVG/candy13.svg', 'Media/SVG/candy21.svg', 'Media/SVG/airport20.svg', 'Media/SVG/airport8.svg',
			'Media/SVG/airport1.svg', 'Media/SVG/medical2.svg', 'Media/SVG/medical6.svg']*/
				
			selectedIndex[0] = 0;
			selectedIndex[1] = 1;
			selectedIndex[2] = 2;
			selectedIndex[3] = 3;
			selectedIndex[4] = 4;
			selectedIndex[5] = 5;
			selectedIndex[6] = 6;
			selectedIndex[7] = 7;
			selectedIndex[8] = 8;
			selectedIndex[9] = 9;
			selectedIndex[10] = 10;
			selectedIndex[11] = 11;
			selectedIndex[12] = 12;
			selectedIndex[13] = 13;
			selectedIndex[14] = 14;
			selectedIndex[15] = 15;
			selectedIndex[16] = 16;
			selectedIndex[17] = 17;
			selectedIndex[18] = 18;
			selectedIndex[19] = 19;
			selectedIndex[20] = 20;
			selectedIndex[21] = 21;
			selectedIndex[22] = 22;
				
			//ProfileGenerator
			XAxis[i] = i+1;
			YAxis[i] = (i*3) + 5;		
			XAxisStep[i] = (i*2) + 10;
			YAxisStep[i] = (i*3) + 20;
				
			// XYJoystick
			x[i] = 0;
			y[i] = 0;
		
		
	}
		
	brsstrcpy( (UDINT)&favWatchBoxConfig[0], (UDINT)"[{'itemId':'FavoriteWatchItemInOut1','position':[0,0],'rowSpan':4,'columnSpan':2},{'itemId':'FavoriteWatchItemOut1','position':[2,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[1], (UDINT)"[{'itemId':'FavoriteWatchItemInOut2','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[2], (UDINT)"[{'itemId':'FavoriteWatchItemInOut3','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[3], (UDINT)"[{'itemId':'FavoriteWatchItemInOut4','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[4], (UDINT)"[{'itemId':'FavoriteWatchItemInOut5','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[5], (UDINT)"[{'itemId':'FavoriteWatchItemInOut6','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[6], (UDINT)"[{'itemId':'FavoriteWatchItemInOut7','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[7], (UDINT)"[{'itemId':'FavoriteWatchItemInOut8','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[8], (UDINT)"[{'itemId':'FavoriteWatchItemInOut9','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[9], (UDINT)"[{'itemId':'FavoriteWatchItemInOut10','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[10], (UDINT)"[{'itemId':'FavoriteWatchItemInOut11','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[11], (UDINT)"[{'itemId':'FavoriteWatchItemInOut12','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[12], (UDINT)"[{'itemId':'FavoriteWatchItemInOut13','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[13], (UDINT)"[{'itemId':'FavoriteWatchItemInOut14','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[14], (UDINT)"[{'itemId':'FavoriteWatchItemInOut15','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[15], (UDINT)"[{'itemId':'FavoriteWatchItemInOut16','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[16], (UDINT)"[{'itemId':'FavoriteWatchItemInOut17','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[17], (UDINT)"[{'itemId':'FavoriteWatchItemInOut18','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[18], (UDINT)"[{'itemId':'FavoriteWatchItemInOut19','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[19], (UDINT)"[{'itemId':'FavoriteWatchItemInOut20','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[20], (UDINT)"[{'itemId':'FavoriteWatchItemInOut21','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[21], (UDINT)"[{'itemId':'FavoriteWatchItemInOut22','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[22], (UDINT)"[{'itemId':'FavoriteWatchItemInOut23','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[23], (UDINT)"[{'itemId':'FavoriteWatchItemInOut24','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[24], (UDINT)"[{'itemId':'FavoriteWatchItemInOut25','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[25], (UDINT)"[{'itemId':'FavoriteWatchItemInOut26','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[26], (UDINT)"[{'itemId':'FavoriteWatchItemInOut27','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[27], (UDINT)"[{'itemId':'FavoriteWatchItemInOut28','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[28], (UDINT)"[{'itemId':'FavoriteWatchItemInOut29','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[29], (UDINT)"[{'itemId':'FavoriteWatchItemInOut30','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
	brsstrcpy( (UDINT)&favWatchBoxConfig[30], (UDINT)"[{'itemId':'FavoriteWatchItemInOut31','position':[0,0],'rowSpan':4,'columnSpan':2}]" );
}
