#ifndef SCR_SETTINGS_H
#define SCR_SETTINGS_H

#include <lvgl.h>
#include <stdint.h>

void scr_settings_create(lv_obj_t *parent);
void scr_settings_update(uint32_t tick_count);
void scr_settings_destroy(void);

#endif