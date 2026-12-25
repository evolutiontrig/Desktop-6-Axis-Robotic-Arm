/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: MIT
 * The auto-generated can only be used on NXP devices
 */

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"
int knot=1;
float p_anglepos=0;
float n_anglepos=0;

char sendflag=0;
float angle_t=0;
float Angles[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};


void events_init(lv_ui *ui)
{
}

static void main_btn_1_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
				if(knot<6){
					knot+=1;
				}
				else{knot=1;}
				
				if(knot==1){
					lv_label_set_text_static(guider_ui.main_btn_1_label, "1");
				}
				else if(knot==2){
					lv_label_set_text_static(guider_ui.main_btn_1_label, "2");
				}
				else if(knot==3){
					lv_label_set_text_static(guider_ui.main_btn_1_label, "3");
				}
				else if(knot==4){
					lv_label_set_text_static(guider_ui.main_btn_1_label, "4");
				}
				else if(knot==5){
					lv_label_set_text_static(guider_ui.main_btn_1_label, "5");
				}
				else if(knot==6){
					lv_label_set_text_static(guider_ui.main_btn_1_label, "6");
				}
	}
		break;
	default:
		break;
	}
}

static void main_btn_2_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
				if(p_anglepos<60){
					p_anglepos+=10;
				}
				else{p_anglepos=0;}
				
				if(p_anglepos==0){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "0");
				}
				else if(p_anglepos==10){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "10");
				}
				else if(p_anglepos==20){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "20");
				}
				else if(p_anglepos==30){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "30");
				}
				else if(p_anglepos==40){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "40");
				}
				else if(p_anglepos==50){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "50");
				}
				else if(p_anglepos==60){
					lv_label_set_text_static(guider_ui.main_btn_2_label, "60");
				}
	}
		break;
	default:
		break;
	}
}

static void main_btn_3_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
				if(n_anglepos<60){
					n_anglepos+=10;
				}
				else{n_anglepos=0;}
				
				if(n_anglepos==0){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-0");
				}
				else if(n_anglepos==10){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-10");
				}
				else if(n_anglepos==20){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-20");
				}
				else if(n_anglepos==30){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-30");
				}
				else if(n_anglepos==40){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-40");
				}
				else if(n_anglepos==50){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-50");
				}
				else if(n_anglepos==60){
					lv_label_set_text_static(guider_ui.main_btn_3_label, "-60");
				}
	}
		break;
	default:
		break;
	}
}

static void main_btn_4_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
		sendflag=1;
		if(Angles[knot-1]<=55.0){
			Angles[knot-1] += 5.0;
		}
	}
		break;
	default:
		break;
	}
}

static void main_btn_5_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
		sendflag=1;
		if(Angles[knot-1]>=-55.0){
			Angles[knot-1] -= 5.0;
		}
	}
		break;
	default:
		break;
	}
}

static void main_btn_6_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
		
		angle_t=p_anglepos;
		Angles[knot-1] = angle_t;
		sendflag=1;
	}
		break;
	default:
		break;
	}
}

static void main_btn_7_event_handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	switch (code)
	{
	case LV_EVENT_CLICKED:
	{
		sendflag=1;
		angle_t=n_anglepos;
		Angles[knot-1] = -angle_t;
	}
		break;
	default:
		break;
	}
}

void events_init_main(lv_ui *ui)
{
	lv_obj_add_event_cb(ui->main_btn_1, main_btn_1_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->main_btn_2, main_btn_2_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->main_btn_3, main_btn_3_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->main_btn_4, main_btn_4_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->main_btn_5, main_btn_5_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->main_btn_6, main_btn_6_event_handler, LV_EVENT_ALL, NULL);
	lv_obj_add_event_cb(ui->main_btn_7, main_btn_7_event_handler, LV_EVENT_ALL, NULL);
}
