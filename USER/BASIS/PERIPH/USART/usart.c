#include "usart.h"
#include "string.h"

void vUsart1DubugInit(uint32_t bound)  //PA9 - TX   PA10 - RX
{
	//初始化io管脚类型的结构体变量
	GPIO_InitTypeDef  gpio_init_type_struct;
	
	//初始化串口的结构体变量（波特率，校验位，停止位，传输字长）
	USART_InitTypeDef  usart_init_type_strcut;
	
	//初始化中断优先级的结构体变量（抢占优先级，响应优先级）
	NVIC_InitTypeDef  nvic_init_type_strcut;
	
	
	//使能时钟 GPIOA,因为UART1 ,用到PA9  PA10 两个管脚
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA时钟
	//使能uart1时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	
	//复位串口1
	USART_DeInit(USART1);
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9,GPIO_AF_USART1);  //GPIOA9复用为USART1
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1); //GPIOA10复用为USART1
 
	//初始化io口，使其成为TX  RX
	// PA9 = TX    PA10 = RX
	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_100MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOA,&gpio_init_type_struct);
	
	
	//串口参数初始化 115200 8N1  TX/RX  NC
	usart_init_type_strcut.USART_BaudRate = bound; //波特率
	usart_init_type_strcut.USART_HardwareFlowControl =USART_HardwareFlowControl_None; //无硬件数据流控制
	usart_init_type_strcut.USART_Mode = USART_Mode_Rx | USART_Mode_Tx ;                //串口收，发模式
	usart_init_type_strcut.USART_Parity = USART_Parity_No;                             //无校验
	usart_init_type_strcut.USART_StopBits = USART_StopBits_1;                          //停止位1bit
	usart_init_type_strcut.USART_WordLength = USART_WordLength_8b;                     //数据位8bit
	USART_Init(USART1,&usart_init_type_strcut);
	USART_DMACmd(USART1,USART_DMAReq_Tx,ENABLE); //使能串口 1 的 DMA 发送
	USART_Cmd(USART1,ENABLE);	//使能串口1 
}

void vUsart1DubugDeInit(void)
{
	uint8_t tmp;
	NVIC_InitTypeDef NVIC_InitStructure;

  GPIO_InitTypeDef  gpio_init_type_struct;

  gpio_init_type_struct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_IN;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_100MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_NOPULL;           //上拉
	GPIO_Init(GPIOA,&gpio_init_type_struct);

	// Enable the USART1 Interrupt 
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;			
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);


	// 关闭发送和接收中断
	USART_ITConfig(USART1, USART_IT_RXNE|USART_IT_TXE, DISABLE);
	USART_Cmd(USART1,DISABLE);									
		
	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(USART1);
	tmp += USART_ReceiveData(USART1);
	USART_DeInit( USART1 );				

	USART_Cmd(USART1,DISABLE);
}



void  vUsart1DubugDmaInit(uint8_t *seng_buf)
{
	DMA_InitTypeDef  DMA_InitStructure;                                     //初始化结构体变量
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2 , ENABLE);	//DMA2 时钟使能				
	
	DMA_DeInit(DMA2_Stream7);
	while (DMA_GetCmdStatus(DMA2_Stream7) != DISABLE){}; //等待 DMA 可配置						
	DMA_InitStructure.DMA_Channel = DMA_Channel_4; 	//设置 DMA 数据流对应的通道						
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;		//DMA外设地址
	DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)seng_buf;	    		//发送缓存指针
	DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;					//DMA传输方向：内存--->外设
	DMA_InitStructure.DMA_BufferSize = strlen((const char *)seng_buf);		//数据传输字节数量
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;		//外设非增量模式
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;					//存储器增量模式
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;	//外设数据长度:8位
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;			//存储器数据长度:8位
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;							//使用普通模式 DMA 传输模式选择，可选一次传输或者循环传输，它设定 DMA_SxCR 寄存器的 CIRC 位的值。我们希望 ADC 采集是持续循环进行的，所以使用循环传输模式。 
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;					//中等优先级 DMA_Priority_High
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;                  // 禁用fifo
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;				//存储器突发单次传输
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;		//外设突发单次传输
	DMA_Init(DMA2_Stream7 , &DMA_InitStructure);							//初始化DMA Stream
	DMA_Cmd(DMA2_Stream7 , DISABLE); 										//不开启DMA传输
}



void vUsart1DubugDmaSendData(uint8_t *send_buffer , uint32_t nSendCount)
{
	if(nSendCount == 0)
		return;
	DMA_Cmd(DMA2_Stream7 , DISABLE);                    //关闭DMA传输
	while (DMA_GetCmdStatus(DMA2_Stream7) != DISABLE);	//确保DMA可以被设置
	DMA_SetCurrDataCounter(DMA2_Stream7 , nSendCount);  //设置数据传输量
	DMA_Cmd(DMA2_Stream7 , ENABLE);               		//DMA使能,开始发送	
	while(DMA_GetFlagStatus(DMA2_Stream7,DMA_FLAG_TCIF7) == RESET) ;// 等待发送完成
	DMA_Cmd(DMA2_Stream7 , DISABLE);                    //关闭DMA传输
	while (DMA_GetCmdStatus(DMA2_Stream7) != DISABLE);	//确保DMA可以被设置
	DMA_SetCurrDataCounter(DMA2_Stream7 , 0);
	DMA_ClearFlag(DMA2_Stream7 , DMA_FLAG_TCIF7 | DMA_FLAG_FEIF7 | DMA_FLAG_DMEIF7 | DMA_FLAG_TEIF7 | DMA_FLAG_HTIF7);
}






void vUsart3WifiInit(uint32_t bound)  
{
	//初始化io管脚类型的结构体变量
	GPIO_InitTypeDef  gpio_init_type_struct;
	
	//初始化串口的结构体变量（波特率，校验位，停止位，传输字长）
	USART_InitTypeDef  usart_init_type_strcut;
	
	//初始化中断优先级的结构体变量（抢占优先级，响应优先级）
	NVIC_InitTypeDef  nvic_init_type_strcut;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE); 
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	 
	//复位串口
	USART_DeInit(USART3);
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource10,GPIO_AF_USART3);  //GPIOA9复用为USART1
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource11,GPIO_AF_USART3); //GPIOA10复用为USART1
 
	//初始化io口，使其成为TX  RX
	// PA9 = TX    PA10 = RX
	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_100MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOB,&gpio_init_type_struct);
	
	//串口参数初始化 115200 8N1  TX/RX  NC
	usart_init_type_strcut.USART_BaudRate = bound; //波特率
	usart_init_type_strcut.USART_HardwareFlowControl =USART_HardwareFlowControl_None; //无硬件数据流控制
	usart_init_type_strcut.USART_Mode = USART_Mode_Rx | USART_Mode_Tx ;                //串口收，发模式
	usart_init_type_strcut.USART_Parity = USART_Parity_No;                             //无校验
	usart_init_type_strcut.USART_StopBits = USART_StopBits_1;                          //停止位1bit
	usart_init_type_strcut.USART_WordLength = USART_WordLength_8b;                     //数据位8bit
	USART_Init(USART3,&usart_init_type_strcut);
	
	USART_Cmd(USART3,ENABLE);	//使能串口1 

	//Usart1 NVIC 配置
 	nvic_init_type_strcut.NVIC_IRQChannel = USART3_IRQn;//串口1中断通道
	nvic_init_type_strcut.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级3
	nvic_init_type_strcut.NVIC_IRQChannelSubPriority =0;		//子优先级3
	nvic_init_type_strcut.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&nvic_init_type_strcut);	//根据指定的参数初始化VIC寄存器、

	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启相关中断
}



void vUsart3WifiDeInit(void)
{
	uint8_t tmp;
	NVIC_InitTypeDef NVIC_InitStructure;

  GPIO_InitTypeDef  gpio_init_type_struct;

  gpio_init_type_struct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_100MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOB,&gpio_init_type_struct);

	// Enable the USART1 Interrupt 
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;			
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// 关闭发送和接收中断
	USART_ITConfig(USART3, USART_IT_RXNE|USART_IT_TXE, DISABLE);
	USART_Cmd(USART3,DISABLE);									
		
	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(USART3);
	tmp += USART_ReceiveData(USART3);
	USART_DeInit( USART3 );	
	USART_Cmd(USART3,DISABLE);
}


void vUsart3Special_AFInit(uint32_t bound)  
{
	//初始化io管脚类型的结构体变量
	GPIO_InitTypeDef  gpio_init_type_struct;
	
	//初始化串口的结构体变量（波特率，校验位，停止位，传输字长）
	USART_InitTypeDef  usart_init_type_strcut;
	
	//初始化中断优先级的结构体变量（抢占优先级，响应优先级）
	NVIC_InitTypeDef  nvic_init_type_strcut;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); 
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
	 
	//复位串口
	USART_DeInit(USART3);
	//串口3对应引脚复用映射
	GPIO_PinAFConfig(GPIOC,GPIO_PinSource10,GPIO_AF_USART3);  //GPIOC10复用为USART3
	GPIO_PinAFConfig(GPIOC,GPIO_PinSource11,GPIO_AF_USART3); //GPIOC11复用为USART3
 
	//初始化io口，使其成为TX  RX
	// PC10 = TX    PC11 = RX
	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOC10与GPIOC11
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_100MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOC,&gpio_init_type_struct);
	
	//串口参数初始化 115200 8N1  TX/RX  NC
	usart_init_type_strcut.USART_BaudRate = bound; //波特率
	usart_init_type_strcut.USART_HardwareFlowControl =USART_HardwareFlowControl_None; //无硬件数据流控制
	usart_init_type_strcut.USART_Mode = USART_Mode_Rx | USART_Mode_Tx ;                //串口收，发模式
	usart_init_type_strcut.USART_Parity = USART_Parity_No;                             //无校验
	usart_init_type_strcut.USART_StopBits = USART_StopBits_1;                          //停止位1bit
	usart_init_type_strcut.USART_WordLength = USART_WordLength_8b;                     //数据位8bit
	USART_Init(USART3,&usart_init_type_strcut);
	
	USART_Cmd(USART3,ENABLE);	//使能串口3

	//Usart1 NVIC 配置
 	nvic_init_type_strcut.NVIC_IRQChannel = USART3_IRQn;//串口3中断通道
	nvic_init_type_strcut.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级3
	nvic_init_type_strcut.NVIC_IRQChannelSubPriority =0;		//子优先级3
	nvic_init_type_strcut.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&nvic_init_type_strcut);	//根据指定的参数初始化VIC寄存器、

	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启相关中断
}



void vUsart3Special_AFDeInit(void)
{
	uint8_t tmp;
	NVIC_InitTypeDef NVIC_InitStructure;

  GPIO_InitTypeDef  gpio_init_type_struct;

  gpio_init_type_struct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOC10与GPIOC11
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_100MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOC,&gpio_init_type_struct);

	// Enable the USART3 Interrupt 
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;			
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// 关闭发送和接收中断
	USART_ITConfig(USART3, USART_IT_RXNE|USART_IT_TXE, DISABLE);
	USART_Cmd(USART3,DISABLE);									
		
	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(USART3);
	tmp += USART_ReceiveData(USART3);
	USART_DeInit( USART3 );	
	USART_Cmd(USART3,DISABLE);
}


void uart_extern_Special_burn_usart3_tx_buf(uint8_t * p_tx_buf, uint16_t len )
{
	uint16_t count = len;

	while ( count-- )
	{
		// 数据写入串口发送缓冲
		USART_SendData( USART3, *p_tx_buf++ );	
		while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);	
	}
}


void VUuart4BurnInit(uint32_t bound)
{
		//初始化io管脚类型的结构体变量
	GPIO_InitTypeDef  gpio_init_type_struct;
	
	//初始化串口的结构体变量（波特率，校验位，停止位，传输字长）
	USART_InitTypeDef  usart_init_type_strcut;
	
	//初始化中断优先级的结构体变量（抢占优先级，响应优先级）
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	
	//使能时钟 GPIOA,因为UART1 ,用到PA9  PA10 两个管脚
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); //使能GPIOA时钟
	//使能uart1时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4 , ENABLE);
	
	//复位串口1
	USART_DeInit(UART4);
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOC,GPIO_PinSource10,GPIO_AF_UART4);  
	GPIO_PinAFConfig(GPIOC,GPIO_PinSource11,GPIO_AF_UART4); 
 
	
	//初始化io口，使其成为TX  RX
	// PA9 = TX    PA10 = RX
	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_50MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOC,&gpio_init_type_struct);
	
	
	//串口参数初始化 115200 8N1  TX/RX  NC
	usart_init_type_strcut.USART_BaudRate = bound; //波特率
	usart_init_type_strcut.USART_HardwareFlowControl =USART_HardwareFlowControl_None; //无硬件数据流控制
	usart_init_type_strcut.USART_Mode = USART_Mode_Rx | USART_Mode_Tx ;                //串口收，发模式
	usart_init_type_strcut.USART_Parity = USART_Parity_No;                             //无校验
	usart_init_type_strcut.USART_StopBits = USART_StopBits_1;                          //停止位1bit
	usart_init_type_strcut.USART_WordLength = USART_WordLength_8b;                     //数据位8bit
	USART_Init(UART4,&usart_init_type_strcut);
	
	USART_Cmd(UART4,ENABLE);

	//Usart1 NVIC 配置
 	NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;//串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
	USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);//开启相关中断
}


void VUuart4BurnDeInit(void)
{
	uint8_t tmp;
	GPIO_InitTypeDef  gpio_init_type_struct;
	USART_DeInit(UART4);

	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_IN;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_50MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_DOWN;          
	GPIO_Init(GPIOC,&gpio_init_type_struct);


	// 关闭发送和接收中断
	USART_ITConfig(UART4, USART_IT_RXNE|USART_IT_TXE, DISABLE);

	// 空读两次，清除串口接收缓冲
	tmp  = USART_ReceiveData(UART4);
	tmp += USART_ReceiveData(UART4);
	USART_Cmd(UART4,DISABLE);
}

void VUuart4RF_TestInit(uint32_t bound)     //PA0 - TX  PA1 - RX
{
		//初始化io管脚类型的结构体变量
	GPIO_InitTypeDef  gpio_init_type_struct;
	
	//初始化串口的结构体变量（波特率，校验位，停止位，传输字长）
	USART_InitTypeDef  usart_init_type_strcut;
	
	//初始化中断优先级的结构体变量（抢占优先级，响应优先级）
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	
	//使能时钟 GPIOA,因为UART4 ,用到PA0 PA1 两个管脚
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA时钟
	//使能uart4时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4 , ENABLE);
	
	//复位串口4
	USART_DeInit(UART4);
	//串口4对应引脚复用映射
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource0,GPIO_AF_UART4);  
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource1,GPIO_AF_UART4); 
 
	
	//初始化io口，使其成为TX  RX
	// PA0 = TX    PA1 = RX
	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1; //GPIOA0与GPIOA1
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_50MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOA,&gpio_init_type_struct);
	
	
	//串口参数初始化 115200 8N1  TX/RX  NC
	usart_init_type_strcut.USART_BaudRate = bound; //波特率
	usart_init_type_strcut.USART_HardwareFlowControl =USART_HardwareFlowControl_None; //无硬件数据流控制
	usart_init_type_strcut.USART_Mode = USART_Mode_Rx | USART_Mode_Tx ;                //串口收，发模式
	usart_init_type_strcut.USART_Parity = USART_Parity_No;                             //无校验
	usart_init_type_strcut.USART_StopBits = USART_StopBits_1;                          //停止位1bit
	usart_init_type_strcut.USART_WordLength = USART_WordLength_8b;                     //数据位8bit
	USART_Init(UART4,&usart_init_type_strcut);
	
	USART_Cmd(UART4,ENABLE);

	//Usart1 NVIC 配置
 	NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;//串口4中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
	USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);//开启相关中断
}


void VUuart4RF_TestDeInit(void)
{
	uint8_t tmp;
	GPIO_InitTypeDef  gpio_init_type_struct;
	USART_DeInit(UART4);

	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1; //GPIOA0与GPIOA1
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_IN;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_50MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_DOWN;          
	GPIO_Init(GPIOA,&gpio_init_type_struct);


	// 关闭发送和接收中断
	USART_ITConfig(UART4, USART_IT_RXNE|USART_IT_TXE, DISABLE);

	// 空读两次，清除串口接收缓冲
	tmp  = USART_ReceiveData(UART4);
	tmp += USART_ReceiveData(UART4);
	USART_Cmd(UART4,DISABLE);
}

void uart_extern_burn_and_at_uart_tx_buf(uint8_t * p_tx_buf, uint16_t len )
{
	uint16_t count = len;

	while ( count-- )
	{
		// 数据写入串口发送缓冲
		USART_SendData( UART4, *p_tx_buf++ );	
		while (USART_GetFlagStatus(UART4, USART_FLAG_TXE) == RESET);	
	}
}


void uart_extern_seng_0x55(void)
{
	// 数据写入串口发送缓冲
	USART_SendData( UART4, 0x55 );	
	while (USART_GetFlagStatus(UART4, USART_FLAG_TXE) == RESET);	
}






void usart2_init(u32 bound)
{
	//初始化io管脚类型的结构体变量
	GPIO_InitTypeDef  gpio_init_type_struct;
	
	//初始化串口的结构体变量（波特率，校验位，停止位，传输字长）
	USART_InitTypeDef  usart_init_type_strcut;
	
	//初始化中断优先级的结构体变量（抢占优先级，响应优先级）
	NVIC_InitTypeDef  NVIC_InitStructure;
	
	//使能时钟 GPIOA,因为UART1 ,用到PA9  PA10 两个管脚
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE); //使能GPIOA时钟
	//使能uart1时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2 , ENABLE);
	
	//复位串口1
	USART_DeInit(USART2);
	//串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_USART2);  
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource3,GPIO_AF_USART2); 
 
	//初始化io口，使其成为TX  RX
	// PA9 = TX    PA10 = RX
	gpio_init_type_struct.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3; //GPIOA9与GPIOA10
	gpio_init_type_struct.GPIO_Mode = GPIO_Mode_AF;           //复用功能
	gpio_init_type_struct.GPIO_Speed = GPIO_Speed_50MHz;	   //速度50MHz
	gpio_init_type_struct.GPIO_OType = GPIO_OType_PP;         //推挽复用输出
	gpio_init_type_struct.GPIO_PuPd = GPIO_PuPd_UP;           //上拉
	GPIO_Init(GPIOA,&gpio_init_type_struct);
	
	//串口参数初始化 115200 8N1  TX/RX  NC
	usart_init_type_strcut.USART_BaudRate = bound; //波特率
	usart_init_type_strcut.USART_HardwareFlowControl =USART_HardwareFlowControl_None; //无硬件数据流控制
	usart_init_type_strcut.USART_Mode = USART_Mode_Rx | USART_Mode_Tx ;                //串口收，发模式
	usart_init_type_strcut.USART_Parity = USART_Parity_No;                             //无校验
	usart_init_type_strcut.USART_StopBits = USART_StopBits_1;                          //停止位1bit
	usart_init_type_strcut.USART_WordLength = USART_WordLength_8b;                     //数据位8bit
	USART_Init(USART2,&usart_init_type_strcut);
	
	USART_Cmd(USART2,ENABLE);

	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);//开启相关中断
	//Usart1 NVIC 配置
 	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;//串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=2;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =2;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
	
}

void vUsar2tDisable(void)
{
	uint8_t tmp;
	NVIC_InitTypeDef NVIC_InitStructure;

	// Enable the USART1 Interrupt 
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;			
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// 关闭发送和接收中断
	USART_ITConfig(USART2, USART_IT_RXNE|USART_IT_TXE, DISABLE);
	USART_Cmd(USART2,DISABLE);									

	// 空读两次，清除串口接收缓冲
	tmp = USART_ReceiveData(USART2);
	tmp += USART_ReceiveData(USART2);
	USART_DeInit( USART2 );
	USART_Cmd(USART2,DISABLE);
}



#if NO_USE_MICRO_LIB   // 使用标准库时编译的代码（不使用micro lib）
	#include <stdio.h> 
	/* 告知连接器不从C库链接使用半主机的函数 */
	#pragma import(__use_no_semihosting) 
	/* 定义 _sys_exit() 以避免使用半主机模式 */
	void _sys_exit(int x)
	{
		x = x;
	}
	/* 标准库需要的支持类型 */
	struct __FILE
	{
		int handle;
	};
	FILE __stdout;
	int fputc(int ch, FILE *stream)
	{
		//堵塞判断串口是否发送完成 
		while((USART1->SR & 0X40) == 0);
		//串口发送完成，将该字符发送 
		USART1->DR = (uint8_t) ch;
		return ch;
	}
#else  //使用micro lib 时候编译的代码
	#include <stdio.h>
	int fputc(int ch, FILE *stream)
	{
		/* 堵塞判断串口是否发送完成 */
		while((USART1->SR & 0X40) == 0);
		/* 串口发送完成，将该字符发送 */
		USART1->DR = (uint8_t) ch;
		return ch;
	}
#endif
