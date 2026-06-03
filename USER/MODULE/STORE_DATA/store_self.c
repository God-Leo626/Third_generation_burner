/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-12 10:31:51
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-04 17:14:17
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\store_fir.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "store_head.h"
#include "sys_data.h"

void vStoreSelfInEepromMyTest(void)
{
  	uint8_t	ret , i;
	burn_tool_self_save_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_SELF_ADDR;
	burn_tool_self_save_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_SELF_ADDR;
	strcpy(burn_tool_self_save_info.burn_chip_name,"BL602");
	burn_tool_self_save_info.burn_mode = MODE_IOT;
	burn_tool_self_save_info.burn_info_sign |=  (1 << NEED_BURN_FIR_SIGN);
	burn_tool_self_save_info.burn_info_sign |=  (1 << NEED_BURN_LICENSE_SIGN);
	xEepromAt24cWriteBuf( (uint8_t *)&burn_tool_self_save_info,EEPEOM_STORE_SELF_ADDR , sizeof(BURN_TOOL_SAVE_INFO));
}


void vStoreSelfInEeprom(void)
{
  	uint8_t	ret , i;
	burn_tool_self_save_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_SELF_ADDR;
	burn_tool_self_save_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_SELF_ADDR;

	if(strstr(burn_tool_self_save_info.burn_chip_name,"BL602") != NULL)
	{
		burn_tool_self_save_info.burn_support_chip = NOW_BURN_CHIP_BL602;
	}
	else if (strstr(burn_tool_self_save_info.burn_chip_name,"BL702") != NULL)
	{
		burn_tool_self_save_info.burn_support_chip = NOW_BURN_CHIP_BL702;
	}
	else if ((strstr(burn_tool_self_save_info.burn_chip_name,"25H08") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25F08") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"45DB08") != NULL)
		||(strstr(burn_tool_self_save_info.burn_chip_name,"25Q16") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25VQ16") != NULL)
	||(strstr(burn_tool_self_save_info.burn_chip_name,"25Q32") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25VQ32") != NULL)
	||(strstr(burn_tool_self_save_info.burn_chip_name,"25Q64") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25VQ64") != NULL)
	||(strstr(burn_tool_self_save_info.burn_chip_name,"25Q80") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25VQ80") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25S80") != NULL)
	||(strstr(burn_tool_self_save_info.burn_chip_name,"25Q128") != NULL)||(strstr(burn_tool_self_save_info.burn_chip_name,"25VQ128") != NULL)
	||(strstr(burn_tool_self_save_info.burn_chip_name,"25DF512") != NULL))
	{
		burn_tool_self_save_info.burn_support_chip = NOW_BURN_CHIP_FLASH;
	}
	else if (strstr(burn_tool_self_save_info.burn_chip_name,"AB2036A") != NULL)
	{
		burn_tool_self_save_info.burn_support_chip = NOW_BURN_CHIP_AB2036A;
	}
	

	TRACE_WP_ALL("burn_tool_self_save_info.burn_info_sign = %02x\r\n",burn_tool_self_save_info.burn_info_sign);	
	TRACE_WP_ALL("burn_tool_self_save_info.burn_chip_name = %s\r\n",burn_tool_self_save_info.burn_chip_name);
	TRACE_WP_ALL("burn_tool_self_save_info.burn_mode = %d\r\n",burn_tool_self_save_info.burn_mode);	

	xEepromAt24cWriteBuf( (uint8_t *)&burn_tool_self_save_info,EEPEOM_STORE_SELF_ADDR , sizeof(BURN_TOOL_SAVE_INFO));
}



uint8_t xStoreSelfReadInformaInfoForEeprom(void)
{
  	uint8_t	ret,i;
	uint32_t eeprom_result = 0; 
	eeprom_result = xEepromAt24cReadBuf( (uint8_t *)&burn_tool_self_save_info,EEPEOM_STORE_SELF_ADDR , sizeof(BURN_TOOL_SAVE_INFO));

	if(eeprom_result != 0)
	{
		return eeprom_result;
	}		
	// Flash lamp Success
	if( ( burn_tool_self_save_info.check_start == MCU_INFO_CHECH_START + EEPEOM_STORE_SELF_ADDR ) && (burn_tool_self_save_info.check_end == MCU_INFO_CHECH_END + EEPEOM_STORE_SELF_ADDR)  )
	{

		if (burn_tool_self_save_info.burn_chip_name == NULL )
		{
			TRACE_WP("ERROR burn_tool_self_save_info.burn_chip_name = NULL \r\n");
			return  RESULT_ERROR;
		}
		if (((burn_tool_self_save_info.burn_info_sign >> NEED_BURN_SIGN_END) != 0) ||  (burn_tool_self_save_info.burn_info_sign == 0))
		{
			
			TRACE_WP("ERROR burn_tool_self_save_info.burn_info_sign = %02x ERROR \r\n",burn_tool_self_save_info.burn_info_sign);
			return  RESULT_ERROR;
		}
		if ((burn_tool_self_save_info.burn_mode > MODE_END) ||  (burn_tool_self_save_info.burn_mode == 0))
		{
			
			TRACE_WP("ERROR burn_tool_self_save_info.burn_mode = %d ERROR \r\n",burn_tool_self_save_info.burn_mode);
			return  RESULT_ERROR;
		}

		TRACE_WP("SUCCESS burn_tool_self_save_info.burn_chip_name = %s \r\n",burn_tool_self_save_info.burn_chip_name);
		TRACE_WP("SUCCESS burn_tool_self_save_info.burn_info_sign = %02x \r\n",burn_tool_self_save_info.burn_info_sign);
		TRACE_WP("SUCCESS burn_tool_self_save_info.burn_mode = %d \r\n",burn_tool_self_save_info.burn_mode);
		return  RESULT_SUCCESS;
	}
	else
	{
		// 读取数据失败
		TRACE_WP("burn_read_flash CHECK error\r\n");		
		TRACE_WP("burn_tool_self_save_info.check_start = %04x\r\n",burn_tool_self_save_info.check_start);	
		TRACE_WP("burn_tool_self_save_info.check_end = %04x\r\n",burn_tool_self_save_info.check_end);
		memset(&burn_tool_self_save_info,0,sizeof(burn_tool_self_save_info));
	}
	return  RESULT_ERROR;
}


