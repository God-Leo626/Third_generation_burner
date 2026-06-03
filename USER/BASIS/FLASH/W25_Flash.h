/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-06-11 16:22:18
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-06-03 10:46:35
 * @FilePath: \1.third_generation_burner\USER\BASIS\FLASH\W25_Flash.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __W25_FLASH_H__
#define __W25_FLASH_H__

#include "stm32f4xx.h"
#include "sys_data.h"

//数据的引脚
#define  FLASH_DATA_GPIO     GPIOB
#define  FLASH_DATA_PIN      GPIO_Pin_0


//固件的引脚
#define  FLASH_BURN_GPIO     GPIOC
#define  FLASH_BURN_PIN      GPIO_Pin_5


//OTA
#define  FLASH_OTHER_GPIO    GPIOC
#define  FLASH_OTHER_PIN     GPIO_Pin_4


#define  sFLASH_ID                     0XEF4016     //W25Q32
//#define  sFLASH_ID                   0XEF4017     //W25Q64
//#define  FLASH_ID                    0XEF4018     //W25Q128


#define  SPI_FLASH_PageSize                256
//支持一次性写入的数量(一页的数量)
#define  SPI_FLASH_PerWritePageSize        256   
//最小擦除数量 扇区大小
#define  SPI_FLASH_ERASE_SECTOR_SIZE       4096   



#define W25X_WriteEnable		    0x06 
#define W25X_WriteDisable		    0x04 
#define W25X_ReadStatusReg		    0x05 
#define W25X_WriteStatusReg		    0x01 
#define W25X_ReadData			    0x03 
#define W25X_FastReadData		    0x0B 
#define W25X_FastReadDual		    0x3B 
#define W25X_PageProgram		    0x02 
#define W25X_BlockErase			    0xD8 
#define W25X_SectorErase		    0x20 
#define W25X_ChipErase			    0xC7 
#define W25X_PowerDown			    0xB9 
#define W25X_ReleasePowerDown	    0xAB 
#define W25X_DeviceID			    0xAB 
#define W25X_ManufactDeviceID   	0x90 
#define W25X_JedecDeviceID		    0x9F 

extern uint8_t w25q_read_buf[4100];
void vW25FlashInit(void);

uint16_t vW25FlashReadId(W25Q_FLASH_ID input_id);


void vWriteFLashPage(W25Q_FLASH_ID input_id,
                            uint8_t *will_write_buf,
                            uint16_t will_write_len,
                            uint32_t input_sectoraddr);

void vW25FlashWriteDate(W25Q_FLASH_ID input_id,
                       uint8_t *will_write_buf,
                       uint32_t will_write_len,
                       uint32_t input_sectoraddr);


void vW25FlashReadData(W25Q_FLASH_ID input_id,
                       uint8_t *will_read_buf,
                       uint16_t will_read_len,
                       uint32_t input_sectoraddr);


void vW25EraseChip(W25Q_FLASH_ID input_id);


uint32_t xW25ReadDataCheckSum(W25Q_FLASH_ID input_id,uint32_t file_len);

#endif
