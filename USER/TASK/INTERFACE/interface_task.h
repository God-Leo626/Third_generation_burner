/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-22 14:45:01
 * @FilePath: \1.third_generation_burner\USER\TASK\INTERFACE\interface_task.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __INTERFACE_TASK_H__
#define __INTERFACE_TASK_H__

#include "FreeRTOS.h"
#include "task.h"


#define     INTERFACE_TASK_STACK_SIZE    256
#define     INTERFACE_TASK_PRIORITY      14
#define     INTERFACE_TASK_NAME          "INTERFACE_TASK"



void vInterfaceTask(void);

//最后指向任务控制块的头部
extern TaskHandle_t  p_head_interface_task;

#endif
