/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-16 15:00:50
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-22 15:10:39
 * @FilePath: \1.third_generation_burner\USER\main\tool_config.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __TOOL_CONFIG_H__
#define __TOOL_CONFIG_H__

#include "stm32f4xx.h"


#define  TOOL_VER  "V1.1.5_2025_8_1"

//打开自我测试  这个主要是针对自己测试的时候 CHiPid因为只有一个芯片 所以用触发加编号来完成
#define MT_TEST_SIGN   (1)


#define  IOT_BUF_SIZE        (1024)
#define  IPC_BUF_SIZE        (4100)

#define  BURN_DATA_BUF_SIZE  (256)



#ifndef RESULT_SUCCESS
#define RESULT_SUCCESS   (0)
#endif

#ifndef RESULT_ERROR
#define RESULT_ERROR     (1)
#endif

#ifndef RESULT_OTHER
#define RESULT_OTHER     (2)
#endif


//一些基础配置

//低电平触发
#define  TRIGGER_LEVEL_OF_START_SIGNAL    (0)
//保持的时间
#define  START_SIGNAL_TRIGGER_TIME        (50)





//烧录用到的一些接口
#ifndef  _USART_
#define  USART_DEBUG   USART1
#define  USART_WIFI    USART3
#define  USART_BURN    UART4
#endif


//烧录器相关的接口
#ifndef  __BURN_INTERFACE_GPIO_

//5v接口
#define BURN_PIN1_2_POW_5V_PIN          GPIO_Pin_4
#define BURN_PIN1_2_POW_5V_GPIO         GPIOA

#define  BURN_PIN5_SCK_PIN              GPIO_Pin_13
#define  BURN_PIN5_SCK_GPIO             GPIOB

#define  BURN_PIN6_CS_PIN               GPIO_Pin_12
#define  BURN_PIN6_CS_GPIO              GPIOB

#define  BURN_PIN7_MOSI_PIN             GPIO_Pin_15
#define  BURN_PIN7_MOSI_GPIO            GPIOB

#define  BURN_PIN8_MISO_PIN             GPIO_Pin_14    
#define  BURN_PIN8_MISO_GPIO            GPIOB

//RST接口
#define BURN_PIN9_RST_PIN               GPIO_Pin_9
#define BURN_PIN9_RST_GPIO              GPIOC

//单总线用的
#define BURN_PIN10_SINGLE_DATA_PIN      GPIO_Pin_8 
#define BURN_PIN10_SINGLE_DATA_GPIO     GPIOC            

//这个是STM32的TX
#define BURN_PIN11_TX_PIN               GPIO_Pin_10    
#define BURN_PIN11_TX_GPIO              GPIOC         

//BOOT接口
#define BURN_PIN12_BOOT_PIN             GPIO_Pin_8
#define BURN_PIN12_BOOT_GPIO            GPIOA

#define BURN_PIN13_GPIO1_PIN            GPIO_Pin_2
#define BURN_PIN13_GPIO1_GPIO           GPIOA     

#define BURN_PIN14_RX_PIN               GPIO_Pin_11
#define BURN_PIN14_RX_GPIO              GPIOC

#define BURN_PIN15_GPIO3_PIN            GPIO_Pin_0
#define BURN_PIN15_GPIO3_GPIO           GPIOA

#define BURN_PIN16_GPIO2_PIN            GPIO_Pin_1
#define BURN_PIN16_GPIO2_GPIO           GPIOA    

#define BURN_PIN_19_20_POW_3V_PIN       GPIO_Pin_3
#define BURN_PIN_19_20_POW_3V_GPIO      GPIOA

#endif




//与机台交互的接口
#ifndef  _MACHINE_BURN_INTERFACE_
//烧录开始
#define MACHINE_BURN_START_PIN      GPIO_Pin_1
#define MACHINE_BURN_START_GPIO     GPIOE
//烧录成功
#define MACHINE_BURN_OK_PIN         GPIO_Pin_8
#define MACHINE_BURN_OK_GPIO        GPIOB
//烧录失败
#define MACHINE_BURN_NG_PIN         GPIO_Pin_9   
#define MACHINE_BURN_NG_GPIO        GPIOB
//烧录中
#define MACHINE_BURN_ON_PIN         GPIO_Pin_0
#define MACHINE_BURN_ON_GPIO        GPIOE
#endif


//指示灯
#ifndef _STATUS_BURN_LED_
//烧录成功
#define STATUS_BURN_OK_GLED_PIN     GPIO_Pin_5
#define STATUS_BURN_OK_GLED_GPIO    GPIOB
//烧录失败
#define STATUS_BURN_NG_RLED_PIN     GPIO_Pin_2   
#define STATUS_BURN_NG_RLED_GPIO    GPIOD
//烧录中
#define STATUS_BURN_ON_BLED_PIN     GPIO_Pin_3
#define STATUS_BURN_ON_BLED_GPIO    GPIOD
#endif


//第三方烧录器
#ifndef _THIRD_PARTY_BURNER_INTERFACE_
#define THIRD_PARTY_BURN_START_PIN  GPIO_Pin_6
#define THIRD_PARTY_BURN_START_GPIO GPIOE
//烧录成功
#define THIRD_PARTY_BURN_OK_PIN     GPIO_Pin_3
#define THIRD_PARTY_BURN_OK_GPIO    GPIOE
//烧录失败
#define THIRD_PARTY_BURN_NG_PIN     GPIO_Pin_4 
#define THIRD_PARTY_BURN_NG_GPIO    GPIOE
//烧录中
#define THIRD_PARTY_BURN_ON_PIN     GPIO_Pin_5
#define THIRD_PARTY_BURN_ON_GPIO    GPIOE
#endif


//wifi 模块
#define IOT_WIFI_MODULE_RST_PIN     GPIO_Pin_1
#define IOT_WIFI_MODULE_RST_GPIO    GPIOB

#define IOT_WIFI_MODULE_POW_PIN     GPIO_Pin_3
#define IOT_WIFI_MODULE_POW_GPIO    GPIOC



//外部的两个按键 这个目前打算拿来当开始用
#define TOOL_LEFT_KEY2_PIN          GPIO_Pin_4
#define TOOL_LEFT_KEY2_GPIO         GPIOB

//目前打算拿KEY1当切换界面用 
#define TOOL_RIGHT_KEY1_PIN         GPIO_Pin_3
#define TOOL_RIGHT_KEY1_GPIO        GPIOB

#endif

