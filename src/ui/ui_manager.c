#include "ui_manager.h"
#include "screens/scr_dashboard.h"
#include "screens/scr_sensors.h"
#include "screens/scr_settings.h"
#include "screens/scr_about.h"
#include "screens/scr_media.h"
#include "screens/scr_terminal.h"    /* NEW */
#include <zephyr/sys/printk.h>

/* Layout constants */
#define NAV_PANEL_WIDTH    60
#define CONTENT_WIDTH      (320 - NAV_PANEL_WIDTH)
#define SCREEN_HEIGHT      240

/* Main containers */
static lv_obj_t *main_screen;
static lv_obj_t *content_container;
static lv_obj_t *nav_panel;
static lv_obj_t *nav_buttons[SCREEN_COUNT];

/* Current screen tracking */
static screen_id_t current_screen = SCREEN_DASHBOARD;

/* Nav button callback */
static void nav_btn_event_cb(lv_event_t *e)
{
    lv_obj_t *btn = lv_event_get_target(e);
    screen_id_t screen_id = (screen_id_t)(intptr_t)lv_event_get_user_data(e);
    ui_switch_screen(screen_id);
}

/* Create the navigation panel */
static void create_nav_panel(void)
{
    nav_panel = lv_obj_create(main_screen);
    lv_obj_set_size(nav_panel, NAV_PANEL_WIDTH, SCREEN_HEIGHT);
    lv_obj_align(nav_panel, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_bg_color(nav_panel, lv_color_hex(0x1a1a2e), LV_PART_MAIN);
    lv_obj_set_style_border_width(nav_panel, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(nav_panel, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(nav_panel, 5, LV_PART_MAIN);
    lv_obj_clear_flag(nav_panel, LV_OBJ_FLAG_SCROLLABLE);

    /* Use flex layout for buttons */
    lv_obj_set_flex_flow(nav_panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(nav_panel, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    /* Button labels/symbols - UPDATED */
    const char *btn_symbols[] = {
        LV_SYMBOL_HOME,       /* Dashboard */
        LV_SYMBOL_EYE_OPEN,   /* Sensors */
        LV_SYMBOL_AUDIO,      /* Media */
        LV_SYMBOL_KEYBOARD,   /* Terminal - NEW */
        LV_SYMBOL_SETTINGS,   /* Settings */
        LV_SYMBOL_LIST        /* About */
    };

    /* Create nav buttons */
    for (int i = 0; i < SCREEN_COUNT; i++) {
        nav_buttons[i] = lv_btn_create(nav_panel);
        lv_obj_set_size(nav_buttons[i], 50, 35);
        lv_obj_add_event_cb(nav_buttons[i], nav_btn_event_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);

        lv_obj_t *label = lv_label_create(nav_buttons[i]);
        lv_label_set_text(label, btn_symbols[i]);
        lv_obj_center(label);

        /* Default style */
        lv_obj_set_style_bg_color(nav_buttons[i], lv_color_hex(0x2d2d44), LV_PART_MAIN);
        lv_obj_set_style_radius(nav_buttons[i], 8, LV_PART_MAIN);
    }

    lv_obj_set_style_bg_color(nav_buttons[0], lv_palette_darken(LV_PALETTE_GREY, 2), LV_PART_MAIN);
}

/* Create the content container */
static void create_content_container(void)
{
    content_container = lv_obj_create(main_screen);
    lv_obj_set_size(content_container, CONTENT_WIDTH, SCREEN_HEIGHT);
    lv_obj_align(content_container, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_bg_color(content_container, lv_palette_darken(LV_PALETTE_GREY, 2), LV_PART_MAIN);
    lv_obj_set_style_border_width(content_container, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(content_container, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(content_container, 5, LV_PART_MAIN);
    lv_obj_clear_flag(content_container, LV_OBJ_FLAG_SCROLLABLE);
}

/* Update nav button highlighting */
static void update_nav_highlight(screen_id_t new_screen)
{
    for (int i = 0; i < SCREEN_COUNT; i++) {
        if (i == new_screen) {
            lv_obj_set_style_bg_color(nav_buttons[i], lv_color_hex(0x4a4a6a), LV_PART_MAIN);
        } else {
            lv_obj_set_style_bg_color(nav_buttons[i], lv_color_hex(0x2d2d44), LV_PART_MAIN);
        }
    }
}

int ui_init(void)
{
    printk("Initializing UI...\n");

    main_screen = lv_screen_active();
    lv_obj_set_style_bg_color(main_screen, lv_palette_darken(LV_PALETTE_GREY, 2), LV_PART_MAIN);

    /* Create layout */
    create_content_container();
    create_nav_panel();

    /* Load initial screen */
    scr_dashboard_create(content_container);
    current_screen = SCREEN_DASHBOARD;

    printk("UI initialized\n");
    return 0;
}

void ui_update(uint32_t tick_count)
{
    /* Call the current screen's update function */
    switch (current_screen) {
        case SCREEN_DASHBOARD:
            scr_dashboard_update(tick_count);
            break;
        case SCREEN_SENSORS:
            scr_sensors_update(tick_count);
            break;
        case SCREEN_MEDIA:
            scr_media_update(tick_count);
            break;
        case SCREEN_TERMINAL:                /* NEW */
            scr_terminal_update(tick_count);
            break;
        case SCREEN_SETTINGS:
            scr_settings_update(tick_count);
            break;
        case SCREEN_ABOUT:
            scr_about_update(tick_count);
            break;
        default:
            break;
    }
}

void ui_switch_screen(screen_id_t screen)
{
    if (screen == current_screen || screen >= SCREEN_COUNT) {
        return;
    }

    printk("Switching to screen %d\n", screen);

    /* Destroy current screen's widgets */
    switch (current_screen) {
        case SCREEN_DASHBOARD:
            scr_dashboard_destroy();
            break;
        case SCREEN_SENSORS:
            scr_sensors_destroy();
            break;
        case SCREEN_MEDIA:
            scr_media_destroy();
            break;
        case SCREEN_TERMINAL:                /* NEW */
            scr_terminal_destroy();
            break;
        case SCREEN_SETTINGS:
            scr_settings_destroy();
            break;
        case SCREEN_ABOUT:
            scr_about_destroy();
            break;
        default:
            break;
    }

    /* Create new screen's widgets */
    switch (screen) {
        case SCREEN_DASHBOARD:
            scr_dashboard_create(content_container);
            break;
        case SCREEN_SENSORS:
            scr_sensors_create(content_container);
            break;
        case SCREEN_MEDIA:
            scr_media_create(content_container);
            break;
        case SCREEN_TERMINAL:                /* NEW */
            scr_terminal_create(content_container);
            break;
        case SCREEN_SETTINGS:
            scr_settings_create(content_container);
            break;
        case SCREEN_ABOUT:
            scr_about_create(content_container);
            break;
        default:
            break;
    }

    update_nav_highlight(screen);
    current_screen = screen;
}

lv_obj_t *ui_get_content_container(void)
{
    return content_container;
}

void ui_style_title(lv_obj_t *label)
{
    lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_bg_color(label, lv_color_hex(0x1a1a2e), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(label, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_border_color(label, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_border_width(label, 2, LV_PART_MAIN);
    lv_obj_set_style_radius(label, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(label, 8, LV_PART_MAIN);
}