/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-07-31 18:06:35
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-09-04 16:16:45
 * @FilePath: \1.third_generation_burner\USER\MODULE\IOT\iot_basic.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
//主要用来与底层模块通信 
#include "iot_basic.h"
#include "usart.h"
#include "debug.h"
#include "string.h"
#include "tool_config.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "FreeRTOSConfig.h"
#include "task.h"


//延时函数
void vIotBasicDelayMs(uint32_t delay_ms)
{
    //uint32_t real_delay_ms = delay_ms/(1000/configTICK_RATE_HZ);
    systick_delay_ms_no_dispatch(delay_ms);
}


//初始化复位的RST GPIO引脚
void vIotBasicInit(void)
{
    //配置为输出
    vGpioSetGpioModeOutPut(IOT_WIFI_MODULE_RST_GPIO,IOT_WIFI_MODULE_RST_PIN);
    vGpioSetGpioModeOutPut(IOT_WIFI_MODULE_POW_GPIO,IOT_WIFI_MODULE_POW_PIN);
    GPIO_SetBits(IOT_WIFI_MODULE_RST_GPIO,IOT_WIFI_MODULE_RST_PIN);
    GPIO_SetBits(IOT_WIFI_MODULE_POW_GPIO,IOT_WIFI_MODULE_POW_PIN);
    //初始化串口
    vUsart3WifiInit(115200);
}



//复位设备
void vIotBasicRstModule(uint16_t delay_ms)
{
    GPIO_ResetBits(IOT_WIFI_MODULE_RST_GPIO,IOT_WIFI_MODULE_RST_PIN);
    systick_delay_ms_no_dispatch(delay_ms);
    GPIO_SetBits(IOT_WIFI_MODULE_RST_GPIO,IOT_WIFI_MODULE_RST_PIN);
}


//发送数据
void vIotBasicSendData(char *seng_buf)
{
    uint16_t len = 0;
    if(seng_buf == NULL)
    {
        return;
    }
    len = strlen(seng_buf);
    while ( len-- )
    {
        USART_SendData( USART_WIFI, *seng_buf++ );	
		while (USART_GetFlagStatus(USART_WIFI, USART_FLAG_TXE) == RESET);	
    }  
}

