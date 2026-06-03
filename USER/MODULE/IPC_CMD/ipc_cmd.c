
/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-04 11:40:43
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-13 17:25:35
 * @FilePath: \1.third_generation_burner\USER\MODULE\IPC_CMD\ipc_cmd.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "ipc_cmd.h"
#include "ipc_data.h"
#include "tool_config.h"
#include "sys_data.h"
#include "debug.h"
#include "W25_Flash.h"
#include "FreeRTOS.h"
#include "string.h"
// 数据发送
static uint8_t ipc_msg_tx_buff[IPC_MSG_TX_BUFFER_LEN];

// IPC数据接收结构体
static IPC_MSG_APP_PKT ipc_rx_buf;






/************************************************************************************************
* 功能描述： 	消息包命令:未知命令
* 输入参数：   	
	msg_length: 消息包的长度，不包括CRC
	p_msg_dat: 指向存放消息包的缓冲指针
	p_tx_buff: 指向应答包缓冲区指针
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_pkt_unknow_cmd( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;


	p_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_EE_ERROR;

	p_tx_buff[msg_tx_len++] = 0;
	p_tx_buff[msg_tx_len++] = 0;
	p_tx_buff[msg_tx_len++] = 0;
	p_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, p_tx_buff );
}


/************************************************************************************************
* 功能描述： 	CRC错误校正包
* 输入参数：   	
	msg_length: 消息包的长度，不包括CRC
	p_msg_dat: 指向存放消息包的缓冲指针
	p_tx_buff: 指向应答包缓冲区指针
* 输出参数：	无
* 返回值  ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_pkt_crc_error(  uint8_t  cmd,  uint16_t crc )
{
	uint32_t msg_tx_len;
	
	// 应答包的命令字
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_CMD ] = cmd;

	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CRC_ERROR;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;

	ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((crc>>8)&0x00ff);
	ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(crc&0x00ff);

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
}


/************************************************************************************************
* 功能描述： 	设备发现
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_static_device_find( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	uint8_t buf[64]={0};
	uint8_t i;
	
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;
	// unix time
	tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
	msg_rx_len += 4;

	
	// 应答信息
	p_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;
	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	
	
	p_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>24)&0x00ff);
	p_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>16)&0x00ff);
	p_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
	p_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

	// 设备序列号
	tmp = xSysDataGetChipId();
	p_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>24)&0x00ff);
	p_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>16)&0x00ff);
	p_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
	p_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

	TRACE_WP("chip id =%X\r\n",xSysDataGetChipId());
	TRACE_WP("TOOL_VER =%s\r\n",TOOL_VER);


	sprintf((char*)buf,"%s,%s%s\r\n",TOOL_VER ,__DATE__,__TIME__ );

	for(i=0;i<64;i++)
	{
		p_tx_buff[msg_tx_len++] = buf[i];
	}
	TRACE_WP("Device find recv,len=%d\r\n",msg_tx_len);
	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, p_tx_buff );
}




/************************************************************************************************
* 功能描述： 	烧录信息导入
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_static_information_import( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	uint8_t read_chip_name_len = 0;	
	
	// 前置校验码
	uint16_t read_pre_check_code;
	uint8_t ret;
	uint8_t i;

	memset(burn_tool_self_save_info.burn_chip_name, 0, sizeof(burn_tool_self_save_info.burn_chip_name));
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_INFOR_IMPORT_CHECK_CODE)
	{
		// 前置校验码有效
		read_chip_name_len = p_msg_dat[msg_rx_len];
		msg_rx_len++;
		TRACE_WP("read_chip_name_len = %d\r\n",read_chip_name_len);
		if(read_chip_name_len < 32)
		{
			for(i = 0; i < read_chip_name_len; i++)
			{
				burn_tool_self_save_info.burn_chip_name[i] = p_msg_dat[msg_rx_len++];
			}
			TRACE_WP("burn_tool_self_save_info.burn_chip_name = %s\r\n",burn_tool_self_save_info.burn_chip_name);
		}
		else
		{
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OTHER_ERROR;
		}


		burn_tool_self_save_info.burn_info_sign =  U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
		msg_rx_len += 2;
		TRACE_WP("burn_tool_self_save_info.burn_info_sign = %d\r\n",burn_tool_self_save_info.burn_info_sign);
		if((burn_tool_self_save_info.burn_info_sign == 0) || ((burn_tool_self_save_info.burn_info_sign >> (NEED_BURN_SIGN_END -1)) >0 ) )
		{
			//传输的通讯信息标志有误
			TRACE_WP("burn_tool_self_save_info.burn_info_sign ERROR\r\n");
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OTHER_ERROR;
		}
		burn_tool_self_save_info.burn_mode = p_msg_dat[msg_rx_len];
		TRACE_WP("burn_tool_self_save_info.burn_mode = %d\r\n",burn_tool_self_save_info.burn_mode);
		if(burn_tool_self_save_info.burn_mode >= MODE_END)
		{
			TRACE_WP("burn_tool_self_save_info.burn_mode ERROT\r\n");
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OTHER_ERROR;
		}
		else
		{
			TRACE_WP("ipc_msg_static_information_import SUCCESS\r\n");
			vStoreSelfInEeprom();		
		}
	}
	else
	{
		// 无效前置码
		TRACE_WP("start pre check in BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
}





//传输工单信息的玩意
void ipc_msg_extern_bearer_order( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;

	//证书校验和
	uint32_t read_bearer_sum;
	//验证的证书校验和
	uint32_t check_bearer_sum;
	//证书长度
	uint16_t read_bearer_len;
	//工单长度
	uint8_t read_order_len;

	uint16_t read_pre_check_code;

	uint8_t ret;
	uint16_t i;
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	// 前置校验码有效
	if( read_pre_check_code == BURN_ORDER_CERTIFICATE_CHECK_CODE)
	{
		//工单号长度
		read_order_len = p_msg_dat[msg_rx_len];
		TRACE_WP("read_order_len =%d\r\n",read_order_len);
		if(read_order_len >= 32)
		{
			TRACE_WP("read_order_len  ERROR \r\n");	
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
		}
		else
		{
			msg_rx_len++;	
			memset(iot_load_info.order_buf,0,sizeof(iot_load_info.order_buf));
			for(i = 0 ; i < read_order_len; i++ )
			{
				iot_load_info.order_buf[i] = p_msg_dat[msg_rx_len++];
			}
			TRACE_WP("iot_load_info.order_buf = %s\r\n",iot_load_info.order_buf);

			//凭证
			read_bearer_len = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
			msg_rx_len+=2;
			TRACE_WP("read_bearer_len = %d\r\n",read_bearer_len);

			read_bearer_sum = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
			msg_rx_len+=4;
			TRACE_WP("read_bearer_sum = %x\r\n",read_bearer_sum);
			check_bearer_sum = 0;
			for(i = 0 ; i < read_bearer_len; i++ )
			{
				iot_load_info.bearer_buf[i] = p_msg_dat[msg_rx_len++];
				check_bearer_sum += iot_load_info.bearer_buf[i];
			}
			iot_load_info.bearer_buf[i] = '\0';
			TRACE_WP("iot_load_info.order_buf = %s\r\n",iot_load_info.bearer_buf);
			TRACE_WP("check_bearer_sum = %x\r\n",check_bearer_sum);

			if(check_bearer_sum != read_bearer_sum)
			{
				//校验失败
				TRACE_WP("check_bearer_sum != read_bearer_sum \r\n");
				ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CMD_NOT_EXE;
			}
			else
			{		
				TRACE_WP("check_bearer_sum OK \r\n");
				tmp = xSysDataGetChipId();
				sprintf(iot_load_info.burner_buf,"%X",tmp);
				// 是否需要数据擦除
				TRACE_WP("CHIP ID = %s \r\n",iot_load_info.burner_buf);
				vStoreIotInfoInEeprom();		
			}	
		}
	}
	else
	{
		// 无效前置码
		TRACE_WP("start pre check in data fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
}





#define BURN_ESP_UPGRADE_WRITE
/************************************************************************************************
* 功能描述： 	burn file 开始前的检查
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
static uint8_t burn_fw_static_iap_start_check(unsigned long file_len)
{
	// 启动升级
	s_burn_fir.upgrade_start = 1;

	// 判断最大数据长度
	if ( file_len > BURN_FW_MAX_FILE_LEN )
	{
		s_burn_fir.upgrade_start = 0;
		TRACE_WP("burn_fw_static_iap_start_check LEN=%d\r\n",file_len);
		return 0XFF;
	}

	// 判断flash 操作
	if(s_burn_fir.upgrade_flash_erase==2)
	{
		s_burn_fir.upgrade_flash_erase  = 0;
	}

	// 清除包计数及文件长度
	s_burn_fir.upgrade_pkt_index	= 0;
	s_burn_fir.upgrade_start = 1;
	s_burn_fir.read_upgrade_file_len=0;
	return 0;
}


/************************************************************************************************
* 功能描述： 	IAP开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_burn_fw_write_start( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	
	// 前置校验码
	uint16_t read_pre_check_code;
	uint16_t read_file_pkt_count;
	uint32_t read_file_len;

	uint8_t	fir_check_sign;
	uint8_t	read_soft_uart_flag;

	uint8_t date_nums; //记录传输过来的日期长度

	uint8_t ret;
	uint8_t i;

	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 文件数据包长度
		read_file_pkt_count = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
		msg_rx_len += 2;
		
		// 获取文件数据长度 
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_len = tmp;

		//烧录数据的校验位标识
		fir_check_sign = p_msg_dat[msg_rx_len++];
		if( (fir_check_sign==0x50) || (fir_check_sign==0xA0))
		{
			// 数据有效
			s_burn_fir.fir_check_sign = fir_check_sign;
			TRACE_WP("burn data=%02X\r\n",s_burn_fir.fir_check_sign);
		}
		else
		{
			TRACE_WP("fir_check_sign ERROR=%02X\r\n",fir_check_sign);
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CMD_NOT_EXE;
		}

		//0x50 是SHA256校验和
		if(s_burn_fir.fir_check_sign == 0x50)
		{
			for(i=0;i<32;i++)
			{
				s_burn_fir.file_des_sha256[i] = p_msg_dat[msg_rx_len++];
				if( msg_rx_len >= msg_length )
				{
					break;
				}
			}
		}
		//0xa0则是校验累加和
		else if(s_burn_fir.fir_check_sign == 0xA0)
		{		
			s_burn_fir.receive_checksum = U8TU32(p_msg_dat[msg_rx_len],p_msg_dat[msg_rx_len+1],p_msg_dat[msg_rx_len+2],p_msg_dat[msg_rx_len+3]) ;
			msg_rx_len += 32;
		}
		//文件信息长度
		s_burn_fir.file_des_len = p_msg_dat[msg_rx_len];
		msg_rx_len++;
		TRACE_WP("s_burn_fir.file_des_len  = %d \r\n",s_burn_fir.file_des_len);
		if(s_burn_fir.file_des_len <= 150)
		{
			for(i = 0 ; i < s_burn_fir.file_des_len; i++)
		    {
				s_burn_fir.file_des_info[i] = p_msg_dat[msg_rx_len+i];
			}
			TRACE_WP("s_burn_fir.file_des_info  = %s \r\n",s_burn_fir.file_des_info);
		}
		else
		{
			TRACE_WP("s_burn_fir.file_des_len ERROR\r\n");
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OTHER_ERROR;
		}
		msg_rx_len += 150;


		//这里是存储上次过来的工单时间
		date_nums = p_msg_dat[msg_rx_len++];
		for(i = 0 ; i < date_nums ; i++)
		{
			iot_load_info.log_buf[i] = p_msg_dat[msg_rx_len++];
		}
		vStoreIotInfoInEeprom();	


		// 获取实际文件长度
		s_burn_fir.actual_file_len = U8TU32(
			p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len + 1], 
			p_msg_dat[msg_rx_len + 2], p_msg_dat[msg_rx_len + 3]);

		TRACE_WP("burn fw count=%d,file len=%d,actual_file_len=%d\r\n",read_file_pkt_count,read_file_len,
			s_burn_fir.actual_file_len );
		
		
		// 文件摘要
		TRACE_WP("SHA256::");
		for(i=0;i<32;i++)
		{
			TRACE_WP("%02X",s_burn_fir.file_des_sha256[i] );	
		}
		TRACE_WP("\r\n");	
		TRACE_WP("checksum %02X \r\n",s_burn_fir.receive_checksum );			

		ret = burn_fw_static_iap_start_check(read_file_len);
		if(ret == 0xff)
		{
			// burn fw iap 校验失败
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CMD_NOT_EXE;
		}
		else
		{
			// 设置文件长度包计数
			s_burn_fir.upgrade_pkt_count = read_file_pkt_count;
			s_burn_fir.upgrade_file_len = read_file_len;
			// 是否需要数据擦除
			TRACE_WP("burn_iap.upgrade_flash_erase=%d\r\n",s_burn_fir.upgrade_flash_erase);
			if(s_burn_fir.upgrade_flash_erase!=1)
			{
				// 擦除芯片数据
				vW25EraseChip(FLASH_ID_BURN);
				s_burn_fir.upgrade_flash_erase = 1;
			}
			TRACE_WP("burn_iap erase end\r\n");
		}	
	}
	else
	{
		// 无效前置码
		TRACE_WP("start pre check in BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
}


/************************************************************************************************
* 功能描述： 	IAP data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_burn_fw_write_data( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t 	msg_tx_len;
	uint32_t	msg_rx_len;
	
	// 获取文件数据
	uint16_t    read_pkt_index;
	uint16_t	read_data_len;
	
	uint32_t 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	uint32_t 	wr_len;
	uint8_t	*p_dat=NULL;
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;
	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;
	
	if( read_pkt_index == (s_burn_fir.upgrade_pkt_index + 1 ) )
	{
		read_data_len =  U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
		msg_rx_len += 2;
		
		// 判定最大升级包长度
		if(read_data_len <= BURN_FW_UPGRADE_PAGE_SIZE)
		{
			// 切换擦除模式
			if(s_burn_fir.upgrade_flash_erase==1)
			{
				s_burn_fir.upgrade_flash_erase = 2;
			}

			// 设置写入地址
			wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;
			TRACE_WP("pkt_no=%d,len=%d,addr=%08x.\r\n", read_pkt_index,read_data_len,wr_addr);

			// 设置写入数据源
			p_dat = &p_msg_dat[msg_rx_len];

			// 读取文件长度增加
			s_burn_fir.read_upgrade_file_len += read_data_len;

			// 执行数据 PAGE 写入
			while ( read_data_len>0 )
			{

				// 分页写入
				wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
				TRACE("wr_len = %d\r\n",wr_len);
				
				// 写入数据
				vW25FlashWriteDate(FLASH_ID_BURN,p_dat,(uint16_t)wr_len,wr_addr);
				TRACE("WRITE OK\r\n");
				wr_addr += wr_len;
				// 指针后移
				p_dat += wr_len;	
				// 计算剩余长度
				read_data_len -= wr_len;		
			}

			// 包下移
			s_burn_fir.upgrade_pkt_index++;
			
		}
		else
		{
			// PAGE 异常
			TRACE_WP("dat len err read_pkt_index=%d,data_len=%d,index=%d\r\n",read_pkt_index,read_data_len,s_burn_fir.upgrade_pkt_index);
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;

		}
	}
	else
	{
		// pkt index 异常
		TRACE_WP("BURN IAP pkt index err read_pkt_index=%d,index=%d\r\n",read_pkt_index,s_burn_fir.upgrade_pkt_index);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
		
	}

	// 数据应答
	ipc_msg_tx_buff[msg_tx_len++] = s_burn_fir.upgrade_pkt_index/256;
	ipc_msg_tx_buff[msg_tx_len++] = s_burn_fir.upgrade_pkt_index%256;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	TRACE("AAAA\r\n");	

	portDISABLE_INTERRUPTS();
	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
	portENABLE_INTERRUPTS()	;


}


/************************************************************************************************
* 功能描述： 	IAP end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_burn_fw_write_end( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	uint8_t i;
	
	// 后置引导码
	uint16_t read_post_check_code;
	// 读取文件和校验值
	uint32_t read_file_check_sum;

	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据
		// 数据保留
		msg_rx_len += 2;	
		// 获取文件校验值 
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_check_sum = tmp;

		s_burn_fir.upgrade_check_sum = xW25ReadDataCheckSum(FLASH_ID_BURN,s_burn_fir.upgrade_file_len);
		TRACE_WP("updata end check_sum=%08X,read_sum=%08X,read len=%d,file_len=%d\r\n",s_burn_fir.upgrade_check_sum,
			read_file_check_sum,s_burn_fir.read_upgrade_file_len,s_burn_fir.upgrade_file_len);

		if( read_file_check_sum == s_burn_fir.upgrade_check_sum ) 
		{
			if(s_burn_fir.read_upgrade_file_len  == s_burn_fir.upgrade_file_len)
			{
				// 校验OK，完成数据升级
				TRACE_WP("UPDATE SUCESS file len=%d\r\n",s_burn_fir.read_upgrade_file_len);

				// 准备存储数据
				burn_load_info.upgrade_file_len = s_burn_fir.upgrade_file_len;
				burn_load_info.upgrade_check_sum = s_burn_fir.upgrade_check_sum;
				burn_load_info.actual_file_len = s_burn_fir.actual_file_len;
				burn_load_info.fir_check_sign = s_burn_fir.fir_check_sign;
				burn_load_info.soft_uart_flag = s_burn_fir.soft_uart_flag;	
				burn_load_info.file_des_len = s_burn_fir.file_des_len;	

				// 文件摘要
				for(i=0;i<32;i++)
				{
					burn_load_info.file_des_sha256[i] = s_burn_fir.file_des_sha256[i];
				}
				
				burn_load_info.file_des_sha256[i] = 0;
				for(i=0;i<burn_load_info.file_des_len ;i++)
				{
					burn_load_info.file_des_info[i] = s_burn_fir.file_des_info[i];
				}	
				burn_load_info.file_des_info[i] = 0;
				vStoreFirInEeprom();
				//清空触发次数
				vStoreStartNumClear();
				TRACE_WP("burn SAVE UPGRADE FILE END ,,, RST device actual:%d\r\n",burn_load_info.actual_file_len);
			}
			else
			{
				ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OTHER_ERROR;
			}
		}
		else
		{
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OTHER_ERROR;
		}
	}
	else
	{
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}
	// 数据应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	// 写入完成，重新启动
	//sys_work_info |= SYSTEM_FLAG_MCU_RELOAD;
}


#define BURN_ESP_UPGRADE_READ

/************************************************************************************************
* 功能描述： 	IAP开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_burn_fw_read_start( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	
	// 前置校验码
	uint16_t read_pre_check_code;

	uint8_t i;
	
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 反馈前置引导码
		tmp = read_pre_check_code;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 包个数
		tmp = (burn_load_info.upgrade_file_len+4095)/4096;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		TRACE_WP("read burn_fw_start PKT=%d,len=%d\r\n", tmp , burn_load_info.upgrade_file_len);
		// 文件长度
		tmp = burn_load_info.upgrade_file_len;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>24)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>16)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		
		// 文件摘要
		for(i=0;i<64;i++)
		{
			ipc_msg_tx_buff[msg_tx_len++] = burn_load_info.file_des_info[i];
		}

		// 启动数据传输

		s_burn_fir.upgrade_start = 1;

		//包计数
		s_burn_fir.upgrade_pkt_index	= 0;
		s_burn_fir.upgrade_pkt_count = (burn_load_info.upgrade_file_len+4095)/4096;

		//文件长度及校验
		s_burn_fir.read_upgrade_file_len=0;
		s_burn_fir.upgrade_file_len = burn_load_info.upgrade_file_len;
		s_burn_fir.upgrade_check_sum = burn_load_info.upgrade_check_sum;
		s_burn_fir.upgrade_flash_erase = 0;
			
	}
	else
	{
		// 无效前置码
		TRACE_WP("file_read_fw_start BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	IAP data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_burn_fw_read_data( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t 	msg_tx_len;
	uint32_t	msg_rx_len;
	uint32_t 	tmp;
	
	// 获取文件数据
	uint16_t    read_pkt_index;
	uint16_t	read_data_len;
	
	uint32_t 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	uint32_t 	wr_len;
	uint8_t	*p_dat=NULL;
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;
	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;

	//包序号比对
	if( read_pkt_index == (s_burn_fir.upgrade_pkt_index + 1 ) )
	{

		// 读取长度为一个PAGE
		read_data_len = BURN_FW_UPGRADE_PAGE_SIZE;
		
		// 设置读取地址
		wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;

		// 读取文件长度增加
		s_burn_fir.read_upgrade_file_len += read_data_len;

		// 文件长度非4096 倍数
		if(s_burn_fir.read_upgrade_file_len > s_burn_fir.upgrade_file_len)
		{
			// 回弹长度
			s_burn_fir.read_upgrade_file_len = s_burn_fir.read_upgrade_file_len-read_data_len;

			// 计算需要长度
			read_data_len = s_burn_fir.upgrade_file_len - s_burn_fir.read_upgrade_file_len;
			
			// 读取文件长度增加
			s_burn_fir.read_upgrade_file_len += read_data_len;
			
			TRACE_WP("....burn not one page,len=%d,file len=%d\r\n",read_data_len,s_burn_fir.upgrade_file_len);
		}

		// 包序号
		tmp = read_pkt_index;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 包长度
		tmp = read_data_len;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		TRACE_WP("burn pkt_no=%d,len=%d,addr=%08x.msg_tx_len=%d\r\n", read_pkt_index,read_data_len,wr_addr,s_burn_fir.read_upgrade_file_len);


		// 设置写入数据源
		p_dat = &ipc_msg_tx_buff[msg_tx_len];

		// 设置长度
		msg_tx_len += read_data_len;
		
		// 执行数据 PAGE 写入
		while ( read_data_len>0 )
		{
			// 分页写入
			wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
			
			// 读取数据
			vW25FlashReadData(FLASH_ID_BURN,p_dat,(uint16_t)wr_len,wr_addr);
			
			wr_addr += wr_len;
			// 指针后移
			p_dat += wr_len;	
			// 计算剩余长度
			read_data_len -= wr_len;		
		}
	
		// 包下移
		s_burn_fir.upgrade_pkt_index++;		
		
	}
	else
	{
		// pkt index 异常
		TRACE_WP("file_read_fw_data BURN err read_pkt_index=%d,index=%d\r\n",read_pkt_index,s_burn_fir.upgrade_pkt_index);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}


	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	file read end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_burn_fw_read_end( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	
	// 后置引导码
	uint16_t read_post_check_code;


	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;
		
		// 反馈后置校验码
		tmp = read_post_check_code;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 包个数
		tmp = (burn_load_info.upgrade_file_len+4095)/4096;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 文件长度
		tmp = burn_load_info.upgrade_check_sum;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>24)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>16)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		
	}
	else
	{
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}



/************************************************************************************************
* 功能描述： 	erase
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_burn_flash_erase( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	
	// 前置校验码
	uint16_t read_pre_check_code;

	WARN_NOUSER(msg_tx_len);
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_FLASH_ERASE_CODE )
	{
		// 前置校验码有效
		
		// 是否需要数据擦除
		TRACE_WP("burn_flash_erase =%d\r\n",s_burn_fir.upgrade_flash_erase);
		// 擦除芯片数据
		vW25EraseChip(FLASH_ID_BURN);
		s_burn_fir.upgrade_flash_erase = 1;
	}
	else
	{
		// 无效前置码
		TRACE_WP("burn_flash_erase BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}



#define DATA_ESP_UPGRADE_WRITE

/************************************************************************************************
* 功能描述： 	data file 开始前的检查
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
static uint8_t datafile_static_iap_start_check(unsigned long file_len)
{
	
	// 启动升级
	s_burn_license.upgrade_start = 1;

	// 判断最大数据长度
	if ( file_len > DATA_FILE_MAX_FILE_LEN )
	{
		s_burn_license.upgrade_start = 0;

		TRACE_WP("datafile_static_iap_start_check LEN=%d\r\n",file_len);
		return 0XFF;
	}

	// 判断flash 操作
	if(s_burn_license.upgrade_flash_erase==2)
	{
		s_burn_license.upgrade_flash_erase  = 0;
	}

	// 清除包计数及文件长度
	s_burn_license.upgrade_pkt_index	= 0;
	s_burn_license.upgrade_start = 1;
	s_burn_license.read_upgrade_file_len=0;
	
	return 0;
}


/************************************************************************************************
* 功能描述： 	data 开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_datafile_write_start( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	
	// 前置校验码
	uint16_t read_pre_check_code;
	uint16_t read_file_pkt_count;
	uint32_t read_file_len;
	
	uint8_t ret;
	uint8_t i;
	
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 文件数据包长度
		read_file_pkt_count = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
		msg_rx_len += 2;
		
		// 获取文件数据长度
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_len = tmp;

		// 文件摘要
		for(i=0;i<64;i++)
		{
			s_burn_license.file_des_info[i] = p_msg_dat[msg_rx_len++];
			if( msg_rx_len >= msg_length )
			{
				break;
			}
		}
		s_burn_license.file_des_info[i] = 0;


		TRACE_WP("data fw count=%d,file len=%d,file info=%s\r\n",read_file_pkt_count,read_file_len,
			s_burn_license.file_des_info);
		
		ret = datafile_static_iap_start_check(read_file_len);
		if(ret == 0xff)
		{
			// burn fw iap 校验失败
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CMD_NOT_EXE;
		}
		else
		{
			// 设置文件长度包计数
			s_burn_license.upgrade_pkt_count = read_file_pkt_count;
			s_burn_license.upgrade_file_len = read_file_len;
			
			// 是否需要数据擦除
			TRACE_WP("data_iap.upgrade_flash_erase=%d\r\n",s_burn_license.upgrade_flash_erase);
			if(s_burn_license.upgrade_flash_erase!=1)
			{
				// 擦除芯片数据
				vW25EraseChip(FLASH_ID_DATA);
				s_burn_license.upgrade_flash_erase = 1;
			}
			TRACE_WP("burn_iap erase end\r\n");
		}
		
	}
	else
	{
		// 无效前置码
		TRACE_WP("start pre check in data fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data  data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_datafile_write_data( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t 	msg_tx_len;
	uint32_t	msg_rx_len;
	
	// 获取文件数据
	uint16_t    read_pkt_index;
	uint16_t	read_data_len;
	
	uint32_t 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	uint32_t 	wr_len;
	uint8_t	*p_dat=NULL;
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;
	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;
	
	if( read_pkt_index == (s_burn_license.upgrade_pkt_index + 1 ) )
	{
		read_data_len =  U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
		msg_rx_len += 2;
		
		// 判定最大升级包长度
		if(read_data_len <= BURN_FW_UPGRADE_PAGE_SIZE)
		{
			// 切换擦除模式
			if(s_burn_license.upgrade_flash_erase==1)
			{
				s_burn_license.upgrade_flash_erase = 2;
			}

			// 设置写入地址
			wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;
			TRACE_WP("pkt_no=%d,len=%d,addr=%08x.\r\n", read_pkt_index,read_data_len,wr_addr);

			// 设置写入数据源
			p_dat = &p_msg_dat[msg_rx_len];

			// 读取文件长度增加
			s_burn_license.read_upgrade_file_len += read_data_len;

			// 执行数据 PAGE 写入
			while ( read_data_len>0 )
			{
				// 分页写入
				wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
				
				// 写入数据
				vW25FlashWriteDate(FLASH_ID_DATA,p_dat,(uint16_t)wr_len,wr_addr);
			
				wr_addr += wr_len;
				// 指针后移
				p_dat += wr_len;	
				// 计算剩余长度
				read_data_len -= wr_len;		
			}

			// 包下移
			s_burn_license.upgrade_pkt_index++;
			
		}
		else
		{
			// PAGE 异常
			TRACE_WP("data dat len err read_pkt_index=%d,data_len=%d,index=%d\r\n",read_pkt_index,read_data_len,s_burn_license.upgrade_pkt_index);
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
		}
	}
	else
	{
		// pkt index 异常
		TRACE_WP("data IAP pkt index err read_pkt_index=%d,index=%d\r\n",read_pkt_index,s_burn_license.upgrade_pkt_index);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	ipc_msg_tx_buff[msg_tx_len++] = s_burn_license.upgrade_pkt_index/256;
	ipc_msg_tx_buff[msg_tx_len++] = s_burn_license.upgrade_pkt_index%256;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_datafile_write_end( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;

	uint8_t i;

	// 后置引导码
	uint16_t read_post_check_code;
	// 读取文件和校验值
	uint32_t read_file_check_sum;

	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;
		
		// 获取文件校验值 
		tmp = U8TU32(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1], p_msg_dat[msg_rx_len+2], p_msg_dat[msg_rx_len+3]);
		msg_rx_len += 4;
		read_file_check_sum = tmp;

		s_burn_license.upgrade_check_sum = xW25ReadDataCheckSum(FLASH_ID_DATA,s_burn_license.upgrade_file_len);
		TRACE_WP("data updata end check_sum=%08X,read_sum=%08X,read len=%d,file_len=%d\r\n",s_burn_license.upgrade_check_sum,
			read_file_check_sum,s_burn_license.read_upgrade_file_len,s_burn_license.upgrade_file_len);

		if( read_file_check_sum == s_burn_license.upgrade_check_sum )
		{
			if(s_burn_license.read_upgrade_file_len  == s_burn_license.upgrade_file_len)
			{
				// 校验OK，完成数据升级
				TRACE_WP("data UPDATE SUCESS file len=%d\r\n",s_burn_license.read_upgrade_file_len);

				// 准备存储数据
				data_load_info.upgrade_file_len = s_burn_license.upgrade_file_len;
				data_load_info.upgrade_check_sum = s_burn_license.upgrade_check_sum;

				// 文件摘要
				for(i=0;i<64;i++)
				{
					data_load_info.file_des_info[i] = s_burn_license.file_des_info[i];
				}
			
				// 写入数据
				vStoreLicenseInEeprom();
				
				TRACE_WP("data SAVE UPGRADE FILE END  ,,, RST device\r\n");	
			}
			else
			{
				ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CMD_NOT_EXE;
			}
		}
		else
		{
			ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_CMD_NOT_EXE;
		}
	
		
	}
	else
	{
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	// 写入完成，重新启动
	//sys_work_info |= SYSTEM_FLAG_MCU_RELOAD;
}


#define BURN_ESP_UPGRADE_READ

/************************************************************************************************
* 功能描述： 	data 开始
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_datafile_read_start( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	
	// 前置校验码
	uint16_t read_pre_check_code;

	uint8_t i;
	
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_PRE_CHECK_CODE)
	{
		// 前置校验码有效
		
		// 反馈前置引导码
		tmp = read_pre_check_code;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 包个数
		tmp = (data_load_info.upgrade_file_len+4095)/4096;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		TRACE_WP("read data_fw_start PKT=%d,len=%d\r\n", tmp , data_load_info.upgrade_file_len);
		// 文件长度
		tmp = data_load_info.upgrade_file_len;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>24)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>16)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		
		// 文件摘要
		for(i=0;i<64;i++)
		{
			ipc_msg_tx_buff[msg_tx_len++] = data_load_info.file_des_info[i];
		}

		// 启动数据传输

		s_burn_license.upgrade_start = 1;

		// 包计数
		s_burn_license.upgrade_pkt_index	= 0;
		s_burn_license.upgrade_pkt_count = (data_load_info.upgrade_file_len+4095)/4096;

		// 文件长度及校验
		s_burn_license.read_upgrade_file_len=0;
		s_burn_license.upgrade_file_len = data_load_info.upgrade_file_len;
		s_burn_license.upgrade_check_sum = data_load_info.upgrade_check_sum;
		s_burn_license.upgrade_flash_erase = 0;
				
	}
	else
	{
		// 无效前置码
		TRACE_WP("file_read_fw_start BURN fw ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data data
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_datafile_read_data( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t 	msg_tx_len;
	uint32_t	msg_rx_len;
	uint32_t 	tmp;
	
	// 获取文件数据
	uint16_t    read_pkt_index;
	uint16_t	read_data_len;
	
	uint32_t 	wr_addr = BURN_FW_UPGRADE_START_ADDR;
	uint32_t 	wr_len;
	uint8_t	*p_dat=NULL;
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;
	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取当前index
	read_pkt_index = U8TU16(p_msg_dat[msg_rx_len] , p_msg_dat[msg_rx_len+1] );
	msg_rx_len += 2;

	// 包序号比对
	if( read_pkt_index == (s_burn_license.upgrade_pkt_index + 1 ) )
	{

		// 读取长度为一个PAGE
		read_data_len = BURN_FW_UPGRADE_PAGE_SIZE;
		
		// 设置读取地址
		wr_addr = (BURN_FW_UPGRADE_START_ADDR + (read_pkt_index-1)*( BURN_FW_UPGRADE_PAGE_SIZE) )  ;

		// 读取文件长度增加
		s_burn_license.read_upgrade_file_len += read_data_len;

		// 文件长度非4096 倍数
		if(s_burn_license.read_upgrade_file_len > s_burn_license.upgrade_file_len)
		{
			// 回弹长度
			s_burn_license.read_upgrade_file_len = s_burn_license.read_upgrade_file_len-read_data_len;

			// 计算需要长度
			read_data_len = s_burn_license.upgrade_file_len - s_burn_license.read_upgrade_file_len;
			
			// 读取文件长度增加
			s_burn_license.read_upgrade_file_len += read_data_len;
			
			TRACE_WP("....data not one page,len=%d\r\n",read_data_len);
		}

		// 包序号
		tmp = read_pkt_index;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 包长度
		tmp = read_data_len;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		TRACE_WP("data pkt_no=%d,len=%d,addr=%08x.msg_tx_len=%d\r\n", read_pkt_index,read_data_len,wr_addr,s_burn_license.read_upgrade_file_len);


		// 设置写入数据源
		p_dat = &ipc_msg_tx_buff[msg_tx_len];

		// 设置长度
		msg_tx_len += read_data_len;
		
		// 执行数据 PAGE 写入
		while ( read_data_len>0 )
		{
			// 分页写入
			wr_len = (read_data_len>BURN_FW_UPGRADE_PAGE_SIZE) ? BURN_FW_UPGRADE_PAGE_SIZE : read_data_len;
			
			// 读取数据
			vW25FlashReadData(FLASH_ID_DATA,p_dat,(uint16_t)wr_len,wr_addr);
			
			wr_addr += wr_len;
			// 指针后移
			p_dat += wr_len;	
			// 计算剩余长度
			read_data_len -= wr_len;		
		}

		
		// 包下移
		s_burn_license.upgrade_pkt_index++;
			
		
	}
	else
	{
		// pkt index 异常
		TRACE_WP("datafile_read_fw_data BURN err read_pkt_index=%d,index=%d\r\n",read_pkt_index,s_burn_license.upgrade_pkt_index);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}


	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	data file read end
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void  ipc_msg_extern_datafile_read_end( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	uint32_t tmp;
	
	// 后置引导码
	uint16_t read_post_check_code;


	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取后置校验码
	read_post_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_post_check_code == BURN_FW_POST_CHECK_CODE)
	{
		// 有效后导数据

		// 数据保留
		msg_rx_len += 2;

		data_load_info.upgrade_check_sum = xW25ReadDataCheckSum(FLASH_ID_DATA,s_burn_license.upgrade_file_len);
		
		// 反馈后置校验码
		tmp = read_post_check_code;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 包个数
		tmp = (data_load_info.upgrade_file_len+4095)/4096;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);

		// 文件check sum
		tmp = data_load_info.upgrade_check_sum;
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>24)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>16)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)((tmp>>8)&0x00ff);
		ipc_msg_tx_buff[msg_tx_len++] = (uint8_t)(tmp&0x00ff);
		TRACE_WP("datafile_read_end check sum=%08X\r\n",data_load_info.upgrade_check_sum);
		
	}
	else
	{
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 数据应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}


/************************************************************************************************
* 功能描述： 	erase
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void ipc_msg_extern_data_flash_erase( uint16_t msg_length, uint8_t * p_msg_dat, uint8_t * p_tx_buff )
{
	uint32_t msg_tx_len;
	uint32_t msg_rx_len;
	
	// 前置校验码
	uint16_t read_pre_check_code;

	WARN_NOUSER(msg_tx_len);
	
	// 应答信息
	ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_OK;

	msg_tx_len = IPC_MSG_PKT_HEAD_SIZE;
	msg_rx_len = IPC_MSG_PKT_HEAD_SIZE;

	// 获取前置校验码
	read_pre_check_code = U8TU16(p_msg_dat[msg_rx_len], p_msg_dat[msg_rx_len+1]);
	msg_rx_len += 2;

	if( read_pre_check_code == BURN_FW_FLASH_ERASE_CODE )
	{
		// 前置校验码有效
		
		// 是否需要数据擦除
		TRACE_WP("data_flash_erase =%d\r\n",s_burn_fir.upgrade_flash_erase);
		// 擦除芯片数据
		 vW25EraseChip(FLASH_ID_DATA );

		s_burn_license.upgrade_flash_erase = 1;
		
	}
	else
	{
		// 无效前置码
		TRACE_WP("data_flash_erase file ERROR read=%04X\r\n", read_pre_check_code);
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_ACK] = IPC_MSG_ACK_PDU_PARA_ERROR;
	}

	// 应答
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	// 保留
	ipc_msg_tx_buff[msg_tx_len++] = 0;
	ipc_msg_tx_buff[msg_tx_len++] = 0;

	// 发送应答包
	vipcSendPktToIpc( msg_tx_len, ipc_msg_tx_buff );
	
}









#define IPC_MSG_PKT_HANDLE

/************************************************************************************************
* 功能描述： 	MSG处理程序入口
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void vIpcMsgPtkHande(uint8_t *p_msg_dat, uint32_t msg_len)
{
	uint32_t tx_len;
	
	TRACE_WP(" ipc msg len=%d ,cmd=%02X,ACK=%02X\r\n",msg_len, 
		p_msg_dat[IPC_MSG_PROTOCOL_CMD]  ,p_msg_dat[IPC_MSG_PROTOCOL_ACK]);

	if ( IPC_MSG_ACK_APP_SEND  == p_msg_dat[IPC_MSG_PROTOCOL_ACK] )
	{
		// 应答包的命令字
		ipc_msg_tx_buff[IPC_MSG_PROTOCOL_CMD] = p_msg_dat[IPC_MSG_PROTOCOL_CMD];
		
		// 处理应答包命令
		switch ( p_msg_dat[IPC_MSG_PROTOCOL_CMD] )
		{
			//发现设备
			case IPC_MSG_CMD_DEVICE_FIND:      		
				ipc_msg_static_device_find(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;
			//信息导入指令
			case IPC_MSG_CMD_IFMT_INPOT:
				ipc_msg_static_information_import(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;
			//工单信息导入
			case IPC_MSG_CMD_BEARER_ORDER:
				ipc_msg_extern_bearer_order(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;



			case IPC_MSG_CMD_BURN_FW_W_START:
				ipc_msg_extern_burn_fw_write_start(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;
			case IPC_MSG_CMD_BURN_FW_W_DATA:
				ipc_msg_extern_burn_fw_write_data(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;	
			case IPC_MSG_CMD_BURN_FW_W_END:
				ipc_msg_extern_burn_fw_write_end(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;
	


			case IPC_MSG_CMD_BURN_FW_R_START:
				ipc_msg_extern_burn_fw_read_start(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_BURN_FW_R_DATA:
				ipc_msg_extern_burn_fw_read_data(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_BURN_FW_R_END:
				ipc_msg_extern_burn_fw_read_end(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_BURN_FLASH_ERASE:
				ipc_msg_extern_burn_flash_erase(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;	



			case IPC_MSG_CMD_DATA_W_START:
				ipc_msg_extern_datafile_write_start(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_DATA_W_DATA:
				ipc_msg_extern_datafile_write_data(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_DATA_W_END:
				ipc_msg_extern_datafile_write_end(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_DATA_R_START:
				ipc_msg_extern_datafile_read_start(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_DATA_R_DATA:
				ipc_msg_extern_datafile_read_data(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_DATA_R_END:
				ipc_msg_extern_datafile_read_end(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;

			case IPC_MSG_CMD_DATA_FLASH_ERASE:
				ipc_msg_extern_data_flash_erase(msg_len, p_msg_dat, ipc_msg_tx_buff);
				break;



			default:
				ipc_msg_extern_pkt_unknow_cmd( msg_len, p_msg_dat, ipc_msg_tx_buff );
				break;
		}
	}
}



