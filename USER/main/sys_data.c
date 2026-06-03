/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-06 18:01:59
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-22 16:37:01
 * @FilePath: \1.third_generation_burner\USER\main\sys_data.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "sys_data.h"
#include "string.h"
#include "debug.h"
#include "module_burn_fir.h"
#include "burn_module.h"

static volatile uint32_t sys_run_time; //记录系统运行的时间 100ms为单位
volatile    DISPLAY_INTERFACE_NUMBER   display_interface_number = DISPLAY_INIT_INFO;

typedef struct  _SYSTEM_BURN_CHIP_DATA_
{
    uint8_t license[15];
    uint8_t roll_code[16];
    uint8_t p2p[60];
    uint8_t log[512];
}SYSTEM_BURN_CHIP_DATA;



typedef struct  _SYSTEM_DATA_ST_
{
    //license             
	uint32_t  record_now_used;           //记录现在licesne现在使用的数量
	uint32_t  record_already_used_count; //记录已经使用的licesne 数量
	uint32_t  record_total_count;        //记录licesne总数
    uint32_t  record_remain_num;         //记录剩下多少个

	uint32_t  rtc_time_unix;             //时间戳
	uint32_t  chip_id;                   //芯片ID
    uint8_t   fir_check_sign;            //是否要烧录数据
    uint32_t  chip_burn_time;            //记录芯片烧录的时间
}SYSTEM_DATA;

//限制任务的调度时间
typedef struct 
{
	uint32_t  burn_sch_time;        
	uint32_t  iot_sch_time;         
	uint32_t  display_sch_time;     
    uint32_t  ipc_sch_time;         
}TASK_SCHEDULE_TIME;




typedef struct  _SYSTEM_DATA_IOT_
{
    uint8_t updat_order_sign; //更新工单的标志
}SYSTEM_DATA_IOT;
static SYSTEM_DATA_IOT system_data_iot;



typedef struct  _SYSTEM_DATA_BURN_
{
    uint8_t chip_id; 
}SYSTEM_DATA_burn;
static SYSTEM_DATA_burn system_data_burn;



typedef struct  _SYSTEM_BURN_STATE_
{
    BURN_FIR_SIGN fir_data; 
    BURN_FIR_SIGN result;
}SYSTEM_BURN_STATE;




static volatile SYSTEM_DATA sys_data;
static volatile SYSTEM_BURN_STATE  s_burn_state;
static volatile TASK_SCHEDULE_TIME  task_schedule_time;
static volatile SYSTEM_BURN_CHIP_DATA s_burn_chip_data; //用来记录烧录芯片的一些数据信息

IOT_INFO_LOAD		 			  iot_load_info;
BURNFILE_FLASH_BURN_INFO_LOAD	  burn_load_info;
DATAFILE_FLASH_BURN_INFO_LOAD	  data_load_info;
PAGE_DATA_BURN_INFO  			  g_page_data_burn;
BURN_TOOL_SAVE_INFO				  burn_tool_self_save_info; 
BURN_FIR  s_burn_fir;
BURN_FIR  s_burn_license;



//系统时间
void xSysDataRecordSysTime(void) {sys_run_time++;}
uint32_t vSysDataGetSysTime(void){ return sys_run_time;}

//界面显示
DISPLAY_INTERFACE_NUMBER xSysDataGetDisNum(void){return display_interface_number;}
void vSysDataSetDisNum(DISPLAY_INTERFACE_NUMBER num){display_interface_number = num;}

//是否需要烧录数据
WRITE_LICENSE_SIGN xSysDataGetDataBurnFlag(void) {return sys_data.fir_check_sign;}
void vSysDataSetDataBurnFlag(WRITE_LICENSE_SIGN fir_check_sign){sys_data.fir_check_sign = fir_check_sign;}

//CHIP ID
uint32_t xSysDataGetChipId(void){return sys_data.chip_id;}
void vSysDataSetChipId(uint32_t id){sys_data.chip_id = id;}

//芯片烧录的时间
uint32_t xSysDataGetChipBurnTime(void) { return sys_data.chip_burn_time;}
void vSysDataResetChipBurnTime(void){sys_data.chip_burn_time = 0; }
void vSysDataAddChipBurnTime(void){sys_data.chip_burn_time ++ ;}



//用来记录license 
void vSysDataSetBurnChipLicnse(uint8_t *input_licesne)
{
    if(input_licesne != NULL)
    {
        strcpy((char *)s_burn_chip_data.license,(char *)input_licesne);
    }
}
void vSysDataGetBurnChipLicnse(uint8_t *output_licesne)
{
    if(output_licesne != NULL)
    {
        strcpy((char *)output_licesne,(char *)s_burn_chip_data.license);
    }
}


//用来记录log
void vSysDataSetBurnChipLog(uint8_t *input_log)
{
    if(input_log != NULL)
    {
        strcpy((char *)s_burn_chip_data.log,(char *)input_log);
    }
}
void vSysDataGetBurnChipLog(uint8_t *output_log)
{
    if(output_log != NULL)
    {
        strcpy((char *)output_log,(char *)s_burn_chip_data.log);
    }
}
void vSysDataAddBurnChipLog(uint8_t *input_log)
{
    if(input_log != NULL)
    {
        strcat((char *) &s_burn_chip_data.log[strlen((char *)s_burn_chip_data.log)],(char *)input_log);
    }
}




/***************************************************** 数据相关 ******************************************** */
//现在要用数据
uint32_t xSysDataGetLicenseRecordNowUsed(void)
{
    return sys_data.record_now_used;
}
void vSysDataSetLicenseRecordNowUsed(uint32_t now_used)
{
    sys_data.record_now_used = now_used;
}
//已经使用过的数据
uint32_t xSysDataGetLicenseAlreadyUsedCount(void)
{
    return sys_data.record_already_used_count;
}
void vSysDataSetLicenseAlreadyUsedCount(uint32_t already_used_count)
{
    sys_data.record_already_used_count = already_used_count;
}
//总数据
uint32_t xSysDataGetLicenseTotalCount(void)
{
    return sys_data.record_total_count;
}
void vSysDataSetLicenseTotalCount(uint32_t total_count)
{
    sys_data.record_total_count = total_count;
}
//该订单还剩下多少数据
uint32_t xSysDataGetOrderDataRemainCount(void)
{
    return sys_data.record_remain_num;
}
void xSysDataSetOrderDataRemainCount(uint32_t remain_count)
{
    sys_data.record_remain_num = remain_count;
}






/***************************************************** 烧录事件 ******************************************** */
uint32_t xSysDataJudgeBurnEvent(BURN_FIR_SIGN input_sign)
{
    return ((s_burn_state.fir_data ==  input_sign)? 1:0);
}
void vSysDataSetBurnEvent(BURN_FIR_SIGN input_sign)
{
    s_burn_state.fir_data = input_sign;
}
uint32_t vSysDataGetBurnEvent(void)
{  
    return s_burn_state.fir_data;
}




uint32_t xSysDataJudgeBurnResultState(BURN_FIR_SIGN input_sign)
{
    return ((s_burn_state.result ==  input_sign)? 1:0);
}
void vSysDataSetBurnResultState(BURN_FIR_SIGN input_sign)
{
    s_burn_state.result = input_sign;
}
uint32_t vSysDataGetBurnResultState(void)
{  
    return s_burn_state.result;
}

void vSysDataResetBurnEvent(void)
{
    memset(&s_burn_state,0,sizeof(SYSTEM_BURN_STATE));
}






/***************************************************** 任务调度相关 ********************************************/ 
//设置任务调度的时间
void vSysDataSetTaskScheduleTime(SYS_TASK_SCHEDULE_TIME task,uint32_t input_time)
{
   switch (task)
   {
    case BURN_SCH_TIME:
        task_schedule_time.burn_sch_time = input_time;
    break;

    case IOT_SCH_TIME:
        task_schedule_time.iot_sch_time = input_time;
    break;

    case DISPLAY_SCH_TIME:
        task_schedule_time.display_sch_time = input_time;
    break;

    case IPC_SCH_TIME:
        task_schedule_time.ipc_sch_time = input_time;
    break;  

    default:
    break;
   }
}
//获取任务调度的时间
uint32_t vSysDataGetTaskScheduleTime(SYS_TASK_SCHEDULE_TIME task,uint16_t input_time)
{
   switch (task)
   {
    case BURN_SCH_TIME:
        return task_schedule_time.burn_sch_time;
    break;

    case IOT_SCH_TIME:
        return task_schedule_time.iot_sch_time;
    break;

    case DISPLAY_SCH_TIME:
        return task_schedule_time.display_sch_time;
    break;

    case IPC_SCH_TIME:
        return  task_schedule_time.ipc_sch_time;
    break;

    default:
        //默认返回100吧 避免卡死
        return 100;
    break;
   }
}



/***************************************************** IOT 联网相关的标志 ********************************************/ 
void vSysDataIotSetUpdatOrderSign(void)
{
    system_data_iot.updat_order_sign = 1;
}
void vSysDataIotResetOrderSign(void)
{
    system_data_iot.updat_order_sign = 0;
}
uint8_t vSysDataIotGetUpdatOrderSign(void)
{
    return system_data_iot.updat_order_sign;
}

/***************************************************** 烧录开始进度条状态 ********************************************/ 
void prvTestBurnBeginDisBarState(BURN_FIR_SIGN input_sign)  
{
	TRACE_WP("fir new input_sign = %d\r\n",input_sign);
	vSysDataSetBurnEvent(input_sign);
	vDisplayModuleDisBar();
}

void prvTestFlashBurnBeginDisBarState(BURN_FIR_SIGN input_sign)  
{
	TRACE_WP("fir new input_sign = %d\r\n",(input_sign - 12));
	vSysDataSetBurnEvent(input_sign);
	vFlashBurnDisplayModuleDisBar();
}

