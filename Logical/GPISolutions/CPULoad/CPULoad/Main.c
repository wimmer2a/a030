
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	// Insert code here 
	RTInfo_0.enable = 1;
}

void _CYCLIC ProgramCyclic(void)
{
	RTInfo(&RTInfo_0);
	
	if(gCPULoad.start == 1)
	{	
		if(set_load_old != gCPULoad.set_load)
		{
			set_load_old = gCPULoad.set_load;
			
			gCPULoad.run = 0;
		}
		
		
		start_msec = TIM_musec();
		start_tick = TIM_ticks();

		for (i=0; i < set_load; i++)
		{
			dummyvar1 = dummyvar1 * dummyvar1 + dummyvar1 + 1;
		}
		
		end_msec = TIM_musec();
		end_tick = TIM_ticks();
		
		
		if(start_tick > end_tick)
		{
			end_tick = end_tick + 100;
		}
		
		if(start_msec > end_msec)
		{
			end_msec = end_msec + (10000 * (end_tick - start_tick));
		}
		task_duration_real = end_msec - start_msec;
		
		
		if(task_duration_real < (((RTInfo_0.cycle_time / 100) * gCPULoad.set_load) - ((RTInfo_0.cycle_time / 100) * 2)))
		{
			set_load = set_load + (((RTInfo_0.cycle_time / 100) * gCPULoad.set_load) - task_duration_real);
			
			if((set_load > 10000000) || (set_load <= 0))
			{
				set_load = 0;
			}
		}
		else if(task_duration_real > (((RTInfo_0.cycle_time / 100) * gCPULoad.set_load) + ((RTInfo_0.cycle_time / 100) * 2)))
		{
			set_load = set_load - (task_duration_real - ((RTInfo_0.cycle_time / 100) * gCPULoad.set_load));
			
			if((set_load > 10000000) || (set_load <= 0))
			{
				set_load = 0;
			}
		}
		else if((task_duration_real >= (((RTInfo_0.cycle_time / 100) * gCPULoad.set_load) - ((RTInfo_0.cycle_time / 100) * 2))) && 
			(task_duration_real <= (((RTInfo_0.cycle_time / 100) * gCPULoad.set_load) + ((RTInfo_0.cycle_time / 100) * 2))))
		{
			gCPULoad.run = 1;
		}
	}
	else
	{
		set_load = 0;
		gCPULoad.run = 0;
	}
}

void _EXIT ProgramExit(void)
{
	// Insert code here 

}

