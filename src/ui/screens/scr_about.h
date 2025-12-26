#ifndef SCR_ABOUT_H
#define SCR_ABOUT_H

#include <lvgl.h>
#include <stdint.h>

void scr_about_create(lv_obj_t *parent);
void scr_about_update(uint32_t tick_count);
void scr_about_destroy(void);

#endif