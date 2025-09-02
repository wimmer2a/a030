/********************************************************************
 * COPYRIGHT -- B&R Industrial Automation GmbH
 ********************************************************************
 * Library: GPI_Logger
 * File: ModuleIDtoProductName.c
 * Author: user
 * Created: May 12, 2014
 ********************************************************************/

#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif

	#include "GPI_Logger.h"

#ifdef __cplusplus
	};
#endif

/* TODO: Add your comment here */
void ModuleIDtoProductName(struct ModuleIDtoProductName* inst)
{
	STRING	TmpValue[20];

	/* ist das enable gesetzt? */
	if(	inst->enable == 0 )
	{
		inst->status = 65534;	
		return;
	}
	
	/* ModuleID suchen */	
	switch(inst->ModuleID)
	{
		case 4881:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC83xxio" );	break;
		case 6685:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8321.L12io" );	break;
		case 7058:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DI4371" );	break;
		case 7059:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DI6371" );	break;
		case 7061:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DI9371" );	break;
		case 7063:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DO4322" );	break;
		case 7066:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DO9322" );	break;
		case 7073:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20AI4632" );	break;
		case 7077:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20AO4632" );	break;
		case 7080:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20AT2402" );	break;
		case 7082:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20AI4622" );	break;
		case 7088:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DC1198" );	break;
		case 7464:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DI9372" );	break;
		case 7614:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20SO4110" );	break;
		case 7735:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8321-1" );	break;
		case 7957:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20SI2100" );	break;
		case 7966:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20BC0083" );	break;
		case 7967:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20IF1082" );	break;
		case 8076:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20PS9400" );	break;
		case 8548:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20CP1486" );	break;
		case 8625:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"8BVI0014HCD0.000" );	break;
		case 8808:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20BC1083" );	break;
		case 8828:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20BC0087" );	break;
		case 8885:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20DO4331" );	break;
		case 9843:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20BC8083" );	break;
		case 9844:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20BC8084" );	break;
		case 9857:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20SM1426" );	break;
		case 42915:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20IF1082-2" );	break;
		case 42917:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8331" );	break;
		case 43006:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20AO4635" );	break;
		case 43278:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8321.L12" );	break;
		case 43886:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"80VD100PD.C022-14" );	break;
		case 44347:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BCJ321" );	break;
		case 44348:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BCJ321.L12" );	break;
		case 45283:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"8I0IF248.300-1" );	break;
		case 45996:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8513.L12" );	break;
		case 46029:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8513.L12io" );	break;
		case 46165:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20IF1086-2" );	break;
		case 46176:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20HB8815" );	break;
		case 46296:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"5PP5IF.FPLM-00" );	break;
		case 47348:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20CM2821" );	break;
		case 48939:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20CP3586" );	break;
		case 49819:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"8I74XXXXXXX.01P-1" );	break;
		case 50094:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20CP1585" );	break;
		case 50099:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20IF2181-2" );	break;
		case 50610:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20SLX410" );	break;
		case 53788:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8591.L12" );	break;
		case 53821:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC8591.L12io" );	break;
		case 54647:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cBC0087" );	break;
		case 54649:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cPS9400" );	break;
		case 57104:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cBC8084" );	break;
		case 57878:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cBC0083" );	break;
		case 57879:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cBC1083" );	break;
		case 57880:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cBC8083" );	break;
		case 57905:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20cHB8815" );	break;
		case 58076:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC81RT.L12" );	break;
		case 58079:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X67BC81RT.L12io" );	break;
		case 58204:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20CP1381" );	break;
		case 60063:	brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"X20BC0087-10" );	break;
		
		default:
			brsstrcpy( (UDINT)&inst->ProductName, (UDINT)"ID_" );
			brsitoa(inst->ModuleID, (UDINT)&TmpValue);
			brsstrcat( (UDINT)&inst->ProductName, (UDINT)&TmpValue );
			inst->status = ERR_LOG_PRODUCT_NOT_FOUND;
			break;
	}



}
