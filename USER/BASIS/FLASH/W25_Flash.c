#include "W25_Flash.h"
#include "spi.h"
#include "gpio.h"
#include "stdint.h"
#include "string.h"
#include "debug.h"

uint8_t w25q_read_buf[4100] = {0};


//片选信号
void prvSelectFlash(W25Q_FLASH_ID input_id)
{
    switch (input_id)
    {
        case FLASH_ID_BURN:
        {
            GPIO_ResetBits(FLASH_BURN_GPIO,FLASH_BURN_PIN);
            GPIO_SetBits(FLASH_DATA_GPIO,FLASH_DATA_PIN);
            GPIO_SetBits(FLASH_OTHER_GPIO,FLASH_OTHER_PIN);
        }
        break;
    
        case FLASH_ID_DATA:
        {
            GPIO_ResetBits(FLASH_DATA_GPIO,FLASH_DATA_PIN);
            GPIO_SetBits(FLASH_BURN_GPIO,FLASH_BURN_PIN);
            GPIO_SetBits(FLASH_OTHER_GPIO,FLASH_OTHER_PIN);
        }
        break;

        case FLASH_ID_OTHER:
        {
            GPIO_ResetBits(FLASH_OTHER_GPIO,FLASH_OTHER_PIN);
            GPIO_SetBits(FLASH_DATA_GPIO,FLASH_DATA_PIN);
            GPIO_SetBits(FLASH_BURN_GPIO,FLASH_BURN_PIN);
        }
        break;

        default:
        break;
    } 
}

//取消片选
static void prvCloseFlash(void)
{
    GPIO_SetBits(FLASH_BURN_GPIO,FLASH_BURN_PIN);
    GPIO_SetBits(FLASH_DATA_GPIO,FLASH_DATA_PIN);
    GPIO_SetBits(FLASH_OTHER_GPIO,FLASH_OTHER_PIN);  
}


//读取W25片子的ID
//W25Q32 返回 0XEF16
uint16_t vW25FlashReadId(W25Q_FLASH_ID input_id)
{
    uint16_t temp = 0;
    uint8_t  address = 0;

    prvSelectFlash(input_id);
    vSpiSendData(W25X_JedecDeviceID);

    temp = vSpiReadData();    //固定EF
    temp = (temp<<8);

    address = vSpiReadData() ;//固定40
    
    temp |= vSpiReadData();   //按照大小不同而不同

    prvCloseFlash();
    return temp;
}



//读取状态寄存器
static uint8_t prvReadW25FlashSr(W25Q_FLASH_ID input_id)
{
    uint8_t byte=0;   
    prvSelectFlash(input_id);
    vSpiSendData(W25X_ReadStatusReg); //读取状态指示的寄存器
    byte = vSpiReadData(); 
    prvCloseFlash();
    return byte;   
}

//等待忙状态
static void prvWaitFlashBusy(W25Q_FLASH_ID input_id)
{
    while(( prvReadW25FlashSr(input_id)&0x01) == 0x01);
}

//使能写入
static void prvWriteEnableFlash(W25Q_FLASH_ID input_id)
{
    prvSelectFlash(input_id);
    vSpiSendData(W25X_WriteEnable);
    prvCloseFlash();
}

//失能写入
static void prvDisableFlash(W25Q_FLASH_ID input_id)
{
    prvSelectFlash(input_id);
    vSpiSendData(W25X_WriteDisable);
    prvCloseFlash();
}

//擦除整片
void vW25EraseChip(W25Q_FLASH_ID input_id)
{
    //使能写指令
    prvWriteEnableFlash(input_id);
    //等待芯片忙状态结束
    prvWaitFlashBusy(input_id);
    //选择片子
    prvSelectFlash(input_id);
    //发送擦除指令
    vSpiSendData(W25X_ChipErase);
    //取消片选
    prvCloseFlash();
    //等待擦除完毕
    prvWaitFlashBusy(input_id);
}



/**
 * 擦除扇区 输入的是以4096为倍数的地址 
*/
static void prvEraseFLashSector(W25Q_FLASH_ID input_id,uint32_t input_sectoraddr)
{
    //使能写指令
    prvWriteEnableFlash(input_id);
    //等待芯片忙状态结束
    prvWaitFlashBusy(input_id);
    //选择片子
    prvSelectFlash(input_id);

    //发送擦除指令
    vSpiSendData(W25X_SectorErase);

    vSpiSendData((uint8_t)((input_sectoraddr & 0xFF0000) >> 16));  
    vSpiSendData((uint8_t)((input_sectoraddr & 0xFF00) >> 8));  
    vSpiSendData((uint8_t)(input_sectoraddr & 0xFF));  

    //取消片选
    prvCloseFlash();
    //等待擦除完毕
    prvWaitFlashBusy(input_id);
}


/**
 * 写入页 flash里面有一个256字节的RAM 也就是一次只能写入256字节 然后就要等待FLAHS写入了
*/
void vWriteFLashPage(W25Q_FLASH_ID input_id,
                            uint8_t *will_write_buf,
                            uint16_t will_write_len,
                            uint32_t input_sectoraddr)
{
    uint16_t write_len = will_write_len ;
    uint16_t i = 0;
    //使能写指令
    prvWriteEnableFlash(input_id);

    //等待芯片忙状态结束
    prvWaitFlashBusy(input_id);
    //选择片子
    prvSelectFlash(input_id);

    //发送指令
    vSpiSendData(W25X_PageProgram);

    vSpiSendData((uint8_t)((input_sectoraddr & 0xFF0000) >> 16));  
    vSpiSendData((uint8_t)((input_sectoraddr & 0xFF00) >> 8));  
    vSpiSendData((uint8_t)(input_sectoraddr & 0xFF));  

    if(write_len > SPI_FLASH_PerWritePageSize)
    {
        write_len = SPI_FLASH_PerWritePageSize;
    }
    for( i = 0; i < write_len; i++)
	{
        vSpiSendData(will_write_buf[i]);
    }
    //取消片选
    prvCloseFlash();
    //等待擦除完毕
    prvWaitFlashBusy(input_id);
}


/**
 * 读取指令
*/
void vW25FlashReadData(W25Q_FLASH_ID input_id,
                       uint8_t *will_read_buf,
                       uint16_t will_read_len,
                       uint32_t input_sectoraddr)
{
    uint16_t i = 0;

    //选择片子
    prvSelectFlash(input_id);

    //发送指令
    vSpiSendData(W25X_ReadData);

    vSpiSendData((uint8_t)((input_sectoraddr & 0xFF0000) >> 16));  
    vSpiSendData((uint8_t)((input_sectoraddr & 0xFF00) >> 8));  
    vSpiSendData((uint8_t)(input_sectoraddr & 0xFF));  

    for( i = 0; i < will_read_len; i++)
	{
        will_read_buf[i] = vSpiReadData();
    }
    //取消片选
    prvCloseFlash();
}





/**
 * 外部接口  写flash数据  包换页  包擦除
*/
void vW25FlashWriteDate(W25Q_FLASH_ID input_id,
                       uint8_t *will_write_buf,
                       uint32_t will_write_len,
                       uint32_t input_sectoraddr)
{
    uint32_t sec_pos = 0;    //表示扇区的编号
    uint32_t write_add = 0;
    uint32_t write_len = 0;  
    uint32_t page_num = 0;
    uint32_t last_page_data = 0;
    uint32_t i = 0;


    write_len = will_write_len;
    write_add = input_sectoraddr;
    sec_pos = write_add/4096;
    page_num = write_len/SPI_FLASH_PerWritePageSize;
    last_page_data = will_write_len % SPI_FLASH_PerWritePageSize;
    while(write_len > 0) 
	{	
        prvEraseFLashSector(input_id,sec_pos*SPI_FLASH_ERASE_SECTOR_SIZE);

        for(i = 0; i < page_num; i++ )
        {
            //判断要擦除的地方
            if(sec_pos != (write_add/4096))
            {
                sec_pos = write_add/4096;
                prvEraseFLashSector(input_id,sec_pos*SPI_FLASH_ERASE_SECTOR_SIZE);
            }
            //页写入
            vWriteFLashPage(input_id,will_write_buf,SPI_FLASH_PerWritePageSize,write_add); 
            //
            write_add+=SPI_FLASH_PerWritePageSize;
            will_write_buf+=SPI_FLASH_PerWritePageSize;      
            write_len -= SPI_FLASH_PerWritePageSize;
        }
        vWriteFLashPage(input_id,will_write_buf,last_page_data,write_add); 
        write_len -= last_page_data;
	}
}

void vW25FlashInit(void)
{
    vSpiInit(); //初始化SPI
    vGpioSetGpioModeOutPut(FLASH_DATA_GPIO,FLASH_DATA_PIN);
    vGpioSetGpioModeOutPut(FLASH_BURN_GPIO,FLASH_BURN_PIN);
    vGpioSetGpioModeOutPut(FLASH_OTHER_GPIO,FLASH_OTHER_PIN);
    prvCloseFlash();
}




uint32_t xW25ReadDataCheckSum(W25Q_FLASH_ID input_id,uint32_t file_len)
{
	uint32_t sum=0;
	uint32_t i,j;
	uint32_t addr;
	uint32_t flash_rx_len=0;
   

	sum = 0;
	flash_rx_len=0;

	// flash 数据读取
	for(i=0;i<4096;i++)
	{
		addr = i*4096;
		vW25FlashReadData(input_id,w25q_read_buf, 4096, addr);
		for(j=0;j<4096;j++)
		{
			// 先判断长度，再执行和校验
			sum += w25q_read_buf[j];
			flash_rx_len++;
            		// 判断是否达到文件长度
			if( flash_rx_len>= file_len )
			{
				break;
			}
		}
		
		if( flash_rx_len>= file_len )
		{
			break;
		}
		
	}
	return (sum&0xffffffff);
}


