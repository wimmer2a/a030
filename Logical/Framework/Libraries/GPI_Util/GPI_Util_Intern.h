
#include <bur/plctypes.h>


typedef struct
{
	USINT	Seperator[10];

}InternSeperatorList_typ;

typedef struct
{
	BOOL 	bIsChar;
	BOOL 	bIsNumber;
	USINT 	VersionPart[10];
}InternVersionPartDetail_typ;

typedef struct
{
	USINT	CntElements;						// wieviele Teile sind gefunden worden
	InternVersionPartDetail_typ Element[10];

}InternVersionPart_typ;



UINT PartVersionString( UDINT pSourceString, InternSeperatorList_typ *pSeperatorList, InternVersionPart_typ *pVersionParts);
