/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-01-22 14:51:52
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-06-03 17:15:26
 * @FilePath: \project\bl_bootload\eflash_boot_loader_40m_file.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	
* Summary Content		:
* Document			:	None
* Notes				:

* Version				:	V1.0
*
* Modification date 	Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703          	V1.0 				Alex		       	Establish
************************************************************************************/

#ifndef __BL_EFLASH_BOOTLOAD_40M_H__
#define __BL_EFLASH_BOOTLOAD_40M_H__

#include "sys_data.h"



//��д Segment DATA ���ݰ�����
#define BL_BURN_SEGMENT_DATA_PKT_NUM				10

extern const uint8_t bl_bootload_header_table[180];

extern const uint8_t bl_segment_header_table[20];

extern const uint8_t bl_segment_data_table[10][4084];


#endif




