/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-06 10:40:46
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-06-06 15:22:13
 * @FilePath: \1.third_generation_burner\USER\TASK\STORE\store_task.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __STORE_TESK_H__
#define __STORE_TESK_H__


#include "FreeRTOS.h"
#include "task.h"

#define STORE_TASK_STACK_SIZE    2048
#define STORE_TASK_PRIORITY      10
#define STORE_TASK_NAME          "STORE_TASK"



void vStoreTask(void);
void vStoreTaskReadToolChipId(void);

//最后指向任务控制块的头部
extern TaskHandle_t  p_head_store_task;

#endif
