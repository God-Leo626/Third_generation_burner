/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-19 14:38:53
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-10-30 11:21:29
 * @FilePath: \1.third_generation_burner\PERIPH\IIC\iic.h
 * @Description: iic 的 .h文件
 */
#ifndef __SYS_IIC_H__
#define __SYS_IIC_H__
#include "stm32f4xx.h"


#define EEPROM_I2C                          I2C1
#define EEPROM_I2C_CLK                      RCC_APB1Periph_I2C1
#define EEPROM_I2C_CLK_INIT					RCC_APB1PeriphClockCmd

#define EEPROM_I2C_SCL_PIN                  GPIO_Pin_6                 
#define EEPROM_I2C_SCL_GPIO_PORT            GPIOB                       
#define EEPROM_I2C_SCL_GPIO_CLK             RCC_AHB1Periph_GPIOB
#define EEPROM_I2C_SCL_SOURCE               GPIO_PinSource6
#define EEPROM_I2C_SCL_AF                   GPIO_AF_I2C1

#define EEPROM_I2C_SDA_PIN                  GPIO_Pin_7                  
#define EEPROM_I2C_SDA_GPIO_PORT            GPIOB                       
#define EEPROM_I2C_SDA_GPIO_CLK             RCC_AHB1Periph_GPIOB
#define EEPROM_I2C_SDA_SOURCE               GPIO_PinSource7
#define EEPROM_I2C_SDA_AF                   GPIO_AF_I2C1

void vIicInit(uint32_t I2C_Speed,uint16_t I2C_OwnAddress1);

#endif

