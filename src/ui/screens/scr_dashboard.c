#include "scr_dashboard.h"
#include "../ui_manager.h"
#include "../time_state.h"
#include "../../assets/logo.h"
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/pwm.h>
#include <string.h>

extern const struct pwm_dt_spec led_pwm;

/* Widget pointers */
static lv_obj_t *brightness_slider;
static lv_obj_t *status_label;

/* State */
static int brightness = 50;

/* Clock widgets */
static lv_obj_t *clock_container;
static lv_obj_t *time_label;
static lv_obj_t *date_label;
static lv_obj_t *day_label;

static void update_status(void)
{
    lv_label_set_text_fmt(status_label, "B:%d%%",
                          brightness);
}

static void brightness_slider_event_cb(lv_event_t *e)
{
    lv_obj_t *slider = lv_event_get_target(e);
    brightness = lv_slider_get_value(slider);

    uint32_t pulse = (led_pwm.period * brightness) / 100;
    pwm_set_pulse_dt(&led_pwm, pulse);

    printk("Brightness: %d%%\n", brightness);
}

static void update_clock_display(void)
{
    time_state_t *ts = time_state_get();
    
    /* Time - 12 hour format with AM/PM */
    int display_hour = ts->hours % 12;
    if (display_hour == 0) display_hour = 12;
    const char *ampm = (ts->hours < 12) ? "AM" : "PM";
    
    lv_label_set_text_fmt(time_label, "%d:%02d %s", display_hour, ts->minutes, ampm);
    
    /* Date */
    lv_label_set_text_fmt(date_label, "%s %d, 20%02d", 
                          time_state_get_month_name(ts->month), ts->day, ts->year);
    
    /* Day of week */
    lv_label_set_text(day_label, time_state_get_day_name(ts->day_of_week));
}

void scr_dashboard_create(lv_obj_t *parent)
{
    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, "Dashboard");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);


    /* Brightness slider */
    lv_obj_t *bright_lbl = lv_label_create(parent);
    lv_label_set_text(bright_lbl, "Brightness");
    lv_obj_set_style_text_color(bright_lbl, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(bright_lbl, LV_ALIGN_TOP_LEFT, 75, 40);

    brightness_slider = lv_slider_create(parent);
    lv_obj_set_size(brightness_slider, 120, 12);
    lv_slider_set_range(brightness_slider, 0, 100);
    lv_slider_set_value(brightness_slider, brightness, LV_ANIM_OFF);
    lv_obj_align(brightness_slider, LV_ALIGN_TOP_LEFT, 75, 60);
    lv_obj_add_event_cb(brightness_slider, brightness_slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);

    /* Clock widget container */
    clock_container = lv_obj_create(parent);
    lv_obj_set_size(clock_container, 110, 70);
    lv_obj_align(clock_container, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(clock_container, lv_color_hex(0x1A1A2E), LV_PART_MAIN);
    lv_obj_set_style_border_color(clock_container, lv_color_hex(0x4A4A6A), LV_PART_MAIN);
    lv_obj_set_style_border_width(clock_container, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(clock_container, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(clock_container, 5, LV_PART_MAIN);
    lv_obj_clear_flag(clock_container, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(clock_container, LV_OBJ_FLAG_CLICKABLE);

    /* Time label - large */
    time_label = lv_label_create(clock_container);
    lv_obj_set_style_text_color(time_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_align(time_label, LV_ALIGN_TOP_MID, -10, 0);

    /* Day of week */
    day_label = lv_label_create(clock_container);
    lv_obj_set_style_text_color(day_label, lv_color_hex(0x00BFFF), LV_PART_MAIN);
    lv_obj_align(day_label, LV_ALIGN_BOTTOM_LEFT, 5, -20);

    /* Date label */
    date_label = lv_label_create(clock_container);
    lv_obj_set_style_text_color(date_label, lv_color_hex(0xAAAAAA), LV_PART_MAIN);
    lv_obj_align(date_label, LV_ALIGN_BOTTOM_RIGHT, -5, 0);

    update_clock_display();

    printk("Dashboard screen created\n");
}

void scr_dashboard_update(uint32_t tick_count)
{
    /* Update temperature every 5 seconds */

    /* Update clock every second (assuming 100ms tick) */
    if ((tick_count % 1000) == 0) {
        time_state_tick();
        update_clock_display();
    }
}

void scr_dashboard_destroy(void)
{
    lv_obj_clean(ui_get_content_container());
    printk("Dashboard screen destroyed\n");
}