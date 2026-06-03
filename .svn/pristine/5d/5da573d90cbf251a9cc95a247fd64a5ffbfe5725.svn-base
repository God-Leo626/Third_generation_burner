/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-06 11:27:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-11-23 16:29:24
 * @FilePath: \1.third_generation_burner\USER\TASK\IPC\ipc_task.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#ifndef __IPC_TASK_H__
#define __IPC_TASK_H__


#include "FreeRTOS.h"
#include "task.h"

#define     IPC_TASK_STACK_SIZE    512
#define     IPC_TASK_PRIORITY      13
#define     IPC_TASK_NAME          "IPC_TASK"



void vIpcTask(void);

//最后指向任务控制块的头部
extern TaskHandle_t  p_head_ipc_task;


#endif


