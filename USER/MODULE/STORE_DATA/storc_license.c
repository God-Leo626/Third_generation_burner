/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-12 10:32:06
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-10-31 15:07:45
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\storc_license.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#include "store_head.h"

void vStoreLicenseEepromMyTest(void)
{
  	uint8_t	ret,i;

	data_load_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_LICENSE_ADDR;
	data_load_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_LICENSE_ADDR;

	data_load_info.upgrade_file_len = 99999;
	data_load_info.upgrade_check_sum = 0x123456;
	strcpy(data_load_info.file_des_info , "ce shi gong dan ");

	xEepromAt24cWriteBuf( (uint8_t *)&data_load_info,EEPEOM_STORE_LICENSE_ADDR , sizeof(DATAFILE_FLASH_BURN_INFO_LOAD));
}



void vStoreLicenseInEeprom(void)
{
  	uint8_t	ret,i;

	data_load_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_LICENSE_ADDR;
	data_load_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_LICENSE_ADDR;

	TRACE_WP_ALL("data_read_flash CHECK error\r\n");
		
	TRACE_WP_ALL("data_load_info.check_start = %x\r\n",data_load_info.check_start);	
	TRACE_WP_ALL("data_load_info.upgrade_file_len = %x\r\n",data_load_info.upgrade_file_len);	
	TRACE_WP_ALL("data_load_info.upgrade_check_sum = %x\r\n",data_load_info.upgrade_check_sum);
	TRACE_WP_ALL("data_load_info.check_end = %x\r\n",data_load_info.check_end);
	for ( i = 0; i < 64; i++)
	{
		TRACE_WP_ALL("data_load_info.file_des_info[%d] = %02x\r\n",i,data_load_info.file_des_info[i]);	
	}

	xEepromAt24cWriteBuf( (uint8_t *)&data_load_info,EEPEOM_STORE_LICENSE_ADDR , sizeof(DATAFILE_FLASH_BURN_INFO_LOAD));
}


uint8_t xStoreFirReadDataInfoForEeprom(void)
{
  	uint8_t	ret,i;
	if(xSysDataGetDataBurnFlag() == NO_NEED_WRITE_LICENSE)
	{
		TRACE_WP_ALL("NO NEED WRITE DATA");
		return  RESULT_SUCCESS;	
	}

	xEepromAt24cReadBuf( (uint8_t *)&data_load_info,EEPEOM_STORE_LICENSE_ADDR , sizeof(DATAFILE_FLASH_BURN_INFO_LOAD));
	
	// Flash lamp Success
	if( ( data_load_info.check_start == MCU_INFO_CHECH_START + EEPEOM_STORE_LICENSE_ADDR ) && (data_load_info.check_end == MCU_INFO_CHECH_END + EEPEOM_STORE_LICENSE_ADDR)  )
	{
		// 数据获取成功		
		TRACE_WP_ALL("data_read_flash file len=%d,check=%04X\r\n",data_load_info.upgrade_file_len,data_load_info.upgrade_check_sum);
		return  RESULT_SUCCESS;
	}
	else
	{
		// 数据异常
		TRACE_WP_ALL("data_read_flash CHECK error\r\n");	
		TRACE_WP_ALL("data_load_info.check_start = %x\r\n",data_load_info.check_start);	
		TRACE_WP_ALL("data_load_info.upgrade_file_len = %x\r\n",data_load_info.upgrade_file_len);	
		TRACE_WP_ALL("data_load_info.upgrade_check_sum = %x\r\n",data_load_info.upgrade_check_sum);
		TRACE_WP_ALL("data_load_info.check_end = %x\r\n",data_load_info.check_end);
	    for ( i = 0; i < 64; i++)
		{
			TRACE_WP_ALL("data_load_info.file_des_info[%d] = %02x\r\n",i,data_load_info.file_des_info[i]);	
		}
	}
	// 配置默认
	data_load_info.upgrade_check_sum = 0x00000001;
	data_load_info.upgrade_file_len = 0;
	return  RESULT_ERROR;
}


