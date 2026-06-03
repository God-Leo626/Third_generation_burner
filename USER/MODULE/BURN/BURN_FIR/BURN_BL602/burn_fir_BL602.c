/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-18 16:13:05
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-27 16:47:06
 * @FilePath: \1.third_generation_burner\USER\MODULE\BURN\burn_fir.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#include "sys_data.h"
#include "burn_module.h"
#include "usart.h"
#include "eflash_boot_loader_40m_file.h"
#include "debug.h"
#include "W25_Flash.h"
#include "mach_itfa.h"
#include "ipc_data.h"

#define ISP_CMD_ANALYSIS_BUF_LEN		512
#define ISP_RCV_MODE_OK					1
#define ISP_RCV_MODE_FL					5
#define BURN_AND_AT_BURN_BAUD			921600
#define BURN_AND_AT_FAST_BAUD			2000000
#define BURN_AND_AT_CMD_BAUD			921600

extern bool burn_fir_end;
extern bool burn_license_end;

typedef struct _ISP_CMD_ANALYSIS_ST_
{
	uint8_t isp_mode;
	uint8_t isp_need_len;

	uint8_t res1;
	uint8_t res2;
	uint32_t isp_len;
	uint8_t isp_buf[ISP_CMD_ANALYSIS_BUF_LEN];
} ISP_CMD_ANALYSIS;


 
typedef struct  _BURN_FIR_INFORMATION_
{
	uint8_t  burn_fir_error_times;	   //烧录过程中错误次数
	uint32_t start_burn_bootload_time; //记录烧录事件
	uint32_t chip_id_l3_0;			   //记录芯片的CHIP ID
	uint32_t chip_id_h7_4;			  
	uint8_t  bootload_curr_pack_count; //烧录BOOT LOAD 包的索引
    uint8_t  bootload_max_pack_count;  //最大烧录BOOT LOAD 包的数量

	uint32_t eflash_actual_file_len;   //未压缩的文件大小 
	uint32_t eflash_compress_file_len; //压缩后的文件大小
	uint32_t eflash_max_pack_count;    //要烧录固件总的包数
	uint32_t eflash_curr_pack_count;   //现在烧录的包数
}BURN_FIR_INFO;


static volatile BURN_FIR_INFO burn_fir_info;
ISP_CMD_ANALYSIS   g_isp_analysis = {0};
static volatile uint8_t s_burn_init_sign = 0;
static volatile uint8_t s_burn_start_sign = 0;


void isp_cmd_extern_tx_string( uint8_t * p_str )
{
	uart_extern_burn_and_at_uart_tx_buf( p_str, strlen( (int8_t *)p_str ) );
}

void isp_cmd_extern_tx_cmd( uint8_t * p_tx_buf, uint16_t len )
{
	uart_extern_burn_and_at_uart_tx_buf( p_tx_buf, len );
}

void prvCleanIspAnalysis( void )
{
	memset( &g_isp_analysis, 0, sizeof(ISP_CMD_ANALYSIS) );
}

void ms_nop_delay(uint32_t delay_ms)
{
	vTaskDelay(delay_ms);
}

void prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN input_sign)  
{
	TRACE_WP("fir new input_sign = %d\r\n",input_sign);
	burn_fir_info.burn_fir_error_times = 0;
	vSysDataSetBurnResultState(BURN_STATE_BUSY);
	vSysDataSetBurnEvent(input_sign);
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();	
	vDisplayModuleDisBar();
}



uint8_t check_sum_for_buf(uint8_t * buf, int len )
{
	uint8_t check_tmp;
	int i;
	check_tmp = 0;
	for (i=0;i<len;i++)
	{
		check_tmp += buf[i];
	}
	return check_tmp;
}
			

/************************************************************************************************
* 功能描述： 	ISP 指令解析处理
**************************************************************************************************/
uint8_t isp_cmd_extern_analysis_uart_fifo( uint8_t tmp, uint8_t ok_need_len)
{
//	uint8_t ret;


	// ISP 缓冲为空
	if ( 0 == g_isp_analysis.isp_len )	
	{	
		if ( ( tmp=='O' )||( tmp=='F' ) )		
		{
			// 保存数据到isp 缓冲
			g_isp_analysis.isp_buf[g_isp_analysis.isp_len++] = tmp;		
		}
	}
	else if ( 1 == g_isp_analysis.isp_len )	
	{
		if ( ( tmp=='K' )||( tmp=='L' ) )		
		{
			// 保存数据到isp 缓冲
			g_isp_analysis.isp_buf[g_isp_analysis.isp_len++] = tmp;	
			// 模式判断
			if( (g_isp_analysis.isp_buf[0]=='O')&&(g_isp_analysis.isp_buf[1]=='K') )
			{
				// OK 模式
				g_isp_analysis.isp_mode = ISP_RCV_MODE_OK;
				g_isp_analysis.isp_need_len = ok_need_len;
				if( g_isp_analysis.isp_need_len == 0)
				{
					//TRACE_WP("[ISP]ZERO ack, len=%d::%s \r\n", g_isp_analysis.isp_len,g_isp_analysis.isp_buf  );
					return RESULT_SUCCESS;	
				}
			}
			else if( (g_isp_analysis.isp_buf[0]=='F')&&(g_isp_analysis.isp_buf[1]=='L') )
			{
				// FL 模式
				g_isp_analysis.isp_mode = ISP_RCV_MODE_FL;
				g_isp_analysis.isp_need_len = 2;
				TRACE_WP("[ISP]Wait FL\r\n" );
			}
			else
			{
				// 异常重新读取
				TRACE_WP("[ISP]2 No find OK or FL %s\r\n" ,g_isp_analysis.isp_buf );
				prvCleanIspAnalysis();
			}
		}
		else
		{
			// 异常重新读取
			TRACE_WP("[ISP]1 No find OK or FL\r\n" );
			prvCleanIspAnalysis();		
		}
	}
	else
	{
		// 保存数据到isp 缓冲
		g_isp_analysis.isp_buf[g_isp_analysis.isp_len++] = tmp;	//
		if( (g_isp_analysis.isp_len-2) >=  g_isp_analysis.isp_need_len )
		{
			// 等待足够数据
			g_isp_analysis.isp_buf[g_isp_analysis.isp_len] = '\0';		
			//g_isp_analysis.isp_len = g_isp_analysis.isp_len - 1;
			
			//TRACE_WP("[ISP]len=%d::%s \r\n", g_isp_analysis.isp_len,g_isp_analysis.isp_buf  );

			return RESULT_SUCCESS;	
		}
		
		// ISP 缓冲满 丢弃数据，重新接收
		if ( g_isp_analysis.isp_len >= ISP_CMD_ANALYSIS_BUF_LEN )	
		{
			TRACE_WP("[ISP]lost at more len %d\r\n",ISP_CMD_ANALYSIS_BUF_LEN);
			prvCleanIspAnalysis();	
		}
	}
	return RESULT_ERROR;
}


void isp_bootload_extern_find_cmd_error( void )
{
	uint8_t log_buf[256] = {0};
	// AT 指令异常判断
	burn_fir_info.burn_fir_error_times++;
	vModuleBurnFirClearFifo();
	if(burn_fir_info.burn_fir_error_times >= 3 )
	{
		sprintf(log_buf,"烧录固件失败 错误码%d\r\n",vSysDataGetBurnEvent());
		vSysDataSetBurnChipLog(log_buf);
		TRACE_WP("[isp_bootload]isp_bootload error more than %d timers \r\n",burn_fir_info.burn_fir_error_times);
		vSysDataResetBurnEvent();
		vSysDataSetBurnResultState(BURN_STATE_ERROR);
	}
}







static uint8_t  isp_cmd_extern_bl_bootload_sync( void )
{
	uint8_t ret;
	uint8_t dat;
	int i;
	int sync_need_len;
	
	TRACE_WP("isp_cmd_extern_bl_bootload_sync\r\n");
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// 确定同步7ms 数据量
	// 发送0x55 进行同步
	dat = 0x55;
	sync_need_len = BURN_AND_AT_BURN_BAUD/1000;
	for(i=0;i<sync_need_len;i++)
	{
		uart_extern_seng_0x55();
	}
	ms_nop_delay(20);
	// 查看是否同步成功
	for(i=0;i<30;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount())	
			{
				break;		
			}

			// 从接收缓冲读取一个字符
			dat = vModuleBurnFirGetFifoDat();
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					TRACE_WP("OK\r\n");
					// 协议处理完成后必须清零解析数据包长度
					//TRACE_WP("[ISP]Success Bootload SYNC \r\n");
					burn_fir_info.start_burn_bootload_time = xTaskGetTickCount();
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_GET_CHIP_INFO);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload SYNC ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		ms_nop_delay(20);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload SYNC\r\n");
	isp_bootload_extern_find_cmd_error();
	return RESULT_ERROR;
}

uint8_t isp_cmd_extern_bl_bootload_chip_info( void )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
	TRACE_WP("isp_cmd_extern_bl_bootload_chip_info\r\n");
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// Chip info 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x10;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	//TRACE_WP("[ISP]isp_cmd_extern_bl_bootload_chip_info\r\n");

	// 查看是否获取成功
	for(i=0;i<30;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 22);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度

					// 获取chip id
					tx_len = 16;
					burn_fir_info.chip_id_l3_0 = U8TU32LTH(	
								g_isp_analysis.isp_buf[tx_len],g_isp_analysis.isp_buf[tx_len+1],
								g_isp_analysis.isp_buf[tx_len+2],g_isp_analysis.isp_buf[tx_len+3]);

					tx_len += 4;
					burn_fir_info.chip_id_h7_4 = U8TU32LTH(	
								g_isp_analysis.isp_buf[tx_len],g_isp_analysis.isp_buf[tx_len+1],
								g_isp_analysis.isp_buf[tx_len+2],g_isp_analysis.isp_buf[tx_len+3]);
				
					TRACE_WP("[ISP]Success Bootload chip info,Chip id:%08X %08X\r\n",	burn_fir_info.chip_id_h7_4,
																burn_fir_info.chip_id_l3_0 );
		
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_SET_BOOTLOAD_HEADER);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload chip info ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}
	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload chip info\r\n");
	isp_bootload_extern_find_cmd_error();
	return RESULT_ERROR;
}


#define ISP_BOOTLOAD_HEADER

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
uint8_t isp_cmd_extern_bl_bootload_header_set( void )
{
	uint8_t ret;
	uint8_t dat;
	int i;
	TRACE_WP("isp_cmd_extern_bl_bootload_header_set\r\n");
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// bootload header 指令
	isp_cmd_extern_tx_cmd( (uint8_t *)bl_bootload_header_table,180);
	
	// 查看是否获取成功
	for(i=0;i<30;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					//TRACE_WP("[ISP]Success Bootload bootload header set\r\n");
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_SET_SEGMENT_HEADER);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload bootload header set ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload bootload header set\r\n");
	isp_bootload_extern_find_cmd_error();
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
uint8_t isp_cmd_extern_bl_segment_header_set( void )
{
	uint8_t ret;
	uint8_t dat;
	int i;
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// segment header 指令
	isp_cmd_extern_tx_cmd( (uint8_t *)bl_segment_header_table,20);

	// 查看是否获取成功
	for(i=0;i<30;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					//TRACE_WP("[ISP]Success Bootload segment header set\r\n");
					burn_fir_info.bootload_curr_pack_count = 0;
					burn_fir_info.bootload_max_pack_count = BL_BURN_SEGMENT_DATA_PKT_NUM;
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_WRITE_SEGMENT_DATA);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload segment header set ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload segment header set\r\n");
	isp_bootload_extern_find_cmd_error();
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
uint8_t isp_cmd_extern_bl_segment_data_set( void )
{
	uint8_t ret;
	uint8_t dat;
	int i;
	uint16_t tx_len;
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// segment_data 指令
	// 获取文件长度
	tx_len = U8TU16( bl_segment_data_table[burn_fir_info.bootload_curr_pack_count][3],
					bl_segment_data_table[burn_fir_info.bootload_curr_pack_count][2]);
	isp_cmd_extern_tx_cmd( 
			(uint8_t *)bl_segment_data_table[burn_fir_info.bootload_curr_pack_count],tx_len+4);

	TRACE_WP("[ISP]bl_segment_data%d:%d\r\n",burn_fir_info.bootload_curr_pack_count,tx_len+4);

	// 查看是否获取成功
	for(i=0;i<30;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					//TRACE_WP("[ISP]Success Bootload segment data set\r\n");
					TRACE_WP("*");
					burn_fir_info.bootload_curr_pack_count++;
					if( burn_fir_info.bootload_curr_pack_count >= BL_BURN_SEGMENT_DATA_PKT_NUM)
					{
						// 完成数据烧录
						//TRACE_WP("\r\n[ISP]end Success Bootload segment data set\r\n");
						prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_CHECK_CHIP_IMAGE);
					}
					
					vModuleBurnFirClearFifo();
					prvCleanIspAnalysis();
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload segment data set ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload segment data set\r\n");
	isp_bootload_extern_find_cmd_error();
	return RESULT_ERROR;
}

#define BL_CHECK_IMAGE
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
uint8_t isp_cmd_extern_bl_bootload_chip_image( void )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
	TRACE_WP("isp_cmd_extern_bl_bootload_chip_image\r\n");
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// Chip image 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x19;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	//TRACE_WP("[ISP]isp_cmd_extern_bl_bootload_chip_image\r\n");

	// 查看是否获取成功
	for(i=0;i<50;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					//TRACE_WP("[ISP]Success Bootload chip image\r\n");
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_RUN_IMAGE);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload chip image ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload chip image i:%d\r\n",i);
	isp_bootload_extern_find_cmd_error();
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
uint8_t isp_cmd_extern_bl_bootload_run_image( void )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// Chip image 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x1a;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	//TRACE_WP("[ISP]isp_cmd_extern_bl_bootload_run_image\r\n");

	// 查看是否获取成功
	for(i=0;i<30;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					//TRACE_WP("[ISP]Success Bootload run image\r\n");
					
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_EFLASH_SYNC);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Bootload run image ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Bootload run image\r\n");
	isp_bootload_extern_find_cmd_error();
	return RESULT_ERROR;
}

#define ISP_EFLASH_SYNC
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
uint8_t isp_cmd_extern_bl_eflash_sync( void )
{
	uint8_t ret;
	uint8_t dat;
	int i;
	int sync_need_len;
	TRACE_WP("isp_cmd_extern_bl_eflash_sync\r\n");
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// 确定同步7ms 数据量
	// 发送0x55 进行同步
	// dat = 0x55;
	// sync_need_len = 7*BURN_AND_AT_FAST_BAUD/10000;
	// for(i=0;i<sync_need_len;i++)
	// {
	// 	isp_cmd_extern_tx_cmd(&dat,1);
	// }
	
	dat = 0x55;
	sync_need_len = BURN_AND_AT_FAST_BAUD/1000;
	for(i=0;i<sync_need_len;i++)
	{
		uart_extern_seng_0x55();
	}
	ms_nop_delay(20);

	TRACE_WP("[ISP]eflash sync len=%d\r\n",sync_need_len);

	// 查看是否同步成功
	for(i=0;i<50;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[ISP]Success eflash SYNC \r\n");
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_ERASE_EFLASH);

					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL eflash SYNC ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out eflash SYNC\r\n");
	isp_bootload_extern_find_cmd_error();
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
uint8_t isp_cmd_extern_bl_eflash_chip_erase( void  )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
//	uint32_t tmp;

	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// erase flash 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x3C;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	// 和校验
	p_tx_buf[1] = check_sum_for_buf(&p_tx_buf[2],tx_len-2);

	// 发送指令
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	//TRACE_WP("[ISP]Eflash erase Chip\r\n");
	// 查看是否获取成功
	for(i=0;i<200;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			//TRACE_WP("%02X ",dat);
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_PROG_EFLASH_DATA);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Eflash erase Chip ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		ms_nop_delay(20);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Eflash erase Chip i:%d\r\n", i);
	isp_bootload_extern_find_cmd_error();
	prvCleanIspAnalysis();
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
uint8_t isp_cmd_extern_bl_eflash_erase_flash( uint32_t start_addr,uint32_t end_addr )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
	uint32_t tmp;
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// erase flash 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x30;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x08;
	p_tx_buf[tx_len++] = 0x00;
	// start addr
	tmp = start_addr;
	p_tx_buf[tx_len++] = ( (tmp)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>8)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>16)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>24)&0x00ff );
	
	// end addr
	tmp = end_addr;
	p_tx_buf[tx_len++] = ( (tmp)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>8)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>16)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>24)&0x00ff );
	// 和校验
	p_tx_buf[1] = check_sum_for_buf(&p_tx_buf[2],tx_len-2);

	// 发送指令
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	TRACE_WP("[ISP]Eflash erase flash start:%08X,END:%08X\r\n",start_addr,end_addr);
	ms_nop_delay(3);
	// 查看是否获取成功
	for(i=0;i<150;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度

					// burn_fir_info.end_eflash_erase = time_system_now_time;
					// burn_fir_info.erase_eflash = 1;
					
					// TRACE_WP("[ISP]Success Eflash erase flash used time:%d ms\r\n",
					// 			burn_fir_info.end_eflash_erase 
					// 			- burn_fir_info.start_eflash_time );
					
					// vModuleBurnFirClearFifo();
					// prvCleanIspAnalysis();
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_PROG_EFLASH_DATA);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Eflash erase flash ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					vModuleBurnFirClearFifo();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		ms_nop_delay(50);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Eflash erase flash\r\n");
	vModuleBurnFirClearFifo();
	return RESULT_ERROR;
}


#define ISP_EFLASH_PROG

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
uint8_t isp_cmd_extern_bl_eflash_compress_prog_flash( void )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
	uint32_t tmp;
	uint32_t write_addr;
	uint32_t write_len;
	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// compress prog flash 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x3F;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;

	// 读取数据
	write_addr = burn_fir_info.eflash_curr_pack_count * 4096;
	vW25FlashReadData(FLASH_ID_BURN,w25q_read_buf,4096 , write_addr );

	// 长度计算
	if( (write_addr+4096) > burn_fir_info.eflash_compress_file_len )
	{
		// 最后一包数据
		write_len = burn_fir_info.eflash_compress_file_len - write_addr;
	}
	else
	{
		write_len = 4096;
	}
	tmp = write_len+4;
	p_tx_buf[2] = ( (tmp)&0x00ff );
	p_tx_buf[3] = ( (tmp>>8)&0x00ff );

	// start addr 3b  + 1b first pkt flag
	if ( burn_fir_info.eflash_curr_pack_count == 0)
	{
		tmp = 0x80000000;
	} 
	else
	{
		tmp = write_addr;
	}
	p_tx_buf[tx_len++] = ( (tmp)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>8)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>16)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>24)&0x00ff );
	
	// 和校验
	p_tx_buf[1] = check_sum_for_buf(p_tx_buf+2,tx_len-2) +  check_sum_for_buf(w25q_read_buf,write_len);

	// 发送指令
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	isp_cmd_extern_tx_cmd(w25q_read_buf,write_len);
	/*TRACE_WP("[ISP]Eflash compress prog %d,len:%d,check:%02x\r\n",burn_fir_info.eflash_curr_pack_count,
					write_len,p_tx_buf[1]);*/
	vTaskDelay(5);
	// 查看是否获取成功
	for(i=0;i<200;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("@");
					burn_fir_info.eflash_curr_pack_count++;
					if( burn_fir_info.eflash_curr_pack_count >= burn_fir_info.eflash_max_pack_count )
					{
						TRACE_WP("\r\n[ISP]End Success compress prog flash time=%d\r\n");
						prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_PROG_EFLASH_CHECK);
					}
					vModuleBurnFirClearFifo();
					prvCleanIspAnalysis();
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Eflash compress prog flash ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		vTaskDelay(5);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Eflash compress prog flash\r\n");
	isp_bootload_extern_find_cmd_error();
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
uint8_t isp_cmd_extern_bl_eflash_check_flash_write( void )
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;

	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// flash program check 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x3A;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x00;

	// 发送指令
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	//TRACE_WP("[ISP]Eflash flash program check\r\n");
	vTaskDelay(5);
	// 查看是否获取成功
	for(i=0;i<50;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 0);
			if( ret == RESULT_SUCCESS )
			{
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[ISP]Success flash program check\r\n");
					//burn_fir_info.end_eflash_check = time_system_now_time;
					//burn_fir_info.prog_eflash_check = 1;
					//vModuleBurnFirClearFifo();
					//prvCleanIspAnalysis();
					prvTestSucessSetNewBurnFirSign(BURN_FIR_SIGN_PROG_SHA256_CHECK);
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Eflash flash program check ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		ms_nop_delay(25);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Eflash flash program check\r\n");
	isp_bootload_extern_find_cmd_error();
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
uint8_t isp_cmd_extern_bl_eflash_sha256_check( uint32_t start_addr,uint32_t check_len)
{
	uint8_t ret;
	uint8_t dat;
	uint8_t p_tx_buf[32];
	uint16_t tx_len;
	int i;
	uint32_t tmp;

	
	// 清除fifo 及解析源
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();

	// flash program check 指令
	tx_len = 0;
	p_tx_buf[tx_len++] = 0x3D;
	p_tx_buf[tx_len++] = 0x00;
	p_tx_buf[tx_len++] = 0x08;
	p_tx_buf[tx_len++] = 0x00;

	// start addr
	tmp = start_addr;
	p_tx_buf[tx_len++] = ( (tmp)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>8)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>16)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>24)&0x00ff );

	// end addr
	tmp = start_addr+check_len;
	p_tx_buf[tx_len++] = ( (tmp)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>8)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>16)&0x00ff );
	p_tx_buf[tx_len++] = ( (tmp>>24)&0x00ff );
	p_tx_buf[1] = check_sum_for_buf(&p_tx_buf[2],tx_len-2);

	// 发送指令
	isp_cmd_extern_tx_cmd(p_tx_buf,tx_len);
	//TRACE_WP("[ISP]Eflash sha256 check %08X\r\n",tmp);
	vTaskDelay(5);
	// 查看是否获取成功
	for(i=0;i<50;i++)
	{
		while(1)
		{
			if ( 0==vModuleBurnFirGetFifoCount() )	
			{
				// FIFO 中无数据
				break;		
			}

			// 从接收缓冲读取一个字符
			dat =vModuleBurnFirGetFifoDat();	
			// 协议解析
			ret = isp_cmd_extern_analysis_uart_fifo(dat , 34);
			if( ret == RESULT_SUCCESS )
			{   
				if(g_isp_analysis.isp_mode == ISP_RCV_MODE_OK )
				{
					// 协议处理完成后必须清零解析数据包长度
					TRACE_WP("[ISP]Success sha256 check len=%d\r\nsha256:",g_isp_analysis.isp_len);
					for(tx_len=4;tx_len<g_isp_analysis.isp_len;tx_len++)
					{
						TRACE_WP("%02X ",g_isp_analysis.isp_buf[tx_len]);
						if(burn_load_info.file_des_sha256[tx_len-4] != g_isp_analysis.isp_buf[tx_len])
						{
							TRACE_WP("[ISP]BL Sha256 check ERROR at%d,need:%02X But:%02X\r\n",tx_len-4,
									burn_load_info.file_des_sha256[tx_len-4],g_isp_analysis.isp_buf[tx_len]);

							isp_bootload_extern_find_cmd_error();
							prvCleanIspAnalysis();
							return RESULT_ERROR;
						}
					}
					TRACE_WP("\r\n");
					burn_fir_info.burn_fir_error_times = 0;
					
					vModuleBurnFirClearFifo();
					prvCleanIspAnalysis();	
					return RESULT_SUCCESS;
				}
				else
				{
					// 解析失败
					TRACE_WP("[ISP]FL Eflash sha256 check ,ERROR Code:%02X%02X\r\n",g_isp_analysis.isp_buf[2],g_isp_analysis.isp_buf[3]);
					isp_bootload_extern_find_cmd_error();
					return RESULT_ERROR;
				}
			}	
		}
		// 无效指令直接返回
		ms_nop_delay(10);
	}

	// 超时解析失败
	TRACE_WP("[ISP]Time out Eflash sha256 check %d\r\n",g_isp_analysis.isp_len);
	for(tx_len=0;tx_len<g_isp_analysis.isp_len;tx_len++)
	{
		TRACE_WP("%02X ",g_isp_analysis.isp_buf[tx_len]);
	}
	TRACE_WP("\r\n");
	isp_bootload_extern_find_cmd_error();
	return RESULT_ERROR;
}






#define ISP_CMD_MAIN_HANDLE
/************************************************************************************************
* 功能描述： 	处理收到的数据 从串口缓冲提取一条指令,并且立刻处理
* 输入参数：   	
* 输出参数：	无
* 返回值     ： 	
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/

void prvInitInfo(void)
{
	if(s_burn_init_sign == 0)
	{
		//设置IO
		TRACE_WP("bl602 prvInitInfo \r\n");
		vGpioSetGpioModeOutPut(BURN_PIN12_BOOT_GPIO,BURN_PIN12_BOOT_PIN);
		vGpioSetGpioModeOutPut(BURN_PIN9_RST_GPIO,BURN_PIN9_RST_PIN);
		vGpioSetGpioModeOutPut(BURN_PIN1_2_POW_5V_GPIO,BURN_PIN1_2_POW_5V_PIN);
		vGpioSetGpioModeOutPut(BURN_PIN_19_20_POW_3V_GPIO,BURN_PIN_19_20_POW_3V_PIN);
		//初始化串口
		s_burn_init_sign = 1;	
		IWDG_Enable();       //使能看门狗
	}
}


void prvbL602BurnStart(void)
{
	if(xSysDataJudgeBurnResultState(BURN_STATE_START) == 1)
	{
		TRACE_WP("prvbL602BurnStart\r\n");
		vMachItfa3VPowOff();
		vMachItfa5VPowOff();
		vMachItfaSetBootModeWork();
		vMachItfaSetRstL();
		VUuart4BurnDeInit();
		vTaskDelay(100);
		vMachItfaSetBootModeBurn();
		vMachItfaSetRstH();
		vMachItfa3VPowOn();
		vMachItfa5VPowOn();
		VUuart4BurnInit(921600);
		vSysDataSetBurnResultState(BURN_STATE_BUSY);
		prvTestBurnBeginDisBarState(BURN_FIR_SIGN_BOOTLOAD_SYNC);
	}
}




static void prvBurnBl602FirHandle(void)
{
	uint8_t ret;
	BURN_FIR_SIGN read_burn_state;
	read_burn_state = vSysDataGetBurnEvent();
	IWDG_Feed();//喂狗
	switch (read_burn_state)
	{
		// 烧录BOOTLOAD 阶段	// 判断是否同步成功
		case BURN_FIR_SIGN_BOOTLOAD_SYNC: 
		{
			vDisplayModuleUpdatInfa();
        	vTaskDelay(75);
			isp_cmd_extern_bl_bootload_sync();	
		}break;

		// 判断是否获取芯片INFO 成功		
		case BURN_FIR_SIGN_GET_CHIP_INFO: 
		{
			isp_cmd_extern_bl_bootload_chip_info();	
		}break;

		// 判断是否配置BootLoader header
		case BURN_FIR_SIGN_SET_BOOTLOAD_HEADER: 
		{
			isp_cmd_extern_bl_bootload_header_set();	
		}break;

		// 判断是否配置segment header
		case BURN_FIR_SIGN_SET_SEGMENT_HEADER: 
		{
			isp_cmd_extern_bl_segment_header_set();	
		}break;

		// 判断是否完成segment data 烧录
		case BURN_FIR_SIGN_WRITE_SEGMENT_DATA: 
		{
			isp_cmd_extern_bl_segment_data_set();	
		}break;

		// 判断是否完成chip image
		case BURN_FIR_SIGN_CHECK_CHIP_IMAGE: 
		{
			isp_cmd_extern_bl_bootload_chip_image();	
		}break;

		// 是否运行image
		case BURN_FIR_SIGN_RUN_IMAGE: 
		{
			ret = isp_cmd_extern_bl_bootload_run_image();
			if( ret == RESULT_SUCCESS )
			{
				// image 已经运行
				// 切换烧录串口波特率
				TRACE_WP("AT HERE\r\n");
				VUuart4BurnDeInit();
				ms_nop_delay(10);
				VUuart4BurnInit( BURN_AND_AT_FAST_BAUD );
				ms_nop_delay(10);
			}
		
		}break;

		// 烧录EFLASH 阶段
		// 总长度2070197
		// 压缩后长度419892
		// sha256:B5 84 ED 1B F3 52 A0 A1 93 5B 39 FF 45 BE 9A 9C AE CF F5 D7 86 4B 50 AF 94 DC 27 CF AD 32 A0 FF 
		// eflash 是否同步
		case BURN_FIR_SIGN_EFLASH_SYNC: 
		{
			ret = isp_cmd_extern_bl_eflash_sync();
			if( ret == RESULT_SUCCESS )
			{
				// 总长度2070197
				// 压缩后长度419892 传输长度为419892
				// burn_fir_info.start_eflash_time = time_system_now_time;
				// TRACE_WP("\r\n[ISP]Bootload segment time:%d\r\n",burn_fir_info.start_eflash_time - burn_fir_info.start_bootload_time );
						
				burn_fir_info.eflash_actual_file_len = burn_load_info.actual_file_len;
				burn_fir_info.eflash_compress_file_len = burn_load_info.upgrade_file_len;
				burn_fir_info.eflash_max_pack_count = (burn_fir_info.eflash_compress_file_len+4095)/4096;
				burn_fir_info.eflash_curr_pack_count = 0;

				//system_run_ram.chip_burn_time = burn_fir_info.start_eflash_time - burn_fir_info.start_bootload_time;		
				//ui_extern_refresh();
			}
		}break;

		// 擦除FLASH 是否完成
		case BURN_FIR_SIGN_ERASE_EFLASH: 
		{
			isp_cmd_extern_bl_eflash_chip_erase();	
		}break;

		// 是否完成EFLASH 烧录
		case BURN_FIR_SIGN_PROG_EFLASH_DATA: 
		{
			isp_cmd_extern_bl_eflash_compress_prog_flash();	
		}break;

		// 是否完成EFLASH 校验
		case BURN_FIR_SIGN_PROG_EFLASH_CHECK: 
		{
			isp_cmd_extern_bl_eflash_check_flash_write();	
		}break;
			
		case BURN_FIR_SIGN_PROG_SHA256_CHECK: 
		{
			ret = isp_cmd_extern_bl_eflash_sha256_check( 0, burn_fir_info.eflash_actual_file_len);
			if( ret == RESULT_SUCCESS )
			{
				// 切换为AT 检测模式
				TRACE_WP("[AT]Change Mode To AT Factory\r\n");		

				vMachItfaSetBootModeWork();
				vMachItfaSetRstL();
				vMachItfa3VPowOff();
				VUuart4BurnDeInit();
				ms_nop_delay(100);
				VUuart4BurnInit( BURN_AND_AT_CMD_BAUD );		
				vModuleBurnFirClearFifo();
				prvCleanIspAnalysis();
				ms_nop_delay(10);
				vMachItfaSetRstH();
				vMachItfa3VPowOn();
				vBurnDataInitData();
			  burn_fir_end = 1;
				burn_license_end = 0;
				vSysDataSetBurnEvent(BURN_LICENSE_START_READ_FIR);
				TRACE_WP("Success Wait For burn license\r\n");
				vSysDataSetBurnChipLog((uint8_t *) "固件烧录成功\n");
			}	
		}break;

		default:
			break;
	}
}



void xBurnBl602FirHandle(void)
{
	prvInitInfo();
	prvbL602BurnStart();
  	prvBurnBl602FirHandle();
}

#define END_ISP_CMD



