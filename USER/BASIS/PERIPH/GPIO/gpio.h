/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-16 14:12:19
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-04-16 16:42:46
 * @FilePath: \1.third_generation_burner\PERIPH\GPIO\gpio.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __GPIO_H__
#define __GPIO_H__

#include  "stm32f4xx_gpio.h"









/**
 * 设置IO为输出 默认为低电平输出
*/
void vGpioSetGpioModeOutPut(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN);

/**
 * 设置IO为输出 默认为高电平输出
*/
void vGpioSetDefaultTallGpioModeOutPut(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN);

/**
 * 设置IO为输入 浮空
*/
void vGpioSetGpioModeIntPut(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN);

/**
 * 设置IO为输入 上拉
*/
void vGpioSetGpioModeIntPutPuPdUP(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN);

/**
 * 设置IO为输入 下拉
*/
void vGpioSetGpioModeIntPutPuPdDOWN(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN);

#endif
