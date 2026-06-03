/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-10-17 09:52:17
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-27 17:17:24
 * @FilePath: \1.third_generation_burner\USER\MODULE\DISPLAY\display_module.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef ___DISPLAY_MODULE__H__
#define ___DISPLAY_MODULE__H__

#include "stdint.h"
#include "sys_data.h"
typedef enum 
{
   DIS_RESULT_NONE  = 1,
   DIS_RESULT_ERROR ,
   DIS_RESULT_SUCCER,
   DIS_RESULT_OTHER 
}DISPLAY_RESULT;


#define DISFUN(fun) void (*fun)(DISPLAY_RESULT result, char *notes)


typedef struct 
{
    DISFUN(dis_init_eeprom);
    DISFUN(dis_init_W25Q32);
    DISFUN(dis_init_WIFI);
}DISPLAY_INFO;



typedef struct _DISPLAY_MODULE_INIT_STATUS_
{
    //初始化自身的信息  包括是否联网  烧录的芯片  是否要烧录数据等
    DISPLAY_RESULT self_status;
    char self_status_buf[256];

    //固件信息
    char fir_buf[256];
     //固件信息
    char data_buf[256];

    //显示wifi模块信息
    char wifi_sta_buf[384];

}DISPLAY_MODULE_INIT_STATUS;



typedef struct _DISPLAY_BURN_STATUS_
{
    char order_buf[256];
    //固件信息
    char fir_buf[256];
     //固件信息
    char data_buf[256];
    //显示wifi模块信息
    char log_buf[512];
}DISPLAY_BURN_STATUS;



//更新界面的标志
void vDisplayModuleUpdatInfa(void);
//显示初始化界面中的  烧录器信息
void vDisplayModuleBurnInfo(char *input_info);
//显示初始化界面中的  固件信息
void vDisplayModuleFirInfo(char *input_fir);
//显示初始化界面中的  工单信息
void vDisplayModuleDataOrIotInit(char *input_data) ;

//界面2的wifi模块初始化
void  vDisplayModuleWifiMoudleInit(char *input_data) ;

//显示界面
void vDisplayModuleInterface(void);

//初始化界面
void vDisplayModuleInit(void);



//显示数据总量
void vDisplayModuleDisTotalData(BURN_RUN_STATUS burn_result,uint32_t total_data);
//显示剩余量
void vDisplayModuleDisSurplusData(BURN_RUN_STATUS burn_result,uint32_t surplus_data);
//本烧录器已经烧录的数量
void vDisplayModuleDisAlreadyData(BURN_RUN_STATUS burn_result,uint32_t already_num);
//显示licesne
void vDisplayModuleDisLicense(BURN_RUN_STATUS burn_result,char *license);
//显示p2p
void vDisplayModuleDisP2P(BURN_RUN_STATUS burn_result,char *p2p);
//显示滚吗
void vDisplayModuleDisRollingCode(BURN_RUN_STATUS burn_result,char *rolling_code);

//显示进度条
void vDisplayModuleDisBar(void);
void vFlashBurnDisplayModuleDisBar(void);

//显示跟新烧录状态
void vDisplayModuleDisBurnDataFromState(void);

#endif


