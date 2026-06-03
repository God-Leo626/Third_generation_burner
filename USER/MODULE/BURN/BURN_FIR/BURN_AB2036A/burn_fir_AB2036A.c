#include "burn_fir_AB2036A.h"
#include "burn_module.h"
#include "sys_data.h"
#include "debug.h"
#include "mach_itfa.h"

extern bool burn_fir_end;
extern bool burn_license_end;
static volatile uint8_t s_burn_AB2036A_init_sign = 0;

void prvAB2036A_InitInfo(void)
{
	if(s_burn_AB2036A_init_sign == 0)
	{
		//设置IO
		TRACE_WP("prvAB2036A_InitInfo\r\n");
		vGpioSetGpioModeIntPut(BURN_PIN15_GPIO3_GPIO,BURN_PIN15_GPIO3_PIN);   //NG
		vGpioSetGpioModeIntPut(BURN_PIN16_GPIO2_GPIO,BURN_PIN16_GPIO2_PIN);   //BUSY
		vGpioSetGpioModeIntPut(BURN_PIN13_GPIO1_GPIO,BURN_PIN13_GPIO1_PIN);   //OK
		vGpioSetDefaultTallGpioModeOutPut(BURN_PIN12_BOOT_GPIO,BURN_PIN12_BOOT_PIN);  //控制脱机烧录
		vGpioSetGpioModeOutPut(BURN_PIN_19_20_POW_3V_GPIO,BURN_PIN_19_20_POW_3V_PIN);  //供电
		//初始化串口
		s_burn_AB2036A_init_sign = 1;	
		IWDG_Enable();       //使能看门狗
	}
}

void prvAB2036A_BurnStart(void)
{
	if(xSysDataJudgeBurnResultState(BURN_STATE_START) == 1)
	{
		TRACE_WP("prvAB2036A_BurnStart\r\n");
		vMachItfa3VPowOff();
		vMachItfaSetBootModeWork();
//		VUuart4BurnDeInit();
		vTaskDelay(100);
//		VUuart4BurnInit(115200);
		vMachItfaSetBootModeBurn();
		vSysDataSetBurnResultState(BURN_STATE_BUSY);
		prvTestBurnBeginDisBarState(BURN_FIR_SIGN_BOOTLOAD_SYNC);
		//供电，机台指示灯，串口
	}
}

void prvBurnAB2036A_FirHandle(void)
{
	if(GPIO_ReadInputDataBit(BURN_PIN13_GPIO1_GPIO,BURN_PIN13_GPIO1_PIN) == 1) //OK
	{
		TRACE_WP("Firmware_burn_success\r\n");
		prvTestBurnBeginDisBarState(BURN_FIR_SIGN_GET_CHIP_INFO);
		
		prvCleanIspAnalysis();	
		prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_GET_LICENSE);
		VUuart4BurnDeInit();
		vTaskDelay(100);
		VUuart4BurnInit(115200);
		vMachItfa3VPowOn();
		burn_fir_end = 1;
		burn_license_end = 0;
		vSysDataSetBurnChipLog((uint8_t *) "固件烧录成功\n");
		
		//vSysDataSetBurnResultState(BURN_STATE_SUCCESS);
	}
	else if(GPIO_ReadInputDataBit(BURN_PIN16_GPIO2_GPIO,BURN_PIN16_GPIO2_PIN) == 1) //BUSY
	{
		TRACE_WP("*\r\n");
		vTaskDelay(100);
	}
	else if(GPIO_ReadInputDataBit(BURN_PIN15_GPIO3_GPIO,BURN_PIN15_GPIO3_PIN) == 1) //NG
	{
		TRACE_WP("Firmware_burn_error\r\n");
		
		prvTestBurnBeginDisBarState(BURN_FIR_SIGN_GET_CHIP_INFO);
		vModuleBurnFirClearFifo();
		prvCleanIspAnalysis();	
		
		vMachItfa3VPowOff();
		vSysDataSetBurnChipLog((uint8_t *) "固件烧录失败\n");
		vSysDataSetBurnResultState(BURN_STATE_ERROR);
	}
	else
	{
		TRACE_WP("@\r\n");
		vTaskDelay(100);
	}
}

void xBurnAB2036AFirHandle(void)
{
		prvAB2036A_InitInfo();
		prvAB2036A_BurnStart();
		prvBurnAB2036A_FirHandle();
}