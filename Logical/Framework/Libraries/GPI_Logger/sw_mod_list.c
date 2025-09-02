/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: mod_list.c
 * Author: user
 * Created: October 31, 2007
 *******************************************************************/

#include <bur/plctypes.h>
#include "GPI_Logger.h"
#include "log_intern.h"
#include <sys_lib.h>

/* Schrittkette */
enum{
	STEP_FILE_CREATE = 0,
	STEP_FILE_DELETE,
	STEP_CREATE_FILEHEADER,
	STEP_CREATE_ENTRY,
	STEP_WRITE_ENTRY,
	STEP_WRITE_ENTRY_LAST,
	STEP_FILE_CLOSE,
};

/* Speicherort */
enum{
	SYSROM = 0,
	SYSRAM,
	USERROM,
	USERRAM,
	MEMCARD,
	FIXRAM,
	DRAM = 65,
};
/************************************************************/
/* Funktion erzeugt eine Software-Modul Liste im xml-Format */
/************************************************************/
UINT ExportSwModuleList( UDINT pFileName, UDINT pDevice, UDINT pStyleSheetName, UDINT Option)
{
#ifdef _SG4

			UINT			Status;	
	static	FileCreate_typ	ModuleFileCreate;
	static	FileDelete_typ	ModuleFileDelete;
	static	FileWrite_typ	ModuleFileWrite;
	static	FileClose_typ	ModuleFileClose;
	static	USINT			Step = STEP_FILE_CREATE;
	static 	UINT			Index = 0xFFFF;
	static	UDINT			FileOffset = 0;
			MO_List_typ		ModuleList;
			MoVerStruc_typ 	ModuleVersion;
	static	STRING			ModuleText[300];
			STRING			TmpString[10];
			USINT			Mark[2];

	/* Eingabeparameter Ueberpruefung (Nullpointer)*/
	if( (pFileName == 0) || (pDevice == 0) )
	{
		return ERR_LOG_NULL_PTR;	
	}

	/* Schrittkette */
	switch( Step )
	{		
		/************************************/
		/* Schritt: ein neues File erzeugen */
		/************************************/
		case STEP_FILE_CREATE:
			/* ein File erzeugen */
			ModuleFileCreate.enable = 1;
			ModuleFileCreate.pFile = (UDINT)pFileName;
			ModuleFileCreate.pDevice = pDevice;
			FileCreate( &ModuleFileCreate);
			
			/* Kein Fehler */
			if( ModuleFileCreate.status == 0 )
			{
				/* Status setzen */
				Status = 65535;
				/* File Header erzeugen*/
				Step = STEP_CREATE_FILEHEADER;
			}
			/* File existiert bereits */
			else if( ModuleFileCreate.status == fiERR_EXIST )
			{
				/* Status setzen */
				Status = 65535;
				/* File l�schen */
				Step = STEP_FILE_DELETE;	
			}
			/* FUB noch nicht fertig */
			else if( ModuleFileCreate.status != 65535 )
			{
				/* Fehler einfach zurueckgeben*/
				Status = ModuleFileCreate.status;	
			}
			/* sonstige Fehler -> Abbruch */
			else
			{
				Status = ModuleFileCreate.status;				
			}			
			break;

		/*************************/
		/* Schritt: File loeschen */
		/*************************/
		case STEP_FILE_DELETE:
			/* File l�schen */
			ModuleFileDelete.enable = 1;
			ModuleFileDelete.pName = (UDINT)pFileName;
			ModuleFileDelete.pDevice = pDevice;
			FileDelete( &ModuleFileDelete);
			
			/* kein Fehler */
			if( ModuleFileDelete.status == 0 )
			{
				/* Status setzen, damit die Funktion weiter aufgerufen wird */
				Status = 65535;
				/* File erzeugen */
				Step = STEP_FILE_CREATE;
			}
			/* Fehler -> Abbruch */
			else if( ModuleFileDelete.status != 65535 )
			{
				/* Fehler zurueckgeben */
				Status = ModuleFileDelete.status;
				/* Schritt wieder auf Startschritt stellen */				
				Step = STEP_FILE_CREATE;
			}
			/* FUB noch nicht fertig */
			else
			{
				Status = ModuleFileDelete.status;					
			}
			break;
		
		/********************************/
		/* Schritt: Fileheader erzeugen */
		/********************************/		
		case STEP_CREATE_FILEHEADER:
			Mark[0] = 34;	/* Asciizeichen ["] */
			Mark[1] = 0;	/* Nullterminierung */	
			/* Fileheader zusammenbauen */
			brsstrcpy( (UDINT)&ModuleText, (UDINT)"<?xml version=");
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
			brsstrcat( (UDINT)&ModuleText, (UDINT)"1.0" );
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );				
			brsstrcat( (UDINT)&ModuleText, (UDINT)" encoding=" );
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );	
			brsstrcat( (UDINT)&ModuleText, (UDINT)"ISO-8859-1" );
			brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
			/* xsl-File */
			if( pStyleSheetName != 0)
			{
				brsstrcat( (UDINT)&ModuleText, (UDINT)"?>\n<?xml-stylesheet type=" );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );	
				brsstrcat( (UDINT)&ModuleText, (UDINT)"text/xsl" );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );	
				brsstrcat( (UDINT)&ModuleText, (UDINT)" href=" );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
				brsstrcat( (UDINT)&ModuleText, (UDINT)pStyleSheetName );
				brsstrcat( (UDINT)&ModuleText, (UDINT)&Mark );
			}		
			brsstrcat( (UDINT)&ModuleText, (UDINT)"?>\n<ModuleList>\n" );
			/* Status setzen, damit die Funktion weiter aufgerufen wird */
			Status = 65535;
			/* erzeugter Header ins File schreiben */
			Step = 	STEP_WRITE_ENTRY;	
			break;

		/***********************************/
		/* Schritt: Modul-Eintrag erzeugen */
		/***********************************/					
		case STEP_CREATE_ENTRY:
			/* naechstes Modul holen */
			Status = MO_list( Index, &Index, &ModuleList); 
			/* kein Fehler */
			if( Status == 0 )
			{
				/* Version des gefundenen Modul's holen */
				Status = MO_ver( (char*)&ModuleList.name, 0, &ModuleVersion);
				/* kein Fehler */
				if( Status == 0 )
				{
					/* String loeschen */
					brsmemset( (UDINT)&ModuleText, 0 , sizeof(ModuleText) );
					/* Modul-Name */
					brsstrcpy( (UDINT)&ModuleText, (UDINT)"    <Module>\n        <Name>");	
					brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleList.name);
					/* Modul-Version */
					brsstrcat( (UDINT)&ModuleText, (UDINT)"</Name>\n        <Version>");
					brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleVersion.version);
					/* Speicherort */
					brsstrcat( (UDINT)&ModuleText, (UDINT)"</Version>\n        <MemType>");	
					switch( ModuleList.memtype )
					{
						case SYSROM:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"SYSROM");
							break;
							
						case SYSRAM:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"SYSRAM");
							break;
							
						case USERROM:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"USERROM");
							break;
							
						case USERRAM:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"USERRAM");
							break;
							
						case MEMCARD:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"MEMCARD");
							break;
						
						case FIXRAM:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"FIXRAM");
							break;	
												
						case DRAM:
							brsstrcat( (UDINT)&ModuleText, (UDINT)"DRAM");
							break;								
					}
					/* Modul-Typ */
					brsstrcat( (UDINT)&ModuleText, (UDINT)"</MemType>\n        <Group>");
					brsitoa( ModuleList.grp, (UDINT)&TmpString);
					brsstrcat( (UDINT)&ModuleText, (UDINT)&TmpString);
					brsstrcat( (UDINT)&ModuleText, (UDINT)"</Group>\n    </Module>\n");									
					/* kein break, damit gleich mit Schreiben begonnen wird */
					Step = STEP_WRITE_ENTRY;
				}
				/* es kann keine Version ermittelt werden, da es sich um ein internes Modul handelt */
				else if( Status == 3019 )
				{
					/* naechstes Modul */
					Index++;
					/* Status setzen, damit die Funktion weiter aufgerufen wird */
					Status = 65535;
					/* Modul-Name */
					brsstrcpy( (UDINT)&ModuleText, (UDINT)"    <Module>\n    <Name>");	
					brsstrcat( (UDINT)&ModuleText, (UDINT)&ModuleList.name);
					/* keiner Version und kein SpeicherType, nur mehr die Gruppe */
					brsstrcat( (UDINT)&ModuleText, (UDINT)"</Name>\n        <Version></Version>\n        <MemType></MemType>\n        <Group>");	
					brsitoa( ModuleList.grp, (UDINT)&TmpString);
					brsstrcat( (UDINT)&ModuleText, (UDINT)&TmpString);
					brsstrcat( (UDINT)&ModuleText, (UDINT)"</Group>\n    </Module>\n");																			
					/* kein break, damit gleich mit Schreiben begonnen wird */
					Step = STEP_WRITE_ENTRY;					
				}
				/* sonstige Fehler-> Abbruch */
				else
				{
					/* Schrittkette zuruecksetzen */
					Index = 0xFFFF;
					FileOffset = 0;
					Step = STEP_FILE_CREATE;
					break;
				}					
			}
			/* Modul-Liste ist zuende */
			else if( Status == 3332 )
			{
				/* Status setzen, damit die Funktion weiter aufgerufen wird */
				Status = 65535;
				/* File-Ende schreiben */
				brsstrcpy( (UDINT)&ModuleText, (UDINT)"</ModuleList>");
				Step = STEP_WRITE_ENTRY_LAST;
			}
			/* sonstige Fehler->Abbruch */
			else
			{
				/* Schrittkette zur�cksetzen */
				Index = 0xFFFF;
				FileOffset = 0;
				Step = STEP_FILE_CREATE;
				break;
			}
			
		/****************************************/
		/* Schritt: Eintr�ge ins File schreiben */
		/****************************************/				
		case STEP_WRITE_ENTRY:
		case STEP_WRITE_ENTRY_LAST:
			/* Eintrag ins File schreiben */
			ModuleFileWrite.enable = 1;
			ModuleFileWrite.ident = ModuleFileCreate.ident;
			ModuleFileWrite.offset = FileOffset;
			ModuleFileWrite.pSrc = (UDINT)&ModuleText;
			ModuleFileWrite.len = brsstrlen( (UDINT)&ModuleText);
			FileWrite(&ModuleFileWrite);
			/* kein Fehler  */
			if( ModuleFileWrite.status == 0 )
			{	
				/* letzter Eintrag ins File */							
				if( Step == STEP_WRITE_ENTRY_LAST )
				{
					/* Status setzen, damit die Funktion weiter aufgerufen wird */
					Status = 65535;
					/* File schlie�en */
					Step = STEP_FILE_CLOSE;
				}
				else
				{
					/* Status setzen, damit die Funktion weiter aufgerufen wird */
					Status = 65535;
					/* Fileoffset um gerade geschriebenen Eintrag erhoehen */
					FileOffset += ModuleFileWrite.len;
					/* naechsten Eintrag erhoehen */
					Step = STEP_CREATE_ENTRY;
				}
			}
			/* sonstige Fehler -> Abbruch */
			else if( ModuleFileWrite.status != 65535 )
			{
				/* Schrittkette zuruecksetzen */
				Index = 0xFFFF;
				FileOffset = 0;
				Step = STEP_FILE_CREATE;
				Status = ModuleFileWrite.status;
			}
			/* FUB noch nicht fertig */
			else
			{
				Status = ModuleFileWrite.status;	
			}
			break;

		/****************************/
		/* Schritt: File schliessen */
		/****************************/			
		case STEP_FILE_CLOSE:
			/* File schliesssen */
			ModuleFileClose.enable = 1;
			ModuleFileClose.ident = ModuleFileCreate.ident;
			FileClose( &ModuleFileClose );
			/* Status zurueckgeben*/
			Status = ModuleFileClose.status;
			
			/* sobald der FUB fertig ist, Schrittkette zuruecksetzen */
			if( ModuleFileClose.status != 65535 )
			{
				/* Schrittkette zuruecksetzen */
				Index = 0xFFFF;
				FileOffset = 0;
				Step = STEP_CREATE_ENTRY;
				Status = ModuleFileClose.status;
			}
			break;
	}	
	return Status;
#else
	UINT				Status = ERR_LOG_NO_ERROR;
	return Status;
#endif		
}
/*

VORLAGE XSL-File f�r diese SoftwaremoduleListe 
*/
/*

<?xml version="1.0" encoding="ISO-8859-1"?>
<!-- Edited with XML Spy v2007 (http://www.altova.com) -->
<xsl:stylesheet version="1.0" xmlns:xsl="http://www.w3.org/1999/XSL/Transform">
<xsl:template match="/">
  <html>
  <body>
    <h2>MODULES</h2>
    <table border="1">
      <tr bgcolor="#9acd32">
        <th>Name</th>
        <th>Version</th>
        <th>Mem</th>
				<th>Group</th>        
      </tr>
      <xsl:for-each select="ModuleList/Module">
      <xsl:sort select="Name" />
      <tr>
        <td><xsl:value-of select="Name"/></td>
        <td><xsl:value-of select="Version"/></td>
        <td><xsl:value-of select="MemType"/></td>
        <td><xsl:value-of select="Group"/></td>        
      </tr>
      </xsl:for-each>
    </table>
  </body>
  </html>
</xsl:template>
</xsl:stylesheet>
*/
