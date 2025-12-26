#include "scr_settings.h"
#include "../ui_manager.h"
#include <zephyr/sys/printk.h>

void scr_settings_create(lv_obj_t *parent)
{
    printk("Settings create START\n");
    
    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, LV_SYMBOL_SETTINGS " Settings");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);

    /* Placeholder message */
    lv_obj_t *info_lbl = lv_label_create(parent);
    lv_label_set_text(info_lbl, "Settings coming soon...");
    lv_obj_set_style_text_color(info_lbl, lv_color_hex(0x888888), LV_PART_MAIN);
    lv_obj_align(info_lbl, LV_ALIGN_CENTER, 0, 0);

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