/*
 * @Author: WHP 
 * @Date: 2024-05-Mo 08:09:38 
 * @fun  by: FIFO 缓存区相关函数
 */

#include "fifo.h"


void vFifoSaveDataToFifo(FIFO_INFO *p_fifo, uint8_t input_data)
{
	uint32_t cnt;

	// // 长度计算
	// if ( p_fifo->count < p_fifo->r_count )
	// {
	// 	cnt = p_fifo->count+p_fifo->buf_len-p_fifo->r_count;
	// }
	// else
	// {
	// 	cnt = p_fifo->count-p_fifo->r_count;
	// }

	// // 缓冲区满，丢弃数据
	// if ( cnt>=p_fifo->buf_len )		
	// {
	// 	return;
	// }
	// 写入指针环回检测
	if ( p_fifo->wpos>=p_fifo->buf_len )		
	{
		p_fifo->wpos = 0;
	}
	// 将数据保存到接收缓冲，同时将写入指针后移
	p_fifo->buf[p_fifo->wpos++] = input_data;	
	p_fifo->count++;					


	// 写入指针环回检测
	if ( p_fifo->count>=p_fifo->buf_len )		
	{
		p_fifo->count = 0;
	}
}



/************************************************************************************************
* 功能描述： 	清除串口接收FIFO
**************************************************************************************************/
void vFifoUatrClearFifo( FIFO_INFO *p_fifo )
{
	p_fifo->wpos = 0;
	p_fifo->rpos = 0;
	p_fifo->count = 0;
	p_fifo->r_count = 0;
}



/************************************************************************************************
* 功能描述： 	读取串口FIFO缓冲中的数据个数
**************************************************************************************************/
int xFifoUatrGetFifoCount( FIFO_INFO *p_fifo )
{
	if ( p_fifo->count<p_fifo->r_count )
	{
		return p_fifo->count+p_fifo->buf_len-p_fifo->r_count;
	}
	else
	{
		return p_fifo->count-p_fifo->r_count;
	}
}

/************************************************************************************************
* 功能描述： 	从接收FIFO读取一字节数据	
**************************************************************************************************/
uint8_t xFifoUatrGetFifoDat( FIFO_INFO *p_fifo )
{
	uint8_t ret;
	
	if ( p_fifo->r_count == p_fifo->count )
	{
		return 0;
	}

	// 从缓冲读出数据
	ret = p_fifo->buf[p_fifo->rpos++];
	p_fifo->r_count++;
	// 读出指针环回检测
	if ( p_fifo->rpos>=p_fifo->buf_len)		
	{
		p_fifo->rpos = 0;
	}

	// 写入指针环回检测
	if ( p_fifo->r_count>=p_fifo->buf_len )		
	{
		p_fifo->r_count = 0;
	}
	
	return ret;
}
