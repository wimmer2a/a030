
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _CYCLIC ProgramCyclic(void)
{
	
	brsstrcpy( (UDINT)&Parameters.Sequence, (UDINT)"Sequence.xml" );
	
	MpSequenceCore_0.Enable = 1;
	MpSequenceCore_0.MpLink = &gSequenceCore;
	MpSequenceCore_0.Parameters = &Parameters;
	MpSequenceCore(&MpSequenceCore_0);
	
	

	
	
}
