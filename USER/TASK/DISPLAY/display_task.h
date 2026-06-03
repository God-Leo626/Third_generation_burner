/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-27 20:22:32
 * @FilePath: \1.third_generation_burner\USER\TASK\DISPLAY\display_task.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#ifndef __DISPLAY_TASK_H__
#define __DISPLAY_TASK_H__


#include "FreeRTOS.h"
#include "task.h"
#include "display_module.h"


#define     DISPLAY_TASK_STACK_SIZE    1024
#define     DISPLAY_TASK_PRIORITY      11
#define     DISPLAY_TASK_NAME          "DISPLAY_TASK"



void vDisplayTask(void);

//最后指向任务控制块的头部
extern TaskHandle_t  p_head_display_task;



#endif

