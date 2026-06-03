/*
 * @Author: WHP 
 * @Date: 2024-05-Fr 04:34:17 
 * 调试接口 
 * utf -8 (VSCODE)
 */
#include "debug.h"
#include "stdio.h"
#include "stdarg.h"	
#include "FreeRTOS.h"
#include "FreeRTOSConfig.h"
#include "portmacro.h"
#include "task.h"

#ifdef DEBUG_SIGN == 1
 uint8_t  PRINTF_Buffer[DEBUG_BUF_SIZE];


void debug_printf(char* fmt,...)  
{  
	taskENTER_CRITICAL();
	uint16_t i,j;
	va_list ap;
	va_start(ap,fmt);
	vsprintf((char*)PRINTF_Buffer,fmt,ap);
	va_end(ap);
	i=strlen((const char*)PRINTF_Buffer);//此次发送数据的长度
	// for(j=0;j<i;j++)//循环发送数据
	// {
	// 	while((USART1->SR & 0X40) == 0);
	// 	/* 串口发送完成，将该字符发送 */
	// 	USART1->DR = (uint8_t) PRINTF_Buffer[j];
	// }
	vUsart1DubugDmaSendData(PRINTF_Buffer,i);
	taskEXIT_CRITICAL();
}

#else
void debug_printf(char* fmt,...)  
{  
}		  
#endif

