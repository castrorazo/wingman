#ifndef SCR_MEDIA_H
#define SCR_MEDIA_H

#include <lvgl.h>
#include <stdint.h>

void scr_media_create(lv_obj_t *parent);
void scr_media_update(uint32_t tick_count);
void scr_media_destroy(void);

#endif