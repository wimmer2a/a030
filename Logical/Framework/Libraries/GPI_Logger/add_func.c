/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: add_func.c
 * Author: user
 * Created: October 31, 2007
 *******************************************************************/

#include <bur/plctypes.h>
#include <asiodiag.h>
#include <brsystem.h>
#include "GPI_Logger.h"
#include "log_intern.h"

/********************************************/
/* CPU-Typ finden 							*/
/********************************************/
UINT GetCpuType( UDINT pCpuString )
{
#ifdef _SG4

	DiagCreateInfo_typ      DiagCreateInfo_1;
	DiagDisposeInfo_typ     DiagDisposeInfo_1;
	DiagGetStrInfo_typ      DiagGetStrInfo_1;
	STRING					BufferString[80];
	UINT					i;
	BOOL					Found = 0;
	UINT					Status = 0;
	
	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( pCpuString == 0 ) 
	{
		return ERR_LOG_NULL_PTR;	
	}	

	/* Struktur löschen, da C-intern */
	brsmemset( (UDINT)&DiagCreateInfo_1, 0, sizeof(DiagCreateInfo_1) );
	brsmemset( (UDINT)&DiagDisposeInfo_1, 0, sizeof(DiagDisposeInfo_1) );		
	brsmemset( (UDINT)&DiagGetStrInfo_1, 0, sizeof(DiagGetStrInfo_1) );		

	{
		DiagCreateInfo_1.enable = 1;
		DiagCreateInfo_1.infoKind = asdiagPLUGGED;
		DiagCreateInfo( &DiagCreateInfo_1);
		/* so lange aufrufen, bis fertig */	
		}while( DiagCreateInfo_1.status == 65535 );
	
	/* alles gut gegangen */
	if( DiagCreateInfo_1.status == 0)
	{		
		for( i = 0; i < DiagCreateInfo_1.nrEntries; i++ )
		{
			{
				/* nach "$root" suchen (CPU) */
				DiagGetStrInfo_1.enable = 1;
				DiagGetStrInfo_1.ident = DiagCreateInfo_1.ident;
				DiagGetStrInfo_1.index = i;
				DiagGetStrInfo_1.infoCode = asdiagPATH;
				DiagGetStrInfo_1.bufferLen = sizeof(BufferString);
				DiagGetStrInfo_1.pBuffer = (UDINT)&BufferString;
				DiagGetStrInfo(&DiagGetStrInfo_1); 
				}while( DiagGetStrInfo_1.status == 65535 );		
			
			if( DiagGetStrInfo_1.status == 0 )
			{
				if( brsstrcmp( (UDINT)&BufferString, (UDINT)"$root") == 0 )
				{
					Found = 1;
					break;
				}
			}
			else
			{
				Status = DiagGetStrInfo_1.status;
			}			
		}
		/* wurde eine CPU gefunden */
		if( Found == 1 )
		{
			{
				/* Bestellbezeichnung der gefundenen CPU holen */
				DiagGetStrInfo_1.enable = 1;
				DiagGetStrInfo_1.ident = DiagCreateInfo_1.ident;
				DiagGetStrInfo_1.index = i;
				DiagGetStrInfo_1.infoCode = asdiagPLUGGED_MODULE;
				DiagGetStrInfo_1.bufferLen = sizeof(BufferString);
				DiagGetStrInfo_1.pBuffer = (UDINT)&BufferString;
				DiagGetStrInfo(&DiagGetStrInfo_1); 
				}while( DiagGetStrInfo_1.status == 65535 );		
			
			if( DiagGetStrInfo_1.status == 0 )
			{				
				/* String zurueckgeben */
				brsstrcpy( (UDINT)pCpuString, (UDINT)&BufferString);	
			}
			else
			{
				Status = DiagGetStrInfo_1.status;
			}
		}
		else
		{
			Status = ERR_LOG_CPU_NOT_FOUND;	
		}
		
		/* Speicher wiede freigeben */
		{
			DiagDisposeInfo_1.enable = 1;
			DiagDisposeInfo_1.ident = DiagCreateInfo_1.ident;
			DiagDisposeInfo(&DiagDisposeInfo_1); 
			}while( DiagDisposeInfo_1.status == 65535 );				
	
	}
	else
	{
		Status = DiagCreateInfo_1.status;
	}	
	
	return Status;

#else

	UINT				Status = ERR_LOG_NO_ERROR;
	
#ifdef _SG3
	brsstrcpy( (UDINT)pCpuString, (UDINT)"SG3");
#else
	brsstrcpy( (UDINT)pCpuString, (UDINT)"SGC");
#endif
	
	return Status;
#endif	
	
}


/********************************************/
/* Versionsstring ermitteln 				*/
/********************************************/
UINT GetRuntimeVersion( UDINT pVersionString )
{	
	
	//	TARGETInfo_typ 	TARGETInfo_01;
	//	
	//	/* Struktur löschen, da C-intern */
	//	brsmemset( (UDINT)&TARGETInfo_01, 0, sizeof(TARGETInfo_01) );
	//
	//	{
	//		TARGETInfo_01.enable = 1;    
	//		TARGETInfo_01.pOSVersion = (UDINT)pVersionString;        
	//		TARGETInfo(&TARGETInfo_01);
	//		/* aufrufen, solange busy */	
	//		}while( TARGETInfo_01.status == 65535 );
	//	
	//	return TARGETInfo_01.status;
	
	
	/* Eingabeparameter Überprüfung (Nullpointer)*/
	if( pVersionString == 0 ) 
	{
		return ERR_LOG_NULL_PTR;	
	}
	
	USINT 	VersionString[20];
	
	STRING	TmpString[10];
	
	/* Struktur löschen, da C-intern */
	brsmemset( (UDINT)&VersionString, 0, sizeof(VersionString) );
	
	
	brsitoa( OSVersionMajor(), (UDINT)&TmpString );
	brsstrcpy( (UDINT)&VersionString, (UDINT)&TmpString);
	brsstrcat( (UDINT)&VersionString, (UDINT)".");
	
	brsitoa( OSVersionMinor(), (UDINT)&TmpString );
	brsstrcat( (UDINT)&VersionString, (UDINT)&TmpString);
	brsstrcat( (UDINT)&VersionString, (UDINT)".");
	
	brsitoa( OSVersionPatch(), (UDINT)&TmpString );
	brsstrcat( (UDINT)&VersionString, (UDINT)&TmpString);
	brsstrcat( (UDINT)&VersionString, (UDINT)".");
	
	brsitoa( OSVersionBuild(), (UDINT)&TmpString );
	brsstrcat( (UDINT)&VersionString, (UDINT)&TmpString);
		
	
	brsstrcpy( (UDINT)pVersionString, (UDINT)&VersionString);
	
	return 0;	

}
