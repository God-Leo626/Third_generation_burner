/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-04 11:41:47
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-05 11:24:16
 * @FilePath: \1.third_generation_burner\USER\TASK\IOT\iot_task.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __IOT_TASK_H__
#define __IOT_TASK_H__


#include "FreeRTOS.h"
#include "task.h"
#include "iot_cmd.h"

#define     IOT_TASK_STACK_SIZE    1024
#define     IOT_TASK_PRIORITY      13
#define     IOT_TASK_NAME          "IOT_TASK"


void vIotTask(void);

//最后指向任务控制块的头部
extern TaskHandle_t  p_head_iot_task;


#endif

