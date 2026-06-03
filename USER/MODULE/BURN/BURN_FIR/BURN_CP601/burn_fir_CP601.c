#include "burn_fir_CP601.h"
#include "burn_module.h"
#include "sys_data.h"
#include "debug.h"
#include "mach_itfa.h"

extern bool burn_fir_end;
extern bool burn_license_end;
extern bool burn_rollcode_end;
static volatile uint8_t s_burn_CP601_init_sign = 0;

void prvCP601_InitInfo(void)
{
	if(s_burn_CP601_init_sign == 0)
	{
		//设置IO
		TRACE_WP("prvCP601_InitInfo\r\n");
		
		vGpioSetDefaultTallGpioModeOutPut(BURN_PIN12_BOOT_GPIO,BURN_PIN12_BOOT_PIN);  	//烧录板供电
		vGpioSetGpioModeOutPut(BURN_PIN_19_20_POW_3V_GPIO,BURN_PIN_19_20_POW_3V_PIN);  	//RF测试板供电
		
		s_burn_CP601_init_sign = 1;	
		IWDG_Enable();       //使能看门狗
	}
}

void prvCP601_BurnStart(void)
{
	if(xSysDataJudgeBurnResultState(BURN_STATE_START) == 1)
	{
		TRACE_WP("prvCP601_BurnStart\r\n");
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

void prvBurnCP601_FirHandle(void)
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

void xBurnCP601FirHandle(void)
{
		prvCP601_InitInfo();
		prvCP601_BurnStart();
		prvBurnCP601_FirHandle();
}