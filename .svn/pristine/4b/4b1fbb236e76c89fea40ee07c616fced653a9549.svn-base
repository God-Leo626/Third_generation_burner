
#include "lcd.h"
#include "string.h"


static __IO uint16_t 		current_color = 0xffff;
static __IO uint16_t		back_color = 0x0000;


static void prvDelayMs(uint32_t ms)
{
	uint32_t i,k;
	for(i = 10490; i>0 ;i--)
	{
		for(k = 4 * ms ; k > 0 ; k--);
	}
}

static void prvDelayUs(uint32_t us)
{
	uint32_t i,k;
	for(i = 40; i>0 ;i--)
	{
		for(k =  us ; k > 0 ; k--);
	}
}



uint8_t *  fontbuf; //字库缓存

/**
 * 初始化IO引脚
*/
static void prvLcdGpioInit(void)
{
		// 定义 gpio结构体变量，用来初始化GPIO
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能使用 fsmc的 gpio时钟，100pin的 fsmc 使用了 GPIOD GPIOE
   
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD|RCC_AHB1Periph_GPIOE, ENABLE);
	RCC_AHB3PeriphClockCmd(RCC_AHB3Periph_FSMC,ENABLE);//使能FSMC时钟 


	// LCD 的背光控制pin  PD12: BL(L:亮    H:灭) 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;        // 输出
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;       // 推挽
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;           // 引脚
	GPIO_InitStructure.GPIO_PuPd =GPIO_PuPd_UP;          // 上拉
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz ;  // 速度
    GPIO_Init(GPIOD, &GPIO_InitStructure);
		
	  // LCD 的复位控制pin   PD13:RESET（L:复位  H：正常工作）
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;           // 引脚
    GPIO_Init(GPIOD, &GPIO_InitStructure);
	 		   
    // 配置 fsmc 的数据引脚FSMC D0-D15  PD  0 1 8 9 10 14 15   PE 7 8 9 10 11 12 13 14 15  
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;           // 复用输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;         // 推挽输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;           // 上拉
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz ;    // 速度
    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_8 | GPIO_Pin_9 | 
                                    GPIO_Pin_10 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    
		
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | 
                                  GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14 | 
                                  GPIO_Pin_15;
    GPIO_Init(GPIOE, &GPIO_InitStructure); 
    
	//复用功能选择
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource0,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource1,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource8,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource9,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource10,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource14,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource15,GPIO_AF_FSMC);	
	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource7,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource8,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource9,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource10,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource11,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource12,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource13,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource14,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOE,GPIO_PinSource15,GPIO_AF_FSMC);	
	
	
	  // 初始化lcd 的 RD  WR  CS  RS 引脚
	  // PD4:  FSMC_NOE  RD   
	  // PD5:  FSMC_NWE  WR  
	  // PD7:  FSMC_NE1  CS   
	  // PD11: FSMC A16  RS 
    
   // PD4  RD
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4; 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        // 普通输出模式
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;          // 上拉
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;       // 推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
     // PD5  WR
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5; 
    GPIO_Init(GPIOD, &GPIO_InitStructure);
     // PD7  CS
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; 
    GPIO_Init(GPIOD, &GPIO_InitStructure);  
     // PD11  RS
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 ; 
    GPIO_Init(GPIOD, &GPIO_InitStructure);  
	//将引脚复用功能选择为fsmc
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource4,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource5,GPIO_AF_FSMC);	
	GPIO_PinAFConfig(GPIOD,GPIO_PinSource7,GPIO_AF_FSMC);	
    GPIO_PinAFConfig(GPIOD,GPIO_PinSource11,GPIO_AF_FSMC);	
	
    /* tft control gpio init */	 
		// 设置 RD  WR  CS  RS 的默认值
    GPIO_SetBits(GPIOD, GPIO_Pin_13);		 // RST = 1 
    GPIO_SetBits(GPIOD, GPIO_Pin_4);		 // RD  = 1  
    GPIO_SetBits(GPIOD, GPIO_Pin_5);		 // WR  = 1 
    GPIO_SetBits(GPIOD, GPIO_Pin_7);		 //	CS  = 1 
    GPIO_SetBits(GPIOD, GPIO_Pin_12);		 //	BL  = 1  灭
	}


/**
 * 初始化FSMC
*/
 static void prvLcdFsmcInit(void)
{
    FSMC_NORSRAMInitTypeDef  FSMC_NORSRAMInitStructure;
    FSMC_NORSRAMTimingInitTypeDef  fsmc_lcd; 
    
    // 使能fmsc 时钟
//    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_FSMC, ENABLE);
	RCC_AHB3PeriphClockCmd(RCC_AHB3Periph_FSMC,ENABLE);//使能FSMC时钟  
    fsmc_lcd.FSMC_AddressSetupTime       = 0x01;	 //地址建立时间 5* 1/168 = 30ns
    fsmc_lcd.FSMC_AddressHoldTime        = 0x00;	 //地址保持时间
    fsmc_lcd.FSMC_DataSetupTime          = 0x01;		 //数据建立时间
    fsmc_lcd.FSMC_BusTurnAroundDuration  = 0x00;
    fsmc_lcd.FSMC_CLKDivision            = 0x00;
    fsmc_lcd.FSMC_DataLatency            = 0x00;
		//norflash一般用模式B，SRAM一般用模式A，和时序有关
    fsmc_lcd.FSMC_AccessMode             = FSMC_AccessMode_B;	 // 一般使用模式B来控制LCD
    
    FSMC_NORSRAMInitStructure.FSMC_Bank                  = FSMC_Bank1_NORSRAM1;  //使用NE1
    FSMC_NORSRAMInitStructure.FSMC_DataAddressMux        = FSMC_DataAddressMux_Disable; //不复用数据地址
    FSMC_NORSRAMInitStructure.FSMC_MemoryType            = FSMC_MemoryType_NOR;   //设置为NOR类型
    FSMC_NORSRAMInitStructure.FSMC_MemoryDataWidth       = FSMC_MemoryDataWidth_16b;  //存储器数据宽度为16bit
    FSMC_NORSRAMInitStructure.FSMC_BurstAccessMode       = FSMC_BurstAccessMode_Disable;  //
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalPolarity    = FSMC_WaitSignalPolarity_Low;
    FSMC_NORSRAMInitStructure.FSMC_WrapMode              = FSMC_WrapMode_Disable;
    FSMC_NORSRAMInitStructure.FSMC_WaitSignalActive      = FSMC_WaitSignalActive_BeforeWaitState;
    FSMC_NORSRAMInitStructure.FSMC_WriteOperation        = FSMC_WriteOperation_Enable;   //寄存器写使能
    FSMC_NORSRAMInitStructure.FSMC_WaitSignal            = FSMC_WaitSignal_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ExtendedMode          = FSMC_ExtendedMode_Disable;    //扩展位不使能，读写使用相同时序
    FSMC_NORSRAMInitStructure.FSMC_WriteBurst            = FSMC_WriteBurst_Disable;
    FSMC_NORSRAMInitStructure.FSMC_ReadWriteTimingStruct = &fsmc_lcd;
    FSMC_NORSRAMInitStructure.FSMC_WriteTimingStruct     = &fsmc_lcd; 
    
    FSMC_NORSRAMInit(&FSMC_NORSRAMInitStructure); 
    
    /* Enable FSMC Bank1_SRAM Bank */
    FSMC_NORSRAMCmd(FSMC_Bank1_NORSRAM1, ENABLE);  //使能BNAK1，NE1
}


/**
 * 写地址
*/
static void prvLcdWriteAddr(uint16_t reg )
{
	*(__IO uint16_t *)(BANK1_LCD_CMD)  = reg ;   // 发送地址
}

/**
 * 写数据
*/
static void prvLcdWriteData(uint16_t value )
{
	*(__IO uint16_t *)(BANK1_LCD_DATA) = value;  // 发送数据
}


/**
 * 写数据
*/
static  uint16_t prvLcdReadRegister(void)
{
	return *(BANK1_LCD_DATA);
}


/**
 * 写寄存器
*/
static void prvLcdWriteRegister(uint16_t cmd,uint16_t value)
{
	*(BANK1_LCD_CMD)  = cmd ;   // 发送命令
	*(BANK1_LCD_DATA) = value;  // 发送数据
}



/**
 * 背光控制
*/
static void prvLcdBlCtrl(bool on_off)
{
	if(on_off == true)
	{
		LCD_BL = 0;  // 背光亮
	}
	else
	{
		LCD_BL = 1;  // 背光灭
	}
}


/**
 * 设置窗口
*/ 
static void prvLcdSetWindows(uint16_t x_start,uint16_t y_start,uint16_t x_end,uint16_t y_end)
{
	uint8_t x_temp = 0,y_temp = 0;
	prvLcdWriteAddr(0x2A);
	x_temp = (x_start >> 8) & 0x00FF;
	prvLcdWriteData(x_temp);	
    x_temp = x_start & 0x00FF;
	prvLcdWriteData(x_temp);
	
	x_temp = (x_end >> 8) & 0x00FF;
	prvLcdWriteData(x_temp);	
    x_temp = x_end & 0x00FF;
	prvLcdWriteData(x_temp);


	prvLcdWriteAddr(0x2B);	
	y_temp = (y_start >> 8) & 0x00FF;
	prvLcdWriteData(y_temp);	
    y_temp = y_start & 0x00FF;
	prvLcdWriteData(y_temp);
	
	y_temp = (y_end >> 8) & 0x00FF;
	prvLcdWriteData(y_temp);	
    y_temp = y_end & 0x00FF;
	prvLcdWriteData(y_temp);	

}


/**
 *  lcd 驱动
*/ 
static void prvLcd7796Init(void)
{
	//*************LCD Driver Initial **********//
	prvDelayMs(120); // Delay 120ms
	prvLcdWriteAddr(0x11); // Sleep Out
	prvDelayMs(120); // Delay 120ms
	prvLcdWriteAddr(0xf0) ;
	prvLcdWriteData(0xc3) ;
	prvLcdWriteAddr(0xf0) ;
	prvLcdWriteData(0x96) ;
	
	prvLcdWriteAddr(0x36);
	prvLcdWriteData(0x48); //竖屏
	
	//prvLcdWriteAddr(0x36); //横屏
	//prvLcdWriteData((1<<3)|(1<<7)|(1<<5)|(1<<6));//BGR==1,MY==1,MX==0,MV==1 

	prvLcdWriteAddr(0x3A);
	prvLcdWriteData(0x55);
	prvLcdWriteAddr(0xB4);
	prvLcdWriteData(0x01);
	prvLcdWriteAddr(0xB7) ;
	prvLcdWriteData(0xC6) ;
	prvLcdWriteAddr(0xe8);
	prvLcdWriteData(0x40);
	prvLcdWriteData(0x8a);
	prvLcdWriteData(0x00);
	prvLcdWriteData(0x00);
	prvLcdWriteData(0x29);
	prvLcdWriteData(0x19);
	prvLcdWriteData(0xa5);
	prvLcdWriteData(0x33);
	prvLcdWriteAddr(0xc1);
	prvLcdWriteData(0x06);
	prvLcdWriteAddr(0xc2);
	prvLcdWriteData(0xa7);
	prvLcdWriteAddr(0xc5);
	prvLcdWriteData(0x18);
	prvLcdWriteAddr(0xe0); //Positive Voltage Gamma Control
	prvLcdWriteData(0xf0);
	prvLcdWriteData(0x09);
	prvLcdWriteData(0x0b);
	prvLcdWriteData(0x06);
	prvLcdWriteData(0x04);
	prvLcdWriteData(0x15);
	prvLcdWriteData(0x2f);
	prvLcdWriteData(0x54);
	prvLcdWriteData(0x42);
	prvLcdWriteData(0x3c);
	prvLcdWriteData(0x17);
	prvLcdWriteData(0x14);
	prvLcdWriteData(0x18);
	prvLcdWriteData(0x1b);
	prvLcdWriteAddr(0xe1); //Negative Voltage Gamma Control
	prvLcdWriteData(0xf0);
	prvLcdWriteData(0x09);
	prvLcdWriteData(0x0b);
	prvLcdWriteData(0x06);
	prvLcdWriteData(0x04);
	prvLcdWriteData(0x03);
	prvLcdWriteData(0x2d);
	prvLcdWriteData(0x43);
	prvLcdWriteData(0x42);
	prvLcdWriteData(0x3b);
	prvLcdWriteData(0x16);
	prvLcdWriteData(0x14);
	prvLcdWriteData(0x17);
	prvLcdWriteData(0x1b);
	prvLcdWriteAddr(0xf0);
	prvLcdWriteData(0x3c);
	prvLcdWriteAddr(0xf0);
	prvLcdWriteData(0x69);
	prvDelayMs(120); // Delay 120ms
	prvLcdWriteAddr(0x29); //Display ON
}


/**
 *  lcd 设置输出方向
*/ 
void vLcdSetDirection( uint8_t mode_select )
{	
/**
  * Memory Access Control (36h)
  * This command defines read/write scanning direction of the frame memory.
  *
  * These 3 bits control the direction from the MPU to memory write/read.
  *
  * Bit  Symbol  Name  Description
  * D7   MY  Row Address Order     -- 以X轴镜像
  * D6   MX  Column Address Order  -- 以Y轴镜像
  * D5   MV  Row/Column Exchange   -- X轴与Y轴交换
  * D4   ML  Vertical Refresh Order  LCD vertical refresh direction control. 
  *
  * D3   BGR RGB-BGR Order   Color selector switch control
  *      (0 = RGB color filter panel, 1 = BGR color filter panel )
  * D2   MH  Horizontal Refresh ORDER  LCD horizontal refreshing direction control.
  * D1   X   Reserved  Reserved
  * D0   X   Reserved  Reserved
  */
	switch ( mode_select )
	{
		case 1:
/*
		x(319)<--------(0,0)
						       |
						       |
									 |
									 |
									 |
		               |
		       ==fpc== V
						       y(479)
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((0<<7)|(0<<6)|(0<<5)|(1<<3));     // ,MY==0,MX==0,MV==0 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
		

		case 2:
 /*
		  (0,0)-------------------->x(479)
					|                    ||
					|                    fpc
					|                    ||
					|
		      V
					y(319)
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((0<<7)|(0<<6)|(1<<5)|(1<<3));     // ,MY==0,MX==0,MV==1 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
		
		case 3:
/*
		  (0,0)------->x(319)
					|
					|
					|
					|
		      V ==fpc==
					y(479)	
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((0<<7)|(1<<6)|(0<<5)|(1<<3));     // ,MY==0,MX==1,MV==0 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;

		case 4:
 /*
		  (0,0)------->y(319)
					|
					|
					|
					|
		      V ==fpc==
					x(479)
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((0<<7)|(1<<6)|(1<<5)|(1<<3));     // ,MY==0,MX==1,MV==1 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
			
		case 5:
 /*
		              y(479)
		              /\
					        |
					        |
					        |
					        |
	x(319) <-------(0,0)
		      ==fpc==
		
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((1<<7)|(0<<6)|(0<<5)|(1<<3));     // ,MY==1,MX==0,MV==0 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
			
		case 6:
 /*
		              x(479)
		              /\
					        |
					        |
					        |
					        |
	y(319) <-------(0,0)
		      ==fpc==
		
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((1<<7)|(0<<6)|(1<<5)|(1<<3));     // ,MY==1,MX==0,MV==1 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
			
		case 7:
 /*
		     y(479)
		    /\
				|
				|
				|
				|
	(0,0) -------> x(319)
		     ==fpc==
		
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((1<<7)|(1<<6)|(0<<5)|(1<<3));     // ,MY==1,MX==1,MV==0 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
			
		case 8:
 /*
		     x(479)
		    /\
				|
				|
				|
				|
	(0,0) -------> y(319)
		     ==fpc==
		
		
*/
			prvLcdWriteAddr(0x36); 
			prvLcdWriteData((1<<7)|(1<<6)|(1<<5)|(1<<3));     // ,MY==1,MX==1,MV==1 BGR==1
		
			prvLcdWriteAddr(0x2A); 
			prvLcdWriteData(0x00);	                           /* x start */	
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1)>>8);        /* x end */	
			prvLcdWriteData((LCD_DEFAULT_WIDTH-1) & 0XFF);

			prvLcdWriteAddr(0x2B); 
			prvLcdWriteData(0x00);	                          /* y start */  
			prvLcdWriteData(0x00);
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1)>>8);	    /* y end */   
			prvLcdWriteData((LCD_DEFAULT_HEIGTH-1) & 0XFF);				
		  break;
	}	
	
}


/**
 *  lcd 清除屏幕
*/ 
void vLcdClear(unsigned int color)
{
	  u32 i; 
	  prvLcdSetWindows(0,0,LCD_DEFAULT_WIDTH-1,LCD_DEFAULT_HEIGTH-1);
	  /* 开始向GRAM写入数据 */
		prvLcdWriteAddr(0x2C);
		for(i=0;i<320*480;i++)
		{
				prvLcdWriteData(color);
		}
}

/**
 *  lcd 读取id
*/ 
static uint32_t  prvLcdReadid(void)
{
	uint16_t buf[4];
	prvLcdWriteAddr(0x04);  
	buf[0] = prvLcdReadRegister();        // 第一个读取数据无效
	buf[1] = prvLcdReadRegister()&0x00ff; // 只有低8位数据有效
	buf[2] = prvLcdReadRegister()&0x00ff; // 只有低8位数据有效
	buf[3] = prvLcdReadRegister()&0x00ff; // 只有低8位数据有效
	return (buf[1] << 16) + (buf[2] << 8) + buf[3]; 
}



/**
 * 设置光标坐标
*/
void prvlcdSetCursor(uint16_t x,uint16_t y)
{
    prvLcdWriteAddr(0x2A);   // 设置列坐标命令
    prvLcdWriteData((x&0xff00)>>8);
    prvLcdWriteData((x&0x00ff));
    prvLcdWriteData((x&0xff00)>>8);
    prvLcdWriteData((x&0x00ff));
    prvLcdWriteAddr(0x2B);  // 设置page坐标命令
    prvLcdWriteData((y&0xff00)>>8);
    prvLcdWriteData((y&0x00ff));
    prvLcdWriteData((y&0xff00)>>8);
    prvLcdWriteData((y&0x00ff));
}



 void vLcdDrawpoint(uint16_t x,uint16_t y,uint16_t color)
{
	  prvlcdSetCursor(x,y);		//设置光标位置 
	  /* 开始向GRAM写入数据 */
	  prvLcdWriteAddr (0x2C);
	  prvLcdWriteData(color);			 
}




void prvLcdFillColor(uint16_t xstart,uint16_t ystart,uint16_t xend,uint16_t yend,uint16_t color)
{
	int i,j;
	//设置窗口
	prvLcdSetWindows(xstart,ystart,xend,yend);	
		/* 开始向GRAM写入数据 */
	prvLcdWriteAddr (0x2C);	
	for(j=0;j<=yend-ystart;j++)
	{
		for(i=0;i<=xend-xstart;i++)
		{
			prvLcdWriteData(color);			
		}
	}
}

void prvLcdDrawColor(uint16_t xstart,uint16_t ystart,uint16_t xend,uint16_t yend,uint16_t *color)
{
	uint16_t w = xend-xstart+1;
    uint16_t h = yend-ystart+1;
	uint32_t draw_size = w * h;
	int i,j;
	//设置窗口
	prvLcdSetWindows(xstart,ystart,xend,yend);	
		/* 开始向GRAM写入数据 */
	prvLcdWriteAddr (0x2C);	
    for(uint32_t i = 0; i < draw_size; i++)
    {
        prvLcdWriteData(color[i]);
    }
}


/**
 *  lcd 初始化
*/ 
void vLcdInit(void)
{
	uint8_t i = 0 ;
	char id_buf[2] = {0};
	unsigned char buf[5] = {0} ;
	prvLcdGpioInit();              // lcd 的硬件pin的初始化
	prvLcdFsmcInit();             // lcd 使用FSMC的初始化
	LCD_RESET = 0;               // 复位
	prvDelayMs(200);             // 复位保持时间

	LCD_RESET = 1;	     
	prvDelayMs(200);       // 解除复位保持时间


	prvLcd7796Init();   // 驱动ic 7796  lcd各寄存器的初始化，为显示做准备
	
	prvDelayMs(100);  
	vLcdClear(Black);            //清屏函数
	prvLcdBlCtrl(true);           //打开背光
}

