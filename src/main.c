#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <lvgl.h>
#include <zephyr/drivers/pwm.h>

#include "ui/ui_manager.h"
#include "drivers/sensors.h" 
#include "ble/media_remote.h"
//#include "assets/logo.h"


// Display device
const struct device *display_dev;

// LVGL display buffer
static lv_color_t buf1[320 * 10] __aligned(4);
static lv_display_t *disp;

/* Define the PWM spec here */
const struct pwm_dt_spec led_pwm = PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0));

// Display flush callback
static void my_disp_flush(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
    int32_t width = lv_area_get_width(area);
    int32_t height = lv_area_get_height(area);
    uint32_t buf_size = width * height * sizeof(lv_color_t);
    
    if (buf_size > 65536) {
        printk("ERROR: Buffer too large\n");
        lv_display_flush_ready(display);
        return;
    }
    
    struct display_buffer_descriptor desc = {
        .buf_size = buf_size,
        .width = width,
        .height = height,
        .pitch = width,
    };

    if (area->x1 >= 0 && area->y1 >= 0 && area->x2 < 320 && area->y2 < 240) {
        display_write(display_dev, area->x1, area->y1, &desc, px_map);
    }

    lv_display_flush_ready(display);
}


int main(void)
{
    printk("\n=== Enhanced LVGL Dashboard ===\n");
    
    k_msleep(500);
//------------------------------------------------------------------------------
    // // Initialize GPIO LED
    // if (gpio_is_ready_dt(&led)) {
    //     gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    //     printk("✓ LED GPIO configured\n");
    // }
//   OR
    // Replace GPIO init with PWM init:
    if (!pwm_is_ready_dt(&led_pwm)) {
        printk("ERROR: PWM device not ready\n");
        return -1;
    }
    printk("✓ PWM LED configured\n");
//------------------------------------------------------------------------------
    // Initialize sensors used like temp, hum, accel, etc.
    if (!sensors_init()) {
        printk("WARNING: Sensor init failed\n");
        // Continue anyway - UI will show placeholder values
    }

    // Set initial brightness
    uint32_t pulse = (led_pwm.period * 50) / 100;
    pwm_set_pulse_dt(&led_pwm, pulse);

    /* Initialize Bluetooth - advertising starts automatically in callback */
    media_remote_init();
    
    /* DON'T call media_remote_advertise() here - callback handles it */
    
    /* Give BT time to fully initialize */
    k_msleep(300);


    // Initialize display
    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
    if (!device_is_ready(display_dev)) {
        printk("ERROR: Display device not ready\n");
        return -1;
    }

    struct display_capabilities caps;
    display_get_capabilities(display_dev, &caps);
    display_blanking_off(display_dev);
    printk("✓ Display ready: %dx%d\n", caps.x_resolution, caps.y_resolution);

    // Initialize LVGL
    lv_init();
    disp = lv_display_create(caps.x_resolution, caps.y_resolution);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, buf1, NULL, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);
    printk("✓ LVGL configured\n");

    // Create dashboard UI
    ui_init();

    // Animation and update loop
    uint32_t loop_count = 0;
    
    while (1) {
        lv_tick_inc(10);
        lv_timer_handler();
        ui_update(loop_count);  // <-- NEW: handles all UI updates
        
        loop_count++;
        k_msleep(10);
    }

    return 0;
}