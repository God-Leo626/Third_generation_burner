/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-16 10:28:53
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-05-17 13:56:57
 * 烧录状态指示灯
 */
#include "usis_staburn_led.h"
#include "tool_config.h"
#include "sys_data.h"

/**
 * 初始化灯
*/
void vUsisStaburnLedInitGpio(void)
{
    vGpioSetGpioModeOutPut(STATUS_BURN_OK_GLED_GPIO,STATUS_BURN_OK_GLED_PIN);
    vGpioSetGpioModeOutPut(STATUS_BURN_NG_RLED_GPIO,STATUS_BURN_NG_RLED_PIN);
    vGpioSetGpioModeOutPut(STATUS_BURN_ON_BLED_GPIO,STATUS_BURN_ON_BLED_PIN);
}


/**
 * 开灯
*/
void PrvLedOn(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
   GPIO_ResetBits(GPIOx,GPIO_Pin);
}

/**
 * 关灯
*/
void PrvLedOff(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
   GPIO_SetBits(GPIOx,GPIO_Pin);
}


/**
 * 设置灯的状态
*/
void vUsisStaburnLedSetStatus(BURN_RUN_STATUS input_status)
{
   BURN_RUN_STATUS status = input_status;
   switch (status)
   {
        case RUN_STATUS_SUCCESS:
        {
            PrvLedOn(STATUS_BURN_OK_GLED_GPIO,STATUS_BURN_OK_GLED_PIN);
            PrvLedOff(STATUS_BURN_NG_RLED_GPIO,STATUS_BURN_NG_RLED_PIN);  
            PrvLedOff(STATUS_BURN_ON_BLED_GPIO,STATUS_BURN_ON_BLED_PIN); 
        }
        break;

        case RUN_STATUS_ERROR:
        {
            PrvLedOff(STATUS_BURN_OK_GLED_GPIO,STATUS_BURN_OK_GLED_PIN);
            PrvLedOn(STATUS_BURN_NG_RLED_GPIO,STATUS_BURN_NG_RLED_PIN);  
            PrvLedOff(STATUS_BURN_ON_BLED_GPIO,STATUS_BURN_ON_BLED_PIN); 
        }
        break;

        case RUN_STATUS_BUSY:
        {
            PrvLedOff(STATUS_BURN_OK_GLED_GPIO,STATUS_BURN_OK_GLED_PIN);
            PrvLedOff(STATUS_BURN_NG_RLED_GPIO,STATUS_BURN_NG_RLED_PIN);  
            PrvLedOn(STATUS_BURN_ON_BLED_GPIO,STATUS_BURN_ON_BLED_PIN); 
        }
        break;

        default:
        break;
   }
}
