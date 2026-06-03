/*
 * @Author: HP 
 * @Date: 2024-05-29 
 * 实现显示相关功能
 */
#include "display_task.h"
#include "debug.h"
#include "lvgl.h"
#include "sys_data.h"
#include "string.h"
#include "display_module.h"
TaskHandle_t  p_head_display_task = NULL;



//显示任务函数
void vDisplayTask(void)
{
	TRACE_WP("vDisplayTask\r\n");
	static uint8_t dis_up_num = 0;
	vDisplayModuleInit();
    while(1)
	{
		vDisplayModuleInterface();
    	lv_timer_handler();
		vTaskDelay(100);
	}
}
