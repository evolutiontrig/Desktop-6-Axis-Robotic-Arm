/*
 * Copyright 2026 NXP
 * SPDX-License-Identifier: MIT
 * The auto-generated can only be used on NXP devices
 */


#ifndef EVENTS_INIT_H_
#define EVENTS_INIT_H_
#ifdef __cplusplus
extern "C" {
#endif

#include "gui_guider.h"

void events_init(lv_ui *ui);
void events_init_main(lv_ui *ui);

#ifdef __cplusplus
}

extern int knot;
extern float p_anglepos;
extern float n_anglepos;

extern char sendflag;
extern float angle_t;
extern float Angles[6];
#endif
#endif /* EVENT_CB_H_ */