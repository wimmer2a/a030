
FUNCTION GPI_CmpVersion : UINT (*2 Versionsstrings vergleichen*)
	VAR_INPUT
		pVersionString1 : UDINT;
		pVersionString2 : UDINT;
		Format : USINT;
	END_VAR
END_FUNCTION

FUNCTION GPI_VersionRange : UINT
	VAR_INPUT
		pVersionString : UDINT;
		pMinVersionString : UDINT;
		pMaxVersionString : UDINT;
		Format : USINT;
	END_VAR
END_FUNCTION

FUNCTION GPI_CmpActAR : UINT
	VAR_INPUT
		pVersionString : UDINT;
	END_VAR
END_FUNCTION
