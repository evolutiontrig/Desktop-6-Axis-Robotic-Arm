/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: MIT
 * The auto-generated can only be used on NXP devices
 */

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "custom.h"


void setup_scr_main(lv_ui *ui){

	//Write codes main
	ui->main = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui->main, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_main_main_default
	static lv_style_t style_main_main_main_default;
	if (style_main_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_main_main_default);
	else
		lv_style_init(&style_main_main_main_default);
	lv_style_set_bg_color(&style_main_main_main_default, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_bg_opa(&style_main_main_main_default, 255);
	lv_obj_add_style(ui->main, &style_main_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_1
	ui->main_label_1 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_1, 10, 10);
	lv_obj_set_size(ui->main_label_1, 90, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_1, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_1, "关节1 0.00");
	lv_label_set_long_mode(ui->main_label_1, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_1_main_main_default
	static lv_style_t style_main_label_1_main_main_default;
	if (style_main_label_1_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_1_main_main_default);
	else
		lv_style_init(&style_main_label_1_main_main_default);
	lv_style_set_radius(&style_main_label_1_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_1_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_label_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_1_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_label_1_main_main_default, 192);
	lv_style_set_shadow_width(&style_main_label_1_main_main_default, 3);
	lv_style_set_shadow_color(&style_main_label_1_main_main_default, lv_color_make(0x23, 0xd6, 0xf6));
	lv_style_set_shadow_opa(&style_main_label_1_main_main_default, 255);
	lv_style_set_shadow_spread(&style_main_label_1_main_main_default, 3);
	lv_style_set_shadow_ofs_x(&style_main_label_1_main_main_default, 0);
	lv_style_set_shadow_ofs_y(&style_main_label_1_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_1_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_label_1_main_main_default, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_main_label_1_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_1_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_1_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_1_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_1_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_1_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_1_main_main_default, 0);
	lv_obj_add_style(ui->main_label_1, &style_main_label_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_2
	ui->main_label_2 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_2, 10, 58);
	lv_obj_set_size(ui->main_label_2, 90, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_2, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_2, "关节2 0.00");
	lv_label_set_long_mode(ui->main_label_2, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_2_main_main_default
	static lv_style_t style_main_label_2_main_main_default;
	if (style_main_label_2_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_2_main_main_default);
	else
		lv_style_init(&style_main_label_2_main_main_default);
	lv_style_set_radius(&style_main_label_2_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_2_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_label_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_2_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_label_2_main_main_default, 192);
	lv_style_set_shadow_width(&style_main_label_2_main_main_default, 3);
	lv_style_set_shadow_color(&style_main_label_2_main_main_default, lv_color_make(0x23, 0xd6, 0xf6));
	lv_style_set_shadow_opa(&style_main_label_2_main_main_default, 255);
	lv_style_set_shadow_spread(&style_main_label_2_main_main_default, 3);
	lv_style_set_shadow_ofs_x(&style_main_label_2_main_main_default, 0);
	lv_style_set_shadow_ofs_y(&style_main_label_2_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_2_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_label_2_main_main_default, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_main_label_2_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_2_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_2_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_2_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_2_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_2_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_2_main_main_default, 0);
	lv_obj_add_style(ui->main_label_2, &style_main_label_2_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_3
	ui->main_label_3 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_3, 115, 10);
	lv_obj_set_size(ui->main_label_3, 90, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_3, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_3, "关节3 0.00");
	lv_label_set_long_mode(ui->main_label_3, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_3_main_main_default
	static lv_style_t style_main_label_3_main_main_default;
	if (style_main_label_3_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_3_main_main_default);
	else
		lv_style_init(&style_main_label_3_main_main_default);
	lv_style_set_radius(&style_main_label_3_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_3_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_label_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_3_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_label_3_main_main_default, 192);
	lv_style_set_shadow_width(&style_main_label_3_main_main_default, 3);
	lv_style_set_shadow_color(&style_main_label_3_main_main_default, lv_color_make(0x23, 0xf6, 0x2a));
	lv_style_set_shadow_opa(&style_main_label_3_main_main_default, 255);
	lv_style_set_shadow_spread(&style_main_label_3_main_main_default, 3);
	lv_style_set_shadow_ofs_x(&style_main_label_3_main_main_default, 0);
	lv_style_set_shadow_ofs_y(&style_main_label_3_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_3_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_label_3_main_main_default, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_main_label_3_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_3_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_3_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_3_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_3_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_3_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_3_main_main_default, 0);
	lv_obj_add_style(ui->main_label_3, &style_main_label_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_4
	ui->main_label_4 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_4, 115, 58);
	lv_obj_set_size(ui->main_label_4, 90, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_4, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_4, "关节4 0.00");
	lv_label_set_long_mode(ui->main_label_4, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_4_main_main_default
	static lv_style_t style_main_label_4_main_main_default;
	if (style_main_label_4_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_4_main_main_default);
	else
		lv_style_init(&style_main_label_4_main_main_default);
	lv_style_set_radius(&style_main_label_4_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_4_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_label_4_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_4_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_label_4_main_main_default, 192);
	lv_style_set_shadow_width(&style_main_label_4_main_main_default, 3);
	lv_style_set_shadow_color(&style_main_label_4_main_main_default, lv_color_make(0x23, 0xf6, 0x2a));
	lv_style_set_shadow_opa(&style_main_label_4_main_main_default, 255);
	lv_style_set_shadow_spread(&style_main_label_4_main_main_default, 3);
	lv_style_set_shadow_ofs_x(&style_main_label_4_main_main_default, 0);
	lv_style_set_shadow_ofs_y(&style_main_label_4_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_4_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_label_4_main_main_default, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_main_label_4_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_4_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_4_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_4_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_4_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_4_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_4_main_main_default, 0);
	lv_obj_add_style(ui->main_label_4, &style_main_label_4_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_5
	ui->main_label_5 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_5, 220, 10);
	lv_obj_set_size(ui->main_label_5, 90, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_5, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_5, "关节5 0.00");
	lv_label_set_long_mode(ui->main_label_5, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_5_main_main_default
	static lv_style_t style_main_label_5_main_main_default;
	if (style_main_label_5_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_5_main_main_default);
	else
		lv_style_init(&style_main_label_5_main_main_default);
	lv_style_set_radius(&style_main_label_5_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_5_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_label_5_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_5_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_label_5_main_main_default, 192);
	lv_style_set_shadow_width(&style_main_label_5_main_main_default, 3);
	lv_style_set_shadow_color(&style_main_label_5_main_main_default, lv_color_make(0xdd, 0xf6, 0x23));
	lv_style_set_shadow_opa(&style_main_label_5_main_main_default, 255);
	lv_style_set_shadow_spread(&style_main_label_5_main_main_default, 3);
	lv_style_set_shadow_ofs_x(&style_main_label_5_main_main_default, 0);
	lv_style_set_shadow_ofs_y(&style_main_label_5_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_5_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_label_5_main_main_default, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_main_label_5_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_5_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_5_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_5_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_5_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_5_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_5_main_main_default, 0);
	lv_obj_add_style(ui->main_label_5, &style_main_label_5_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_6
	ui->main_label_6 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_6, 220, 58);
	lv_obj_set_size(ui->main_label_6, 90, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_6, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_6, "关节6 0.00");
	lv_label_set_long_mode(ui->main_label_6, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_6_main_main_default
	static lv_style_t style_main_label_6_main_main_default;
	if (style_main_label_6_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_6_main_main_default);
	else
		lv_style_init(&style_main_label_6_main_main_default);
	lv_style_set_radius(&style_main_label_6_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_6_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_label_6_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_6_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_label_6_main_main_default, 192);
	lv_style_set_shadow_width(&style_main_label_6_main_main_default, 3);
	lv_style_set_shadow_color(&style_main_label_6_main_main_default, lv_color_make(0xdd, 0xf6, 0x23));
	lv_style_set_shadow_opa(&style_main_label_6_main_main_default, 255);
	lv_style_set_shadow_spread(&style_main_label_6_main_main_default, 3);
	lv_style_set_shadow_ofs_x(&style_main_label_6_main_main_default, 0);
	lv_style_set_shadow_ofs_y(&style_main_label_6_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_6_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_label_6_main_main_default, &lv_font_simsun_12);
	lv_style_set_text_letter_space(&style_main_label_6_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_6_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_6_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_6_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_6_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_6_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_6_main_main_default, 0);
	lv_obj_add_style(ui->main_label_6, &style_main_label_6_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_7
	ui->main_label_7 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_7, 203, 197);
	lv_obj_set_size(ui->main_label_7, 111, 37);
	lv_obj_set_scrollbar_mode(ui->main_label_7, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_7, "机械臂运动控制系统V1.0 -wyy");
	lv_label_set_long_mode(ui->main_label_7, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_7_main_main_default
	static lv_style_t style_main_label_7_main_main_default;
	if (style_main_label_7_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_7_main_main_default);
	else
		lv_style_init(&style_main_label_7_main_main_default);
	lv_style_set_radius(&style_main_label_7_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_7_main_main_default, lv_color_make(0x11, 0x00, 0xff));
	lv_style_set_bg_grad_color(&style_main_label_7_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_7_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_7_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_7_main_main_default, lv_color_make(0x00, 0xe1, 0xff));
	lv_style_set_text_font(&style_main_label_7_main_main_default, &lv_font_simsun_13);
	lv_style_set_text_letter_space(&style_main_label_7_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_7_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_7_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_7_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_7_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_7_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_7_main_main_default, 0);
	lv_obj_add_style(ui->main_label_7, &style_main_label_7_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_8
	ui->main_label_8 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_8, 10, 99);
	lv_obj_set_size(ui->main_label_8, 50, 24);
	lv_obj_set_scrollbar_mode(ui->main_label_8, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_8, "温度1:");
	lv_label_set_long_mode(ui->main_label_8, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_8_main_main_default
	static lv_style_t style_main_label_8_main_main_default;
	if (style_main_label_8_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_8_main_main_default);
	else
		lv_style_init(&style_main_label_8_main_main_default);
	lv_style_set_radius(&style_main_label_8_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_8_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_main_label_8_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_8_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_8_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_8_main_main_default, lv_color_make(0x00, 0xe1, 0xff));
	lv_style_set_text_font(&style_main_label_8_main_main_default, &lv_font_simsun_13);
	lv_style_set_text_letter_space(&style_main_label_8_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_8_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_8_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_8_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_8_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_8_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_8_main_main_default, 0);
	lv_obj_add_style(ui->main_label_8, &style_main_label_8_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_9
	ui->main_label_9 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_9, 155, 99);
	lv_obj_set_size(ui->main_label_9, 50, 24);
	lv_obj_set_scrollbar_mode(ui->main_label_9, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_9, "温度2:");
	lv_label_set_long_mode(ui->main_label_9, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_9_main_main_default
	static lv_style_t style_main_label_9_main_main_default;
	if (style_main_label_9_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_9_main_main_default);
	else
		lv_style_init(&style_main_label_9_main_main_default);
	lv_style_set_radius(&style_main_label_9_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_9_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_main_label_9_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_9_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_9_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_9_main_main_default, lv_color_make(0x00, 0xe1, 0xff));
	lv_style_set_text_font(&style_main_label_9_main_main_default, &lv_font_simsun_13);
	lv_style_set_text_letter_space(&style_main_label_9_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_9_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_9_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_9_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_9_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_9_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_9_main_main_default, 0);
	lv_obj_add_style(ui->main_label_9, &style_main_label_9_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_10
	ui->main_label_10 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_10, 45, 97);
	lv_obj_set_size(ui->main_label_10, 100, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_10, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_10, "53.6");
	lv_label_set_long_mode(ui->main_label_10, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_10_main_main_default
	static lv_style_t style_main_label_10_main_main_default;
	if (style_main_label_10_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_10_main_main_default);
	else
		lv_style_init(&style_main_label_10_main_main_default);
	lv_style_set_radius(&style_main_label_10_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_10_main_main_default, lv_color_make(0xf6, 0x23, 0x23));
	lv_style_set_bg_grad_color(&style_main_label_10_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_10_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_10_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_10_main_main_default, lv_color_make(0xff, 0x00, 0x26));
	lv_style_set_text_font(&style_main_label_10_main_main_default, &lv_font_simsun_16);
	lv_style_set_text_letter_space(&style_main_label_10_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_10_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_10_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_10_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_10_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_10_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_10_main_main_default, 0);
	lv_obj_add_style(ui->main_label_10, &style_main_label_10_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_11
	ui->main_label_11 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_11, 189, 97);
	lv_obj_set_size(ui->main_label_11, 100, 32);
	lv_obj_set_scrollbar_mode(ui->main_label_11, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_11, "23.7");
	lv_label_set_long_mode(ui->main_label_11, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_11_main_main_default
	static lv_style_t style_main_label_11_main_main_default;
	if (style_main_label_11_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_11_main_main_default);
	else
		lv_style_init(&style_main_label_11_main_main_default);
	lv_style_set_radius(&style_main_label_11_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_11_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_main_label_11_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_11_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_11_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_11_main_main_default, lv_color_make(0x00, 0xff, 0x2a));
	lv_style_set_text_font(&style_main_label_11_main_main_default, &lv_font_simsun_16);
	lv_style_set_text_letter_space(&style_main_label_11_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_11_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_11_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_11_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_11_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_11_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_11_main_main_default, 0);
	lv_obj_add_style(ui->main_label_11, &style_main_label_11_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_btn_1
	ui->main_btn_1 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_1, 77, 135);
	lv_obj_set_size(ui->main_btn_1, 48, 24);
	lv_obj_set_scrollbar_mode(ui->main_btn_1, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_1_main_main_default
	static lv_style_t style_main_btn_1_main_main_default;
	if (style_main_btn_1_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_1_main_main_default);
	else
		lv_style_init(&style_main_btn_1_main_main_default);
	lv_style_set_radius(&style_main_btn_1_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_1_main_main_default, lv_color_make(0xcd, 0x26, 0xd9));
	lv_style_set_bg_grad_color(&style_main_btn_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_1_main_main_default, LV_GRAD_DIR_HOR);
	lv_style_set_bg_opa(&style_main_btn_1_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_1_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_1_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_1_main_main_default, lv_color_make(0x00, 0xff, 0x2a));
	lv_style_set_text_font(&style_main_btn_1_main_main_default, &lv_font_Acme_Regular_16);
	lv_style_set_text_align(&style_main_btn_1_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_1, &style_main_btn_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_1_label = lv_label_create(ui->main_btn_1);
	lv_label_set_text(ui->main_btn_1_label, "1");
	lv_obj_set_style_pad_all(ui->main_btn_1, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_1_label, LV_ALIGN_CENTER, 0, 0);

	//Write codes main_btn_2
	ui->main_btn_2 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_2, 221, 135);
	lv_obj_set_size(ui->main_btn_2, 36, 24);
	lv_obj_set_scrollbar_mode(ui->main_btn_2, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_2_main_main_default
	static lv_style_t style_main_btn_2_main_main_default;
	if (style_main_btn_2_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_2_main_main_default);
	else
		lv_style_init(&style_main_btn_2_main_main_default);
	lv_style_set_radius(&style_main_btn_2_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_2_main_main_default, lv_color_make(0xcd, 0x26, 0xd9));
	lv_style_set_bg_grad_color(&style_main_btn_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_2_main_main_default, LV_GRAD_DIR_HOR);
	lv_style_set_bg_opa(&style_main_btn_2_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_2_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_2_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_2_main_main_default, lv_color_make(0x00, 0xff, 0x2a));
	lv_style_set_text_font(&style_main_btn_2_main_main_default, &lv_font_Acme_Regular_16);
	lv_style_set_text_align(&style_main_btn_2_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_2, &style_main_btn_2_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_2_label = lv_label_create(ui->main_btn_2);
	lv_label_set_text(ui->main_btn_2_label, "0");
	lv_obj_set_style_pad_all(ui->main_btn_2, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_2_label, LV_ALIGN_CENTER, 0, 0);

	//Write codes main_label_12
	ui->main_label_12 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_12, 5, 132);
	lv_obj_set_size(ui->main_label_12, 72, 36);
	lv_obj_set_scrollbar_mode(ui->main_label_12, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_12, "选择关节:");
	lv_label_set_long_mode(ui->main_label_12, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_12_main_main_default
	static lv_style_t style_main_label_12_main_main_default;
	if (style_main_label_12_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_12_main_main_default);
	else
		lv_style_init(&style_main_label_12_main_main_default);
	lv_style_set_radius(&style_main_label_12_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_12_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_main_label_12_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_12_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_12_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_12_main_main_default, lv_color_make(0x00, 0xe1, 0xff));
	lv_style_set_text_font(&style_main_label_12_main_main_default, &lv_font_simsun_13);
	lv_style_set_text_letter_space(&style_main_label_12_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_12_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_12_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_12_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_12_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_12_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_12_main_main_default, 0);
	lv_obj_add_style(ui->main_label_12, &style_main_label_12_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_label_13
	ui->main_label_13 = lv_label_create(ui->main);
	lv_obj_set_pos(ui->main_label_13, 134, 132);
	lv_obj_set_size(ui->main_label_13, 85, 35);
	lv_obj_set_scrollbar_mode(ui->main_label_13, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->main_label_13, "选择角位置:");
	lv_label_set_long_mode(ui->main_label_13, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_main_label_13_main_main_default
	static lv_style_t style_main_label_13_main_main_default;
	if (style_main_label_13_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_label_13_main_main_default);
	else
		lv_style_init(&style_main_label_13_main_main_default);
	lv_style_set_radius(&style_main_label_13_main_main_default, 0);
	lv_style_set_bg_color(&style_main_label_13_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_main_label_13_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_label_13_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_main_label_13_main_main_default, 0);
	lv_style_set_text_color(&style_main_label_13_main_main_default, lv_color_make(0x00, 0xe1, 0xff));
	lv_style_set_text_font(&style_main_label_13_main_main_default, &lv_font_simsun_13);
	lv_style_set_text_letter_space(&style_main_label_13_main_main_default, 2);
	lv_style_set_text_line_space(&style_main_label_13_main_main_default, 0);
	lv_style_set_text_align(&style_main_label_13_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_main_label_13_main_main_default, 0);
	lv_style_set_pad_right(&style_main_label_13_main_main_default, 0);
	lv_style_set_pad_top(&style_main_label_13_main_main_default, 8);
	lv_style_set_pad_bottom(&style_main_label_13_main_main_default, 0);
	lv_obj_add_style(ui->main_label_13, &style_main_label_13_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_btn_3
	ui->main_btn_3 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_3, 266, 135);
	lv_obj_set_size(ui->main_btn_3, 48, 24);
	lv_obj_set_scrollbar_mode(ui->main_btn_3, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_3_main_main_default
	static lv_style_t style_main_btn_3_main_main_default;
	if (style_main_btn_3_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_3_main_main_default);
	else
		lv_style_init(&style_main_btn_3_main_main_default);
	lv_style_set_radius(&style_main_btn_3_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_3_main_main_default, lv_color_make(0xcd, 0x26, 0xd9));
	lv_style_set_bg_grad_color(&style_main_btn_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_3_main_main_default, LV_GRAD_DIR_HOR);
	lv_style_set_bg_opa(&style_main_btn_3_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_3_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_3_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_3_main_main_default, lv_color_make(0x00, 0xff, 0x2a));
	lv_style_set_text_font(&style_main_btn_3_main_main_default, &lv_font_Acme_Regular_16);
	lv_style_set_text_align(&style_main_btn_3_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_3, &style_main_btn_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_3_label = lv_label_create(ui->main_btn_3);
	lv_label_set_text(ui->main_btn_3_label, "-0");
	lv_obj_set_style_pad_all(ui->main_btn_3, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_3_label, LV_ALIGN_CENTER, 0, 0);

	//Write codes main_btn_4
	ui->main_btn_4 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_4, 20, 181);
	lv_obj_set_size(ui->main_btn_4, 80, 40);
	lv_obj_set_scrollbar_mode(ui->main_btn_4, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_4_main_main_default
	static lv_style_t style_main_btn_4_main_main_default;
	if (style_main_btn_4_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_4_main_main_default);
	else
		lv_style_init(&style_main_btn_4_main_main_default);
	lv_style_set_radius(&style_main_btn_4_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_4_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_btn_4_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_4_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_btn_4_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_4_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_4_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_4_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_4_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_btn_4_main_main_default, &lv_font_simsun_16);
	lv_style_set_text_align(&style_main_btn_4_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_4, &style_main_btn_4_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_4_label = lv_label_create(ui->main_btn_4);
	lv_label_set_text(ui->main_btn_4_label, "角度+5");
	lv_obj_set_style_pad_all(ui->main_btn_4, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_4_label, LV_ALIGN_CENTER, 0, 0);

	//Write codes main_btn_5
	ui->main_btn_5 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_5, 120, 181);
	lv_obj_set_size(ui->main_btn_5, 80, 40);
	lv_obj_set_scrollbar_mode(ui->main_btn_5, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_5_main_main_default
	static lv_style_t style_main_btn_5_main_main_default;
	if (style_main_btn_5_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_5_main_main_default);
	else
		lv_style_init(&style_main_btn_5_main_main_default);
	lv_style_set_radius(&style_main_btn_5_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_5_main_main_default, lv_color_make(0x0f, 0x0b, 0xea));
	lv_style_set_bg_grad_color(&style_main_btn_5_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_5_main_main_default, LV_GRAD_DIR_VER);
	lv_style_set_bg_opa(&style_main_btn_5_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_5_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_5_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_5_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_5_main_main_default, lv_color_make(0xf1, 0x8e, 0x1e));
	lv_style_set_text_font(&style_main_btn_5_main_main_default, &lv_font_simsun_16);
	lv_style_set_text_align(&style_main_btn_5_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_5, &style_main_btn_5_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_5_label = lv_label_create(ui->main_btn_5);
	lv_label_set_text(ui->main_btn_5_label, "角度-5");
	lv_obj_set_style_pad_all(ui->main_btn_5, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_5_label, LV_ALIGN_CENTER, 0, 0);

	//Write codes main_btn_6
	ui->main_btn_6 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_6, 221, 167);
	lv_obj_set_size(ui->main_btn_6, 40, 24);
	lv_obj_set_scrollbar_mode(ui->main_btn_6, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_6_main_main_default
	static lv_style_t style_main_btn_6_main_main_default;
	if (style_main_btn_6_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_6_main_main_default);
	else
		lv_style_init(&style_main_btn_6_main_main_default);
	lv_style_set_radius(&style_main_btn_6_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_6_main_main_default, lv_color_make(0xcd, 0x26, 0xd9));
	lv_style_set_bg_grad_color(&style_main_btn_6_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_6_main_main_default, LV_GRAD_DIR_HOR);
	lv_style_set_bg_opa(&style_main_btn_6_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_6_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_6_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_6_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_6_main_main_default, lv_color_make(0x00, 0xff, 0x2a));
	lv_style_set_text_font(&style_main_btn_6_main_main_default, &lv_font_Acme_Regular_14);
	lv_style_set_text_align(&style_main_btn_6_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_6, &style_main_btn_6_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_6_label = lv_label_create(ui->main_btn_6);
	lv_label_set_text(ui->main_btn_6_label, "Send1");
	lv_obj_set_style_pad_all(ui->main_btn_6, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_6_label, LV_ALIGN_CENTER, 0, 0);

	//Write codes main_btn_7
	ui->main_btn_7 = lv_btn_create(ui->main);
	lv_obj_set_pos(ui->main_btn_7, 270, 167);
	lv_obj_set_size(ui->main_btn_7, 40, 24);
	lv_obj_set_scrollbar_mode(ui->main_btn_7, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_main_btn_7_main_main_default
	static lv_style_t style_main_btn_7_main_main_default;
	if (style_main_btn_7_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_main_btn_7_main_main_default);
	else
		lv_style_init(&style_main_btn_7_main_main_default);
	lv_style_set_radius(&style_main_btn_7_main_main_default, 5);
	lv_style_set_bg_color(&style_main_btn_7_main_main_default, lv_color_make(0xcd, 0x26, 0xd9));
	lv_style_set_bg_grad_color(&style_main_btn_7_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_main_btn_7_main_main_default, LV_GRAD_DIR_HOR);
	lv_style_set_bg_opa(&style_main_btn_7_main_main_default, 255);
	lv_style_set_border_color(&style_main_btn_7_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_border_width(&style_main_btn_7_main_main_default, 0);
	lv_style_set_border_opa(&style_main_btn_7_main_main_default, 255);
	lv_style_set_text_color(&style_main_btn_7_main_main_default, lv_color_make(0x00, 0xff, 0x2a));
	lv_style_set_text_font(&style_main_btn_7_main_main_default, &lv_font_Acme_Regular_14);
	lv_style_set_text_align(&style_main_btn_7_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_obj_add_style(ui->main_btn_7, &style_main_btn_7_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	ui->main_btn_7_label = lv_label_create(ui->main_btn_7);
	lv_label_set_text(ui->main_btn_7_label, "Send2");
	lv_obj_set_style_pad_all(ui->main_btn_7, 0, LV_STATE_DEFAULT);
	lv_obj_align(ui->main_btn_7_label, LV_ALIGN_CENTER, 0, 0);

	//Init events for screen
	events_init_main(ui);
}