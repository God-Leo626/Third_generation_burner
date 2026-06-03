/*
 * @Author: �HP �1357243695@qq.com�
 * @Date: 2024-06-17 16:07:45
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-06-18 11:45:37
 * @FilePath: \1.third_generation_burner\USER\MODULE\STORE_DATA\data_info_file.h
 * @Description: ??????,???`customMade`, ??koroFileHeader???? ????: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/**********************************************************************************
*Copyright (c) 2019, Sonoff.ltd
*All rights reserved.
*
* File name			:	Sys  init 
* Summary Content		:	
* Document			:	None
* Notes				:	

* Version				:	V1.0
*
* Modification date		Ver		       	Name		 		Modify 
*  ----------------------------------------------------------------------------
* 20190703		       V1.0 			 Alex		       	Establish
************************************************************************************/

#ifndef __DATA_INFO_FILE_H__
#define __DATA_INFO_FILE_H__

#include "sys_data.h"


#define SHA256_ROTL(a,b) 		(((a>>(32-b))&(0x7fffffff>>(31-b)))|(a<<b))
#define SHA256_SR(a,b) 			((a>>b)&(0x7fffffff>>(b-1)))
#define SHA256_Ch(x,y,z) 		((x&y)^((~x)&z))
#define SHA256_Maj(x,y,z) 		((x&y)^(x&z)^(y&z))
#define SHA256_E0(x) 			(SHA256_ROTL(x,30)^SHA256_ROTL(x,19)^SHA256_ROTL(x,10))
#define SHA256_E1(x) 			(SHA256_ROTL(x,26)^SHA256_ROTL(x,21)^SHA256_ROTL(x,7))
#define SHA256_O0(x) 			(SHA256_ROTL(x,25)^SHA256_ROTL(x,14)^SHA256_SR(x,3))
#define SHA256_O1(x) 			(SHA256_ROTL(x,15)^SHA256_ROTL(x,13)^SHA256_SR(x,10))



void data_info_sha25_cal(const uint8_t * str, uint32_t length, uint8_t * sha256);

void data_info_file_extern_setting_specified_param(uint32_t index ,uint8_t used,uint32_t unix,uint8_t *p_chip_id);
void data_info_file_extern_read_one_page_info(uint32_t read_page);
uint32_t data_info_file_extern_read_one_data_for_json(uint8_t *p_json_buf,uint8_t *p_json_sha256 , int *p_json_len);

uint32_t data_info_file_extern_get_valid_data_info(void);
uint32_t data_info_file_extern_read_one_data_info(void);
uint8_t data_info_file_extern_data_info_boot_record(void);
void data_info_file_extern_read_init(void);

uint32_t data_info_file_extern_gei_one_data_for_iot(uint8_t *p_json_buf,uint8_t *p_json_sha256 , int *p_json_len,char *input_licesne);
#endif

