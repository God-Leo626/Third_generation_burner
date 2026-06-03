#ifndef ___IPC__H__
#define ___IPC__H__


#include "user.h"


//信息导入的前置码
#define BURN_INFOR_IMPORT_CHECK_CODE        0x5AA1
//工单信息导入的前置码
#define BURN_ORDER_CERTIFICATE_CHECK_CODE   0x5AA2



// 有效前置引导码
#define BURN_FW_PRE_CHECK_CODE				0X5AFA
// 有效后置引导码
#define BURN_FW_POST_CHECK_CODE				0XAFA5
// 擦除引导码
#define BURN_FW_FLASH_ERASE_CODE			0XBF75

// 最大文件数据长度1M
#define BURN_FW_MAX_FILE_LEN				0X00100000	
// burn 文件存储起始位置
#define BURN_FW_UPGRADE_START_ADDR			0X00000000
// burn 存储文件 page 大小
#define BURN_FW_UPGRADE_PAGE_SIZE			0X1000
// 最大文件数据长度4M
#define DATA_FILE_MAX_FILE_LEN				0X00400000	




// 协议解析及转义
// 包起始标志位
#define IPC_PKT_FLAG							0x7E
// 包转义标志位
#define IPC_SHIFT_FLAG							0x5E
// 7e 转义标志
#define IPC_SHIFT_FLAG_PKT						0x7D
// 5e 转义标志
#define IPC_SHIFT_FLAG_SHIFT					0x5D


// usb协议偏移量
#define IPC_MSG_PROTOCOL_LEN_H					0
#define IPC_MSG_PROTOCOL_LEN_L					1
#define IPC_MSG_PROTOCOL_CMD					2
#define IPC_MSG_PROTOCOL_ACK					3
#define IPC_MSG_PROTOCOL_PDU					4

#define IPC_MSG_PKT_HEAD_SIZE 					(IPC_MSG_PROTOCOL_PDU)


// 命令编码
// 设备心跳状态信息
#define IPC_MSG_CMD_DEVICE_HEART				0X0C
// 设备出厂配置
#define IPC_MSG_CMD_DEVICE_SETTING				0X0D
// 设备射频参数配置
#define IPC_MSG_CMD_RADIO_PARAM					0X0E


// 设备发现
#define IPC_MSG_CMD_DEVICE_FIND					0xA0
// 烧录信息导入
#define IPC_MSG_CMD_IFMT_INPOT					0xA1
// 证书及工单信息
#define IPC_MSG_CMD_BEARER_ORDER			    0xA2





// 固件烧录
// BURN固件下载起始
#define IPC_MSG_CMD_BURN_FW_W_START				0XC0
// BURN固件下载数据
#define IPC_MSG_CMD_BURN_FW_W_DATA				0XC1
// BURN固件下载完成
#define IPC_MSG_CMD_BURN_FW_W_END				0XC2
// BURN固件读取起始
#define IPC_MSG_CMD_BURN_FW_R_START				0XC3
// BURN固件读取数据
#define IPC_MSG_CMD_BURN_FW_R_DATA				0XC4
// BURN固件读取完成
#define IPC_MSG_CMD_BURN_FW_R_END				0XC5
// BURN固件FLASH 擦除
#define IPC_MSG_CMD_BURN_FLASH_ERASE			0XC6

// DATA数据烧录
// DATA数据下载起始
#define IPC_MSG_CMD_DATA_W_START				0XC8
// DATA数据下载数据
#define IPC_MSG_CMD_DATA_W_DATA					0XC9
// DATA数据下载完成
#define IPC_MSG_CMD_DATA_W_END					0XCA
// DATA数据读取起始
#define IPC_MSG_CMD_DATA_R_START				0XCB
// DATA数据读取数据
#define IPC_MSG_CMD_DATA_R_DATA					0XCC
// DATA数据读取完成
#define IPC_MSG_CMD_DATA_R_END					0XCD
// DATA数据FLASH 擦除
#define IPC_MSG_CMD_DATA_FLASH_ERASE			0XCE









// RESULT
// APP下发指令，需要设备应答
#define IPC_MSG_ACK_APP_SEND					0XFF
// device上报数据，无需应答
#define IPC_MSG_ACK_UPDATA						0X80
// 处理成功
#define IPC_MSG_ACK_OK							0X00
// 协议包长度错误
#define IPC_MSG_ACK_LEN_ERROR					0X01
// 协议包crc错误
#define IPC_MSG_ACK_CRC_ERROR					0X02
// 未知命令（无此命令）
#define IPC_MSG_ACK_NO_CMD						0X03
// 协议包PDU长度异常
#define IPC_MSG_ACK_PDU_LEN_ERROR				0X04
// 协议包PDU参数异常
#define IPC_MSG_ACK_PDU_PARA_ERROR				0X05
// 命令无法执行（命令执行需要前置条件）
#define IPC_MSG_ACK_CMD_NOT_EXE					0X06
// 硬件异常 
#define IPC_MSG_ACK_EE_ERROR					0X08
// 其他错误
#define IPC_MSG_ACK_OTHER_ERROR					0X0F

 



//处理函数
void vIpcMsgPtkHande(uint8_t *p_msg_dat, uint32_t msg_len);


#endif