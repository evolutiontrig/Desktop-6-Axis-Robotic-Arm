/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: MIT
 * The auto-generated can only be used on NXP devices
 */

#ifndef GUI_GUIDER_H
#define GUI_GUIDER_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include "custom\guider_fonts\guider_fonts.h"

typedef struct
{
	lv_obj_t *main;
	bool main_del;
	lv_obj_t *main_label_1;
	lv_obj_t *main_label_2;
	lv_obj_t *main_label_3;
	lv_obj_t *main_label_4;
	lv_obj_t *main_label_5;
	lv_obj_t *main_label_6;
	lv_obj_t *main_label_7;
	lv_obj_t *main_label_8;
	lv_obj_t *main_label_9;
	lv_obj_t *main_label_10;
	lv_obj_t *main_label_11;
	lv_obj_t *main_btn_1;
	lv_obj_t *main_btn_1_label;
	lv_obj_t *main_btn_2;
	lv_obj_t *main_btn_2_label;
	lv_obj_t *main_label_12;
	lv_obj_t *main_label_13;
	lv_obj_t *main_btn_3;
	lv_obj_t *main_btn_3_label;
	lv_obj_t *main_btn_4;
	lv_obj_t *main_btn_4_label;
	lv_obj_t *main_btn_5;
	lv_obj_t *main_btn_5_label;
	lv_obj_t *main_btn_6;
	lv_obj_t *main_btn_6_label;
	lv_obj_t *main_btn_7;
	lv_obj_t *main_btn_7_label;
	lv_obj_t *load;
	bool load_del;
	lv_obj_t *load_spinner_1;
	lv_obj_t *load_label_1;
	lv_obj_t *load_label_2;
	lv_obj_t *load_label_3;
}lv_ui;

void init_scr_del_flag(lv_ui *ui);
void setup_ui(lv_ui *ui);
void setup_ui2(lv_ui *ui);
extern lv_ui guider_ui;
void setup_scr_main(lv_ui *ui);
void setup_scr_load(lv_ui *ui);

#ifdef __cplusplus
}
#endif
#endif