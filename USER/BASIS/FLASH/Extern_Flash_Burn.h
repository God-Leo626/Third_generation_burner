#ifndef __ExternW25_FLASH_H__
#define __ExternW25_FLASH_H__

#include "stm32f4xx.h"

//固件烧录的CS引脚
#define  EXTERN_FLASH_BURN_GPIO     GPIOB
#define  EXTERN_FLASH_BURN_PIN      GPIO_Pin_12

//开启和关闭外部烧录Flash
#define  Start_Burn_Flash   GPIO_ResetBits(EXTERN_FLASH_BURN_GPIO,EXTERN_FLASH_BURN_PIN)
#define  Close_Burn_Flash   GPIO_SetBits(EXTERN_FLASH_BURN_GPIO,EXTERN_FLASH_BURN_PIN)

#define  Extern_8FLASH_ID                     0XEF4014    //W25Q8
#define  Extern_16FLASH_ID                     0XEF4015     //W25Q16
#define  Extern_32FLASH_ID                     0XEF4016     //W25Q32
#define  Extern_64FLASH_ID                   0XEF4017     //W25Q64
#define  Extern_80FLASH_ID                     0XEF4021     //W25Q80
#define  Extern_128FLASH_ID                    0XEF4018     //W25Q128
#define  Extern_256FLASH_ID                     0XEF4019    //W25Q256
#define  Extern_512FLASH_ID                     0XEF4020    //W25Q512


#define  SPI_Extern_FLASH_PageSize                256
//支持一次性写入的数量(一页的数量)
#define  SPI_Extern_FLASH_PerWritePageSize        256   
//最小擦除数量 扇区大小
#define  SPI_Extern_FLASH_ERASE_SECTOR_SIZE       4096   



#define Extern_W25X_WriteEnable		    0x06 
#define Extern_W25X_WriteDisable		    0x04 
#define Extern_W25X_ReadStatusReg		    0x05 
#define Extern_W25X_WriteStatusReg		    0x01 
#define Extern_W25X_ReadData			    0x03 
#define Extern_W25X_FastReadData		    0x0B 
#define Extern_W25X_FastReadDual		    0x3B 
#define Extern_W25X_PageProgram		    0x02 
#define Extern_W25X_BlockErase			    0xD8 
#define Extern_W25X_SectorErase		    0x20 
#define Extern_W25X_ChipErase			    0xC7 
#define Extern_W25X_PowerDown			    0xB9 
#define Extern_W25X_ReleasePowerDown	    0xAB 
#define Extern_W25X_DeviceID			    	0xAB 
#define Extern_W25X_ManufactDeviceID   	0x90 
#define Extern_W25X_JedecDeviceID		    0x9F 
#define Extern_W25X_Unique_ID						0x4B

extern uint8_t Extern_w25q_read_buf[4100];
extern uint32_t flash_burn_pack_count;   //现在烧录的包数
extern uint32_t flash_burn_max_pack_count;    //要烧录固件总的包数

void vExternW25FlashInit(void);

uint16_t vExternW25FlashReadDeviceID();
uint16_t vExternW25FlashReadManufactDeviceID();
uint16_t vExternW25FlashReadJedecDeviceID();
void vExternW25FlashReadUniqueID(uint8_t UID[8]);

void vWriteExternFLashPage(uint8_t *will_write_buf,
                            uint16_t will_write_len,
                            uint32_t input_sectoraddr);

void vExternW25FlashWriteDate(uint8_t *will_write_buf,
                       uint32_t will_write_len,
                       uint32_t input_sectoraddr);


void vExternW25FlashReadData(uint8_t *will_read_buf,
                       uint16_t will_read_len,
                       uint32_t input_sectoraddr);


void vExternW25EraseChip();

void xBurnFlashFirHandle(); 
static void prvBurnFlashFirHandle(void);

uint32_t xExternW25ReadDataCheckSum(uint32_t file_len);

#endif
