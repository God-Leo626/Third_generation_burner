/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-07-31 18:06:56
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-09-04 14:50:43
 * @FilePath: \1.third_generation_burner\USER\MODULE\IOT\iot_basic copy.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef ___IOT_BASIC__H__
#define ___IOT_BASIC__H__

#include "stm32f4xx_usart.h"
#include "tool_config.h"
#include "debug.h"
#include "string.h"


void vIotBasicInit(void);
void vIotBasicDelayMs(uint32_t delay_ms);
void vIotBasicSendData(char *seng_buf);


#define  IOT_CMD_INTERVAL_TIME_OUT   2000


#if   IOT_DEBUG_SIGN == 1
#define  IOT_TRACE_WP_LOW    TRACE_WP_LOW  
#define  IOT_TRACE_WP_HIGH   TRACE_WP_HIGH  
#define  IOT_TRACE_WP_ALL    TRACE_WP_ALL   
#else
#define  IOT_TRACE_WP_LOW(...)     ()
#define  IOT_TRACE_WP_HIGH(...)    ()
#define  IOT_TRACE_WP_ALL(...)     ()
#endif



#endif

