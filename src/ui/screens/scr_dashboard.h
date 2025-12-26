#ifndef SCR_DASHBOARD_H
#define SCR_DASHBOARD_H

#include <lvgl.h>
#include <stdint.h>

void scr_dashboard_create(lv_obj_t *parent);
void scr_dashboard_update(uint32_t tick_count);
void scr_dashboard_destroy(void);

#endif