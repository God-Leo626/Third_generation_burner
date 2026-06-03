
#include "delay.h"
#include "stm32f4xx.h"
#include "system_stm32f4xx.h"

static uint32_t  fac_us ;							//us延时倍乘数			   	

void systick_delay_us(uint32_t nus)
{	
    fac_us = SystemCoreClock/1000000;	
	uint32_t ticks;
	uint32_t told,tnow,tcnt=0;
	uint32_t reload=SysTick->LOAD;				//LOAD的值	    	 
	ticks=nus*fac_us; 						//需要的节拍数 
	told=SysTick->VAL;        				//刚进入时的计数器值
	while(1)
	{
		tnow=SysTick->VAL;	
		if(tnow!=told)
		{	    
			if(tnow<told)tcnt+=told-tnow;	//这里注意一下SYSTICK是一个递减的计数器就可以了.
			else tcnt+=reload-tnow+told;	    
			told=tnow;
			if(tcnt>=ticks)break;			//时间超过/等于要延迟的时间,则退出.
		}  
	};										    
}


void systick_delay_ms_no_dispatch(uint32_t nms)
{
	uint32_t i;
	for(i=0;i<nms;i++) 
	{
		systick_delay_us(1000);
	}
	
}
