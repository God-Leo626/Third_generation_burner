/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-12 10:31:51
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-11-18 09:58:40
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\store_fir.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "store_head.h"
#include "sys_data.h"



void vStoreFirInEepromMyTest(void)
{
  	uint8_t	ret , i;
	burn_load_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_FIR_ADDR;
	burn_load_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_FIR_ADDR;


	burn_load_info.upgrade_file_len = 112233;
	burn_load_info.upgrade_check_sum = 0xDA5D94;
	burn_load_info.actual_file_len = 0x222222;	
	burn_load_info.fir_check_sign = 0x50;
	burn_load_info.soft_uart_flag = 0x51;


	for ( i = 0; i < 64; i++)
	{
		burn_load_info.file_des_sha256[i] = 0x11;	
	}


	strcpy(burn_load_info.file_des_info,"THIS IS A TEST FIR STORE  12312312312312312312312312313123123");	

	xEepromAt24cWriteBuf( (uint8_t *)&burn_load_info,EEPEOM_STORE_FIR_ADDR , sizeof(BURNFILE_FLASH_BURN_INFO_LOAD));
}





void vStoreFirInEeprom(void)
{
  	uint8_t	ret , i;
	burn_load_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_FIR_ADDR;
	burn_load_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_FIR_ADDR;

	TRACE_WP_ALL("burn_load_info.check_start = %04x\r\n",burn_load_info.check_start);	
	TRACE_WP_ALL("burn_load_info.upgrade_file_len = %04x\r\n",burn_load_info.upgrade_file_len);	
	TRACE_WP_ALL("burn_load_info.upgrade_check_sum = %04x\r\n",burn_load_info.upgrade_check_sum);
	TRACE_WP_ALL("burn_load_info.actual_file_len = %04x\r\n",burn_load_info.actual_file_len);	
	TRACE_WP_ALL("burn_load_info.fir_check_sign = %04x\r\n",burn_load_info.fir_check_sign);
	TRACE_WP_ALL("burn_load_info.soft_uart_flag = %04x\r\n",burn_load_info.soft_uart_flag);
	TRACE_WP_ALL("burn_load_info.check_end = %04x\r\n",burn_load_info.check_end);

	for ( i = 0; i < 64; i++)
	{
		TRACE_WP_ALL("burn_load_info.file_des_sha256[%d] = %02x\r\n",i,burn_load_info.file_des_sha256[i]);	
	}
	
	TRACE_WP_ALL("burn_load_info.file_des_info = %s\r\n",burn_load_info.file_des_info);	
	
	xEepromAt24cWriteBuf( (uint8_t *)&burn_load_info,EEPEOM_STORE_FIR_ADDR , sizeof(BURNFILE_FLASH_BURN_INFO_LOAD));
}


uint8_t xStoreFirReadFirInfoForEeprom(void)
{
  	uint8_t	ret,i;
	uint32_t eeprom_result = 0; 
	eeprom_result = xEepromAt24cReadBuf( (uint8_t *)&burn_load_info,EEPEOM_STORE_FIR_ADDR , sizeof(BURNFILE_FLASH_BURN_INFO_LOAD));

	if(eeprom_result != 0)
	{
		return eeprom_result;
	}		
	// Flash lamp Success
	if( ( burn_load_info.check_start == MCU_INFO_CHECH_START  + EEPEOM_STORE_FIR_ADDR) && (burn_load_info.check_end == MCU_INFO_CHECH_END  + EEPEOM_STORE_FIR_ADDR)  )
	{
		TRACE_WP("read_data_burn_flag =%02X\r\n",burn_load_info.fir_check_sign);
		switch (burn_load_info.fir_check_sign)
		{
			//sha256
			case 0x50:
			{
				for(i=0;i<32;i++)
				{
					TRACE_WP("%02X",burn_load_info.file_des_sha256[i] );	
				}
			}
			break;
			//校验和
			case 0xA0:
				TRACE_WP("checksum %02X \r\n",s_burn_fir.receive_checksum );
			break;

			default:
				TRACE_WP("read_data_burn_flag ERROR \r\n");
			return  RESULT_ERROR;
		}
		TRACE_WP("SOFT UART=%02X,%d\r\n",burn_load_info.soft_uart_flag);
		TRACE_WP("burn_read_flash file len=%d,check=%04X,actual len=%d\r\n",burn_load_info.upgrade_file_len,burn_load_info.upgrade_check_sum,burn_load_info.actual_file_len);
		TRACE_WP("SHA256::");
		TRACE_WP("\r\n");		
		return  RESULT_SUCCESS;
	}
	else
	{
		// 读取数据失败
		TRACE_WP_ALL("burn_read_flash CHECK error\r\n");		
		TRACE_WP_ALL("burn_load_info.check_start = %04x\r\n",burn_load_info.check_start);	
		TRACE_WP_ALL("burn_load_info.upgrade_file_len = %04x\r\n",burn_load_info.upgrade_file_len);	
		TRACE_WP_ALL("burn_load_info.upgrade_check_sum = %04x\r\n",burn_load_info.upgrade_check_sum);
		TRACE_WP_ALL("burn_load_info.actual_file_len = %04x\r\n",burn_load_info.actual_file_len);	
		TRACE_WP_ALL("burn_load_info.fir_check_sign = %04x\r\n",burn_load_info.fir_check_sign);
		TRACE_WP_ALL("burn_load_info.soft_uart_flag = %04x\r\n",burn_load_info.soft_uart_flag);
		TRACE_WP_ALL("burn_load_info.check_end = %04x\r\n",burn_load_info.check_end);

	    for ( i = 0; i < 64; i++)
		{
			TRACE_WP_ALL("burn_load_info.file_des_sha256[%d] = %02x\r\n",i,burn_load_info.file_des_sha256[i]);	
		}
	    for ( i = 0; i < 64; i++)
		{
			TRACE_WP_ALL("burn_load_info.file_des_info[%d] = %02x\r\n",i,burn_load_info.file_des_info[i]);	
		}
	}

	// 配置默认
	burn_load_info.upgrade_check_sum = 0x00000001;
	burn_load_info.upgrade_file_len = 0;
	return  RESULT_ERROR;
}


