/*
 * @Author: HP 
 * @Date: 2024-05-Fr 04:13:54 
 * 实现烧录相关功能
 */

#include "burn_task.h"
#include "debug.h"
#include "sys_data.h"
#include "stm32f4xx_usart.h"
#include "mach_itfa.h"
#include "burn_module.h"


//这个是FREERTOS创建任务用的
TaskHandle_t  p_head_burn_task = NULL;
//显示用的BUFF
static char s_display_buf[80];


static void prvBurnTask(void) 
{
    //烧录中
    if(xSysDataJudgeBurnResultState(BURN_STATE_BUSY) || xSysDataJudgeBurnResultState(BURN_STATE_START)  )
    {
        vBurnModuleBurnHandle();
    }
}




//烧录任务函数
void vBurnTask(void)
{
    TRACE_WP("vBurnTask\r\n");
	//初始化一些接口
    while(1)
    {
        //跟新烧录标志的一些操作
        prvBurnTask();
        vTaskDelay(5);
    }
}


