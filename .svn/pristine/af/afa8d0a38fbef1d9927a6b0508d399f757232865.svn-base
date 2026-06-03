/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-11-27 19:02:31
 * @FilePath: \1.third_generation_burner\USER\TASK\IOT\iot_task.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "iot_task.h"
#include "debug.h"
#include "usart.h"
#include "fifo.h"
#include "tool_config.h"
#include "delay.h"
#include "sys_data.h"

typedef enum _STATIC_IOT_RESULT_
{
	IOT_RESULT_OTHER  = 0,  //其他错误
    IOT_RESULT_ERROR_ ,	   	//错误原因
	IOT_RESULT_SUCCESS		//成功
}STATIC_IOT_RESULT;


TaskHandle_t  p_head_iot_task = NULL;
FIFO_INFO *p_iot_fifo = NULL;




//初始化缓存区
void vIotTaskSaveIntDataToFifo(uint8_t data)
{
    vFifoSaveDataToFifo(p_iot_fifo,data);
}

void prvSetIotFifo(FIFO_INFO *p_input_fifo) 
{
    p_iot_fifo = p_input_fifo;
}


//USB FIFO 缓存区的做法
static void vIotTaskInitFifo(void)
{
	prvSetIotFifo(vIotCmdInitFifo());
}




static void prvIotPeriphlInit()
{
	static uint8_t result = 0;
	vIotTaskInitFifo();
	vIotBasicInit();
	result = xIotCmdInitModule();
	vDisplayModuleUpdatInfa();
}



static STATIC_IOT_RESULT prvIotUpdatOrderInfoma(void)
{
	//表示没有工单信息的时候
	if( (iot_load_info.bearer_buf[0] == 0)  || 
		(iot_load_info.order_buf[0] == 0)   ||
		(iot_load_info.burner_buf[0] == 0)  ) 
	{
		TRACE_WP("prvIotUpdatOrderInfoma ORDER INFOMA IS NULL");
		return IOT_RESULT_OTHER;
	}
	//在云端查询订单信息
	if(xIotCmdGetOrderInfo(iot_load_info.bearer_buf,iot_load_info.order_buf,iot_load_info.burner_buf) == RESULT_ERROR)
	{
		//如果查询失败 可能是断开链接了 这时候 就得尝试重新接服务器
		vIotCmdWifiModuleReLink();
	}
}



//显示任务函数
void vIotTask(void)
{
	prvIotPeriphlInit();
    while(1)
	{
		if(vSysDataIotGetUpdatOrderSign() == 1)
		{
			vSysDataIotResetOrderSign();
			prvIotUpdatOrderInfoma();
		}
		vTaskDelay(500);
	}
}
