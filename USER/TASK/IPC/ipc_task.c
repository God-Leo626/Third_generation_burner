/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-06 11:23:57
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2025-01-23 14:13:51
 * @FilePath: \1.third_generation_burner\USER\TASK\IPC\ipc_task.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-06 11:23:57
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-06-26 21:12:40
 * @FilePath: \1.third_generation_burner\USER\TASK\IPC\ipc_task.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "ipc_task.h"
#include "fifo.h"
#include "ipc_data.h"
#include "ipc_cmd.h"
#include "debug.h"
static uint8_t fifo_buf[IPC_BUF_SIZE];
TaskHandle_t  p_head_ipc_task = NULL;
static volatile FIFO_INFO ipc_intpt_fifo;
static volatile IPC_MSG_APP_PKT ipc_msg_buf = {0};


//USB FIFO 缓存区的做法
static void vIpcTaskInitFifo(void)
{
    ipc_intpt_fifo.buf = fifo_buf;
    ipc_intpt_fifo.buf_len = IPC_BUF_SIZE;
}


void vIpcTaskSaveIntDataToFifo(uint8_t data)
{
    vFifoSaveDataToFifo(&ipc_intpt_fifo,data);
}


//外部触发接口
void vIpcExEventTrigger(void)
{
   if( xFifoUatrGetFifoCount(&ipc_intpt_fifo) > 0)
   {
        
   }
}




//任务函数
void vIpcTask(void)
{
    uint32_t fifo_num = 0,i = 0;
    uint8_t read_date = 0, check_sign = RESULT_OTHER;
    vIpcTaskInitFifo();
    while(1)
    {
        fifo_num = xFifoUatrGetFifoCount(&ipc_intpt_fifo);
        if(fifo_num != 0)
        {
            for(i = 0 ; i < fifo_num ; i++)
            {
                read_date = xFifoUatrGetFifoDat(&ipc_intpt_fifo);
                check_sign = xIpcDataCheckIpcPkt(read_date,&ipc_msg_buf);
            }
            if(check_sign == RESULT_SUCCESS)
            {
                vIpcMsgPtkHande((uint8_t *)&ipc_msg_buf.dat,ipc_msg_buf.lenth);
            }
        }
        vTaskDelay(2);
    }
}

