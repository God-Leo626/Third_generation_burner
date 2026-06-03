/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-17 19:18:53
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-06-06 17:11:41
 * @FilePath: \1.third_generation_burner\PERIPH\SPI\spi.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#ifndef __SPI_H__
#define __SPI_H__

#include "stm32f4xx.h"
#include "tool_config.h"

#define FLASH_SPI                           SPI1
#define FLASH_SPI_CLK                       RCC_APB2Periph_SPI1
#define FLASH_SPI_CLK_INIT                  RCC_APB2PeriphClockCmd

#define FLASH_SPI_SCK_PIN                   GPIO_Pin_5            
#define FLASH_SPI_SCK_GPIO_PORT             GPIOA                       
#define FLASH_SPI_SCK_GPIO_CLK              RCC_AHB1Periph_GPIOA
#define FLASH_SPI_SCK_PINSOURCE             GPIO_PinSource5
#define FLASH_SPI_SCK_AF                    GPIO_AF_SPI1


#define FLASH_SPI_MISO_PIN                  GPIO_Pin_6                
#define FLASH_SPI_MISO_GPIO_PORT            GPIOA                  
#define FLASH_SPI_MISO_GPIO_CLK             RCC_AHB1Periph_GPIOA
#define FLASH_SPI_MISO_PINSOURCE            GPIO_PinSource6
#define FLASH_SPI_MISO_AF                   GPIO_AF_SPI1

#define FLASH_SPI_MOSI_PIN                  GPIO_Pin_7               
#define FLASH_SPI_MOSI_GPIO_PORT            GPIOA                     
#define FLASH_SPI_MOSI_GPIO_CLK             RCC_AHB1Periph_GPIOA
#define FLASH_SPI_MOSI_PINSOURCE            GPIO_PinSource7
#define FLASH_SPI_MOSI_AF                   GPIO_AF_SPI1






#define BURN_SPI                           SPI2
#define BURN_SPI_CLK                       RCC_APB1Periph_SPI2
#define BURN_SPI_CLK_INIT                  RCC_APB1PeriphClockCmd

#define BURN_SPI_SCK_PIN                   BURN_PIN5_SCK_PIN            
#define BURN_SPI_SCK_GPIO_PORT             BURN_PIN5_SCK_GPIO                       
#define BURN_SPI_SCK_GPIO_CLK              RCC_AHB1Periph_GPIOB
#define BURN_SPI_SCK_PINSOURCE             GPIO_PinSource13
#define BURN_SPI_SCK_AF                    GPIO_AF_SPI2


#define BURN_SPI_MISO_PIN                  BURN_PIN8_MISO_PIN                
#define BURN_SPI_MISO_GPIO_PORT            BURN_PIN8_MISO_GPIO                  
#define BURN_SPI_MISO_GPIO_CLK             RCC_AHB1Periph_GPIOB
#define BURN_SPI_MISO_PINSOURCE            GPIO_PinSource14
#define BURN_SPI_MISO_AF                   GPIO_AF_SPI2

#define BURN_SPI_MOSI_PIN                  BURN_PIN7_MOSI_PIN               
#define BURN_SPI_MOSI_GPIO_PORT            BURN_PIN7_MOSI_GPIO                     
#define BURN_SPI_MOSI_GPIO_CLK             RCC_AHB1Periph_GPIOB
#define BURN_SPI_MOSI_PINSOURCE            GPIO_PinSource15
#define BURN_SPI_MOSI_AF                   GPIO_AF_SPI2




void  vSpiInit(void);
void  vSpiSendData(uint8_t byte);
uint8_t  vSpiReadData(void);


//烧录的SPI
void  vSpiBurnInit(void);
void  vSpiBurnSendData(uint8_t byte);
uint8_t  vSpiBurnReadData(void);
#endif
