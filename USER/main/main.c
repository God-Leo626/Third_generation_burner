
/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-16 10:28:53
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2026-02-28 10:32:31
 * @FilePath: \1.third_generation_burner\USER\main\main.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AvUserCreateTask
 */
#include "user.h"


int main(void) 
{
	//初始化设备
	vUserInitPeriph();
	BaseType_t xReturn = pdPASS;
	xReturn =  xTaskCreate	((TaskFunction_t)vUserCreateTask, 			//任务函数
							(const char *)"vUserCreateTask",  			//任务名称
							(uint32_t)1024,				  	  			//任务堆栈大小
							(void *)NULL,					 			//传递给任务函数的参数
							(UBaseType_t)10,				  			//任务优先级
							(TaskHandle_t *)&P_HEAD_USER_CREATE_TASK);  //任务控制块			
	if (pdPASS == xReturn)
	{
		vTaskStartScheduler();
	}
	while(1);  
}

  