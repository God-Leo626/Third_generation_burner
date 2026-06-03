/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-12-18 10:07:10
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2025-01-22 16:16:33
 * @FilePath: \2024_project\project\1.third_generation_burner\USER\TASK\SYS_CORE\sys_core_task.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#include "sys_core_task.h"
#include "debug.h"
#include "sys_data.h"
#include "iwdg.h"


TaskHandle_t  p_head_sys_core_task = NULL;
static char s_display_buf[80] = {0};
static uint32_t burn_over_time = 6000;

//烧录接收的时候 断电之类的操作
static void prvBurnEndHandle()
{
	vMachItfa3VPowOff();  
	vMachItfa5VPowOff();
	vMachItfaSetBootModeWork();
	vMachItfaSetRstL();
	VUuart4BurnDeInit();
	vTaskDelay(100);
}


//判断烧录是否超时
static void prvMonitorBurnOverTime(void)
{
	if(xSysDataJudgeBurnResultState(BURN_STATE_BUSY) == 1)
	{
		vSysDataAddChipBurnTime();
		if(xSysDataGetChipBurnTime() >= burn_over_time)//1分钟 10ms调用一次 也就是说
		{
			//然后触发错误
			vSysDataSetBurnResultState(BURN_STATE_ERROR);
			//添加超时失败显示机制
			sprintf(s_display_buf,"\n烧录超时失败 超时时间:%ds\n",burn_over_time/100);
			vSysDataAddBurnChipLog(s_display_buf);
		}
	}
}


static void prvJudgeBurnState(void) 
{
    static uint32_t burn_sign = BURN_FIR_SIGN_NON;
		static uint32_t burn_fail_num;
    uint8_t updata_sign = 0;
    if(burn_sign != vSysDataGetBurnResultState())
    {
        burn_sign = vSysDataGetBurnResultState();  
        //烧录中
        if(xSysDataJudgeBurnResultState(BURN_STATE_BUSY)  )
        {       
            updata_sign = 1;
            sprintf(s_display_buf,"\n烧录中");
            vSysDataAddBurnChipLog(s_display_buf);
						IWDG_Feed();//喂狗
            vMachItfaSetBurnStateInfo(RUN_STATUS_BUSY);
        }

        //烧录失败
        else if(xSysDataJudgeBurnResultState(BURN_STATE_ERROR))
        {        
						burn_fail_num++;
            updata_sign = 1;
						prvBurnEndHandle();
            TRACE_WP("ERROR xSysDataGetChipBurnTime() = %d",xSysDataGetChipBurnTime());
            sprintf(s_display_buf,"\n烧录时间为：%d.%d s",xSysDataGetChipBurnTime()/100,(xSysDataGetChipBurnTime()/10)%10);
            vSysDataAddBurnChipLog(s_display_buf);
					vMachItfaSetBurnStateInfo(RUN_STATUS_ERROR);
			vSysDataIotSetUpdatOrderSign();	
					if(burn_fail_num == 3 )
					{
						burn_fail_num = 0;
						System_SoftReset();
					}
        }
        //烧录成功
        else if(xSysDataJudgeBurnResultState(BURN_STATE_SUCCESS))
        {
						burn_fail_num = 0;
            updata_sign = 1;
			prvBurnEndHandle();
            TRACE_WP("SUCCESS xSysDataGetChipBurnTime() = %d",xSysDataGetChipBurnTime());
            sprintf(s_display_buf,"\n烧录时间为：%d.%d s",xSysDataGetChipBurnTime()/100,(xSysDataGetChipBurnTime()/10)%10);
            vSysDataAddBurnChipLog(s_display_buf);
					vMachItfaSetBurnStateInfo(RUN_STATUS_SUCCESS);
			vSysDataIotSetUpdatOrderSign();
            #if MT_TEST_SIGN == 1
                vStoreStartNumAdd();
            #endif
        }
        else
        {
            TRACE_WP("prvJudgeBurnResult ERROR 0x%x\r\n", vSysDataGetBurnResultState());   
        }
        
        if(updata_sign == 1 )
        {
            updata_sign = 0;
            vDisplayModuleUpdatInfa();
        }
    }
}



// static void prvCheckIpcUsbFifoToTriggerEvent(void)
// {
//     if()
// }




//系统核心任务 用来触发各个事件
void vSysCoreTask(void)
{
    static portTickType PreviousWakeTime;
    const portTickType TimeIncrement = pdMS_TO_TICKS(10);
    PreviousWakeTime = xTaskGetTickCount();
		IWDG_Init(7,0XFFF);
    while(1)
	{
		//检测上位机的任务 IPC USB如果发现缓存区有数据 那么就触发事件
       // prvCheckIpcUsbFifoToTriggerEvent();
        //检测IOT wifi 模块的数据
        
        //外部按键
		prvJudgeBurnState();
		prvMonitorBurnOverTime();	
		vTaskDelayUntil( &PreviousWakeTime,TimeIncrement);
	}
}
