#include "spi.h"
#include "debug.h"

void vSpiInit(void)
{
  SPI_InitTypeDef  SPI_InitStructure;
  GPIO_InitTypeDef GPIO_InitStructure;
  
  /* 使能 FLASH_SPI 及GPIO 时钟 */
  /*!< SPI_FLASH_SPI_CS_GPIO, SPI_FLASH_SPI_MOSI_GPIO, 
       SPI_FLASH_SPI_MISO_GPIO,SPI_FLASH_SPI_SCK_GPIO 时钟使能 */
  RCC_AHB1PeriphClockCmd (FLASH_SPI_SCK_GPIO_CLK | FLASH_SPI_MISO_GPIO_CLK|FLASH_SPI_MOSI_GPIO_CLK, ENABLE);

  /*!< SPI_FLASH_SPI 时钟使能 */
  FLASH_SPI_CLK_INIT(FLASH_SPI_CLK, ENABLE);
 
  //设置引脚复用
  GPIO_PinAFConfig(FLASH_SPI_SCK_GPIO_PORT,FLASH_SPI_SCK_PINSOURCE,FLASH_SPI_SCK_AF); 
  GPIO_PinAFConfig(FLASH_SPI_MISO_GPIO_PORT,FLASH_SPI_MISO_PINSOURCE,FLASH_SPI_MISO_AF); 
  GPIO_PinAFConfig(FLASH_SPI_MOSI_GPIO_PORT,FLASH_SPI_MOSI_PINSOURCE,FLASH_SPI_MOSI_AF); 
  
  /*!< 配置 SPI_FLASH_SPI 引脚: SCK */
  GPIO_InitStructure.GPIO_Pin = FLASH_SPI_SCK_PIN;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;  
  
  GPIO_Init(FLASH_SPI_SCK_GPIO_PORT, &GPIO_InitStructure);
  
	/*!< 配置 SPI_FLASH_SPI 引脚: MISO */
  GPIO_InitStructure.GPIO_Pin = FLASH_SPI_MISO_PIN;
  GPIO_Init(FLASH_SPI_MISO_GPIO_PORT, &GPIO_InitStructure);
  
	/*!< 配置 SPI_FLASH_SPI 引脚: MOSI */
  GPIO_InitStructure.GPIO_Pin = FLASH_SPI_MOSI_PIN;
  GPIO_Init(FLASH_SPI_MOSI_GPIO_PORT, &GPIO_InitStructure); 


  /* FLASH_SPI 模式配置 */
  // FLASH�?�? �?持SPI模式0及模�?3，据此�?�置CPOL CPHA
  SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
  SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
  SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
  SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
  SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
  SPI_InitStructure.SPI_CRCPolynomial = 7;
  SPI_Init(FLASH_SPI, &SPI_InitStructure);

  /* 使能 FLASH_SPI  */
  SPI_Cmd(FLASH_SPI, ENABLE);
}


//SPI 发送数�?
void  vSpiSendData(uint8_t byte)
{
#if 0
    uint16_t tx_cnt=0;
    uint16_t wt_us=0;

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(FLASH_SPI, SPI_I2S_FLAG_TXE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }
    /* 写入数据寄存�?，把要写入的数据写入发送缓冲区 */
    SPI_I2S_SendData(FLASH_SPI, byte);

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(FLASH_SPI, SPI_I2S_FLAG_RXNE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }

    /* 读取数据寄存器，获取接收缓冲区数据 */
    tx_cnt =  SPI_I2S_ReceiveData(FLASH_SPI);
#else 
    uint16_t data;
    while((SPI1->SR &SPI_I2S_FLAG_TXE)==RESET);
	SPI1->DR = byte;
	while((SPI1->SR &SPI_I2S_FLAG_RXNE)==RESET);
	//rx_data = SPI1->DR;  
	data =  SPI1->DR;
#endif

}



//SPI 接收数据
uint8_t  vSpiReadData(void)
{
#if 0
    uint16_t tx_cnt=0;
    uint16_t wt_us=0;

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(FLASH_SPI, SPI_I2S_FLAG_TXE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }
    /* 写入数据寄存�?，把要写入的数据写入发送缓冲区 */
    SPI_I2S_SendData(FLASH_SPI, 0xff);

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(FLASH_SPI, SPI_I2S_FLAG_RXNE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }

    /* 读取数据寄存�?，获取接收缓冲区数据 */
    return  SPI_I2S_ReceiveData(FLASH_SPI);
#else 
    while((SPI1->SR &SPI_I2S_FLAG_TXE)==RESET);
	SPI1->DR = 0xff;
	while((SPI1->SR &SPI_I2S_FLAG_RXNE)==RESET);
	//rx_data = SPI1->DR;  
	return SPI1->DR; 	
#endif

}






void vSpiBurnInit(void)
{
  SPI_InitTypeDef  SPI_InitStructure;
  GPIO_InitTypeDef GPIO_InitStructure;
  
  /* 使能 FLASH_SPI 及GPIO 时钟 */
  /*!< SPI_FLASH_SPI_CS_GPIO, SPI_FLASH_SPI_MOSI_GPIO, 
       SPI_FLASH_SPI_MISO_GPIO,SPI_FLASH_SPI_SCK_GPIO 时钟使能 */
  RCC_AHB1PeriphClockCmd (BURN_SPI_SCK_GPIO_CLK | BURN_SPI_MISO_GPIO_CLK | BURN_SPI_MOSI_GPIO_CLK, ENABLE);

  /*!< SPI_FLASH_SPI 时钟使能 */
  BURN_SPI_CLK_INIT(BURN_SPI_CLK, ENABLE);
 
  //设置引脚复用
  GPIO_PinAFConfig(BURN_SPI_SCK_GPIO_PORT,BURN_SPI_SCK_PINSOURCE,BURN_SPI_SCK_AF); 
  GPIO_PinAFConfig(BURN_SPI_MISO_GPIO_PORT,BURN_SPI_MISO_PINSOURCE,BURN_SPI_MISO_AF); 
  GPIO_PinAFConfig(BURN_SPI_MOSI_GPIO_PORT,BURN_SPI_MOSI_PINSOURCE,BURN_SPI_MOSI_AF); 
  
  /*!< 配置 SPI_BURN_SPI 引脚: SCK */
  GPIO_InitStructure.GPIO_Pin = BURN_SPI_SCK_PIN;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;  
  
  GPIO_Init(BURN_SPI_SCK_GPIO_PORT, &GPIO_InitStructure);
  
	/*!< 配置 SPI_BURN_SPI 引脚: MISO */
  GPIO_InitStructure.GPIO_Pin = BURN_SPI_MISO_PIN;
  GPIO_Init(BURN_SPI_MISO_GPIO_PORT, &GPIO_InitStructure);
  
	/*!< 配置 SPI_BURN_SPI 引脚: MOSI */
  GPIO_InitStructure.GPIO_Pin = BURN_SPI_MOSI_PIN;
  GPIO_Init(BURN_SPI_MOSI_GPIO_PORT, &GPIO_InitStructure); 


  /* BURN_SPI 模式配置 */
  // BURN�?�? �?持SPI模式0及模�?3，据此�?�置CPOL CPHA
  SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
  SPI_InitStructure.SPI_CPOL = SPI_CPOL_High;
  SPI_InitStructure.SPI_CPHA = SPI_CPHA_2Edge;
  SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
  SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
  SPI_InitStructure.SPI_CRCPolynomial = 7;
  SPI_Init(BURN_SPI, &SPI_InitStructure);

  /* 使能 BURN_SPI  */
  SPI_Cmd(BURN_SPI, ENABLE);
}



//SPI 发送数�?
void  vSpiBurnSendData(uint8_t byte)
{
#if 0
    uint16_t tx_cnt=0;
    uint16_t wt_us=0;
    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(BURN_SPI, SPI_I2S_FLAG_TXE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }
    /* 写入数据寄存�?，把要写入的数据写入发送缓冲区 */
    SPI_I2S_SendData(BURN_SPI, byte);

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(BURN_SPI, SPI_I2S_FLAG_RXNE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }

    /* 读取数据寄存器，获取接收缓冲区数据 */
    tx_cnt =  SPI_I2S_ReceiveData(BURN_SPI);
#else 
    uint16_t data;
    while((BURN_SPI->SR &SPI_I2S_FLAG_TXE)==RESET);
	BURN_SPI->DR = byte;
	while((BURN_SPI->SR &SPI_I2S_FLAG_RXNE)==RESET);
	//rx_data = BURN_SPI->DR;  
	data =  BURN_SPI->DR;
#endif

}



//SPI 接收数据
uint8_t  vSpiBurnReadData(void)
{
#if 0
    uint16_t tx_cnt=0;
    uint16_t wt_us=0;

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(BURN_SPI, SPI_I2S_FLAG_TXE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }
    /* 写入数据寄存�?，把要写入的数据写入发送缓冲区 */
    SPI_I2S_SendData(BURN_SPI, 0xff);

    while ( wt_us < 0x1000 )
    {
        if (SPI_I2S_GetFlagStatus(BURN_SPI, SPI_I2S_FLAG_RXNE) != RESET)
        {
            wt_us = 0;
            break;
        }
        wt_us++;
    }

    /* 读取数据寄存�?，获取接收缓冲区数据 */
    return  SPI_I2S_ReceiveData(BURN_SPI);
#else 
    while((BURN_SPI->SR &SPI_I2S_FLAG_TXE)==RESET);
	BURN_SPI->DR = 0xff;
	while((BURN_SPI->SR &SPI_I2S_FLAG_RXNE)==RESET);
	//rx_data = BURN_SPI->DR;  
	return BURN_SPI->DR; 	
#endif

}