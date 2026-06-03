/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-04 10:42:49
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-09-04 11:19:39
 * @FilePath: \1.third_generation_burner\USER\BASIS\DELAY\delay.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#ifndef __MY_DELAY_H__
#define __MY_DELAY_H__


#include "stdint.h"

void systick_delay_us(uint32_t nus);
void systick_delay_ms_no_dispatch(uint32_t nms);

#endif
