/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-04-19 16:37:32
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-10-24 11:16:17
 * @FilePath: \1.third_generation_burner\USER\EEPROM\EEPROM_AT24C.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef __EEPROM_EEPROM_H__
#define __EEPROM_EEPROM_H__
#include "iic.h"


#define I2C_FLAG_BUSY_ERROR                                 ((u32)0X01 << 0)
#define I2C_EVENT_MASTER_MODE_SELECT_ERROR                  ((u32)0X01 << 1)
#define I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED_ERROR    ((u32)0X01 << 2)
#define I2C_EVENT_MASTER_BYTE_TRANSMITTED_ERROR             ((u32)0X01 << 3)
#define I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED_ERROR       ((u32)0X01 << 4)
#define I2C_EVENT_MASTER_BYTE_RECEIVED_ERROR                ((u32)0X01 << 5)
#define I2C_EVENT_WAIT_EEPROM_STAND_BY_STATE_ERROR          ((u32)0X01 << 6)

//定义超时的时间
#define I2CT_FLAG_TIMEOUT         ((uint32_t)0x1000)
#define I2CT_LONG_TIMEOUT         ((uint32_t)(10 * I2CT_FLAG_TIMEOUT))

//速度 400k
#define I2C_Speed              400000
//地址
#define I2C_OWN_ADDRESS7       0X55  
//设备地址
#define I2C_DEVICE_ADDRESS7    0XA0  
//页的大小
#define I2C_PageSize           8



void vEepromAt24cInit(void);
uint32_t xEepromAt24cWriteBuf(uint8_t* pBuffer, uint16_t WriteAddr, uint16_t NumByteToWrite);
uint32_t xEepromAt24cReadBuf(uint8_t* pBuffer, uint16_t ReadAddr, uint16_t NumByteToRead);


#endif

