/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:09
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-11-15 14:22:19
 * @FilePath: \1.third_generation_burner\LVGL\GUI_Guider\generated\gui_guider.h
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/*
 * Copyright 2024 NXP
 * SPDX-License-Identifier: MIT
 * The auto-generated can only be used on NXP devices
 */

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include "guider_fonts.h"

typedef struct
{
	lv_obj_t *screen;
	bool screen_del;
	lv_obj_t *screen_line_1;
	lv_obj_t *screen_line_2;
	lv_obj_t *screen_line_3;
	lv_obj_t *screen_line_4;
	lv_obj_t *screen_line_5;
	lv_obj_t *screen_img_3;
	lv_obj_t *screen_img_1;
	lv_obj_t *screen_bar_1;
	lv_obj_t *screen_line_6;
	lv_obj_t *screen_line_7;
	lv_obj_t *screen_line_8;
	lv_obj_t *screen_line_9;
	lv_obj_t *screen_line_10;
}lv_ui;

void init_scr_del_flag(lv_ui *ui);
void setup_ui(lv_ui *ui);
extern lv_ui guider_ui;
void setup_scr_screen(lv_ui *ui);
LV_IMG_DECLARE(_disandaishaoluqi_129x27);
LV_IMG_DECLARE(_Dingtalk_20240711143437_72x22);

#ifdef __cplusplus
}
#endif
#endif