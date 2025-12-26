#include "scr_media.h"
#include "../ui_manager.h"
#include "../../ble/media_remote.h"
#include <zephyr/sys/printk.h>
#include <string.h> 

static lv_obj_t *status_label;

static void prev_cb(lv_event_t *e)
{
    media_remote_prev_track();
    printk("Prev track\n");
}

static void play_cb(lv_event_t *e)
{
    media_remote_play_pause();
    printk("Play/Pause\n");
}

static void next_cb(lv_event_t *e)
{
    media_remote_next_track();
    printk("Next track\n");
}

static void vol_down_cb(lv_event_t *e)
{
    media_remote_volume_down();
    printk("Vol down\n");
}

static void vol_up_cb(lv_event_t *e)
{
    media_remote_volume_up();
    printk("Vol up\n");
}

void scr_media_create(lv_obj_t *parent)
{
    printk("Media screen create START\n");
    
    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, LV_SYMBOL_AUDIO " Media");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);

    /* Connection status */
    status_label = lv_label_create(parent);
    lv_label_set_text(status_label, "Checking...");
    lv_obj_set_style_text_color(status_label, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_align(status_label, LV_ALIGN_TOP_MID, 0, 45);

    /* Prev button */
    lv_obj_t *btn_prev = lv_btn_create(parent);
    lv_obj_set_size(btn_prev, 50, 50);
    lv_obj_align(btn_prev, LV_ALIGN_CENTER, -60, 0);
    lv_obj_add_event_cb(btn_prev, prev_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *prev_lbl = lv_label_create(btn_prev);
    lv_label_set_text(prev_lbl, LV_SYMBOL_PREV);
    lv_obj_center(prev_lbl);

    /* Play button */
    lv_obj_t *btn_play = lv_btn_create(parent);
    lv_obj_set_size(btn_play, 50, 50);
    lv_obj_align(btn_play, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(btn_play, play_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *play_lbl = lv_label_create(btn_play);
    lv_label_set_text(play_lbl, LV_SYMBOL_PLAY);
    lv_obj_center(play_lbl);

    /* Next button */
    lv_obj_t *btn_next = lv_btn_create(parent);
    lv_obj_set_size(btn_next, 50, 50);
    lv_obj_align(btn_next, LV_ALIGN_CENTER, 60, 0);
    lv_obj_add_event_cb(btn_next, next_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *next_lbl = lv_label_create(btn_next);
    lv_label_set_text(next_lbl, LV_SYMBOL_NEXT);
    lv_obj_center(next_lbl);

    /* Vol down button */
    lv_obj_t *btn_vol_down = lv_btn_create(parent);
    lv_obj_set_size(btn_vol_down, 50, 40);
    lv_obj_align(btn_vol_down, LV_ALIGN_BOTTOM_LEFT, 20, -10);
    lv_obj_add_event_cb(btn_vol_down, vol_down_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *vd_lbl = lv_label_create(btn_vol_down);
    lv_label_set_text(vd_lbl, LV_SYMBOL_VOLUME_MID);
    lv_obj_center(vd_lbl);

    /* Vol up button */
    lv_obj_t *btn_vol_up = lv_btn_create(parent);
    lv_obj_set_size(btn_vol_up, 50, 40);
    lv_obj_align(btn_vol_up, LV_ALIGN_BOTTOM_RIGHT, -20, -10);
    lv_obj_add_event_cb(btn_vol_up, vol_up_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *vu_lbl = lv_label_create(btn_vol_up);
    lv_label_set_text(vu_lbl, LV_SYMBOL_VOLUME_MAX);
    lv_obj_center(vu_lbl);

    printk("Media screen created\n");
}

void scr_media_update(uint32_t tick_count)
{
    /* Update connection status every second (not every 100ms) */
    if ((tick_count % 1000) == 0) {
        if (media_remote_is_connected()) {
            lv_label_set_text(status_label, LV_SYMBOL_BLUETOOTH " Connected");
            lv_obj_set_style_text_color(status_label, lv_color_hex(0x00FF00), LV_PART_MAIN);
        } else {
            lv_label_set_text(status_label, LV_SYMBOL_BLUETOOTH " Pairing...");
            lv_obj_set_style_text_color(status_label, lv_color_hex(0xFFAA00), LV_PART_MAIN);
        }
    }
}

void scr_media_destroy(void)
{
    status_label = NULL;
    lv_obj_clean(ui_get_content_container());
    printk("Media screen destroyed\n");
}