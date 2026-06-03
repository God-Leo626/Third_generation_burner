#include  "gpio.h"

/**
 * 设置IO为输出 默认为低电平输出
*/
void vGpioSetGpioModeOutPut(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN)
{
    GPIO_InitTypeDef gpio_config_struct;
    gpio_config_struct.GPIO_Pin = INPUT_PIN;
    gpio_config_struct.GPIO_Mode = GPIO_Mode_OUT;
    gpio_config_struct.GPIO_Speed = GPIO_High_Speed;
    gpio_config_struct.GPIO_OType = GPIO_OType_PP;
    gpio_config_struct.GPIO_PuPd = GPIO_PuPd_DOWN; 
    GPIO_Init(INPUT_GPIO,&gpio_config_struct);
}

/**
 * 设置IO为输出 默认为高电平输出
*/
void vGpioSetDefaultTallGpioModeOutPut(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN)
{
	  GPIO_InitTypeDef gpio_config_struct;
    gpio_config_struct.GPIO_Pin = INPUT_PIN;
    gpio_config_struct.GPIO_Mode = GPIO_Mode_OUT;
    gpio_config_struct.GPIO_Speed = GPIO_High_Speed;
    gpio_config_struct.GPIO_OType = GPIO_OType_PP;
    gpio_config_struct.GPIO_PuPd = GPIO_PuPd_UP; 
    GPIO_Init(INPUT_GPIO,&gpio_config_struct);
}

/**
 * 设置IO为输入 浮空
*/
void vGpioSetGpioModeIntPut(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN)
{
    GPIO_InitTypeDef gpio_config_struct;
    gpio_config_struct.GPIO_Pin = INPUT_PIN;
    gpio_config_struct.GPIO_Mode = GPIO_Mode_IN;
    gpio_config_struct.GPIO_Speed = GPIO_High_Speed;
    gpio_config_struct.GPIO_PuPd = GPIO_PuPd_NOPULL; 
    GPIO_Init(INPUT_GPIO,&gpio_config_struct);
}


void vGpioSetGpioModeIntPutPuPdUP(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN)
{
    GPIO_InitTypeDef gpio_config_struct;
    gpio_config_struct.GPIO_Pin = INPUT_PIN;
    gpio_config_struct.GPIO_Mode = GPIO_Mode_IN;
    gpio_config_struct.GPIO_Speed = GPIO_High_Speed;
    gpio_config_struct.GPIO_PuPd = GPIO_PuPd_UP; 
    GPIO_Init(INPUT_GPIO,&gpio_config_struct);  
}

void vGpioSetGpioModeIntPutPuPdDOWN(GPIO_TypeDef* INPUT_GPIO, uint32_t INPUT_PIN)
{
    GPIO_InitTypeDef gpio_config_struct;
    gpio_config_struct.GPIO_Pin = INPUT_PIN;
    gpio_config_struct.GPIO_Mode = GPIO_Mode_IN;
    gpio_config_struct.GPIO_Speed = GPIO_High_Speed;
    gpio_config_struct.GPIO_PuPd = GPIO_PuPd_DOWN; 
    GPIO_Init(INPUT_GPIO,&gpio_config_struct);  
}