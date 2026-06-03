/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2025-03-31 13:44:40
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-07-22 18:40:34
 * @FilePath: \Third_generation_burner_喂狗完全_v2.0.0\USER\TASK\SYS_CORE\sys_core_task.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#ifndef __SYS_CORE_TASK_H__
#define __SYS_CORE_TASK_H__


#include "FreeRTOS.h"
#include "task.h"

#define SYS_CORE_TASK_STACK_SIZE    1024
#define SYS_CORE_TASK_PRIORITY      14
#define SYS_CORE_TASK_NAME          "SYS_CORE_TASK"


void vSysCoreTask(void);

//最后指向任务控制块的头部
extern TaskHandle_t  p_head_sys_core_task;
#endif
