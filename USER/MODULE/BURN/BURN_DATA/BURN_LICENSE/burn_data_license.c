
/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	at handle
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#include "sys_data.h"
#include "W25_Flash.h"
#include "burn_module.h"
#include "usart.h"
#include "debug.h"
#include "W25_Flash.h"
#include "FreeRTOS.h"
#include "task.h"
#include "store_head.h"
#include "tool_config.h"
#include "iot_cmd.h"

#define AT_CMD_ANALYSIS_BUF_LEN			512	
#define  AT_CMD_INTERVAL_TIME_OUT		2200

extern bool burn_license_end;

// AT ָ������ṹ��
typedef struct _AT_CMD_ANALYSIS_ST_
{
	uint32_t end_at_time;
	uint32_t at_len;
	uint8_t at_buf[AT_CMD_ANALYSIS_BUF_LEN];
} AT_CMD_ANALYSIS;


AT_CMD_ANALYSIS g_at_analysis;
static volatile FIFO_INFO burn_license_intpt_fifo;
static uint8_t  burn_fifo_buf[BURN_DATA_BUF_SIZE];


void bouffalo_isp_extern_device_end_burn(void);
void bouffalo_isp_extern_device_start_burn(void);
void bouffalo_isp_extern_device_fail_burn( void );

typedef struct  _BURN_LICENSE_INFORMATION_
{
	uint32_t test_chip_id;
	uint8_t  fw_ver[100];	  	
	uint8_t  model_pcba[50];
	uint8_t  chip_id[20];	
	uint8_t  dev_id[12]; 
	uint8_t  get_license_id;
	uint8_t license_id_state;
	uint8_t write_license;
	uint8_t delete_license;
    uint8_t in_factory_mode;
	uint8_t en_burn_bl_chip;
	uint8_t burn_bl_fail_tick;
	uint8_t  at_bl_chip_fail_tick;	   //烧录过程中错误次数
}BURN_LICENSE_INFO;


static volatile BURN_LICENSE_INFO burn_license_info;



static uint8_t info_json_buf[512];
static uint8_t info_json_sha256[100];
static	char license_iot[256];
static int info_json_len;




//初始化缓存区
FIFO_INFO * xBurnLicenseInitFifo(void)
{
    burn_license_intpt_fifo.buf = burn_fifo_buf;
	burn_license_intpt_fifo.buf_len = BURN_DATA_BUF_SIZE;
	return &burn_license_intpt_fifo;
}
//清空缓存区的状态
static void prvTestErrorClearFifoSign(void)  
{
	vModuleBurnFirClearFifo();
}

void vBurnDataInitData(void)
{
	TRACE_WP(" SIZEOF(BURN_LICENSE_INFO) = %d\r\n ",sizeof(BURN_LICENSE_INFO));
	memset(&burn_license_info,0,sizeof(BURN_LICENSE_INFO));
}



//发送的相关函数
void at_cmd_extern_tx_string( uint8_t * p_str )
{
	uart_extern_burn_and_at_uart_tx_buf( p_str, strlen( (int8_t *)p_str ) );
}
void at_cmd_extern_tx_cmd( uint8_t * p_tx_buf, uint16_t len )
{
	uart_extern_burn_and_at_uart_tx_buf( p_tx_buf, len );
}



static void ms_nop_delay(uint32_t delay_ms)
{
	vTaskDelay(delay_ms);
}



void at_cmd_extern_reset_dev_state( void )
{
	//memset((void *)(&burn_license_info.dev_work_state), 0 , sizeof(DEV_WORK_STATE) );
}



uint8_t * StrFindSubString( uint8_t * p_str, uint8_t * p_sub_str )
{
	uint16_t i;
	
	while( *p_str )
	{
		i = 0;
		while (( p_str[i]!=0 )&&( p_str[i] == p_sub_str[i] ))
		{
			if ( p_sub_str[i+1]==0 )
			{
				return p_str;
			}
			i++;
		}
		p_str++;
	}
	return NULL;
}

uint8_t at_extern_chip_analysis_special_cmd_find( void )
{

	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AB36CH-ZB01M-AB2036A") ) )	
	{
		TRACE_WP("[PRINT FIFO]AB2036A_Firmware_version_found\r\n");
		burn_license_info.in_factory_mode = 1;
		g_at_analysis.at_len = 0;
		return 0;
	}

	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("ERROR") ) )	
	{
		// 指令应答操作错误
		return 2;
	}
	
	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("UNDEFINE") ) )	
	{
		// 指令应答操作错误
		return 2;
	}

	return 1;
}

uint8_t at_cmd_extern_analysis_special_cmd_find( void )
{

	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("factory mode") ) )	
	{
		// 进入工厂模式
		TRACE_WP("[AT FIFO]special device in factory mode\r\n");
		// 复位状态
		
		at_cmd_extern_reset_dev_state();
		burn_license_info.in_factory_mode = 1;
		g_at_analysis.at_len = 0;
		return 0;
	}
	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("factory?") ) )	
	{
		// 应答factory!
		at_cmd_extern_tx_string("factory!\r\n");
		TRACE_WP("[AT FIFO]special read factory?\r\n");
		// 复位状态
		at_cmd_extern_reset_dev_state();

		// 此指令直接处理，不响应
		g_at_analysis.at_len = 0;
		return 0;
	}

	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("ERROR") ) )	
	{
		// 指令应答操作错误
		return 2;
	}
	
	if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("UNDEFINE") ) )	
	{
		// 指令应答操作错误
		return 2;
	}

	return 1;
}

uint8_t at_extern_chip_analysis_uart_fifo( uint8_t tmp )
{
	uint8_t ret;
	uint32_t now_time;
	static uint32_t last_time;


	// AT 指令连续最大超时判定
	now_time = xTaskGetTickCount();
	now_time = now_time-last_time;
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		//TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,g_at_analysis.at_len,g_at_analysis.at_buf);
		g_at_analysis.at_len = 0;
		
	}
	last_time = xTaskGetTickCount();

	// AT缓冲为空
	if ( 0==g_at_analysis.at_len )	
	{
		// 收到有效的AT字符(ASCII码排在空格以后的字符，不含空格)，判断为AT命令开始
		if (( tmp>' ' )&&( tmp<0x80 ))		
		{
			// 保存数据到AT缓冲
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;		
		}
	}
	else
	{
		// 保存数据到AT缓冲
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = xTaskGetTickCount();
		// 收到控制字符(ASCII码排在空格以前的字符，不含空格)，判断为AT命令结束
		if ( ( tmp < ' ')||( tmp > 0x80 ) )	
		{
			// 添加字符串结束标志到末尾
			g_at_analysis.at_buf[g_at_analysis.at_len-1] = '\0';		
			g_at_analysis.at_len = g_at_analysis.at_len - 1;
			
			//TRACE_WP("[##AT CMD##]len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );

			// 特殊指令处理
			if(burn_tool_self_save_info.burn_support_chip == NOW_BURN_CHIP_AB2036A)
			{
				ret = at_extern_chip_analysis_special_cmd_find();
			}
			else if(burn_tool_self_save_info.burn_support_chip == NOW_BURN_CHIP_ESP32C3)
			{
				
			}
			else if(burn_tool_self_save_info.burn_support_chip == NOW_BURN_CHIP_BL702)
			{
				
			}
			else
			{
				TRACE_WP("---extern_chip_analysis_error---\r\n");
				vModuleBurnFirClearFifo();
				prvCleanIspAnalysis();	
				
				vMachItfa3VPowOff();
				vSysDataSetBurnChipLog((uint8_t *) "固件烧录失败\n");
				vSysDataSetBurnResultState(BURN_STATE_ERROR);
			}
			
	
			return ret;	
		}
		
		// AT缓冲满 丢弃数据，重新接收
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			//TRACE_WP("[AT CMD]lost at more len %d\r\n",AT_CMD_ANALYSIS_BUF_LEN);
			g_at_analysis.at_len = 0;		
		}
	}
	return 0;
}

uint8_t at_cmd_extern_analysis_uart_fifo( uint8_t tmp)
{
	uint8_t ret;
	uint32_t now_time;
	static uint32_t last_time;


	// AT 指令连续最大超时判定
	now_time = xTaskGetTickCount();
	now_time = now_time-last_time;
	if ( now_time > AT_CMD_INTERVAL_TIME_OUT )
	{
		//TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,g_at_analysis.at_len,g_at_analysis.at_buf);
		g_at_analysis.at_len = 0;
		
	}
	last_time = xTaskGetTickCount();

	// AT缓冲为空
	if ( 0==g_at_analysis.at_len )	
	{
		// 收到有效的AT字符(ASCII码排在空格以后的字符，不含空格)，判断为AT命令开始
		if (( tmp>' ' )&&( tmp<0x80 ))		
		{
			// 保存数据到AT缓冲
			g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;		
		}
	}
	else
	{
		// 保存数据到AT缓冲
		g_at_analysis.at_buf[g_at_analysis.at_len++] = tmp;			
		g_at_analysis.end_at_time = xTaskGetTickCount();
		// 收到控制字符(ASCII码排在空格以前的字符，不含空格)，判断为AT命令结束
		if ( ( tmp < ' ')||( tmp > 0x80 ) )	
		{
			// 添加字符串结束标志到末尾
			g_at_analysis.at_buf[g_at_analysis.at_len-1] = '\0';		
			g_at_analysis.at_len = g_at_analysis.at_len - 1;
			
			//TRACE_WP("[##AT CMD##]len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );

			// 特殊指令处理
			ret = at_cmd_extern_analysis_special_cmd_find();
	
			return ret;	
		}
		
		// AT缓冲满 丢弃数据，重新接收
		if ( g_at_analysis.at_len >= AT_CMD_ANALYSIS_BUF_LEN )	
		{
			//TRACE_WP("[AT CMD]lost at more len %d\r\n",AT_CMD_ANALYSIS_BUF_LEN);
			g_at_analysis.at_len = 0;		
		}
	}
	return 0;
}




void prvTestSucessSetNewBurnLicenseEvent(BURN_FIR_SIGN input_event)  
{
	TRACE_WP("license new event = %d\r\n",input_event);
	burn_license_info.at_bl_chip_fail_tick = 0;
	if(xSysDataJudgeBurnResultState(BURN_STATE_ERROR) == 1)
	{
		TRACE_WP("TEST_ERROR \r\n");
		return;
	}
	vSysDataSetBurnResultState(BURN_STATE_BUSY);
	vSysDataSetBurnEvent(input_event);
	vDisplayModuleDisBar();
	vModuleBurnFirClearFifo();
	g_at_analysis.at_len = 0;	
}







void prvTestError(void)  
{
	vModuleBurnFirClearFifo();
	g_at_analysis.at_len = 0;	
	burn_license_info.at_bl_chip_fail_tick++;
	if(burn_license_info.at_bl_chip_fail_tick >= 3 )
	{
		vSysDataResetBurnEvent();
		vSysDataSetBurnResultState(BURN_STATE_ERROR);
		TRACE_WP("[at]cmd_error at cmd error more than %d timers \r\n",burn_license_info.at_bl_chip_fail_tick);
	}
}
	



uint8_t at_cmd_extern_get_fw_ver( void )
{
	int i;
	int j;
	uint8_t ret;
	uint8_t dat;
	uint8_t *p;
	
	TRACE(" at_cmd_extern_read_dev_fw_ver \r\n");
	vModuleBurnFirClearFifo();
	at_cmd_extern_tx_string("AT+FW_VER?\r\n");
	ms_nop_delay(10);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+FW_VER=") ) )
				{
					TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf  );
					p = StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+FW_VER=") );
					p = p+10;
					for(j=0;(j<64)||(*p=='\0');j++)
					{
						burn_license_info.fw_ver[j] = p[j]; 
					}
					TRACE_WP("[AT]FW ver:%s\r\n",burn_license_info.fw_ver);
					vSysDataAddBurnChipLog("固件版本:");
					vSysDataAddBurnChipLog(burn_license_info.fw_ver);
					prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_READ_PCBA);
					return RESULT_SUCCESS;
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					prvTestError();
					return RESULT_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				prvTestError();
				return RESULT_ERROR;
			}
		}
		// 无效指令直接返回
		ms_nop_delay(30);
	}

	// 指令超时
	TRACE_WP("[AT]Time out AT cmd\r\n");
	prvTestError();
	return RESULT_ERROR;
}


/************************************************************************************************
* 功能描述： 	
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
uint8_t at_cmd_extern_read_dev_pcba_ver( void )
{
	int i;
	int j;
	uint8_t ret;
	uint8_t dat;
	uint8_t *p;
	
  	TRACE(" at_cmd_extern_read_dev_pcba_ver \r\n");
	vModuleBurnFirClearFifo();
	at_cmd_extern_tx_string("AT+MODEL_PCBA?\r\n");
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+MODEL_PCBA=") ) )
				{
					TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf  );
					p = StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+MODEL_PCBA=") );
					p = p+14;
					for(j=0;(j<64)||(*p=='\0');j++)
					{
						burn_license_info.model_pcba[j] = p[j]; 
					}

					TRACE_WP("[AT]AT+MODEL_PCBA:%s\r\n",burn_license_info.model_pcba);
					prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_READ_CHIPID);
					return RESULT_SUCCESS;
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					prvTestError();
					return RESULT_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				prvTestError();
				return RESULT_ERROR;
			}
		}
		// 无效指令直接返回
		ms_nop_delay(20);
	}

	// 指令超时
	TRACE_WP("[AT]Time out AT cmd\r\n");
	prvTestError();
	return RESULT_ERROR;
	
}


uint8_t prvReadChipId(void)
{
	int i;
	int j;
	uint8_t ret;
	uint8_t dat;
	uint8_t *p;
	
  	TRACE(" prvReadChipId \r\n");
	vModuleBurnFirClearFifo();
	at_cmd_extern_tx_string("AT+MASTER_CHIP_ID?\r\n");


	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}
			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("-") ) )
				{
					TRACE_WP("[AT]%s \r\n", g_at_analysis.at_buf  );
					p = StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("-") );
					if(p != NULL)
					{
						p = p+1;
						for(j=0;(j<16)&&(p[j]!='\0');j++)
						{
							burn_license_info.chip_id[j] = p[j]; 
						}
						#if MT_TEST_SIGN == 1
						sprintf(burn_license_info.chip_id,"BL602_2_%d",vStoreStartNumGetData());
						#endif
						TRACE_WP("CHIP_ID:%s\r\n",burn_license_info.chip_id);
					}
					vSysDataAddBurnChipLog("\n芯片ID:");
					vSysDataAddBurnChipLog(burn_license_info.chip_id);
					prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_READ_LICENSE);
					return RESULT_SUCCESS;
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					prvTestError();
					return RESULT_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				prvTestError();
				return RESULT_ERROR;
			}
		}
		// 无效指令直接返回
		ms_nop_delay(20);
	}

	// 指令超时
	TRACE_WP("[AT]Time out AT cmd\r\n");
	prvTestError();
	return RESULT_ERROR;
}


/************************************************************************************************
* 功能描述： 	
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
uint8_t at_cmd_extern_read_dev_server_license_id( void )
{
	int i;
	int j;
	uint8_t ret;
	uint8_t dat;
	uint8_t *p;

	
	TRACE_WP("AT  at_cmd_extern_read_dev_server_license_id?\r\n");
	vModuleBurnFirClearFifo();
	at_cmd_extern_tx_string("AT+SERVER_DEV_ID?\r\n");
	ms_nop_delay(10);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}
			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				//正常来说 不应该在擦除芯片后 还是有license 数据
				if ( ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+SERVER_DEV_ID=1") ) )
					&& (g_at_analysis.at_len == 27 ) )
				{
					TRACE_WP("[WAIT]len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					p = StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+SERVER_DEV_ID=1") );
					p = p+17;
					for(j=0;j<10;j++)
					{
						burn_license_info.dev_id[j] = p[j]; 
					}
					TRACE_WP("[AT]License id:%s\r\n",burn_license_info.dev_id);
					// server license ID 读取成功
					// 协议处理完成后必须清零解析数据包长度
					g_at_analysis.at_len = 0;	
					prvTestError();
					return RESULT_ERROR;
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );	
					prvTestError();
					return RESULT_ERROR;
				}
			}
			//因为烧录数据后 芯片为空片 所以读取数据必为ERROR
			else if( ret == 2 ) 
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]ACK AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_GET_LICENSE);
				return RESULT_SUCCESS;
			}
		}
		// 无效指令直接返回
		ms_nop_delay(30);
	}

	// 指令超时
	TRACE_WP("[AT]Time out AT cmd\r\n");
	prvTestError();
	return RESULT_ERROR;
	
}





/************************************************************************************************
* 功能描述： 	
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
uint8_t at_cmd_extern_get_license_id(void)
{
//	int i;
//	uint8_t buf[20] = "28bbed6f0325";
//	TRACE_WP("111111111111111111\r\n");
//	TRACE_WP("buf: %s\r\n",buf);
//	for(i = 0; i < 12; i++)
//	{
//		burn_license_info.chip_id[i] = buf[i];
//	}
//	TRACE_WP("CHIP_ID:%s\r\n",burn_license_info.chip_id);
	
	//获取数据失败
	if(xIotCmdGetLicense(iot_load_info.bearer_buf,iot_load_info.order_buf,iot_load_info.burner_buf,burn_license_info.chip_id,license_iot) == RESULT_ERROR)
	{
		TRACE_WP("1111111112222222222222\r\n");
		//触发重新链接云端的操作
		vSysDataIotSetUpdatOrderSign();
		ms_nop_delay(750);
		prvTestError();

		return RESULT_ERROR;
	}
	TRACE_WP("1111111113333333\r\n");
	prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_WRITE_LICENSE);
	return RESULT_SUCCESS;
}


uint8_t at_cmd_extern_send_burn_license_success(void)
{					TRACE_WP("33333333311111111111\r\n");
	//获取数据失败
	if(xIotCmdSendLicenseResult(iot_load_info.bearer_buf,iot_load_info.order_buf,iot_load_info.burner_buf,burn_license_info.chip_id,1) == RESULT_ERROR)
	{
		TRACE_WP("33333333322222222222\r\n");
		//触发重新链接云端的操作
		vSysDataIotSetUpdatOrderSign();
		ms_nop_delay(750);
		prvTestError();
		return RESULT_ERROR;
	}
	TRACE_WP("333333333333333\r\n");
	burn_license_end = 1;
	vSysDataSetBurnResultState(BURN_STATE_SUCCESS);
	return RESULT_SUCCESS;
}




/************************************************************************************************
* 功能描述： 	 
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20180516		    V1.0 			        Alex		    创建
**************************************************************************************************/
uint8_t at_cmd_extern_write_dev_send_data_info(uint8_t *p_json_buf,uint8_t *p_json_sha256 , 
  						int json_len   , uint32_t  used_index, uint32_t chip_id )
{
	uint8_t ret;
	uint8_t dat;
	int i,j;
	uint8_t chip_id_buf[32];
	uint8_t buf[32];	
	at_cmd_extern_tx_cmd(p_json_buf,json_len);
	for(i=0;i<100;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;	
			}
			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+LICENSE_WRITE=OK") ) )
				{
					//TRACE_WP("[WAIT]3len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					g_at_analysis.at_len = 0;
					ms_nop_delay(100);
					TRACE_WP("AT+LICENSE_WRITE=OK\r\n" );	
					while(1)
					{
						if ( 0==vModuleBurnFirGetFifoCount() )	
						{
							// FIFO 中无数据
							break;	
						}
						// 从接收缓冲读取一个字符
						dat = vModuleBurnFirGetFifoDat();	
						// 协议解析
						ret = at_cmd_extern_analysis_uart_fifo(dat);
						if( ret == 1 )
						{
							TRACE_WP("[WAIT]4 len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
							for ( j=0; j<64; j++ )
							{
								if( g_at_analysis.at_buf[j] !=  p_json_sha256[j] )
								{
									TRACE_WP("ERR AT:%d,need:%02X %02X\r\n",j, p_json_sha256[j] , g_at_analysis.at_buf[j]);
									TRACE_WP("NEED:%s;read:%s;\r\n",p_json_sha256 , g_at_analysis.at_buf);
									return RESULT_ERROR;
								}
							}

							// // 记录写入数据
							// data_info_file_extern_setting_specified_param(used_index ,
							// 			1, xTaskGetTickCount() , chip_id );
							// // 执行引导变更
							// if(used_index < xSysDataGetLicenseTotalCount() )
							// {
							// 	vSysDataSetLicenseRecordNowUsed (used_index+1);   
							// }
							// else
							// {				
							// 	vSysDataSetLicenseRecordNowUsed(xSysDataGetLicenseTotalCount()) ;
							// } 

							// TRACE_WP("used_index =%d,record_now_used=%d,record_total=%d\r\n",used_index,
							// 		xSysDataGetLicenseRecordNowUsed(), xSysDataGetLicenseTotalCount() );
							// vSysDataSetLicenseAlreadyUsedCount(xSysDataGetLicenseRecordNowUsed());							
		
							return RESULT_SUCCESS;
						}
					}
					return RESULT_ERROR;
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					prvTestError();
				
					vModuleBurnFirClearFifo();
					return RESULT_ERROR;
				}
				
			}
			else if( ret == 2 )
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]2ssACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				g_at_analysis.at_len = 0;	
				ms_nop_delay(50);
				while(1)
				{
					if ( 0==vModuleBurnFirGetFifoCount() )	
					{
						// FIFO 中无数据
						break;	
					}
					
					// 从接收缓冲读取一个字符
					dat = vModuleBurnFirGetFifoDat();	
					// 协议解析
					ret = at_cmd_extern_analysis_uart_fifo(dat);
					if( ret == 1 )
					{
						TRACE_WP("[AT]2ssACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					}
				}
				prvTestError();
				return RESULT_ERROR;
			}
		}
		// 无效指令直接返回
		ms_nop_delay(30);
	}
	
	// 指令超时
	TRACE_WP("[AT]2Time out AT cmd\r\n");
	prvTestError();
	return RESULT_ERROR;
	
}

uint8_t at_cmd_extern_count_dev_server_license( void )
{
	uint32_t used_index;
	TRACE_WP("222222222222222222\r\n");
#if 0
	used_index = data_info_file_extern_read_one_data_for_json(info_json_buf,info_json_sha256,&info_json_len);
	if( used_index == 0xffffffff )
	{
		// 异常 结束

		return RESULT_ERROR;
	}
	TRACE_WP("at_cmd_extern_write_dev_server_license used_index=%d,len=%d\r\n",used_index,info_json_len);
#endif

	used_index = data_info_file_extern_gei_one_data_for_iot(info_json_buf,info_json_sha256,&info_json_len,license_iot);

	if( used_index == 0xffffffff )
	{
		// 异常 结束
		prvTestError();
		return RESULT_ERROR;
	}
	TRACE_WP("at_cmd_extern_write_dev_server_license used_index=%d,len=%d\r\n",used_index,info_json_len);

	//TRACE_WP("[AT]Success Write data info %d\r\n",used_index);
	burn_license_info.write_license = 1;
	prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_UPLOAD_LICENSE_STATE);
	return RESULT_SUCCESS;
}


uint8_t at_cmd_extern_write_dev_server_license( void )
{
	uint8_t ret;
	uint8_t dat;
	int i;
	uint8_t buf[32];
	uint32_t used_index;
	
#if 0
	used_index = data_info_file_extern_read_one_data_for_json(info_json_buf,info_json_sha256,&info_json_len);
	if( used_index == 0xffffffff )
	{
		// 异常 结束

		return RESULT_ERROR;
	}
	TRACE_WP("at_cmd_extern_write_dev_server_license used_index=%d,len=%d\r\n",used_index,info_json_len);
#endif

	used_index = data_info_file_extern_gei_one_data_for_iot(info_json_buf,info_json_sha256,&info_json_len,license_iot);

	if( used_index == 0xffffffff )
	{
		// 异常 结束
		prvTestError();
		return RESULT_ERROR;
	}
	TRACE_WP("at_cmd_extern_write_dev_server_license used_index=%d,len=%d\r\n",used_index,info_json_len);

	
	vModuleBurnFirClearFifo();
	sprintf( (char *)buf, "AT+LICENSE_WRITE=%d\r\n",info_json_len);
	at_cmd_extern_tx_string(buf);
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}
			
			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)(">") ) )
				{
					// 协议处理完成后必须清零解析数据包长度
					g_at_analysis.at_len = 0;	
					vModuleBurnFirClearFifo();
					ret = at_cmd_extern_write_dev_send_data_info(info_json_buf,info_json_sha256, 
									info_json_len,used_index,burn_license_info.test_chip_id);
					if( ret == RESULT_SUCCESS )
					{
						//TRACE_WP("[AT]Success Write data info %d\r\n",used_index);
						burn_license_info.write_license = 1;					
						g_at_analysis.at_len = 0;	
						vModuleBurnFirClearFifo();
						prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_UPLOAD_LICENSE_STATE);
						return RESULT_SUCCESS;
					}
					else
					{
						TRACE_WP("[AT]2 Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf );
						prvTestError();
						return RESULT_ERROR;
					}
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					prvTestError();
					return RESULT_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				prvTestError();
				return RESULT_ERROR;
			}
		}   
		// 无效指令直接返回
		ms_nop_delay(30);
	}

	// 指令超时
	TRACE_WP("[AT]Time out AT cmd\r\n");
	prvTestError();
	return RESULT_ERROR;
	
}


/************************************************************************************************
* 功能描述： 	
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
uint8_t at_cmd_extern_delete_dev_server_license( void )
{
	int i;
	uint8_t ret;
	uint8_t dat; 

	TRACE_WP("AT delete license id\r\n");
	vModuleBurnFirClearFifo();
	at_cmd_extern_tx_string("AT+LICENSE_DELETE\r\n");
	for(i=0;i<10;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = at_cmd_extern_analysis_uart_fifo(dat);
			if( ret == 1 )
			{
				if ( NULL != StrFindSubString( g_at_analysis.at_buf, (uint8_t *)("AT+LICENSE_DELETE=OK") ) )
				{
					TRACE_WP("[WAIT]len=%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );

					// server license ID 删除成功
					burn_license_info.delete_license = 1;
					// 协议处理完成后必须清零解析数据包长度
					g_at_analysis.at_len = 0;	
					return RESULT_SUCCESS;
				}
				else
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[AT]Error AT cmd len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
					prvTestError();
					//burn_license_info.dev_work_state.delete_license = 1;
					g_at_analysis.at_len = 0;	
					vModuleBurnFirClearFifo();
					return RESULT_ERROR;
				}
			}
			else if( ret == 2 )
			{
				// 协议处理完成后必须清零解析数据包长度
				TRACE_WP("[AT]ACK AT cmd ERROR len:%d::%s \r\n", g_at_analysis.at_len,g_at_analysis.at_buf  );
				//burn_license_info.dev_work_state.delete_license = 1;
				prvTestError();
				return RESULT_ERROR;
			}
		}
		// 无效指令直接返回
		ms_nop_delay(30);
	}

	// 指令超时
	TRACE_WP("[AT]Time out AT cmd\r\n");
	prvTestError();
	g_at_analysis.at_len = 0;	
	vModuleBurnFirClearFifo();
	return RESULT_ERROR;
	
}

/************************************************************************************************
* ���������� 	at ָ���������
* ���������   	
* ���������	��
* ����ֵ  �� 	��
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
void at_cmd_extern_into_factory_handle()
{
	uint8_t ret;
	uint8_t i;
	uint8_t j;
	uint32_t time_tick;
	static int rssi_tick;
	BURN_FIR_SIGN read_burn_state;
	read_burn_state = vSysDataGetBurnEvent();
	
	
	if(  xSysDataJudgeBurnEvent(BURN_LICENSE_START_READ_FIR)  )
	{
		ret = at_cmd_extern_get_fw_ver();
		if( ret != RESULT_SUCCESS )
		{
			return ;
		}
	}
	
	// 读取软件版本
	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_READ_PCBA)  )
	{
		ret = at_cmd_extern_read_dev_pcba_ver();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}

	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_READ_CHIPID)  )
	{
		ret = prvReadChipId();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}

	// 读取芯片license ID
	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_READ_LICENSE) )
	{
		ret = at_cmd_extern_read_dev_server_license_id();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}

	//获取License 
	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_GET_LICENSE) )
	{
		ret = at_cmd_extern_get_license_id();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}


	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_WRITE_LICENSE) )
	{				
		// if( xSysDataGetDataBurnFlag() == NEED_WRITE_LICENSE )
		// {
			ret = at_cmd_extern_write_dev_server_license();
			if( ret != RESULT_SUCCESS )
			{
				return ;
			}
		//}
	}

  
	if( xSysDataJudgeBurnEvent(BURN_LICENSE_UPLOAD_LICENSE_STATE) )
	{
		ret = at_cmd_extern_send_burn_license_success();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}
}

void at_cmd_extern_into_count_handle()
{
	uint8_t ret;
	BURN_FIR_SIGN read_burn_state;
	read_burn_state = vSysDataGetBurnEvent();
	TRACE_WP("at_cmd_extern_into_count_handle\r\n");
	//获取License 
	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_GET_LICENSE) )
	{
		ret = at_cmd_extern_get_license_id();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}


	if( xSysDataJudgeBurnEvent(BURN_LICENSE_START_WRITE_LICENSE) )
	{				
		// if( xSysDataGetDataBurnFlag() == NEED_WRITE_LICENSE )
		// {
			ret = at_cmd_extern_count_dev_server_license();
			if( ret != RESULT_SUCCESS )
			{
				return ;
			}
		//}
	}

  
	if( xSysDataJudgeBurnEvent(BURN_LICENSE_UPLOAD_LICENSE_STATE) )
	{
		ret = at_cmd_extern_send_burn_license_success();
		if( ret != RESULT_SUCCESS )
		{
			return;
		}
	}
}

void at_extern_get_AB2036A_fw_ver_handle()
{
	uint8_t dat;
	uint8_t ret;
	IWDG_Feed();//喂狗
	if( burn_license_info.in_factory_mode )
	{
		at_cmd_extern_into_count_handle();	
	}
	while(1)
	{
		if ( 0==vModuleBurnFirGetFifoCount() )	
		{
			break;		
		}
		dat = vModuleBurnFirGetFifoDat();
		ret = at_extern_chip_analysis_uart_fifo(dat);
		if( ret == 0 )
		{
			return;
		}
		g_at_analysis.at_len = 0;	
	}
}

#define AT_CMD_MAIN_HANDLE
/************************************************************************************************
* ���������� 	�����յ������� �Ӵ��ڻ�����ȡһ��ָ��,�������̴���
* ���������   	
* ���������	��
* ����ֵ     �� 	
* ����˵����
* �޸ļ�¼��   
* �޸�����		  �汾��		       �޸���		 �޸�����
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    ����
**************************************************************************************************/
void xBurnLicenseHandle(void)
{
	uint8_t dat;
	uint8_t ret;
	IWDG_Feed();//喂狗
	if( burn_license_info.in_factory_mode )
	{
		at_cmd_extern_into_factory_handle();	
	}
	while(1)
	{
		if ( 0==vModuleBurnFirGetFifoCount() )	
		{
			break;		
		}
		dat = vModuleBurnFirGetFifoDat();
		ret = at_cmd_extern_analysis_uart_fifo(dat);
		if( ret == 0 )
		{
			return;
		}
		g_at_analysis.at_len = 0;	
	}
}




#define START_BURN_BL
void bouffalo_isp_extern_device_start_burn(void)
{
	// // 判断flash 是否异常
	// // 启动程序烧录
	// burn_license_info.en_burn_bl_chip = 1;
	// // 烧录异常计数
	// burn_license_info.burn_bl_fail_tick = 0;
	// burn_license_info.at_bl_chip_fail_tick = 0;
	// // 工作模式切换 1  烧录模式  2  AT 指令模式
	// burn_license_info.wait_chip_work_mode = 1;
	// // 超时时间
	// burn_license_info.burn_time_out_tick = 0;

	// // 切换状态，开关电源
	// EXTERNAL_BOOT_CHOOSE_WORK;
	// EXTERNAL_CHIP_RST_L;
	// BURN_POWER_3V3_OFF;

	// // 切换串口
	// vUar4tDisable();
	// ms_nop_delay(10);
	// uart4_init( BURN_AND_AT_BURN_BAUD );
	// ms_nop_delay(10);

	// // 清除寄存器
	// memset( (void *)(&burn_license_info.chip_burn_state), 0 , sizeof(CHIP_BURN_STATE) );

	// // 复位芯片
	// ms_nop_delay(100);
	// EXTERNAL_BOOT_CHOOSE_BURN;	
	// EXTERNAL_CHIP_RST_H;
	// BURN_POWER_3V3_ON;
	// ms_nop_delay(10);

}


/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_end_burn(void)
{
	// ui_extern_refresh();
	// burn_license_info.burn_and_test_result = 1;
	// burn_license_info.need_test_io = 0;
	// burn_license_info.en_burn_bl_chip = 0;
	// burn_license_info.burn_bl_fail_tick = 0;
	// burn_license_info.at_bl_chip_fail_tick = 0;
	// burn_license_info.wait_chip_work_mode = 0;
	// burn_license_info.burn_time_out_tick = 0;
	// burn_license_info.success_burn_num++;
	// EXTERNAL_CHIP_RST_L;
	// BURN_POWER_3V3_OFF;
	// LED_G_ON;
	// ms_nop_delay(10);
	vSysDataResetBurnEvent();
	vSysDataSetBurnResultState(BURN_STATE_SUCCESS);
	TRACE_WP("[end]bouffalo_isp_extern_device_end_burn\r\n");
	
}

/************************************************************************************************
* Functional 	:	
* Input		:   	None
* Output		:	None
* Return 		: 	None
* Notes		:
* Modification	:   
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
**************************************************************************************************/
void bouffalo_isp_extern_device_fail_burn( void )
{

	burn_license_info.en_burn_bl_chip = 0;
	burn_license_info.burn_bl_fail_tick = 0;
	burn_license_info.at_bl_chip_fail_tick = 0;

	vSysDataResetBurnEvent();
	vSysDataSetBurnResultState(BURN_STATE_ERROR);
	TRACE_WP("[end]bouffalo_isp_extern_device_fail_burn\r\n");
	// burn_license_info.burn_time_out_tick = 0;

	// burn_license_info.fail_burn_num++;

	// burn_license_info.chip_burn_state.end_at_cmd_time = time_system_now_time;
	// TRACE_WP("######################################################################\r\n");
	// TRACE_WP("[ISP]ERROR BURN BL Chip,All Burn Time is:%d ms , tick = %d , fail = %d\r\n",
	// 	burn_license_info.chip_burn_state.end_at_cmd_time-burn_license_info.chip_burn_state.start_bootload_time,
	// 	burn_license_info.success_burn_num,burn_license_info.fail_burn_num);
	// TRACE_WP("Bootload \t erase flash \t Prog flash  \t Check flash \t sha256 (ms) \t   At cmd   \r\n");
	// TRACE_WP(" %5d   \t   %5d     \t   %5d     \t   %5d     \t   %5d    \t   %5d   \t\r\n",
	// 	burn_license_info.chip_burn_state.start_eflash_time-burn_license_info.chip_burn_state.start_bootload_time,
	// 	burn_license_info.chip_burn_state.end_eflash_erase-burn_license_info.chip_burn_state.start_eflash_time,
	// 	burn_license_info.chip_burn_state.end_eflash_prog-burn_license_info.chip_burn_state.end_eflash_erase,
	// 	burn_license_info.chip_burn_state.end_eflash_check-burn_license_info.chip_burn_state.end_eflash_prog,
	// 	burn_license_info.chip_burn_state.end_eflash_time-burn_license_info.chip_burn_state.end_eflash_check,
	// 	burn_license_info.chip_burn_state.end_at_cmd_time-burn_license_info.chip_burn_state.end_eflash_time);	
	// TRACE_WP("######################################################################\r\n");

	// burn_license_info.run_status = 6;
	// burn_license_info.chip_burn_time = burn_license_info.chip_burn_state.end_at_cmd_time-
	// 		burn_license_info.chip_burn_state.start_bootload_time;
	// ui_extern_refresh();

	// EXTERNAL_BOOT_CHOOSE_WORK;	
	// EXTERNAL_CHIP_RST_L;
	// BURN_POWER_3V3_OFF;
	// ms_nop_delay(10);
	
	// TRACE_WP("####################\r\n"); 
	// TRACE_WP(" Fail burn device \r\n");
	// TRACE_WP("####################\r\n");

	//gpio_extern_key_short_down_handle();
	
}




