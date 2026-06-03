/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-05-17 16:33:47
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-09-10 14:20:29
 * @FilePath: \1.third_generation_burner\USER\MODULE\DEBUG\debug.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef ___DUBUG__H__
#define ___DUBUG__H__

#include "usart.h"
#include "stdint.h"

#define   DEBUG_LEVEL_DISPLAY_ALL    3
#define   DEBUG_LEVEL_DISPLAY_HIGH   2
#define   DEBUG_LEVEL_DISPLAY_LOW    1   
#define   DEBUG_LEVEL_DISPLAY_NON    0   //什么都不打印


//打开调试的标志
#define     DEBUG_SIGN      1
#define     DEBUG_LEVEL     DEBUG_LEVEL_DISPLAY_HIGH   //1 2 3级别   1.什么都打印  2.一些函数不打印  3.只打印关键信息


//管控IOT任务调试
#define     IOT_DEBUG_SIGN    1


#if DEBUG_SIGN == 1

#define DEBUG_BUF_SIZE                 512
#define WARN_NOUSER(X)  			  ( (void)(X) )
extern uint8_t  PRINTF_Buffer[DEBUG_BUF_SIZE];
 	  

#if DEBUG_LEVEL >= DEBUG_LEVEL_DISPLAY_LOW
#define TRACE_WP_LOW(...)    { debug_printf(__VA_ARGS__); 	}
#else
#define TRACE_WP_LOW(...) 
#endif


#if DEBUG_LEVEL >= DEBUG_LEVEL_DISPLAY_HIGH
#define TRACE_WP_HIGH(...)    { debug_printf(__VA_ARGS__); 	}
#else
#define TRACE_WP_HIGH(...) 
#endif

#if DEBUG_LEVEL >= DEBUG_LEVEL_DISPLAY_ALL
#define TRACE_WP_ALL(...)    { debug_printf(__VA_ARGS__); 	}
#else
#define TRACE_WP_ALL(...)    {}
#endif



#define TRACE_ERROR(str,...)      	  {	debug_printf("-E-%s::%d:\t"str"\r\n",  __FILE__ , __LINE__, ##__VA_ARGS__);		}
#define TRACE_WP(...)    			  { debug_printf(__VA_ARGS__); 	}
#define TRACE_INTO_FUN()              TRACE_WP(" ############ into %s  ############\r\n",__func__)
#define TRACE_TEST_FUN_OK()           TRACE_WP(" ############ SUCCESS %s  ############\r\n",__func__)
#define TRACE(str,...)  			  {	debug_printf("%s::%d:\t"str"\r\n",  __FILE__, __LINE__, ##__VA_ARGS__);		}



#else


#define DEBUG_BUF_SIZE                 0
#define DEBUG_BUF_SIZE                 0
#define WARN_NOUSER(X)  			  
#define TRACE_ERROR(str,...)      	 
#define TRACE_WP(...)    			 
#define TRACE_INTO_FUN()              
#define TRACE_TEST_FUN_OK()           
#define TRACE(str,...)  			  
#endif

void debug_printf(char* fmt,...);
#endif
