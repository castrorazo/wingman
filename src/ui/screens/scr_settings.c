#include "scr_settings.h"
#include "../ui_manager.h"
#include "../time_state.h"
#include <zephyr/sys/printk.h>

static void hour_btn_cb(lv_event_t *e)
{
    time_state_t *ts = time_state_get();
    ts->hours = (ts->hours + 1) % 24;
    printk("Hour: %02d\n", ts->hours);
}

static void min_btn_cb(lv_event_t *e)
{
    time_state_t *ts = time_state_get();
    ts->minutes = (ts->minutes + 1) % 60;
    printk("Min: %02d\n", ts->minutes);
}

void scr_settings_create(lv_obj_t *parent)
{
    printk("Settings create START\n");
    
    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, LV_SYMBOL_SETTINGS " Settings");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);

    /* Time info label */
    lv_obj_t *info_lbl = lv_label_create(parent);
    lv_label_set_text(info_lbl, "Adjust Time (check serial)");
    lv_obj_set_style_text_color(info_lbl, lv_color_hex(0x00BFFF), LV_PART_MAIN);
    lv_obj_align(info_lbl, LV_ALIGN_TOP_LEFT, 10, 50);

    /* Hour button */
    lv_obj_t *hour_btn = lv_btn_create(parent);
    lv_obj_set_size(hour_btn, 90, 50);
    lv_obj_align(hour_btn, LV_ALIGN_TOP_LEFT, 10, 90);
    lv_obj_add_event_cb(hour_btn, hour_btn_cb, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *hour_lbl = lv_label_create(hour_btn);
    lv_label_set_text(hour_lbl, "Hour +");
    lv_obj_center(hour_lbl);

    /* Minute button */
    lv_obj_t *min_btn = lv_btn_create(parent);
    lv_obj_set_size(min_btn, 90, 50);
    lv_obj_align(min_btn, LV_ALIGN_TOP_LEFT, 110, 90);
    lv_obj_add_event_cb(min_btn, min_btn_cb, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t *min_lbl = lv_label_create(min_btn);
    lv_label_set_text(min_lbl, "Min +");
    lv_obj_center(min_lbl);

    printk("Settings screen created\n");
}

void scr_settings_update(uint32_t tick_count)
{
}

void scr_settings_destroy(void)
{
    lv_obj_clean(ui_get_content_container());
    printk("Settings screen destroyed\n");
}