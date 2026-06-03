/*
 * @Author: WHP 
 * @Date: 2024-05-21
 * @fun  by: 转意 保持数据 16进制的大型传输
 */

#ifndef _IPC_DATA_H_
#define _IPC_DATA_H_

#include <stdint.h>
#include "tool_config.h"





// 缓冲区最大数据长度
#define UART_MSG_RX_BUFFER_LEN					4200
#define IPC_MSG_TX_BUFFER_LEN					4200




#define PROTOCOL_INITIAL_VAL				    0x1021	

// 协议解析及转义
// 包起始标志位
#define IPC_PKT_FLAG							0x7E
// 包转义标志位
#define IPC_SHIFT_FLAG							0x5E
// 7e 转义标志
#define IPC_SHIFT_FLAG_PKT						0x7D
// 5e 转义标志
#define IPC_SHIFT_FLAG_SHIFT					0x5D


// 协议偏移量
#define IPC_MSG_PROTOCOL_LEN_H				    0
#define IPC_MSG_PROTOCOL_LEN_L				    1
#define IPC_MSG_PROTOCOL_CMD					2
#define IPC_MSG_PROTOCOL_ACK					3
#define IPC_MSG_PROTOCOL_PDU					4

#define IPC_MSG_PKT_HEAD_SIZE 					(IPC_MSG_PROTOCOL_PDU)



#define U8TU16( A ,  B  )				( ( (uint16_t)(A)<<8 ) | (uint16_t)(B))
#define U8TU16LTH( A ,  B  )			( ( (uint16_t)(B)<<8 ) | (uint16_t)(A))
#define U8TI16( A ,  B  )				( ( (int16_t)(A)<<8 ) | (int16_t)(B))
#define U8TU32( A,  B  , C , D )		(  ( (uint32_t)(A)<<24 ) | ( (uint32_t)(B)<<16 ) | ( (uint32_t)(C)<<8 ) | ( (uint32_t)(D) ) )
#define U8TU32LTH( A,  B  , C , D )		(  ( (uint32_t)(D)<<24 ) | ( (uint32_t)(C)<<16 ) | ( (uint32_t)(B)<<8 ) | ( (uint32_t)(A) ) )


#define 	U32_TO_U8_1ST(A)       		(uint8_t)((A)& 0xFF)            
#define 	U32_TO_U8_2ST(A)       		(uint8_t)(((A)& 0xFF00) >> 8)  
#define 	U32_TO_U8_3ST(A)       		(uint8_t)(((A)& 0xFF0000) >> 16)  
#define 	U32_TO_U8_4ST(A)       		(uint8_t)(((A)& 0xFF000000) >> 24)



// 数据接收list 结构体
typedef struct _IPC_MSG_APP_PKT_
{
	uint8_t		dat[UART_MSG_RX_BUFFER_LEN];
	uint32_t	lenth;
}IPC_MSG_APP_PKT;




uint8_t  xIpcDataCheckIpcPkt(uint8_t tmp,IPC_MSG_APP_PKT *p_pkt_buf);

#endif







