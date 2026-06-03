/*
 * Copyright 2024 NXP
 * SPDX-License-Identifier: MIT
 * The auto-generated can only be used on NXP devices
 */

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "custom.h"


void setup_scr_screen(lv_ui *ui){

	//Write codes screen
	ui->screen = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui->screen, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_main_main_default
	static lv_style_t style_screen_main_main_default;
	if (style_screen_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_main_main_default);
	else
		lv_style_init(&style_screen_main_main_default);
	lv_style_set_bg_color(&style_screen_main_main_default, lv_color_make(0x05, 0x05, 0x05));
	lv_style_set_bg_opa(&style_screen_main_main_default, 255);
	lv_obj_add_style(ui->screen, &style_screen_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes screen_line_1
	ui->screen_line_1 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_1, 0, 2);
	lv_obj_set_size(ui->screen_line_1, 320, 2);
	lv_obj_set_scrollbar_mode(ui->screen_line_1, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_1_main_main_default
	static lv_style_t style_screen_line_1_main_main_default;
	if (style_screen_line_1_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_1_main_main_default);
	else
		lv_style_init(&style_screen_line_1_main_main_default);
	lv_style_set_line_color(&style_screen_line_1_main_main_default, lv_color_make(0xd8, 0xf5, 0x00));
	lv_style_set_line_width(&style_screen_line_1_main_main_default, 2);
	lv_style_set_line_rounded(&style_screen_line_1_main_main_default, false);
	lv_obj_add_style(ui->screen_line_1, &style_screen_line_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_1[] ={{1, 1},{317, 1},};
	lv_line_set_points(ui->screen_line_1,screen_line_1,2);

	//Write codes screen_line_2
	ui->screen_line_2 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_2, 1, 478);
	lv_obj_set_size(ui->screen_line_2, 317, 1);
	lv_obj_set_scrollbar_mode(ui->screen_line_2, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_2_main_main_default
	static lv_style_t style_screen_line_2_main_main_default;
	if (style_screen_line_2_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_2_main_main_default);
	else
		lv_style_init(&style_screen_line_2_main_main_default);
	lv_style_set_line_color(&style_screen_line_2_main_main_default, lv_color_make(0xd8, 0xf5, 0x00));
	lv_style_set_line_width(&style_screen_line_2_main_main_default, 2);
	lv_style_set_line_rounded(&style_screen_line_2_main_main_default, false);
	lv_obj_add_style(ui->screen_line_2, &style_screen_line_2_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_2[] ={{1, 1},{317, 1},};
	lv_line_set_points(ui->screen_line_2,screen_line_2,2);

	//Write codes screen_line_3
	ui->screen_line_3 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_3, -2, 2);
	lv_obj_set_size(ui->screen_line_3, 10, 480);
	lv_obj_set_scrollbar_mode(ui->screen_line_3, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_3_main_main_default
	static lv_style_t style_screen_line_3_main_main_default;
	if (style_screen_line_3_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_3_main_main_default);
	else
		lv_style_init(&style_screen_line_3_main_main_default);
	lv_style_set_line_color(&style_screen_line_3_main_main_default, lv_color_make(0xd0, 0xfa, 0x00));
	lv_style_set_line_width(&style_screen_line_3_main_main_default, 2);
	lv_style_set_line_rounded(&style_screen_line_3_main_main_default, false);
	lv_obj_add_style(ui->screen_line_3, &style_screen_line_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_3[] ={{3, 2},{3, 477},};
	lv_line_set_points(ui->screen_line_3,screen_line_3,2);

	//Write codes screen_line_4
	ui->screen_line_4 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_4, 317, 2);
	lv_obj_set_size(ui->screen_line_4, 10, 480);
	lv_obj_set_scrollbar_mode(ui->screen_line_4, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_4_main_main_default
	static lv_style_t style_screen_line_4_main_main_default;
	if (style_screen_line_4_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_4_main_main_default);
	else
		lv_style_init(&style_screen_line_4_main_main_default);
	lv_style_set_line_color(&style_screen_line_4_main_main_default, lv_color_make(0xd0, 0xfa, 0x00));
	lv_style_set_line_width(&style_screen_line_4_main_main_default, 2);
	lv_style_set_line_rounded(&style_screen_line_4_main_main_default, false);
	lv_obj_add_style(ui->screen_line_4, &style_screen_line_4_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_4[] ={{0, 1},{0, 476},};
	lv_line_set_points(ui->screen_line_4,screen_line_4,2);

	//Write codes screen_line_5
	ui->screen_line_5 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_5, 2.5, 47);
	lv_obj_set_size(ui->screen_line_5, 315, 3);
	lv_obj_set_scrollbar_mode(ui->screen_line_5, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_5_main_main_default
	static lv_style_t style_screen_line_5_main_main_default;
	if (style_screen_line_5_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_5_main_main_default);
	else
		lv_style_init(&style_screen_line_5_main_main_default);
	lv_style_set_line_color(&style_screen_line_5_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
	lv_style_set_line_width(&style_screen_line_5_main_main_default, 1);
	lv_style_set_line_rounded(&style_screen_line_5_main_main_default, false);
	lv_obj_add_style(ui->screen_line_5, &style_screen_line_5_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_5[] ={{0, 0},{315, 0},};
	lv_line_set_points(ui->screen_line_5,screen_line_5,2);

	//Write codes screen_img_3
	ui->screen_img_3 = lv_img_create(ui->screen);
	lv_obj_set_pos(ui->screen_img_3, 95.5, 15);
	lv_obj_set_size(ui->screen_img_3, 129, 27);
	lv_obj_set_scrollbar_mode(ui->screen_img_3, LV_SCROLLBAR_MODE_OFF);
	lv_obj_add_flag(ui->screen_img_3, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_img_3,&_disandaishaoluqi_129x27);
	lv_img_set_pivot(ui->screen_img_3, 0,0);
	lv_img_set_angle(ui->screen_img_3, 0);

	//Write codes screen_img_1
	ui->screen_img_1 = lv_img_create(ui->screen);
	lv_obj_set_pos(ui->screen_img_1, 5, 5);
	lv_obj_set_size(ui->screen_img_1, 72, 22);
	lv_obj_set_scrollbar_mode(ui->screen_img_1, LV_SCROLLBAR_MODE_OFF);
	lv_obj_add_flag(ui->screen_img_1, LV_OBJ_FLAG_CLICKABLE);
	lv_img_set_src(ui->screen_img_1,&_Dingtalk_20240711143437_72x22);
	lv_img_set_pivot(ui->screen_img_1, 0,0);
	lv_img_set_angle(ui->screen_img_1, 0);

	//Write codes screen_line_6
	ui->screen_line_6 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_6, 3, 109);
	lv_obj_set_size(ui->screen_line_6, 315, 3);
	lv_obj_set_scrollbar_mode(ui->screen_line_6, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_6_main_main_default
	static lv_style_t style_screen_line_6_main_main_default;
	if (style_screen_line_6_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_6_main_main_default);
	else
		lv_style_init(&style_screen_line_6_main_main_default);
	lv_style_set_line_color(&style_screen_line_6_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
	lv_style_set_line_width(&style_screen_line_6_main_main_default, 1);
	lv_style_set_line_rounded(&style_screen_line_6_main_main_default, false);
	lv_obj_add_style(ui->screen_line_6, &style_screen_line_6_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_6[] ={{0, 0},{315, 0},};
	lv_line_set_points(ui->screen_line_6,screen_line_6,2);

	//Write codes screen_line_7
	ui->screen_line_7 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_7, 2, 216);
	lv_obj_set_size(ui->screen_line_7, 315, 3);
	lv_obj_set_scrollbar_mode(ui->screen_line_7, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_7_main_main_default
	static lv_style_t style_screen_line_7_main_main_default;
	if (style_screen_line_7_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_7_main_main_default);
	else
		lv_style_init(&style_screen_line_7_main_main_default);
	lv_style_set_line_color(&style_screen_line_7_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
	lv_style_set_line_width(&style_screen_line_7_main_main_default, 1);
	lv_style_set_line_rounded(&style_screen_line_7_main_main_default, false);
	lv_obj_add_style(ui->screen_line_7, &style_screen_line_7_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_7[] ={{0, 0},{315, 0},};
	lv_line_set_points(ui->screen_line_7,screen_line_7,2);

	//Write codes screen_line_8
	ui->screen_line_8 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_8, 2, 340);
	lv_obj_set_size(ui->screen_line_8, 315, 3);
	lv_obj_set_scrollbar_mode(ui->screen_line_8, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_8_main_main_default
	static lv_style_t style_screen_line_8_main_main_default;
	if (style_screen_line_8_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_8_main_main_default);
	else
		lv_style_init(&style_screen_line_8_main_main_default);
	lv_style_set_line_color(&style_screen_line_8_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
	lv_style_set_line_width(&style_screen_line_8_main_main_default, 1);
	lv_style_set_line_rounded(&style_screen_line_8_main_main_default, false);
	lv_obj_add_style(ui->screen_line_8, &style_screen_line_8_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_8[] ={{0, 0},{315, 0},};
	lv_line_set_points(ui->screen_line_8,screen_line_8,2);

	//Write codes screen_line_9
	ui->screen_line_9 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_9, 200, 340);
	lv_obj_set_size(ui->screen_line_9, 9, 120);
	lv_obj_set_scrollbar_mode(ui->screen_line_9, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_9_main_main_default
	static lv_style_t style_screen_line_9_main_main_default;
	if (style_screen_line_9_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_9_main_main_default);
	else
		lv_style_init(&style_screen_line_9_main_main_default);
	lv_style_set_line_color(&style_screen_line_9_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
	lv_style_set_line_width(&style_screen_line_9_main_main_default, 1);
	lv_style_set_line_rounded(&style_screen_line_9_main_main_default, false);
	lv_obj_add_style(ui->screen_line_9, &style_screen_line_9_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_9[] ={{1, 0},{1, 149},};
	lv_line_set_points(ui->screen_line_9,screen_line_9,2);

	//Write codes screen_line_10
	ui->screen_line_10 = lv_line_create(ui->screen);
	lv_obj_set_pos(ui->screen_line_10, 3, 461);
	lv_obj_set_size(ui->screen_line_10, 315, 3);
	lv_obj_set_scrollbar_mode(ui->screen_line_10, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_screen_line_10_main_main_default
	static lv_style_t style_screen_line_10_main_main_default;
	if (style_screen_line_10_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_line_10_main_main_default);
	else
		lv_style_init(&style_screen_line_10_main_main_default);
	lv_style_set_line_color(&style_screen_line_10_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
	lv_style_set_line_width(&style_screen_line_10_main_main_default, 1);
	lv_style_set_line_rounded(&style_screen_line_10_main_main_default, false);
	lv_obj_add_style(ui->screen_line_10, &style_screen_line_10_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	static lv_point_t screen_line_10[] ={{0, 0},{315, 0},};
	lv_line_set_points(ui->screen_line_10,screen_line_10,2);
}



// /*
//  * Copyright 2024 NXP
//  * SPDX-License-Identifier: MIT
//  * The auto-generated can only be used on NXP devices
//  */

// #include "lvgl.h"
// #include <stdio.h>
// #include "gui_guider.h"
// #include "events_init.h"
// #include "custom.h"


// void setup_scr_screen(lv_ui *ui){

// 	//Write codes screen
// 	ui->screen = lv_obj_create(NULL);
// 	lv_obj_set_scrollbar_mode(ui->screen, LV_SCROLLBAR_MODE_OFF);

// 	//Write style state: LV_STATE_DEFAULT for style_screen_main_main_default
// 	static lv_style_t style_screen_main_main_default;
// 	if (style_screen_main_main_default.prop_cnt > 1)
// 		lv_style_reset(&style_screen_main_main_default);
// 	else
// 		lv_style_init(&style_screen_main_main_default);
// 	lv_style_set_bg_color(&style_screen_main_main_default, lv_color_make(0x05, 0x05, 0x05));
// 	lv_style_set_bg_opa(&style_screen_main_main_default, 255);
// 	lv_obj_add_style(ui->screen, &style_screen_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_line_1
// 	// ui->screen_line_1 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_1, 0, 2);
// 	// lv_obj_set_size(ui->screen_line_1, 320, 2);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_1, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_1_main_main_default
// 	// static lv_style_t style_screen_line_1_main_main_default;
// 	// if (style_screen_line_1_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_1_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_1_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_1_main_main_default, lv_color_make(0xd8, 0xf5, 0x00));
// 	// lv_style_set_line_width(&style_screen_line_1_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_1_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_1, &style_screen_line_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);


// 	// static lv_point_t screen_line_1[] ={{1, 1},{317, 1},};
// 	// lv_line_set_points(ui->screen_line_1,screen_line_1,2);

// 	// //Write codes screen_line_2
// 	// ui->screen_line_2 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_2, 1, 478);
// 	// lv_obj_set_size(ui->screen_line_2, 317, 1);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_2, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_2_main_main_default
// 	// static lv_style_t style_screen_line_2_main_main_default;
// 	// if (style_screen_line_2_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_2_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_2_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_2_main_main_default, lv_color_make(0xd8, 0xf5, 0x00));
// 	// lv_style_set_line_width(&style_screen_line_2_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_2_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_2, &style_screen_line_2_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_2[] ={{1, 1},{317, 1},};
// 	// lv_line_set_points(ui->screen_line_2,screen_line_2,2);

// 	// //Write codes screen_line_3
// 	// ui->screen_line_3 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_3, -2, 2);
// 	// lv_obj_set_size(ui->screen_line_3, 10, 480);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_3, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_3_main_main_default
// 	// static lv_style_t style_screen_line_3_main_main_default;
// 	// if (style_screen_line_3_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_3_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_3_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_3_main_main_default, lv_color_make(0xd0, 0xfa, 0x00));
// 	// lv_style_set_line_width(&style_screen_line_3_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_3_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_3, &style_screen_line_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_3[] ={{3, 2},{3, 477},};
// 	// lv_line_set_points(ui->screen_line_3,screen_line_3,2);

// 	// //Write codes screen_line_4
// 	// ui->screen_line_4 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_4, 317, 2);
// 	// lv_obj_set_size(ui->screen_line_4, 10, 480);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_4, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_4_main_main_default
// 	// static lv_style_t style_screen_line_4_main_main_default;
// 	// if (style_screen_line_4_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_4_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_4_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_4_main_main_default, lv_color_make(0xd0, 0xfa, 0x00));
// 	// lv_style_set_line_width(&style_screen_line_4_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_4_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_4, &style_screen_line_4_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_4[] ={{0, 1},{0, 476},};
// 	// lv_line_set_points(ui->screen_line_4,screen_line_4,2);

// 	// //Write codes screen_line_5
// 	// ui->screen_line_5 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_5, 2, 32);
// 	// lv_obj_set_size(ui->screen_line_5, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_5, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_5_main_main_default
// 	// static lv_style_t style_screen_line_5_main_main_default;
// 	// if (style_screen_line_5_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_5_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_5_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_5_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_5_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_5_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_5, &style_screen_line_5_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_5[] ={{0, 0},{315, 0},};
// 	// lv_line_set_points(ui->screen_line_5,screen_line_5,2);

// 	// //Write codes screen_line_8
// 	// ui->screen_line_8 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_8, 2, 52);
// 	// lv_obj_set_size(ui->screen_line_8, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_8, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_8_main_main_default
// 	// static lv_style_t style_screen_line_8_main_main_default;
// 	// if (style_screen_line_8_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_8_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_8_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_8_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_8_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_8_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_8, &style_screen_line_8_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_8[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_8,screen_line_8,2);

// 	// //Write codes screen_line_9
// 	// ui->screen_line_9 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_9, 2, 72);
// 	// lv_obj_set_size(ui->screen_line_9, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_9, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_9_main_main_default
// 	// static lv_style_t style_screen_line_9_main_main_default;
// 	// if (style_screen_line_9_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_9_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_9_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_9_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_9_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_9_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_9, &style_screen_line_9_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_9[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_9,screen_line_9,2);

// 	// //Write codes screen_line_6
// 	// ui->screen_line_6 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_6, 2, 147);
// 	// lv_obj_set_size(ui->screen_line_6, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_6, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_6_main_main_default
// 	// static lv_style_t style_screen_line_6_main_main_default;
// 	// if (style_screen_line_6_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_6_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_6_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_6_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_6_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_6_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_6, &style_screen_line_6_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_6[] ={{0, 0},{315, 0},};
// 	// lv_line_set_points(ui->screen_line_6,screen_line_6,2);



// 	// //Write codes screen_img_3
// 	// ui->screen_img_3 = lv_img_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_img_3, 103.5, 7);
// 	// lv_obj_set_size(ui->screen_img_3, 113, 22);
// 	// lv_obj_set_scrollbar_mode(ui->screen_img_3, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_img_3_main_main_default
// 	// static lv_style_t style_screen_img_3_main_main_default;
// 	// if (style_screen_img_3_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_img_3_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_img_3_main_main_default);
// 	// lv_style_set_img_recolor(&style_screen_img_3_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_img_recolor_opa(&style_screen_img_3_main_main_default, 0);
// 	// lv_style_set_img_opa(&style_screen_img_3_main_main_default, 255);
// 	// lv_obj_add_style(ui->screen_img_3, &style_screen_img_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// lv_obj_add_flag(ui->screen_img_3, LV_OBJ_FLAG_CLICKABLE);
// 	// lv_img_set_src(ui->screen_img_3,&_disandaishaoluqi_113x22);
// 	// lv_img_set_pivot(ui->screen_img_3, 0,0);
// 	// lv_img_set_angle(ui->screen_img_3, 0);



// 	//Write codes screen_img_1
// 	ui->screen_img_1 = lv_img_create(ui->screen);
// 	lv_obj_set_pos(ui->screen_img_1, 15, 7);
// 	lv_obj_set_size(ui->screen_img_1, 63, 21);
// 	lv_obj_set_scrollbar_mode(ui->screen_img_1, LV_SCROLLBAR_MODE_OFF);

// 	//Write style state: LV_STATE_DEFAULT for style_screen_img_1_main_main_default
// 	static lv_style_t style_screen_img_1_main_main_default;
// 	if (style_screen_img_1_main_main_default.prop_cnt > 1)
// 		lv_style_reset(&style_screen_img_1_main_main_default);
// 	else
// 		lv_style_init(&style_screen_img_1_main_main_default);

// 	lv_style_set_img_recolor(&style_screen_img_1_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	lv_style_set_img_recolor_opa(&style_screen_img_1_main_main_default, 0);
// 	lv_style_set_img_opa(&style_screen_img_1_main_main_default, 255);
// 	lv_obj_add_style(ui->screen_img_1, &style_screen_img_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	lv_obj_add_flag(ui->screen_img_1, LV_OBJ_FLAG_CLICKABLE);
// 	lv_img_set_src(ui->screen_img_1,&_Dingtalk_20240711143437_63x21);
// 	lv_img_set_pivot(ui->screen_img_1, 0,0);
// 	lv_img_set_angle(ui->screen_img_1, 0);





// LV_LABEL_LONG_WRAP

// 	// //Write codes screen_label_1
// 	// ui->screen_label_1 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_1, 14, 36);
// 	// lv_obj_set_size(ui->screen_label_1, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_1, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_1, "固件信息");
// 	// lv_label_set_long_mode(ui->screen_label_1, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_1_main_main_default
// 	// static lv_style_t style_screen_label_1_main_main_default;
// 	// if (style_screen_label_1_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_1_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_1_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_1_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_1_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_1_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_1_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_1_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_1_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_1_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_1_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_1_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_1_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_1_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_1_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_1, &style_screen_label_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_6
// 	// ui->screen_label_6 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_6, 101, 36);
// 	// lv_obj_set_size(ui->screen_label_6, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_6, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_6, "芯片型号");
// 	// lv_label_set_long_mode(ui->screen_label_6, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_6_main_main_default
// 	// static lv_style_t style_screen_label_6_main_main_default;
// 	// if (style_screen_label_6_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_6_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_6_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_6_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_6_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_6_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_6_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_6_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_6_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_6_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_6_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_6_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_6_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_6_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_6_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_6_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_6_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_6, &style_screen_label_6_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_3
// 	// ui->screen_label_3 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_3, 8, 60);
// 	// lv_obj_set_size(ui->screen_label_3, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_3, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_3, "校验和");
// 	// lv_label_set_long_mode(ui->screen_label_3, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_3_main_main_default
// 	// static lv_style_t style_screen_label_3_main_main_default;
// 	// if (style_screen_label_3_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_3_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_3_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_3_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_3_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_3_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_3_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_3_main_main_default, &lv_font_GenJyuuGothic_Regular_2_12);
// 	// lv_style_set_text_letter_space(&style_screen_label_3_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_3_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_3_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_3_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_3_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_3_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_3_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_3, &style_screen_label_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_5
// 	// ui->screen_label_5 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_5, 8, 80);
// 	// lv_obj_set_size(ui->screen_label_5, 70, 11);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_5, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_5, "大小");
// 	// lv_label_set_long_mode(ui->screen_label_5, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_5_main_main_default
// 	// static lv_style_t style_screen_label_5_main_main_default;
// 	// if (style_screen_label_5_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_5_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_5_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_5_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_5_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_5_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_5_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_5_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_5_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_5_main_main_default, &lv_font_GenJyuuGothic_Regular_2_12);
// 	// lv_style_set_text_letter_space(&style_screen_label_5_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_5_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_5_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_5_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_5_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_5_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_5_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_5, &style_screen_label_5_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_2
// 	// ui->screen_label_2 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_2, 8, 154);
// 	// lv_obj_set_size(ui->screen_label_2, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_2, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_2, "数据信息");
// 	// lv_label_set_long_mode(ui->screen_label_2, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_2_main_main_default
// 	// static lv_style_t style_screen_label_2_main_main_default;
// 	// if (style_screen_label_2_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_2_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_2_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_2_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_2_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_2_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_2_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_2_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_2_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_2_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_2_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_2_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_2_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_2_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_2_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_2, &style_screen_label_2_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_4
// 	// ui->screen_label_4 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_4, 8, 100);
// 	// lv_obj_set_size(ui->screen_label_4, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_4, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_4, "文件名");
// 	// lv_label_set_long_mode(ui->screen_label_4, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_4_main_main_default
// 	// static lv_style_t style_screen_label_4_main_main_default;
// 	// if (style_screen_label_4_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_4_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_4_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_4_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_4_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_4_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_4_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_4_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_4_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_4_main_main_default, &lv_font_GenJyuuGothic_Regular_2_12);
// 	// lv_style_set_text_letter_space(&style_screen_label_4_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_4_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_4_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_4_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_4_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_4_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_4_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_4, &style_screen_label_4_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_line_7
// 	// ui->screen_line_7 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_7, 93, 32);
// 	// lv_obj_set_size(ui->screen_line_7, 5, 61);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_7, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_7_main_main_default
// 	// static lv_style_t style_screen_line_7_main_main_default;
// 	// if (style_screen_line_7_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_7_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_7_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_7_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_7_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_7_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_7, &style_screen_line_7_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_7[] ={{0, 1},{0, 64},};
// 	// lv_line_set_points(ui->screen_line_7,screen_line_7,2);

// 	// //Write codes screen_line_10
// 	// ui->screen_line_10 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_10, 2, 92);
// 	// lv_obj_set_size(ui->screen_line_10, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_10, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_10_main_main_default
// 	// static lv_style_t style_screen_line_10_main_main_default;
// 	// if (style_screen_line_10_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_10_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_10_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_10_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_10_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_10_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_10, &style_screen_line_10_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_10[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_10,screen_line_10,2);

// 	// //Write codes screen_line_11
// 	// ui->screen_line_11 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_11, 2, 172);
// 	// lv_obj_set_size(ui->screen_line_11, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_11, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_11_main_main_default
// 	// static lv_style_t style_screen_line_11_main_main_default;
// 	// if (style_screen_line_11_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_11_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_11_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_11_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_11_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_11_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_11, &style_screen_line_11_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_11[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_11,screen_line_11,2);

// 	// //Write codes screen_line_12
// 	// ui->screen_line_12 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_12, 2, 197);
// 	// lv_obj_set_size(ui->screen_line_12, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_12, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_12_main_main_default
// 	// static lv_style_t style_screen_line_12_main_main_default;
// 	// if (style_screen_line_12_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_12_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_12_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_12_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_12_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_12_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_12, &style_screen_line_12_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_12[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_12,screen_line_12,2);

// 	// //Write codes screen_line_15
// 	// ui->screen_line_15 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_15, 2, 247);
// 	// lv_obj_set_size(ui->screen_line_15, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_15, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_15_main_main_default
// 	// static lv_style_t style_screen_line_15_main_main_default;
// 	// if (style_screen_line_15_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_15_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_15_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_15_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_15_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_15_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_15, &style_screen_line_15_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_15[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_15,screen_line_15,2);

// 	// //Write codes screen_spangroup_1
// 	// ui->screen_spangroup_1 = lv_spangroup_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_spangroup_1, 9, 117);
// 	// lv_obj_set_size(ui->screen_spangroup_1, 296, 22);
// 	// lv_obj_set_scrollbar_mode(ui->screen_spangroup_1, LV_SCROLLBAR_MODE_OFF);
// 	// lv_spangroup_set_align(ui->screen_spangroup_1, LV_TEXT_ALIGN_LEFT);
// 	// lv_spangroup_set_overflow(ui->screen_spangroup_1, LV_SPAN_OVERFLOW_CLIP);
// 	// lv_spangroup_set_mode(ui->screen_spangroup_1, LV_SPAN_MODE_BREAK);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_spangroup_1_main_main_default
// 	// static lv_style_t style_screen_spangroup_1_main_main_default;
// 	// if (style_screen_spangroup_1_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_spangroup_1_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_spangroup_1_main_main_default);
// 	// lv_style_set_radius(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_spangroup_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_spangroup_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_spangroup_1_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_style_set_border_color(&style_screen_spangroup_1_main_main_default, lv_color_make(0x00, 0x00, 0x00));
// 	// lv_style_set_border_width(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_style_set_border_opa(&style_screen_spangroup_1_main_main_default, 255);
// 	// lv_style_set_pad_left(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_spangroup_1_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_spangroup_1, &style_screen_spangroup_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //create spans
// 	// lv_span_t *screen_spangroup_1_span;

// 	// //create a new span
// 	// screen_spangroup_1_span = lv_spangroup_new_span(ui->screen_spangroup_1);
// 	// lv_span_set_text(screen_spangroup_1_span, "hello");
// 	// lv_style_set_text_color(&screen_spangroup_1_span->style, lv_color_make(0x00, 0x00, 0x00));
// 	// lv_style_set_text_decor(&screen_spangroup_1_span->style, LV_TEXT_DECOR_NONE);
// 	// lv_style_set_text_font(&screen_spangroup_1_span->style, &lv_font_simsun_12);
// 	// lv_spangroup_refr_mode(ui->screen_spangroup_1);

// 	// //Write codes screen_label_7
// 	// ui->screen_label_7 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_7, 8, 179);
// 	// lv_obj_set_size(ui->screen_label_7, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_7, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_7, "数据数量");
// 	// lv_label_set_long_mode(ui->screen_label_7, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_7_main_main_default
// 	// static lv_style_t style_screen_label_7_main_main_default;
// 	// if (style_screen_label_7_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_7_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_7_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_7_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_7_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_7_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_7_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_7_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_7_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_7_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_7_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_7_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_7_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_7_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_7_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_7_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_7_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_7, &style_screen_label_7_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_8
// 	// ui->screen_label_8 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_8, 2, 205);
// 	// lv_obj_set_size(ui->screen_label_8, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_8, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_8, "已使用");
// 	// lv_label_set_long_mode(ui->screen_label_8, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_8_main_main_default
// 	// static lv_style_t style_screen_label_8_main_main_default;
// 	// if (style_screen_label_8_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_8_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_8_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_8_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_8_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_8_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_8_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_8_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_8_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_8_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_8_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_8_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_8_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_8_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_8_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_8_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_8_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_8, &style_screen_label_8_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_line_13
// 	// ui->screen_line_13 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_13, 2, 222);
// 	// lv_obj_set_size(ui->screen_line_13, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_13, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_13_main_main_default
// 	// static lv_style_t style_screen_line_13_main_main_default;
// 	// if (style_screen_line_13_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_13_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_13_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_13_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_13_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_13_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_13, &style_screen_line_13_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_13[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_13,screen_line_13,2);

// 	// //Write codes screen_label_9
// 	// ui->screen_label_9 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_9, 141, 205);
// 	// lv_obj_set_size(ui->screen_label_9, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_9, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_9, "未使用");
// 	// lv_label_set_long_mode(ui->screen_label_9, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_9_main_main_default
// 	// static lv_style_t style_screen_label_9_main_main_default;
// 	// if (style_screen_label_9_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_9_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_9_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_9_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_9_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_9_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_9_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_9_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_9_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_9_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_9_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_9_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_9_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_9_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_9_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_9_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_9_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_9, &style_screen_label_9_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_line_14
// 	// ui->screen_line_14 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_14, 147, 200);
// 	// lv_obj_set_size(ui->screen_line_14, 5, 25);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_14, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_14_main_main_default
// 	// static lv_style_t style_screen_line_14_main_main_default;
// 	// if (style_screen_line_14_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_14_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_14_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_14_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_14_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_14_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_14, &style_screen_line_14_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_14[] ={{0, 1},{0, 64},};
// 	// lv_line_set_points(ui->screen_line_14,screen_line_14,2);

// 	// //Write codes screen_label_10
// 	// ui->screen_label_10 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_10, 6, 232);
// 	// lv_obj_set_size(ui->screen_label_10, 70, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_10, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_10, "当前数据");
// 	// lv_label_set_long_mode(ui->screen_label_10, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_10_main_main_default
// 	// static lv_style_t style_screen_label_10_main_main_default;
// 	// if (style_screen_label_10_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_10_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_10_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_10_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_10_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_10_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_10_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_10_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_10_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_10_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_10_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_10_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_10_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_10_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_10_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_10_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_10_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_10, &style_screen_label_10_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_label_11
// 	// ui->screen_label_11 = lv_label_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_label_11, 6, 256);
// 	// lv_obj_set_size(ui->screen_label_11, 81, 13);
// 	// lv_obj_set_scrollbar_mode(ui->screen_label_11, LV_SCROLLBAR_MODE_OFF);
// 	// lv_label_set_text(ui->screen_label_11, "下一条数据");
// 	// lv_label_set_long_mode(ui->screen_label_11, LV_LABEL_LONG_WRAP);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_label_11_main_main_default
// 	// static lv_style_t style_screen_label_11_main_main_default;
// 	// if (style_screen_label_11_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_label_11_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_label_11_main_main_default);
// 	// lv_style_set_radius(&style_screen_label_11_main_main_default, 0);
// 	// lv_style_set_bg_color(&style_screen_label_11_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_color(&style_screen_label_11_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
// 	// lv_style_set_bg_grad_dir(&style_screen_label_11_main_main_default, LV_GRAD_DIR_NONE);
// 	// lv_style_set_bg_opa(&style_screen_label_11_main_main_default, 0);
// 	// lv_style_set_text_color(&style_screen_label_11_main_main_default, lv_color_make(0xff, 0xff, 0xff));
// 	// lv_style_set_text_font(&style_screen_label_11_main_main_default, &lv_font_GenJyuuGothic_Regular_2_14);
// 	// lv_style_set_text_letter_space(&style_screen_label_11_main_main_default, 2);
// 	// lv_style_set_text_line_space(&style_screen_label_11_main_main_default, 0);
// 	// lv_style_set_text_align(&style_screen_label_11_main_main_default, LV_TEXT_ALIGN_CENTER);
// 	// lv_style_set_pad_left(&style_screen_label_11_main_main_default, 0);
// 	// lv_style_set_pad_right(&style_screen_label_11_main_main_default, 0);
// 	// lv_style_set_pad_top(&style_screen_label_11_main_main_default, 0);
// 	// lv_style_set_pad_bottom(&style_screen_label_11_main_main_default, 0);
// 	// lv_obj_add_style(ui->screen_label_11, &style_screen_label_11_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

// 	// //Write codes screen_line_16
// 	// ui->screen_line_16 = lv_line_create(ui->screen);
// 	// lv_obj_set_pos(ui->screen_line_16, 3, 274);
// 	// lv_obj_set_size(ui->screen_line_16, 315, 3);
// 	// lv_obj_set_scrollbar_mode(ui->screen_line_16, LV_SCROLLBAR_MODE_OFF);

// 	// //Write style state: LV_STATE_DEFAULT for style_screen_line_16_main_main_default
// 	// static lv_style_t style_screen_line_16_main_main_default;
// 	// if (style_screen_line_16_main_main_default.prop_cnt > 1)
// 	// 	lv_style_reset(&style_screen_line_16_main_main_default);
// 	// else
// 	// 	lv_style_init(&style_screen_line_16_main_main_default);
// 	// lv_style_set_line_color(&style_screen_line_16_main_main_default, lv_color_make(0xd4, 0xfe, 0x01));
// 	// lv_style_set_line_width(&style_screen_line_16_main_main_default, 2);
// 	// lv_style_set_line_rounded(&style_screen_line_16_main_main_default, true);
// 	// lv_obj_add_style(ui->screen_line_16, &style_screen_line_16_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
// 	// static lv_point_t screen_line_16[] ={{0, 3},{315, 3},};
// 	// lv_line_set_points(ui->screen_line_16,screen_line_16,2);
// }