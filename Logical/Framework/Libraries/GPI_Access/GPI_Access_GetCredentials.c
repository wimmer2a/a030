#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif


#ifdef __cplusplus
	};
#endif

enum{
	STEP_WAIT = 0,
	STEP_WAIT_FOR_RESPONSE,
	STEP_SEARCH_SINGLE_DATA,
	STEP_CHECK_RECV_DATA,
	
	
	
	STEP_ERROR = 250,
};

#include "GPI_Access.h"


void GPI_Access_GetCredentials(struct GPI_Access_GetCredentials* inst)
{

	UINT	InternStatus = 65535,
			i;

	USINT	*pUsint = 0,
			LastParStartIdx,
			LastParValueStartIdx;

	UDINT 	AdrParameterList;

	STRING	ParName[120],
			ParValue[120],
			DecodeParValue[120];

	InternalGPI_Access_typ 	*pIntern;

	// interne Daten reseten
	if( inst->bEnable == 0 )
	{
		inst->httpStatus = 0;	
	
		// Funktionsblock disabled
		InternStatus = 65534;
	}
	else
	{
		if( brsstrlen( (UDINT)&inst->Requester) == 0)
		{
			InternStatus = errGPI_ACCESS_NO_REQUESTER;
		}
		else if( inst->ident != 0)
		{
			// Pointer auf den Internen Speicher legen
			pIntern = (InternalGPI_Access_typ*)inst->ident;

			pIntern->httpClient_0.enable = 1;
//			pIntern->httpClient_0.send = ;
//			pIntern->httpClient_0.abort = ;
			pIntern->httpClient_0.option = httpOPTION_HTTP_11;
			pIntern->httpClient_0.pHost = (UDINT)inst->pHost;
//			pIntern->httpClient_0.hostPort = ;					// Defaultport 80 verwenden
			pIntern->httpClient_0.method = httpMETHOD_GET;
			pIntern->httpClient_0.pUri = (UDINT)&pIntern->RequestedUri;
			pIntern->httpClient_0.pRequestHeader = (UDINT)&pIntern->RequestHeader;
			pIntern->httpClient_0.pRequestData = (UDINT)&pIntern->RequestData;
			pIntern->httpClient_0.requestDataLen = brsstrlen( (UDINT)&pIntern->RequestData );
			pIntern->httpClient_0.pResponseHeader = (UDINT)&pIntern->ResponseHeader;
			pIntern->httpClient_0.pResponseData = (UDINT)&pIntern->ResponseData;
			pIntern->httpClient_0.responseDataSize = sizeof(pIntern->ResponseData);
			pIntern->httpClient_0.pStatistics = (UDINT)&pIntern->Statistics;
			pIntern->httpClient_0.pStruct = 0;
			httpClient(&pIntern->httpClient_0);			

			if( (pIntern->httpClient_0.status != httpERR_SYSTEM) && // Warnung, falls mit "abort" geantwortet wurde
				(pIntern->httpClient_0.status != 65535) && 			// Busy
				(pIntern->httpClient_0.status != 0) )				// kein Fehler
			{
				// unerwarteter Fehler liegt an
		
				// TODO
			}
			
			/************************************************************/
			/* Schrittkette												*/
			/************************************************************/				
			switch( pIntern->Step.No )
			{
				/************************************************************/
				/* auf neue Anfrage warten									*/
				/************************************************************/
				case STEP_WAIT:			
					/* Schritt-Text */
					brsstrcpy( (UDINT)&pIntern->Step.Text, (UDINT)"STEP_WAIT"); 	
					
					// es wurde noch keine Anfrage geschickt
					if( pIntern->httpClient_0.send == 0 )
					{
						brsmemset((UDINT)&pIntern->RequestData, 0, sizeof(pIntern->RequestData) );
						// Requestdaten zusammenbauen
						// benötigter Service
						brsstrcpy((UDINT)&pIntern->RequestedUri, (UDINT)"UsrPwAccess");
						// Daten
						brsstrcpy((UDINT)&pIntern->RequestData, (UDINT)"User=");
						// Requester 
						brsstrcat((UDINT)&pIntern->RequestData, (UDINT)&inst->Requester);
						brsstrcat((UDINT)&pIntern->RequestData, (UDINT)"&Cmd=");
						//gewähltes UserType
						brsstrcat((UDINT)&pIntern->RequestData, (UDINT)inst->UserType);
						
						inst->httpStatus = 0;
						
						// Flag setzen
						pIntern->httpClient_0.send = 1;
						// nächster Schritt
						pIntern->Step.No = STEP_WAIT_FOR_RESPONSE;
					}
					break;
			

				/************************************************************/
				/* auf Response warten				 						*/
				/************************************************************/
				case STEP_WAIT_FOR_RESPONSE:			
					/* Schritt-Text */
					brsstrcpy( (UDINT)&pIntern->Step.Text, (UDINT)"STEP_WAIT_FOR_RESPONSE"); 	
					
					// Daten erhalten 
					if( pIntern->httpClient_0.phase == httpPHASE_RECEIVED )				
					{
						// Sendeflag zurücknehmen
						pIntern->httpClient_0.send = 0;
						
						// HTTP Status nach außen übergeben
						inst->httpStatus = pIntern->httpClient_0.httpStatus;
						// 
						if( pIntern->httpClient_0.httpStatus == 200 )
						{					
							brsstrcpy( (UDINT)&pIntern->ParameterList, (UDINT)&pIntern->ResponseData);
							// nächster Schritt
							pIntern->Step.No = STEP_SEARCH_SINGLE_DATA;
						}
						else
						{
							InternStatus = errGPI_ACCESS_HTTP_ERROR;
							// nächster Schritt
							pIntern->Step.No = STEP_WAIT;
						}
					}					
//					else if( pIntern->httpClient_0.phase == httpPHASE_NOT_CONNECTED )
//					{
//						// Fehler -> keine Parameter vorhanden
						// Sendeflag zurücknehmen
//						pIntern->httpClient_0.send = 0;
//
//						// nächster Schritt
//						pIntern->Step.No = STEP_ERROR;
//					}	
					break;
					
				/************************************************************/
				/* Einzelne Parameter parsen								*/
				/************************************************************/
				case STEP_SEARCH_SINGLE_DATA:			
					/* Schritt-Text */
					brsstrcpy( (UDINT)&pIntern->Step.Text, (UDINT)"STEP_SEARCH_SINGLE_DATA"); 	
								
					// Werte zurücksetzen 
					LastParStartIdx = 0;
					LastParValueStartIdx = 0;
					AdrParameterList = (UDINT)&pIntern->ParameterList;
					brsmemset( (UDINT)&ParName, 0, sizeof(ParName) );
					brsmemset( (UDINT)&ParValue, 0, sizeof(ParValue) );
					brsmemset( (UDINT)&pIntern->ReceivedData, 0, sizeof(pIntern->ReceivedData) );
		
//					brsstrcpy( (UDINT)&pIntern->Description, (UDINT)"new http command -> " );
//					brsstrcat( (UDINT)&pIntern->Description, (UDINT)&pIntern->ParameterList );
					// Loggereintrag
//					GPI_ArLogWriteEntryEx( gFrameworkLoggerExternCtrlIdent, arEVENTLOG_SEVERITY_INFO, 0, (UDINT)"ExternalControl", (UDINT)&Description, 0);
					
					// nächster Schritt vorsetzen (bei Fehler wird der Schritt umgesetzt)
					pIntern->Step.No = STEP_CHECK_RECV_DATA;			
					
					// ganzen String durchsuchen
					for( i=0; i<brsstrlen( (UDINT)&pIntern->ParameterList)+1; i++)
					{
						pUsint = (USINT*)&pIntern->ParameterList;
						pUsint = pUsint+i;
						
						// Trennzeichen zwischen den Parametern
						if( (*pUsint == '&') || (*pUsint == 0) )
						{
							LastParStartIdx = i+1;
							
							// Parametervalue umkopieren
							brsmemcpy( 	(UDINT)&ParValue, 
										(UDINT)(AdrParameterList + LastParValueStartIdx),
										i - LastParValueStartIdx);
							
							pIntern->httpDecodeUrl_0.enable = 1;
							pIntern->httpDecodeUrl_0.pSrc = (UDINT)&ParValue;
							pIntern->httpDecodeUrl_0.pDest = (UDINT)&DecodeParValue;
							pIntern->httpDecodeUrl_0.destSize = sizeof(DecodeParValue);
							httpDecodeUrl(&pIntern->httpDecodeUrl_0);				
										
							// Welcher Parameter ist übertragen worden?( case-sesitive)
							if( brsstrcmp( (UDINT)&ParName, (UDINT)"User") == 0 )
							{
								brsstrcpy( (UDINT)&pIntern->ReceivedData.User, (UDINT)&DecodeParValue);
							}
							else if( brsstrcmp( (UDINT)&ParName, (UDINT)"Version") == 0 )
							{
								brsstrcpy( (UDINT)&pIntern->ReceivedData.Version, (UDINT)&DecodeParValue);
							}
							else if( brsstrcmp( (UDINT)&ParName, (UDINT)"Pw") == 0 )
							{
								brsstrcpy( (UDINT)&pIntern->ReceivedData.Password, (UDINT)&DecodeParValue);
							}
							else if( brsstrcmp( (UDINT)&ParName, (UDINT)"Par1") == 0 )
							{
								brsstrcpy( (UDINT)&pIntern->ReceivedData.Par1, (UDINT)&DecodeParValue);
							}							
							else if( brsstrcmp( (UDINT)&ParName, (UDINT)"Par2") == 0 )
							{
								brsstrcpy( (UDINT)&pIntern->ReceivedData.Par2, (UDINT)&DecodeParValue);
							}							
							else
							{
								// Unbekanter Parameter
								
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
				case STEP_CHECK_RECV_DATA:			
					/* Schritt-Text */
					brsstrcpy( (UDINT)&pIntern->Step.Text, (UDINT)"STEP_CHECK_RECV_DATA"); 	
					
					if( brsstrlen( (UDINT)&pIntern->ReceivedData.User ) != 0 )
					{
						brsstrcpy( (UDINT)&inst->User, (UDINT)&pIntern->ReceivedData.User);
						brsstrcpy( (UDINT)&inst->Password, (UDINT)&pIntern->ReceivedData.Password);	
						brsstrcpy( (UDINT)&inst->Version, (UDINT)&pIntern->ReceivedData.Version);	
						brsstrcpy( (UDINT)&inst->Par1, (UDINT)&pIntern->ReceivedData.Par1);	
						brsstrcpy( (UDINT)&inst->Par2, (UDINT)&pIntern->ReceivedData.Par2);	
						
						InternStatus = 0;
					}
					else
					{
						InternStatus = errGPI_ACCESS_INVALID_RESPONSE;
					
					}
					
					pIntern->Step.No = STEP_WAIT;			
					break;
								
			}
		}
		else
		{
			InternStatus = errGPI_ACCESS_IDENT;
		}
	}

	// Status zurückgeben
	inst->status = InternStatus;





}