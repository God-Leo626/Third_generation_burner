/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-18 16:13:05
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-06-03 17:11:59
 * @FilePath: \1.third_generation_burner\USER\MODULE\BURN\burn_module.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#ifndef __BURN_MODULE_H__
#define __BURN_MODULE_H__

#include "sys_data.h"
#include "fifo.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdbool.h"
//支持的固件
#include "burn_fir_BL602.h"


//支持的数据
#include "burn_data_license.h"


void vBurnModuleBurnHandle(void);



#endif



