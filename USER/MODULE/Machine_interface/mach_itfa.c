/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-16 14:53:35
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-22 14:53:57
 * @FilePath: \1.third_generation_burner\USER\MODULE\Machine_interface\mach_itfa.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#include "mach_itfa.h"


void vMachItfaInit(void)
{
    vGpioSetDefaultTallGpioModeOutPut(MACHINE_BURN_OK_GPIO,MACHINE_BURN_OK_PIN);
    vGpioSetDefaultTallGpioModeOutPut(MACHINE_BURN_NG_GPIO,MACHINE_BURN_NG_PIN);
    vGpioSetDefaultTallGpioModeOutPut(MACHINE_BURN_ON_GPIO,MACHINE_BURN_ON_PIN);
    vGpioSetGpioModeIntPutPuPdUP(MACHINE_BURN_START_GPIO,MACHINE_BURN_START_PIN);
    vGpioSetGpioModeIntPutPuPdUP(TOOL_LEFT_KEY2_GPIO,TOOL_LEFT_KEY2_PIN);
    vGpioSetGpioModeIntPutPuPdUP(TOOL_RIGHT_KEY1_GPIO,TOOL_RIGHT_KEY1_PIN);
}


//一个按键的触发函数
uint8_t  xMachItfaJustStartSignal(uint8_t input_ms_time_tick)
{
    static uint8_t just_nums = 0;
    uint8_t just_time_tick = 0 , i = 0;
    just_time_tick = (input_ms_time_tick >= START_SIGNAL_TRIGGER_TIME )? (START_SIGNAL_TRIGGER_TIME): input_ms_time_tick;
 
    if( (GPIO_ReadInputDataBit(MACHINE_BURN_START_GPIO,MACHINE_BURN_START_PIN) == TRIGGER_LEVEL_OF_START_SIGNAL) ||
        (GPIO_ReadInputDataBit(TOOL_LEFT_KEY2_GPIO,TOOL_LEFT_KEY2_PIN) == TRIGGER_LEVEL_OF_START_SIGNAL)
      )
    {
        just_nums++;
    }
    else
    {
        if(just_nums > START_SIGNAL_TRIGGER_TIME/just_time_tick)   
        {
            just_nums = 0;
            return RESULT_SUCCESS;
        }
        just_nums = 0;
    }

    return RESULT_OTHER;
}


uint8_t  xMachItfaCheckSwitch(uint8_t input_ms_time_tick)
{
    static uint8_t just_switch_nums = 0;
    uint8_t just_time_tick = 0;
    just_time_tick = (input_ms_time_tick >= START_SIGNAL_TRIGGER_TIME )? (START_SIGNAL_TRIGGER_TIME): input_ms_time_tick;
    if(GPIO_ReadInputDataBit(TOOL_RIGHT_KEY1_GPIO,TOOL_RIGHT_KEY1_PIN) == TRIGGER_LEVEL_OF_START_SIGNAL)
    {
        just_switch_nums++;
    }
    else
    {
        if(just_switch_nums > START_SIGNAL_TRIGGER_TIME/just_time_tick)   
        {
            just_switch_nums = 0;
            return RESULT_SUCCESS;
        }
        just_switch_nums = 0;
        
    }
    return RESULT_OTHER;
}






void vMachItfaSetBootModeWork(void)
{
    GPIO_ResetBits(BURN_PIN12_BOOT_GPIO,BURN_PIN12_BOOT_PIN);
}
void vMachItfaSetBootModeBurn(void)
{
    GPIO_SetBits(BURN_PIN12_BOOT_GPIO,BURN_PIN12_BOOT_PIN);
}


void vMachItfaSetRstL(void)
{
    GPIO_ResetBits(BURN_PIN9_RST_GPIO,BURN_PIN9_RST_PIN);
}
void vMachItfaSetRstH(void)
{
    GPIO_SetBits(BURN_PIN9_RST_GPIO,BURN_PIN9_RST_PIN);
}


void vMachItfa5VPowOn(void)
{
    GPIO_SetBits(BURN_PIN1_2_POW_5V_GPIO,BURN_PIN1_2_POW_5V_PIN);
}
void vMachItfa5VPowOff(void)
{
    GPIO_ResetBits(BURN_PIN1_2_POW_5V_GPIO,BURN_PIN1_2_POW_5V_PIN);
}


void vMachItfa3VPowOn(void)
{
    GPIO_SetBits(BURN_PIN_19_20_POW_3V_GPIO,BURN_PIN_19_20_POW_3V_PIN);
}
void vMachItfa3VPowOff(void)
{
    GPIO_ResetBits(BURN_PIN_19_20_POW_3V_GPIO,BURN_PIN_19_20_POW_3V_PIN);
}


void vMachItfaSetBurnStateInfo(BURN_RUN_STATUS input_run_status)
{
    switch (input_run_status)
    {
        case RUN_STATUS_SUCCESS:
        {
            GPIO_ResetBits(MACHINE_BURN_OK_GPIO,MACHINE_BURN_OK_PIN);
            GPIO_SetBits(MACHINE_BURN_NG_GPIO,MACHINE_BURN_NG_PIN);
            GPIO_SetBits(MACHINE_BURN_ON_GPIO,MACHINE_BURN_ON_PIN);
        }
        break;

        case RUN_STATUS_ERROR:
        {
            GPIO_SetBits(MACHINE_BURN_OK_GPIO,MACHINE_BURN_OK_PIN);
            GPIO_ResetBits(MACHINE_BURN_NG_GPIO,MACHINE_BURN_NG_PIN);
            GPIO_SetBits(MACHINE_BURN_ON_GPIO,MACHINE_BURN_ON_PIN);
        }
        break;

        case RUN_STATUS_BUSY:
        {
            GPIO_SetBits(MACHINE_BURN_OK_GPIO,MACHINE_BURN_OK_PIN);
            GPIO_SetBits(MACHINE_BURN_NG_GPIO,MACHINE_BURN_NG_PIN);
            GPIO_ResetBits(MACHINE_BURN_ON_GPIO,MACHINE_BURN_ON_PIN);
        }
        break;
        default:
            break;
    }
}
