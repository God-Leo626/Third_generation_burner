/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-16 14:54:35
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-06-19 17:44:46
 * @FilePath: \project\1.third_generation_burner\USER\Machine_interface\usis_mach_itfa.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __MACH_ITFA_H__
#define __MACH_ITFA_H__

#include  "gpio.h"
#include  "tool_config.h"
#include "sys_data.h"

//初始化机台的接口
void vMachItfaInit(void);

//设置BOOT的工作模式
void vMachItfaSetBootModeWork(void);
void vMachItfaSetBootModeBurn(void);

//设置复位
void vMachItfaSetRstL(void);
void vMachItfaSetRstH(void);

//设置5V
void vMachItfa5VPowOn(void);
void vMachItfa5VPowOff(void);

//设置3v
void vMachItfa3VPowOn(void);
void vMachItfa3VPowOff(void);

//外部触发开关的判断函数
uint8_t  xMachItfaJustStartSignal(uint8_t input_ms_time_tick);
uint8_t  xMachItfaCheckSwitch(uint8_t input_ms_time_tick);


void vMachItfaSetBurnStateInfo(BURN_RUN_STATUS input_run_status);
#endif
