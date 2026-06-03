/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-06 10:40:39
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-11-23 17:33:45
 * @FilePath: \1.third_generation_burner\USER\TASK\STORE\store_task.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "store_task.h"
#include "debug.h"
#include "sys_data.h"
#include "store_head.h"
#include "W25_Flash.h"

TaskHandle_t  p_head_store_task = NULL;



void vStoreTaskReadToolChipId(void)
{
	uint32_t chip_id = 0;
	uint32_t cpu_id[3] = {0};

	cpu_id[0] = *(vu32*)(0x1fff7a10);
	cpu_id[1] = *(vu32*)(0x1FFF7A14);
	cpu_id[2] = *(vu32*)(0x1FFF7A18);
	chip_id  = ( cpu_id[0]>>1 )+( cpu_id[1]>>2 )+( cpu_id[2]>>3 );
	TRACE_WP("chip_id = 0x%X",chip_id);
	vSysDataSetChipId (chip_id);
}


uint8_t xStoreTaskCheckBurnInFlash(void)
{
	uint32_t read_check_sum = 0, i = 0;

	read_check_sum = xW25ReadDataCheckSum(FLASH_ID_BURN,burn_load_info.upgrade_file_len);
	burn_load_info.upgrade_check_sum = read_check_sum;
	if( read_check_sum != burn_load_info.upgrade_check_sum )
	{
		TRACE_WP("#######ERROR  get file check read=%04X,flash=%04X#######\r\n",read_check_sum , burn_load_info.upgrade_check_sum);
		return RESULT_ERROR;
	}
	else
	{
		TRACE_WP("!!!!!!SUCCESS spi flash is OK ,file check read=%04X,flash=%04X!!!\r\n",
				read_check_sum , burn_load_info.upgrade_check_sum);
		
		// // 设置burn 文件参数
		// system_run_ram.bl_eflash_compress_file_len = burn_load_info.upgrade_file_len;
		// system_run_ram.bl_eflash_check_sum = burn_load_info.upgrade_check_sum;
		// system_run_ram.bl_eflash_actual_file_len = burn_load_info.actual_file_len;

		TRACE_WP("Burn File Sha256::")
		for(i=0;i<32;i++)
		{
			//system_run_ram.bl_eflash_sha256[i] = burn_load_info.file_des_sha256[i];
			TRACE_WP("%02X",burn_load_info.file_des_sha256[i]);
		}
		TRACE_WP("\r\n");
		
		TRACE_WP("Burn FILE compress len=%d,actual len=%d,check_sum=%08X\r\n", burn_load_info.upgrade_file_len , 
				burn_load_info.actual_file_len, burn_load_info.upgrade_check_sum);	
	}
	return RESULT_SUCCESS;
}






uint8_t xStoreTaskCheckDataInFlash(void)
{
	uint32_t read_check_sum = 0, i = 0;

	data_info_file_extern_data_info_boot_record();
	
		// 怕的是否存在可用data info
	if(xSysDataGetLicenseRecordNowUsed() >= xSysDataGetLicenseTotalCount() )
	{
		if(xSysDataGetDataBurnFlag())
		{
			TRACE_WP("ERROR AT FILE IS ALL USED %d\r\n",xSysDataGetDataBurnFlag());
			return RESULT_ERROR;
		}
		else
		{
			// 无需烧录数据
			TRACE_WP("NOT NEED BURN DATA IN  %d\r\n",xSysDataGetDataBurnFlag());
			return RESULT_SUCCESS;
		}
	}
}




//存储任务
void vStoreTask(void)
{
    while(1)
	{
		TRACE_WP("vStoreTask\r\n");
		vTaskDelay(1000);
	}
}
