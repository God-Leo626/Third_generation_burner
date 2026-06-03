#include "spi.h"
#include "gpio.h"
#include "stdint.h"
#include "string.h"
#include "debug.h"
#include "sys_data.h"
#include "W25_Flash.h"
#include "Extern_Flash_Burn.h"
#include "tool_config.h"
#include "mach_itfa.h"
#include "burn_module.h"

static volatile uint8_t burn_init_sign = 0;
uint32_t flash_burn_pack_count;   //现在烧录的包数
uint8_t Extern_w25q_read_buf[4100] = {0};
uint32_t flash_burn_max_pack_count;    //要烧录固件总的包数
extern bool burn_fir_end;
extern bool burn_license_end;
//读取W25片子的ID
//W25Q32 返回 0XEF16
uint16_t vExternW25FlashReadJedecDeviceID()
{
    uint16_t temp = 0;
    uint8_t  address = 0;

		Start_Burn_Flash;
    vSpiBurnSendData(Extern_W25X_JedecDeviceID);

    temp = vSpiBurnReadData();    //固定EF
    temp = (temp<<8);

    address = vSpiBurnReadData() ;//固定40
    
    temp |= vSpiBurnReadData();   //按照大小不同而不同

    Close_Burn_Flash;
    return temp;
}

uint16_t vExternW25FlashReadManufactDeviceID()
{
		uint16_t FLASH_ID;
		uint8_t temp0,temp1;
		
		
		Start_Burn_Flash;
		
		vSpiBurnSendData(Extern_W25X_ManufactDeviceID);
		
		vSpiBurnSendData(0x00);
		vSpiBurnSendData(0x00);
		vSpiBurnSendData(0x00);
		
		temp0 = vSpiBurnReadData();
		temp1 = vSpiBurnReadData();
		
		Close_Burn_Flash;
		
		FLASH_ID = (temp0 << 8) | temp1;
	 
		return FLASH_ID;
}
uint16_t vExternW25FlashReadDeviceID()
{
    uint8_t temp = 0;

		Start_Burn_Flash;
    vSpiBurnSendData(Extern_W25X_DeviceID);

    vSpiBurnSendData(0x00);
		vSpiBurnSendData(0x00);
		vSpiBurnSendData(0x00);
    
    temp = vSpiBurnReadData();   //按照大小不同而不同

    Close_Burn_Flash;
    return temp;
}
void vExternW25FlashReadUniqueID(uint8_t UID[8])
{
	int i = 0;
	Start_Burn_Flash;    //使能器件
	
	vSpiBurnSendData(Extern_W25X_Unique_ID);
	vSpiBurnSendData(0x00);
	vSpiBurnSendData(0x00);
	vSpiBurnSendData(0x00);
	vSpiBurnSendData(0x00);
	
  for(i = 0; i < 8; i++)
	{
		UID[i] = vSpiBurnReadData();
	}
  Close_Burn_Flash;    //取消片选
}

//读取状态寄存器
static uint8_t prvReadExternW25FlashSr()
{
    uint8_t byte=0;   
    Start_Burn_Flash;
    vSpiBurnSendData(Extern_W25X_ReadStatusReg); //读取状态指示的寄存器
    byte = vSpiBurnReadData();
    Close_Burn_Flash;
    return byte;   
}

//等待忙状态
static void prvWaitExternFlashBusy()
{
    while(( prvReadExternW25FlashSr()&0x01) == 0x01);
}

//使能写入
static void prvWriteEnableExternFlash()
{
    Start_Burn_Flash;
    vSpiBurnSendData(Extern_W25X_WriteEnable);
    Close_Burn_Flash;
}

//失能写入
static void prvDisableExternFlash()
{
    Start_Burn_Flash;
    vSpiBurnSendData(Extern_W25X_WriteDisable);
    Close_Burn_Flash;
}

//擦除整片
void vExternW25EraseChip()
{
    //使能写指令
    prvWriteEnableExternFlash();
    //等待芯片忙状态结束
    prvWaitExternFlashBusy();
    //选择片子
    Start_Burn_Flash;
    //发送擦除指令
    vSpiBurnSendData(Extern_W25X_ChipErase);
    //取消片选
    Close_Burn_Flash;
    //等待擦除完毕
    prvWaitExternFlashBusy();
}



/**
 * 擦除扇区 输入的是以4096为倍数的地址 
*/
static void prvEraseExternFLashSector(uint32_t input_sectoraddr)
{
    //使能写指令
    prvWriteEnableExternFlash();
    //等待芯片忙状态结束
    prvWaitExternFlashBusy();
    //选择片子
    Start_Burn_Flash;

    //发送擦除指令
    vSpiBurnSendData(Extern_W25X_SectorErase);

    vSpiBurnSendData((uint8_t)((input_sectoraddr & 0xFF0000) >> 16));
    vSpiBurnSendData((uint8_t)((input_sectoraddr & 0xFF00) >> 8));
    vSpiBurnSendData((uint8_t)(input_sectoraddr & 0xFF));

    //取消片选
    Close_Burn_Flash;
    //等待擦除完毕
    prvWaitExternFlashBusy();
}


/**
 * 写入页 flash里面有一个256字节的RAM 也就是一次只能写入256字节 然后就要等待FLASH写入了
*/
void vWriteExternFLashPage(uint8_t *will_write_buf,
                            uint16_t will_write_len,
                            uint32_t input_sectoraddr)
{
    uint16_t write_len = will_write_len ;
    uint16_t i = 0;
    //使能写指令
    prvWriteEnableExternFlash();

    //等待芯片忙状态结束
    prvWaitExternFlashBusy();
    //选择片子
    Start_Burn_Flash;

    //发送指令
    vSpiBurnSendData(Extern_W25X_PageProgram);

    vSpiBurnSendData((uint8_t)((input_sectoraddr & 0xFF0000) >> 16)); 
    vSpiBurnSendData((uint8_t)((input_sectoraddr & 0xFF00) >> 8));  
    vSpiBurnSendData((uint8_t)(input_sectoraddr & 0xFF));

    if(write_len > SPI_Extern_FLASH_PerWritePageSize)
    {
        write_len = SPI_Extern_FLASH_PerWritePageSize;
    }
    for( i = 0; i < write_len; i++)
	{
        vSpiBurnSendData(will_write_buf[i]);  
    }
    //取消片选
    Close_Burn_Flash;
    //等待擦除完毕
    prvWaitExternFlashBusy();
}


/**
 * 读取指令
*/
void vExternW25FlashReadData(uint8_t *will_read_buf,
                       uint16_t will_read_len,
                       uint32_t input_sectoraddr)
{
    uint16_t i = 0;

    //选择片子
    Start_Burn_Flash;

    //发送指令
    vSpiBurnSendData(Extern_W25X_ReadData); 

    vSpiBurnSendData((uint8_t)((input_sectoraddr & 0xFF0000) >> 16)); 
    vSpiBurnSendData((uint8_t)((input_sectoraddr & 0xFF00) >> 8));   
    vSpiBurnSendData((uint8_t)(input_sectoraddr & 0xFF)); 

    for( i = 0; i < will_read_len; i++)
	{
        will_read_buf[i] = vSpiBurnReadData(); 
    }
    //取消片选
    Close_Burn_Flash;
}





/**
 * 外部接口  写flash数据  包换页  包擦除
*/
void vExternW25FlashWriteDate(uint8_t *will_write_buf,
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
    page_num = write_len/SPI_Extern_FLASH_PerWritePageSize;
    last_page_data = will_write_len % SPI_Extern_FLASH_PerWritePageSize;
    while(write_len > 0) 
	{	
        prvEraseExternFLashSector(sec_pos*SPI_Extern_FLASH_ERASE_SECTOR_SIZE);

        for(i = 0; i < page_num; i++ )
        {
            //判断要擦除的地方
            if(sec_pos != (write_add/4096))
            {
                sec_pos = write_add/4096;
                prvEraseExternFLashSector(sec_pos*SPI_Extern_FLASH_ERASE_SECTOR_SIZE);
            }
            //页写入
            vWriteExternFLashPage(will_write_buf,SPI_Extern_FLASH_PerWritePageSize,write_add); 
            //
            write_add+=SPI_Extern_FLASH_PerWritePageSize;
            will_write_buf+=SPI_Extern_FLASH_PerWritePageSize;      
            write_len -= SPI_Extern_FLASH_PerWritePageSize;
        }
        vWriteExternFLashPage(will_write_buf,last_page_data,write_add); 
        write_len -= last_page_data;
	}
}

void vExternW25FlashInit(void)
{
		vSpiBurnInit(); //初始化SPI2
		vGpioSetGpioModeOutPut(EXTERN_FLASH_BURN_GPIO,EXTERN_FLASH_BURN_PIN);
		Close_Burn_Flash;
}

uint32_t xExternW25ReadDataCheckSum(uint32_t file_len)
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
		vExternW25FlashReadData(Extern_w25q_read_buf, 4096, addr);
		for(j=0;j<4096;j++)
		{
			// 先判断长度，再执行和校验
			sum += Extern_w25q_read_buf[j];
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

static void prvBurnFlashFirHandle(void)
{
	int j;
	//TRACE_WP("prvFlashBurnFirHandle\r\n");
	TRACE_WP("*\r\n");
	IWDG_Feed();//喂狗
	BURN_FIR_SIGN read_burn_state;
	read_burn_state = vSysDataGetBurnEvent();
	
	//烧录处理函数执行内容
	uint32_t write_addr;
	uint32_t write_len;
	static uint32_t read_check_sum = 0;
	
	// 读取数据
	write_addr = flash_burn_pack_count * 4096;
	
	// 长度计算
	if( (write_addr+4096) > burn_load_info.upgrade_file_len )
	{
		// 最后一包数据
		write_len = burn_load_info.upgrade_file_len - write_addr;
		memset( Extern_w25q_read_buf, 0xFF, sizeof(Extern_w25q_read_buf) );
	}
	else
	{
		write_len = 4096;
		memset( Extern_w25q_read_buf, 0, sizeof(Extern_w25q_read_buf) );
	}
	
	TRACE_WP("flash_burn_max_pack_count = %d\r\n",flash_burn_max_pack_count);
	TRACE_WP("flash_burn_pack_count = %d\r\n",flash_burn_pack_count);
	TRACE_WP("write_addr = %d\r\n",write_addr);
	TRACE_WP("write_len = %d\r\n",write_len);
	//TRACE_WP("--------------------------------------\r\n");
	
	vW25FlashReadData(FLASH_ID_BURN, Extern_w25q_read_buf, write_len, write_addr);
	
	for(j = 0; j < write_len; j++)
	{
		read_check_sum += Extern_w25q_read_buf[j];
	}
	TRACE_WP("part_read_check: %x\r\n", read_check_sum);
	TRACE_WP("--------------------------------------\r\n");
	
	if(write_len < 4096)
	{
		for(j = 0; j < 4096; j++)
		{
			TRACE_WP("%x ", Extern_w25q_read_buf[j]);
		}
		TRACE_WP( "\r\n");
	}
	
	if(write_addr == 0)
	{
		for(j = 0; j < 4096; j++)
		{
			TRACE_WP("%x ", Extern_w25q_read_buf[j]);
		}
		TRACE_WP( "\r\n");
	}

	vExternW25FlashWriteDate(Extern_w25q_read_buf, write_len, 4096+write_addr);
	
	flash_burn_pack_count++;
	if( flash_burn_pack_count >= flash_burn_max_pack_count )
	{
		if(burn_load_info.upgrade_check_sum == read_check_sum)
		{
			read_check_sum = 0;
			flash_burn_pack_count = 0;
			TRACE_WP("\r\nburn_load_info.upgrade_check_sum: %x\r\nread_check_sum: %x \r\n",burn_load_info.upgrade_check_sum,read_check_sum);
			TRACE_WP("\r\nVERIFICATION_SUCCESSFUL \r\n");
			prvTestFlashBurnBeginDisBarState(FLASH_BURN_FIR_SIGN_STEP_TWO);
			vModuleBurnFirClearFifo();
			prvCleanIspAnalysis();	
			prvTestSucessSetNewBurnLicenseEvent(BURN_LICENSE_START_GET_LICENSE);
			vMachItfa3VPowOff();
			burn_fir_end = 1;
			burn_license_end = 0;
			vSysDataSetBurnChipLog((uint8_t *) "固件烧录成功\n");
//			vSysDataSetBurnResultState(BURN_STATE_SUCCESS);
		}
		else
		{
			TRACE_WP("\r\nburn_load_info.upgrade_check_sum: %x\r\nread_check_sum: %x \r\n",burn_load_info.upgrade_check_sum,read_check_sum);
			TRACE_WP("\r\nVERIFICATION_FAILED \r\n");
			prvTestFlashBurnBeginDisBarState(FLASH_BURN_FIR_SIGN_STEP_TWO);
			vModuleBurnFirClearFifo();
			prvCleanIspAnalysis();	
			
			vMachItfa3VPowOff();
			vSysDataSetBurnChipLog((uint8_t *) "固件烧录失败\n");
			vSysDataSetBurnResultState(BURN_STATE_ERROR);
		}
	}
	vModuleBurnFirClearFifo();
	prvCleanIspAnalysis();
}

void xBurnFlashFirHandle()
{
	int i;
	uint8_t Flash_JedecDeviceID;
	uint8_t Flash_ManufactDeviceID;
	uint8_t Flash_DeviceID;
	uint8_t Flash_UniqueID[8];
	char UniqueID[17] = {0};
	
	if(burn_init_sign == 0)
	{
		TRACE_WP("Flash prvInitInfo \r\n");
		vExternW25FlashInit();
		vGpioSetGpioModeOutPut(BURN_PIN_19_20_POW_3V_GPIO,BURN_PIN_19_20_POW_3V_PIN);
		//vSysDataSetBurnResultState(BURN_STATE_BUSY);
		burn_init_sign = 1;	
		IWDG_Enable();       //使能看门狗
	}
	
	if(xSysDataJudgeBurnResultState(BURN_STATE_START) == 1)
	{
		TRACE_WP("prvFlashBurnStart\r\n");
		flash_burn_pack_count = 0;
		flash_burn_max_pack_count = (burn_load_info.upgrade_file_len+4095)/4096;
		vMachItfa3VPowOff();
		vTaskDelay(100);
		vMachItfa3VPowOn();
		vSysDataSetBurnResultState(BURN_STATE_BUSY);
		prvTestFlashBurnBeginDisBarState(FLASH_BURN_FIR_SIGN_STEP_ONE);
		
		Flash_JedecDeviceID = vExternW25FlashReadJedecDeviceID();
		TRACE_WP("Flash_JedecDeviceID = 0x%x\r\n",Flash_JedecDeviceID);
		Flash_ManufactDeviceID = vExternW25FlashReadManufactDeviceID();
		TRACE_WP("Flash_ManufactDeviceID = 0x%x\r\n",Flash_ManufactDeviceID);
		Flash_DeviceID = vExternW25FlashReadDeviceID();
		TRACE_WP("Flash_DeviceID = 0x%x\r\n",Flash_DeviceID);
		vExternW25FlashReadUniqueID(Flash_UniqueID);
		TRACE_WP("Flash_UniqueID = 0x%x\r\n",Flash_UniqueID);
		for(i = 0; i < 8; i++)
		{
			TRACE_WP("UniqueID[%d] = 0x%x\r\n",i,Flash_UniqueID[i]);
		}
		sprintf(UniqueID, "%02x%02x%02x%02x%02x%02x%02x%02x", 
            Flash_UniqueID[0], Flash_UniqueID[1], Flash_UniqueID[2], Flash_UniqueID[3], Flash_UniqueID[4], Flash_UniqueID[5], Flash_UniqueID[6], Flash_UniqueID[7]);
		TRACE_WP("UniqueID = 0x%s\r\n",UniqueID);
		
		vExternW25EraseChip();
	}	//烧录起始准备
												
	prvBurnFlashFirHandle();//烧录处理函数
}

