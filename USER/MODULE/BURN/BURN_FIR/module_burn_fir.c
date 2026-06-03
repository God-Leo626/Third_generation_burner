/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-12-24 20:23:16
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-27 09:55:02
 * @FilePath: \1.third_generation_burner\USER\MODULE\BURN\BURN_FIR\module_burn_fir.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "module_burn_fir.h"
#include "fifo.h"
#include "debug.h"
static  uint8_t  burn_fifo_buf[BURN_FIR_BUF_SIZE];
static  volatile FIFO_INFO s_burn_fir_fifo = {0,0,0,0,BURN_FIR_BUF_SIZE,burn_fifo_buf};


void vModuleBurnFirSaveIntDataToFifo(uint8_t data)
{
    vFifoSaveDataToFifo(&s_burn_fir_fifo,data);
}


void vModuleBurnFirClearFifo(void)
{
    vFifoUatrClearFifo(&s_burn_fir_fifo);
}


int vModuleBurnFirGetFifoCount(void)
{
    return xFifoUatrGetFifoCount(&s_burn_fir_fifo);
}

uint8_t vModuleBurnFirGetFifoDat(void)
{
    return xFifoUatrGetFifoDat(&s_burn_fir_fifo);
}

