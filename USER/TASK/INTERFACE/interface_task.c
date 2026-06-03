/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-07-09 17:03:25
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-22 17:29:00
 * @FilePath: \1.third_generation_burner\USER\TASK\INTERFACE\interface_task.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AEu
 */
#include "interface_task.h"
#include "debug.h"
#include "mach_itfa.h"
#include "task.h"
#include "sys_data.h"
#include "debug.h"
#include "burn_module.h"

TaskHandle_t  p_head_interface_task = NULL;


extern bool burn_fir_end;
extern bool burn_license_end;

//外部接口任务 主要是烧录成功后输出信号 以及 等待机台触发信号
void vInterfaceTask(void)
{
	TRACE_WP("vInterfaceTask\r\n");
	vMachItfaInit();
	DISPLAY_INTERFACE_NUMBER dis_num;
	while(1)  
	{
		if(xMachItfaJustStartSignal(1000/configTICK_RATE_HZ*5) == RESULT_SUCCESS)
		{
			//=0表示非忙的状态
			if(xSysDataJudgeBurnResultState(BURN_STATE_BUSY) != 1)
			{
				TRACE_WP("BURN start\r\n");
				vSysDataSetBurnResultState(BURN_STATE_START);
				#if MT_TEST_SIGN == 0
				//触发次数加一
					vStoreStartNumAdd();	
				#endif
				burn_fir_end = 0;
				burn_license_end = 1;
				vSysDataSetBurnChipLog("开始烧录固件");
				prvTestBurnBeginDisBarState(space_progress);
				vSysDataResetChipBurnTime();	
			}
		}

		//按下了右边的按键 切换屏幕
		if(xMachItfaCheckSwitch(1000/configTICK_RATE_HZ*5) == RESULT_SUCCESS)
		{
			dis_num = xSysDataGetDisNum();
			TRACE_WP("vInterfaceTask dis_num = %d\r\n",dis_num);
			if(dis_num == DISPLAY_INIT_INFO)
			{
				vSysDataSetDisNum(DISPLAY_WIFI_INFO);
			}
			else if(dis_num == DISPLAY_WIFI_INFO)
			{
				vSysDataSetDisNum(DISPLAY_BURN_INFO);	
			}
			else if(dis_num == DISPLAY_BURN_INFO)
			{
				vSysDataSetDisNum(DISPLAY_INIT_INFO);	
			}
			vDisplayModuleUpdatInfa();
		}
		vTaskDelay(10);
	}
}
