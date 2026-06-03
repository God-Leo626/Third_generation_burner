/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-17 09:59:59
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-03-28 14:43:28
 * @FilePath: \1.third_generation_burner\PERIPH\USART\usart.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __USART__H__
#define __USART__H__

#include "stm32f4xx.h"
#include "stm32f4xx_dma.h"

//调试串口
void vUsart1DubugInit(uint32_t bound);
void vUsart1DubugDeInit(void);

//wifi模块串口
void vUsart3WifiInit(uint32_t bound);
void vUsart3WifiDeInit(void);
void vUsart3Special_AFInit(uint32_t bound);
void vUsart3Special_AFDeInit(void);
void uart_extern_Special_burn_usart3_tx_buf(uint8_t * p_tx_buf, uint16_t len );

//芯片通讯外部串口
void VUuart4BurnInit(uint32_t bound);
void VUuart4BurnDeInit(void);
void VUuart4RF_TestInit(uint32_t bound);
void VUuart4RF_TestDeInit(void);
void uart_extern_burn_and_at_uart_tx_buf(uint8_t * p_tx_buf, uint16_t len );
void  uart_extern_seng_0x55(void);

void usart2_init(u32 bound);
void vUsar2tDisable(void);

void  vUsart1DubugDmaInit(uint8_t *seng_buf);
void vUsart1DubugDmaSendData(uint8_t *send_buffer , uint32_t nSendCount);

#endif
