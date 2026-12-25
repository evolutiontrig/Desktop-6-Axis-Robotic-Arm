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


void setup_scr_load(lv_ui *ui){

	//Write codes load
	ui->load = lv_obj_create(NULL);
	lv_obj_set_scrollbar_mode(ui->load, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for style_load_main_main_default
	static lv_style_t style_load_main_main_default;
	if (style_load_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_load_main_main_default);
	else
		lv_style_init(&style_load_main_main_default);
	lv_style_set_bg_color(&style_load_main_main_default, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_bg_opa(&style_load_main_main_default, 255);
	lv_obj_add_style(ui->load, &style_load_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes load_spinner_1
	ui->load_spinner_1 = lv_spinner_create(ui->load, 1000, 80);
	lv_obj_set_pos(ui->load_spinner_1, 130, 144);
	lv_obj_set_size(ui->load_spinner_1, 60, 60);

	//Write style state: LV_STATE_DEFAULT for style_load_spinner_1_main_main_default
	static lv_style_t style_load_spinner_1_main_main_default;
	if (style_load_spinner_1_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_load_spinner_1_main_main_default);
	else
		lv_style_init(&style_load_spinner_1_main_main_default);
	lv_style_set_bg_color(&style_load_spinner_1_main_main_default, lv_color_make(0xee, 0xee, 0xf6));
	lv_style_set_bg_grad_color(&style_load_spinner_1_main_main_default, lv_color_make(0xee, 0xee, 0xf6));
	lv_style_set_bg_grad_dir(&style_load_spinner_1_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_load_spinner_1_main_main_default, 0);
	lv_style_set_pad_left(&style_load_spinner_1_main_main_default, 5);
	lv_style_set_pad_right(&style_load_spinner_1_main_main_default, 5);
	lv_style_set_pad_top(&style_load_spinner_1_main_main_default, 5);
	lv_style_set_pad_bottom(&style_load_spinner_1_main_main_default, 5);
	lv_style_set_arc_color(&style_load_spinner_1_main_main_default, lv_color_make(0x00, 0x00, 0x00));
	lv_style_set_arc_width(&style_load_spinner_1_main_main_default, 3);
	lv_obj_add_style(ui->load_spinner_1, &style_load_spinner_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for style_load_spinner_1_main_indicator_default
	static lv_style_t style_load_spinner_1_main_indicator_default;
	if (style_load_spinner_1_main_indicator_default.prop_cnt > 1)
		lv_style_reset(&style_load_spinner_1_main_indicator_default);
	else
		lv_style_init(&style_load_spinner_1_main_indicator_default);
	lv_style_set_arc_color(&style_load_spinner_1_main_indicator_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_arc_width(&style_load_spinner_1_main_indicator_default, 12);
	lv_obj_add_style(ui->load_spinner_1, &style_load_spinner_1_main_indicator_default, LV_PART_INDICATOR|LV_STATE_DEFAULT);

	//Write codes load_label_1
	ui->load_label_1 = lv_label_create(ui->load);
	lv_obj_set_pos(ui->load_label_1, 23, 30);
	lv_obj_set_size(ui->load_label_1, 267, 37);
	lv_obj_set_scrollbar_mode(ui->load_label_1, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->load_label_1, "机械臂运动控制系统V1.0");
	lv_label_set_long_mode(ui->load_label_1, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_load_label_1_main_main_default
	static lv_style_t style_load_label_1_main_main_default;
	if (style_load_label_1_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_load_label_1_main_main_default);
	else
		lv_style_init(&style_load_label_1_main_main_default);
	lv_style_set_radius(&style_load_label_1_main_main_default, 0);
	lv_style_set_bg_color(&style_load_label_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_load_label_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_load_label_1_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_load_label_1_main_main_default, 0);
	lv_style_set_text_color(&style_load_label_1_main_main_default, lv_color_make(0xe7, 0xe0, 0x08));
	lv_style_set_text_font(&style_load_label_1_main_main_default, &lv_font_simsun_21);
	lv_style_set_text_letter_space(&style_load_label_1_main_main_default, 2);
	lv_style_set_text_line_space(&style_load_label_1_main_main_default, 0);
	lv_style_set_text_align(&style_load_label_1_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_load_label_1_main_main_default, 0);
	lv_style_set_pad_right(&style_load_label_1_main_main_default, 0);
	lv_style_set_pad_top(&style_load_label_1_main_main_default, 8);
	lv_style_set_pad_bottom(&style_load_label_1_main_main_default, 0);
	lv_obj_add_style(ui->load_label_1, &style_load_label_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes load_label_2
	ui->load_label_2 = lv_label_create(ui->load);
	lv_obj_set_pos(ui->load_label_2, 86, 73);
	lv_obj_set_size(ui->load_label_2, 148, 33);
	lv_obj_set_scrollbar_mode(ui->load_label_2, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->load_label_2, "正在初始化……");
	lv_label_set_long_mode(ui->load_label_2, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_load_label_2_main_main_default
	static lv_style_t style_load_label_2_main_main_default;
	if (style_load_label_2_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_load_label_2_main_main_default);
	else
		lv_style_init(&style_load_label_2_main_main_default);
	lv_style_set_radius(&style_load_label_2_main_main_default, 0);
	lv_style_set_bg_color(&style_load_label_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_load_label_2_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_load_label_2_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_load_label_2_main_main_default, 0);
	lv_style_set_text_color(&style_load_label_2_main_main_default, lv_color_make(0x48, 0xe6, 0x0f));
	lv_style_set_text_font(&style_load_label_2_main_main_default, &lv_font_simsun_13);
	lv_style_set_text_letter_space(&style_load_label_2_main_main_default, 2);
	lv_style_set_text_line_space(&style_load_label_2_main_main_default, 0);
	lv_style_set_text_align(&style_load_label_2_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_load_label_2_main_main_default, 0);
	lv_style_set_pad_right(&style_load_label_2_main_main_default, 0);
	lv_style_set_pad_top(&style_load_label_2_main_main_default, 8);
	lv_style_set_pad_bottom(&style_load_label_2_main_main_default, 0);
	lv_obj_add_style(ui->load_label_2, &style_load_label_2_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes load_label_3
	ui->load_label_3 = lv_label_create(ui->load);
	lv_obj_set_pos(ui->load_label_3, 228, 210);
	lv_obj_set_size(ui->load_label_3, 92, 28);
	lv_obj_set_scrollbar_mode(ui->load_label_3, LV_SCROLLBAR_MODE_OFF);
	lv_label_set_text(ui->load_label_3, "By：王懿杨");
	lv_label_set_long_mode(ui->load_label_3, LV_LABEL_LONG_WRAP);

	//Write style state: LV_STATE_DEFAULT for style_load_label_3_main_main_default
	static lv_style_t style_load_label_3_main_main_default;
	if (style_load_label_3_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_load_label_3_main_main_default);
	else
		lv_style_init(&style_load_label_3_main_main_default);
	lv_style_set_radius(&style_load_label_3_main_main_default, 0);
	lv_style_set_bg_color(&style_load_label_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_load_label_3_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_load_label_3_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_load_label_3_main_main_default, 0);
	lv_style_set_text_color(&style_load_label_3_main_main_default, lv_color_make(0x5b, 0xb3, 0xfb));
	lv_style_set_text_font(&style_load_label_3_main_main_default, &lv_font_simsun_15);
	lv_style_set_text_letter_space(&style_load_label_3_main_main_default, 2);
	lv_style_set_text_line_space(&style_load_label_3_main_main_default, 0);
	lv_style_set_text_align(&style_load_label_3_main_main_default, LV_TEXT_ALIGN_CENTER);
	lv_style_set_pad_left(&style_load_label_3_main_main_default, 0);
	lv_style_set_pad_right(&style_load_label_3_main_main_default, 0);
	lv_style_set_pad_top(&style_load_label_3_main_main_default, 8);
	lv_style_set_pad_bottom(&style_load_label_3_main_main_default, 0);
	lv_obj_add_style(ui->load_label_3, &style_load_label_3_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
}