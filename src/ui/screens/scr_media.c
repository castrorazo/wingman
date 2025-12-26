#include "scr_media.h"
#include "../ui_manager.h"
#include "../../ble/media_remote.h"
#include <zephyr/sys/printk.h>
#include <string.h> 

static lv_obj_t *status_label;
static lv_obj_t *btn_prev;
static lv_obj_t *btn_play;
static lv_obj_t *btn_next;
static lv_obj_t *btn_vol_down;
static lv_obj_t *btn_vol_up;

static void btn_event_cb(lv_event_t *e)
{
    //lv_obj_t *btn = lv_event_get_target(e);
    const char *action = (const char *)lv_event_get_user_data(e);

    if (strcmp(action, "prev") == 0) {
        media_remote_prev_track();
    } else if (strcmp(action, "play") == 0) {
        media_remote_play_pause();
    } else if (strcmp(action, "next") == 0) {
        media_remote_next_track();
    } else if (strcmp(action, "vol_down") == 0) {
        media_remote_volume_down();
    } else if (strcmp(action, "vol_up") == 0) {
        media_remote_volume_up();
    }
}

static lv_obj_t *create_media_btn(lv_obj_t *parent, const char *symbol, const char *action)
{
    lv_obj_t *btn = lv_btn_create(parent);
    lv_obj_set_size(btn, 50, 50);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x2d2d44), LV_PART_MAIN);
    lv_obj_set_style_radius(btn, 25, LV_PART_MAIN);  /* Circle */
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, (void *)action);

    lv_obj_t *label = lv_label_create(btn);
    lv_label_set_text(label, symbol);
    lv_obj_center(label);

    return btn;
}

void scr_media_create(lv_obj_t *parent)
{
    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, LV_SYMBOL_AUDIO " Media Remote");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 5);
    ui_style_title(title);

    /* Connection status */
    status_label = lv_label_create(parent);
    lv_obj_set_style_text_color(status_label, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_align(status_label, LV_ALIGN_TOP_MID, 0, 40);

    /* Media control buttons */
    lv_obj_t *btn_container = lv_obj_create(parent);
    lv_obj_set_size(btn_container, 200, 60);
    lv_obj_align(btn_container, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_bg_opa(btn_container, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(btn_container, 0, LV_PART_MAIN);
    lv_obj_set_flex_flow(btn_container, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(btn_container, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    btn_prev = create_media_btn(btn_container, LV_SYMBOL_PREV, "prev");
    btn_play = create_media_btn(btn_container, LV_SYMBOL_PLAY, "play");
    btn_next = create_media_btn(btn_container, LV_SYMBOL_NEXT, "next");

    /* Volume buttons */
    lv_obj_t *vol_container = lv_obj_create(parent);
    lv_obj_set_size(vol_container, 140, 50);
    lv_obj_align(vol_container, LV_ALIGN_BOTTOM_MID, 0, -30);
    lv_obj_set_style_bg_opa(vol_container, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(vol_container, 0, LV_PART_MAIN);
    lv_obj_set_flex_flow(vol_container, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(vol_container, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    btn_vol_down = create_media_btn(vol_container, LV_SYMBOL_VOLUME_MID, "vol_down");
    btn_vol_up = create_media_btn(vol_container, LV_SYMBOL_VOLUME_MAX, "vol_up");

    printk("Media screen created\n");
}

void scr_media_update(uint32_t tick_count)
{
    /* Update connection status every second */
    if ((tick_count % 100) == 0) {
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
    lv_obj_clean(ui_get_content_container());
    printk("Media screen destroyed\n");
}