/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-23 16:00:06
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-13 17:16:09
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\store_burn_info.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#include "store_head.h"
#include "sys_data.h"
void vStoreIotInfoInEepromMyTest(void)
{
  	uint8_t	ret , i;

	iot_load_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_IOT_INFO_ADDR;
	iot_load_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_IOT_INFO_ADDR;
	
	iot_load_info.bearer_check_sum = 0;
  //strcpy(iot_load_info.bearer_buf,"eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VyIjoicGpsIiwib3JkZXIiOiJXVzEyMzQ1NiIsImJ1cm5lciI6IjEwRjUxQUY5IiwiaWF0IjoxNzM0MDc5MzAzfQ.e80yMX3TfJSB7zQ2FxamOgLPBcdr-4crr6RyEsPpQaI8");	
	strcpy(iot_load_info.bearer_buf,"eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VyIjoicGpsIiwib3JkZXIiOiJXVzEyMzQ1NiIsImJ1cm5lciI6IjEwRjUxQUY5IiwiaWF0IjoxNzMyMTg4NDE0fQ.8P4i-cn-QP1e1rsIUXZ1l7qslVcpLFQB_Hwi0TCIZkY");	
    iot_load_info.bearer_len = strlen(iot_load_info.bearer_buf);
	for(i = 0 ; i < iot_load_info.bearer_len ; i++)
	{
		iot_load_info.bearer_check_sum+=iot_load_info.bearer_buf[i]; 
	}
	strcpy(iot_load_info.order_buf,"WW123456");	
	strcpy(iot_load_info.burner_buf,"10F51AF9");	
	strcpy(iot_load_info.log_buf,"1234567890");
	// 优先擦除数据
	xEepromAt24cWriteBuf( (uint8_t *)&iot_load_info,EEPEOM_STORE_IOT_INFO_ADDR , sizeof(IOT_INFO_LOAD));
}


void vStoreIotInfoInEeprom(void)
{
  	uint8_t	ret , i;

	iot_load_info.check_start = MCU_INFO_CHECH_START + EEPEOM_STORE_IOT_INFO_ADDR;
	iot_load_info.check_end = MCU_INFO_CHECH_END + EEPEOM_STORE_IOT_INFO_ADDR;
	
  //TRACE_WP_ALL("iot_load_info.write_data_mode = %04x %s\r\n",iot_load_info.write_data_mode,(iot_load_info.write_data_mode == WRITE_LICENSE_MODE_LOCAL)? "WRITE_LICENSE_MODE_LOCAL":"WRITE_LICENSE_MODE_IOT");	
	TRACE_WP_ALL("iot_load_info.bearer_len  = %04x\r\n",iot_load_info.bearer_len);	
	TRACE_WP_ALL("iot_load_info.bearer_check_sum = %04x\r\n",iot_load_info.bearer_check_sum);
	TRACE_WP_ALL("iot_load_info.bearer_buf = %s\r\n",iot_load_info.bearer_buf);	
    TRACE_WP_ALL("iot_load_info.order_buf = %s\r\n",iot_load_info.order_buf);	
    TRACE_WP_ALL("iot_load_info.burner_buf = %s\r\n",iot_load_info.burner_buf);	
	
	// 优先擦除数据
	xEepromAt24cWriteBuf( (uint8_t *)&iot_load_info,EEPEOM_STORE_IOT_INFO_ADDR , sizeof(IOT_INFO_LOAD));
}


uint8_t xStoreIotReadInfoForEeprom(void)
{
  	uint8_t	ret,i;
	xEepromAt24cReadBuf( (uint8_t *)&iot_load_info,EEPEOM_STORE_IOT_INFO_ADDR  , sizeof(IOT_INFO_LOAD));
		// Flash lamp Success
	if( ( iot_load_info.check_start == MCU_INFO_CHECH_START + EEPEOM_STORE_IOT_INFO_ADDR) && (iot_load_info.check_end == MCU_INFO_CHECH_END + EEPEOM_STORE_IOT_INFO_ADDR)  )
	{
		TRACE_WP_ALL("iot_load_info.write_data_mode = %04x %s\r\n",iot_load_info.write_data_mode,(iot_load_info.write_data_mode == WRITE_LICENSE_MODE_LOCAL)? "WRITE_LICENSE_MODE_LOCAL":"WRITE_LICENSE_MODE_IOT");	
		TRACE_WP_ALL("iot_load_info.bearer_len  = %04x\r\n",iot_load_info.bearer_len);	
        TRACE_WP_ALL("iot_load_info.bearer_check_sum = %04x\r\n",iot_load_info.bearer_check_sum);
        TRACE_WP_ALL("iot_load_info.bearer_buf = %s\r\n",iot_load_info.bearer_buf);	
        TRACE_WP_ALL("iot_load_info.order_buf = %s\r\n",iot_load_info.order_buf);	
        TRACE_WP_ALL("iot_load_info.burner_buf = %s\r\n",iot_load_info.burner_buf);	
		return  RESULT_SUCCESS;
	}  
	else   
	{
		// 读取数据失败
		TRACE_WP_ALL("burn_read_flash CHECK error\r\n");			
		TRACE_WP_ALL("iot_load_info.check_start = %04x\r\n",iot_load_info.check_start);	
        TRACE_WP_ALL("iot_load_info.write_data_mode = %04x %s\r\n",iot_load_info.write_data_mode,(iot_load_info.write_data_mode == WRITE_LICENSE_MODE_LOCAL)? "WRITE_LICENSE_MODE_LOCAL":"WRITE_LICENSE_MODE_IOT");	
        TRACE_WP_ALL("iot_load_info.bearer_len  = %04x\r\n",iot_load_info.bearer_len);	
        TRACE_WP_ALL("iot_load_info.bearer_check_sum = %04x\r\n",iot_load_info.bearer_check_sum);
        TRACE_WP_ALL("iot_load_info.bearer_buf = %s\r\n",iot_load_info.bearer_buf);	
        TRACE_WP_ALL("iot_load_info.order_buf = %s\r\n",iot_load_info.order_buf);	
        TRACE_WP_ALL("iot_load_info.burner_buf = %s\r\n",iot_load_info.burner_buf);	
        TRACE_WP_ALL("iot_load_info.check_end = %04x\r\n",iot_load_info.check_end);
	}
	return  RESULT_ERROR;
}