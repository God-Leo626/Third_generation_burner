/*
 * @Author: WHP 
 * @Date: 2024-05-21
 * @fun  by: 转意 保持数据 16进制的大型传输
 */

#include "ipc_data.h"
#include "debug.h"






// CRC-CCITT lookup table  Polynominal = 0x1021   初始值为0x0000
// X^15+X^12+X^5+1
// 此table 用于协议处理crc16 计算
static const uint16_t sc_protocol_ccitt_crc_table[256] = 
{
0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50A5, 0x60C6, 0x70E7,
0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C, 0xD1AD, 0xE1CE, 0xF1EF,
0x1231, 0x0210, 0x3273, 0x2252, 0x52B5, 0x4294, 0x72F7, 0x62D6,
0x9339, 0x8318, 0xB37B, 0xA35A, 0xD3BD, 0xC39C, 0xF3FF, 0xE3DE,
0x2462, 0x3443, 0x0420, 0x1401, 0x64E6, 0x74C7, 0x44A4, 0x5485,
0xA56A, 0xB54B, 0x8528, 0x9509, 0xE5EE, 0xF5CF, 0xC5AC, 0xD58D,
0x3653, 0x2672, 0x1611, 0x0630, 0x76D7, 0x66F6, 0x5695, 0x46B4,
0xB75B, 0xA77A, 0x9719, 0x8738, 0xF7DF, 0xE7FE, 0xD79D, 0xC7BC,
0x48C4, 0x58E5, 0x6886, 0x78A7, 0x0840, 0x1861, 0x2802, 0x3823,
0xC9CC, 0xD9ED, 0xE98E, 0xF9AF, 0x8948, 0x9969, 0xA90A, 0xB92B,
0x5AF5, 0x4AD4, 0x7AB7, 0x6A96, 0x1A71, 0x0A50, 0x3A33, 0x2A12,
0xDBFD, 0xCBDC, 0xFBBF, 0xEB9E, 0x9B79, 0x8B58, 0xBB3B, 0xAB1A,
0x6CA6, 0x7C87, 0x4CE4, 0x5CC5, 0x2C22, 0x3C03, 0x0C60, 0x1C41,
0xEDAE, 0xFD8F, 0xCDEC, 0xDDCD, 0xAD2A, 0xBD0B, 0x8D68, 0x9D49,
0x7E97, 0x6EB6, 0x5ED5, 0x4EF4, 0x3E13, 0x2E32, 0x1E51, 0x0E70,
0xFF9F, 0xEFBE, 0xDFDD, 0xCFFC, 0xBF1B, 0xAF3A, 0x9F59, 0x8F78,
0x9188, 0x81A9, 0xB1CA, 0xA1EB, 0xD10C, 0xC12D, 0xF14E, 0xE16F,
0x1080, 0x00A1, 0x30C2, 0x20E3, 0x5004, 0x4025, 0x7046, 0x6067,
0x83B9, 0x9398, 0xA3FB, 0xB3DA, 0xC33D, 0xD31C, 0xE37F, 0xF35E,
0x02B1, 0x1290, 0x22F3, 0x32D2, 0x4235, 0x5214, 0x6277, 0x7256,
0xB5EA, 0xA5CB, 0x95A8, 0x8589, 0xF56E, 0xE54F, 0xD52C, 0xC50D,
0x34E2, 0x24C3, 0x14A0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
0xA7DB, 0xB7FA, 0x8799, 0x97B8, 0xE75F, 0xF77E, 0xC71D, 0xD73C,
0x26D3, 0x36F2, 0x0691, 0x16B0, 0x6657, 0x7676, 0x4615, 0x5634,
0xD94C, 0xC96D, 0xF90E, 0xE92F, 0x99C8, 0x89E9, 0xB98A, 0xA9AB,
0x5844, 0x4865, 0x7806, 0x6827, 0x18C0, 0x08E1, 0x3882, 0x28A3,
0xCB7D, 0xDB5C, 0xEB3F, 0xFB1E, 0x8BF9, 0x9BD8, 0xABBB, 0xBB9A,
0x4A75, 0x5A54, 0x6A37, 0x7A16, 0x0AF1, 0x1AD0, 0x2AB3, 0x3A92,
0xFD2E, 0xED0F, 0xDD6C, 0xCD4D, 0xBDAA, 0xAD8B, 0x9DE8, 0x8DC9,
0x7C26, 0x6C07, 0x5C64, 0x4C45, 0x3CA2, 0x2C83, 0x1CE0, 0x0CC1,
0xEF1F, 0xFF3E, 0xCF5D, 0xDF7C, 0xAF9B, 0xBFBA, 0x8FD9, 0x9FF8,
0x6E17, 0x7E36, 0x4E55, 0x5E74, 0x2E93, 0x3EB2, 0x0ED1, 0x1EF0
};



uint16_t prvCcittCrc16Calculation(uint8_t * p_buff,uint16_t len,uint16_t initial_crc)
{
	
	while(len>0)
	{
		initial_crc = (initial_crc << 8) ^ sc_protocol_ccitt_crc_table[ ( ( initial_crc>>8 ) ^ *p_buff ) & 0xff ]; 
		len--;
		p_buff++;
	}

	return initial_crc;   	
}





/************************************************************************************************
* 功能描述： 	转义保存收到的数据
**************************************************************************************************/
uint8_t  prvIpcMsgCheck(uint8_t *p_msg_dat, uint32_t msg_len)
{
	uint16_t  tmp;
	uint16_t  crc_check;
	
	tmp = U8TU16( p_msg_dat[ IPC_MSG_PROTOCOL_LEN_H] ,  p_msg_dat[ IPC_MSG_PROTOCOL_LEN_L]   );

	if(tmp != msg_len)
	{
		// 数据长度不匹配
		TRACE("len_error read=%d,len=%d",tmp,msg_len );
		return RESULT_ERROR;
	}

	tmp = U8TU16( p_msg_dat[  msg_len - 2] , p_msg_dat[  msg_len -1]  );
	
	crc_check = prvCcittCrc16Calculation( p_msg_dat , msg_len - 2 , PROTOCOL_INITIAL_VAL );
	if(crc_check != tmp)
	{
		// crc 校验失败
		TRACE("crc_error read=%04X,check=%04X", tmp, crc_check);
		return RESULT_ERROR;
	}
	return RESULT_SUCCESS;
}




uint8_t  xIpcDataCheckIpcPkt(uint8_t tmp,IPC_MSG_APP_PKT *p_pkt_buf)
{   
	static uint8_t ipc_pkt_flag = 0x00;
	uint8_t ret;

	if ( 0 == ipc_pkt_flag)
	{
		//等待包分隔标志
		if ( IPC_PKT_FLAG == tmp )
		{
			ipc_pkt_flag = 1;
			p_pkt_buf->lenth = 0;
				
		}
	} 
	else
	{
		if ( 2 == ipc_pkt_flag )
		{
		
			//前一个收到的字符是转义字符
			if ( IPC_SHIFT_FLAG_PKT == tmp )
			{
				p_pkt_buf->dat[p_pkt_buf->lenth] = IPC_PKT_FLAG;
				p_pkt_buf->lenth++;
			}
			else if ( IPC_SHIFT_FLAG_SHIFT == tmp )
			{
				p_pkt_buf->dat[p_pkt_buf->lenth] = IPC_SHIFT_FLAG;
				p_pkt_buf->lenth++;
			}
			ipc_pkt_flag = 1;
		}
		else if ( IPC_PKT_FLAG == tmp )
		{
	
			//收到了分隔标志
			if ( p_pkt_buf->lenth>= IPC_MSG_PKT_HEAD_SIZE )
			{
				//收到完整数据包
				ret = prvIpcMsgCheck( p_pkt_buf->dat , p_pkt_buf->lenth );
				if( ret == RESULT_SUCCESS )
				{
					// 包校验成功
					p_pkt_buf->lenth = p_pkt_buf->lenth - 2;
					TRACE("read pkt len=%d",p_pkt_buf->lenth);
					ipc_pkt_flag = 0;
					return  RESULT_SUCCESS;
				}
				else
				{
					// 无效数据包
					p_pkt_buf->lenth=0;
				}
				
			}
			else
			{
			
				//以新收到这个作为包头，前面收到的数据都去掉
				p_pkt_buf->lenth=0;
			}
		}
		else
		{
			if ( IPC_SHIFT_FLAG == tmp )
			{
			
				ipc_pkt_flag = 2;	
			}
			else
			{
				
				ipc_pkt_flag = 1;
				p_pkt_buf->dat[p_pkt_buf->lenth] = tmp;
				p_pkt_buf->lenth++;
				//长度检查
				if (p_pkt_buf->lenth >= UART_MSG_RX_BUFFER_LEN-10 )
				{
				
					//数据包长度超过了允许长度，丢弃
					ipc_pkt_flag = 0;
					p_pkt_buf->lenth = 0; 
				}
			}
		}
	}
	return RESULT_OTHER ;
}



void nop_delay_ms(uint32_t ms)
{
	uint32_t i,k;
	for(i = 10490; i>0 ;i--)
	{
		for(k = 4 * ms ; k > 0 ; k--);
	}
}


uint8_t send_buf[130] = {0};
/************************************************************************************************
* 功能描述： 	usb 数据发送
* 输入参数：   	无
* 输出参数：	无
* 返回值     ： 	无
* 其它说明：
* 修改记录：   
* 修改日期		  版本号		       修改人		 修改内容
*  ----------------------------------------------------------------------------
* 20160316		    V1.0 			        Alex		    创建
**************************************************************************************************/
void prvIpcSendData( uint32_t msg_length, uint8_t *p_msg_dat )
{
	uint32_t i,len;
	uint8_t tmp = 0;
	len = 0;
	
	send_buf[len++] = IPC_PKT_FLAG;

	//写入消息包数据(包括CRC)，对转义字符进行转换
	for ( i=0; i<msg_length; i++ )
	{
		switch(p_msg_dat[i])
		{
			case IPC_PKT_FLAG:
				send_buf[len++] = IPC_SHIFT_FLAG;
				send_buf[len++] = 0x7D;
				break;
			case IPC_SHIFT_FLAG:
				send_buf[len++] = IPC_SHIFT_FLAG;
				send_buf[len++] = 0x5D;
				break;
			default :
				send_buf[len++] = p_msg_dat[i];
				break;
		}
		if(len >= 128)
		{
			TRACE_WP("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\r\n");
			tmp=usb_extern_txrx_send_buf( send_buf, len);
			len = 0;
		}
	}

	//写入消息包结束标志
	send_buf[len++] = IPC_PKT_FLAG;

	//写入转义后的消息包长度(包括起始和结束字符)
	tmp=usb_extern_txrx_send_buf( send_buf, len);
	nop_delay_ms(1);
}





void vipcSendPktToIpc( uint32_t tx_len, uint8_t * p_msg_dat )
{
	uint16_t crc_val;
	p_msg_dat[IPC_MSG_PROTOCOL_LEN_H] = (tx_len+2)/256;
	p_msg_dat[IPC_MSG_PROTOCOL_LEN_L] = (tx_len+2)%256;
	crc_val = prvCcittCrc16Calculation( p_msg_dat , tx_len , PROTOCOL_INITIAL_VAL );
	p_msg_dat[tx_len++] = (uint8_t)((crc_val>>8)&0x00ff);
	p_msg_dat[tx_len++] = (uint8_t)(crc_val&0x00ff);
	prvIpcSendData( tx_len, p_msg_dat );

}

  