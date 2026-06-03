/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-05 18:09:49
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\store_head.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef _STORE_HEAD_H_
#define _STORE_HEAD_H_

#include "sys_data.h"
#include "EEPROM_AT24C.h"
#include "data_info_file.h"
#include "debug.h"
#include "string.h"

#define	MCU_INFO_CHECH_START			0X35e789f7
#define	MCU_INFO_CHECH_END				0Xcb8a59fc



//自身信息 包括当前脱机/联网状态 芯片信息等一些配置信息
#define	EEPEOM_STORE_SELF_ADDR          0x100
//存储关于固件的信息 包括校验和  长度  SHA256等
#define	EEPEOM_STORE_FIR_ADDR           0x200
//存储关于数据的信息  数据的数量等（一般是脱机模式使用）
#define	EEPEOM_STORE_LICENSE_ADDR       0x300
//存储关于P2P的信息 
#define	EEPEOM_STORE_P2P_ADDR           0x400
//存储关于滚吗的信息 
#define	EEPEOM_STORE_ROLLING_CODE_ADDR  0x500


//存储联网模式下的订单号  证书等信息
#define	EEPEOM_STORE_IOT_INFO_ADDR      0x600

//OTA的一些信息
#define	EEPEOM_STORE_OTA_ADDR           0xA00



//数据 单机的时候
void vStoreLicenseEepromMyTest(void);
void vStoreLicenseInEeprom(void);
uint8_t xStoreFirReadDataInfoForEeprom(void);


//固件
void vStoreFirInEepromMyTest(void);
void vStoreFirInEeprom(void);
uint8_t xStoreFirReadFirInfoForEeprom(void);

//IOT
void vStoreIotInfoInEepromMyTest(void);
void vStoreIotInfoInEeprom(void);
uint8_t xStoreIotReadInfoForEeprom(void);


//自身的一些信息
void vStoreSelfInEepromMyTest(void);
void vStoreSelfInEeprom(void);
uint8_t xStoreSelfReadInformaInfoForEeprom(void);



//存储IIC数据 也就是触发此时的相关函数
uint16_t vStoreStartNumClear(void);
uint16_t vStoreStartNumGetData(void);
void vStoreStartNumAdd(void);
uint8_t vStoreStartInitGetNum(void);

#endif
