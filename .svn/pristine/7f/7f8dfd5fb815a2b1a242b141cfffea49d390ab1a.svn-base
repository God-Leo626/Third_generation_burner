/*
 * @Author: "WHP"
 * @Date: 2024-05-20 
 */

 #ifndef __FIFO__H__
 #define __FIFO__H__

 #include <stdint.h>

typedef struct _UART_FIFO_RX_BUF_
{
	int wpos;
	int rpos;
	int count;
	int r_count;
	uint32_t buf_len;
	uint8_t *buf;
} FIFO_INFO;


void vFifoSaveDataToFifo(FIFO_INFO *p_fifo, uint8_t input_data);
void vFifoUatrClearFifo( FIFO_INFO *p_fifo );
int xFifoUatrGetFifoCount( FIFO_INFO *p_fifo );
uint8_t xFifoUatrGetFifoDat( FIFO_INFO *p_fifo );



 #endif
