#include "scr_about.h"
#include "../ui_manager.h"
#include <zephyr/sys/printk.h>

#define fw_ver 1

void scr_about_create(lv_obj_t *parent)
{
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, LV_SYMBOL_LIST " About");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);//border adding

    lv_obj_t *info1 = lv_label_create(parent);
    lv_label_set_text(info1, "CAN Diagnosing Tool");
    lv_obj_set_style_text_color(info1, lv_color_hex(0x00FFAA), LV_PART_MAIN);
    lv_obj_align(info1, LV_ALIGN_TOP_LEFT, 10, 40);

    lv_obj_t *info2 = lv_label_create(parent);
    lv_label_set_text(info2, "Hardware Version: 1.0.0");
    lv_obj_set_style_text_color(info2, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_align(info2, LV_ALIGN_TOP_LEFT, 10, 65);

    lv_obj_t *info3 = lv_label_create(parent);
    lv_label_set_text(info3, "Firmware Version: 1.0.0");
    lv_obj_set_style_text_color(info3, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_align(info3, LV_ALIGN_TOP_LEFT, 10, 90);
    //Information 4, spaced at 25 px (y-axis)
    lv_obj_t *info4 = lv_label_create(parent);
    lv_label_set_text(info4, "LVGL 9.x + Zephyr");
    lv_obj_set_style_text_color(info4, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_align(info4, LV_ALIGN_TOP_LEFT, 10, 115);

    printk("About screen created\n");
}

void scr_about_update(uint32_t tick_count)
{
    /* About screen doesn't need periodic updates */
}

void scr_about_destroy(void)
{
    lv_obj_clean(ui_get_content_container());
    printk("About screen destroyed\n");
}