/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-05-17 16:13:37
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-06-18 19:02:35
 * @FilePath: \1.third_generation_burner\USER\BURN\burn.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 * 烧录任务
 */
#ifndef __BURN_TASK_H__
#define __BURN_TASK_H__

#include "FreeRTOS.h"
#include "task.h"

#define BURN_TASK_STACK_SIZE    1024
#define BURN_TASK_PRIORITY      12
#define BURN_TASK_NAME          "BURN_TASK"



void vBurnTask(void);
//最后指向任务控制块的头部
extern TaskHandle_t  p_head_burn_task;

#endif

