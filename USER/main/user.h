/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-06-03 11:17:10
 * @FilePath: \1.third_generation_burner\USER\main\user.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef      __USER_H__
#define      __USER_H__

#include "stm32f4xx.h"
#include "tool_config.h"
#include "usis_staburn_led.h"
#include "sys_data.h"
#include "usart.h"
#include "W25_Flash.h"
#include "Extern_Flash_Burn.h"
#include "string.h"
#include "EEPROM_AT24C.h"
#include "store_head.h"

//USB
#include "usbd_usr.h"
#include "usbd_desc.h"
#include "usb_conf.h" 
#include "usbd_cdc_core.h"
#include "usbd_cdc_vcp.h" 


#include "FreeRTOS.h"
#include "task.h"

#include "lvgl.h"                 // 它为整个LVGL提供了更完整的头文件引用
#include "lv_port_disp.h"         // LVGL的显示支持


#include "events_init.h"
#include "gui_guider.h"
#include "custom.h"

#include "gui_guider.h"           // Gui Guider 生成的界面和控件的声明
#include "events_init.h"          // Gui Guider 生成的初始化事件、回调函数

//TASK
#include "burn_task.h"
#include "display_task.h"
#include "ipc_task.h"
#include "iot_task.h"
#include "store_task.h"
#include "interface_task.h"
#include "sys_core_task.h"

#include "iwdg.h"

//module
#include "debug.h"


extern TaskHandle_t P_HEAD_USER_CREATE_TASK;
//创建任务的函数
void vUserCreateTask(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);
#endif
