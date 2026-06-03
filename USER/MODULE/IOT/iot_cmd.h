/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-07-31 18:04:57
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-11-04 10:53:49
 * @FilePath: \1.third_generation_burner\USER\MODULE\IOT\iot_cmd.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
#ifndef ___IOT_CMD__H__
#define ___IOT_CMD__H__


#include "fifo.h"
#include "string.h"
#include "iot_basic.h"

#define WIFI_SSID       "SONOFF_2_4G"
#define WIFI_PASSWORD   "SONOFF_2_4G"
#define SERVER_IP       "161.189.172.202"





/**
 * 在云端获取烧录数据
 * p_certificate  证书
 * p_order  工单号
 * p_burner_num 烧录器编号
 * p_chip_id 芯片ID
 * output_str 接收LICENSE数据用的BUFF
 */
uint8_t xIotCmdGetLicense(char *p_certificate,char *p_order,char *p_burner_num,char *p_chip_id, char *output_str);
/**
 * 获取工单烧录数据的信息
 */
uint8_t xIotCmdGetOrderInfo(char *p_certificate,char *p_order,char *p_burner_num);
/**
 * 上传烧录的结果
 */
uint8_t xIotCmdSendLicenseResult(char *p_certificate,char *p_order,char *p_burner_num,char *p_chip_id, uint8_t result_sign);


//wifi 重链服务器指令
uint8_t vIotCmdWifiModuleReLink(void);


FIFO_INFO *vIotCmdInitFifo(void);
uint8_t xIotCmdInitModule(void);

#endif

