#ifndef SCR_SENSORS_H
#define SCR_SENSORS_H

#include <lvgl.h>
#include <stdint.h>

void scr_sensors_create(lv_obj_t *parent);
void scr_sensors_update(uint32_t tick_count);
void scr_sensors_destroy(void);

#endif