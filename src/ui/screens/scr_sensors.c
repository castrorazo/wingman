#include "scr_sensors.h"
#include "../ui_manager.h"
#include "../../drivers/sensors.h"
#include <zephyr/sys/printk.h>

/* Widget pointers */
static lv_obj_t *temp_label;
static lv_obj_t *humidity_label;
static lv_obj_t *pressure_label;
static lv_obj_t *accel_label;

void scr_sensors_create(lv_obj_t *parent)
{
    printk("[SENSORS] scr_sensors_create() called\n");

    /* Check parent is valid */
    if (parent == NULL) {
        printk("[SENSORS] ERROR: parent is NULL!\n");
        return;
    }

    /* Reset widget pointers */
    temp_label = NULL;
    humidity_label = NULL;
    pressure_label = NULL;
    accel_label = NULL;
    //screen_initialized = false;

    printk("[SENSORS] Creating title...\n");

    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    if (title == NULL) {
        printk("[SENSORS] ERROR: Failed to create title!\n");
        return;
    }
    lv_label_set_text(title, LV_SYMBOL_EYE_OPEN " Sensors");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);//border adding

    printk("[SENSORS] Creating temp_label...\n");

    /* Temperature */
    temp_label = lv_label_create(parent);
    if (temp_label == NULL) {
        printk("[SENSORS] ERROR: Failed to create temp_label!\n");
        return;
    }
    lv_label_set_text(temp_label, "Temp: --.-°C");
    lv_obj_set_style_text_color(temp_label, lv_color_hex(0xFF6B6B), LV_PART_MAIN);
    lv_obj_align(temp_label, LV_ALIGN_TOP_LEFT, 10, 45);

    /* Humidity */
    printk("[SENSORS] Creating humidity_label...\n");

    /* Humidity */
    humidity_label = lv_label_create(parent);
    if (humidity_label == NULL) {
        printk("[SENSORS] ERROR: Failed to create humidity_label!\n");
        return;
    }
    lv_label_set_text(humidity_label, "Humidity: --.-%");
    lv_obj_set_style_text_color(humidity_label, lv_color_hex(0x4ECDC4), LV_PART_MAIN);
    lv_obj_align(humidity_label, LV_ALIGN_TOP_LEFT, 10, 70);

    printk("[SENSORS] Creating pressure_label...\n");

    /* Pressure */
    pressure_label = lv_label_create(parent);
    if (pressure_label == NULL) {
        printk("[SENSORS] ERROR: Failed to create pressure_label!\n");
        return;
    }
    lv_label_set_text(pressure_label, "Pressure: ---- hPa");
    lv_obj_set_style_text_color(pressure_label, lv_color_hex(0xFFE66D), LV_PART_MAIN);
    lv_obj_align(pressure_label, LV_ALIGN_TOP_LEFT, 10, 95);

    printk("[SENSORS] Creating accel_label...\n");

    /* Accelerometer */
    accel_label = lv_label_create(parent);
    if (accel_label == NULL) {
        printk("[SENSORS] ERROR: Failed to create accel_label!\n");
        return;
    }
    lv_label_set_text(accel_label, "Accel: X:-- Y:-- Z:--");
    lv_obj_set_style_text_color(accel_label, lv_color_hex(0x95E1D3), LV_PART_MAIN);
    lv_obj_align(accel_label, LV_ALIGN_TOP_LEFT, 10, 120);

    //screen_initialized = true;

    printk("[SENSORS] Screen created successfully\n");
}

void scr_sensors_update(uint32_t tick_count)
{
    /* Update every 500ms */
    if ((tick_count % 50) != 0) {
        return;
    }

    sensor_data_t data;
    sensors_read(&data);

    /* 1. CELSIUS: Convert float to integer + decimal parts */
    int temp_int = (int)data.temperature;
    int temp_dec = (int)((data.temperature - temp_int) * 10);
    if (temp_dec < 0) temp_dec = -temp_dec;

    /* 2. FAHRENHEIT: Calculate and convert to integer + decimal parts */
    float temp_f = (data.temperature * 1.8f) + 32.0f;
    int f_int = (int)temp_f;
    int f_dec = (int)((temp_f - f_int) * 10);
    if (f_dec < 0) f_dec = -f_dec;

    /* 3. OTHER SENSORS: Humidity, Pressure, Accel */
    int hum_int = (int)data.humidity;
    int hum_dec = (int)((data.humidity - hum_int) * 10);
    if (hum_dec < 0) hum_dec = -hum_dec;

    int press_int = (int)data.pressure;
    int press_dec = (int)((data.pressure - press_int) * 10);
    if (press_dec < 0) press_dec = -press_dec;

    int ax_int = (int)data.accel_x;
    int ay_int = (int)data.accel_y;
    int az_int = (int)data.accel_z;

    /* 4. UPDATE UI */
    lv_label_set_text_fmt(temp_label, "Temp: %d.%d C (%d.%d F)", temp_int, temp_dec, f_int, f_dec);
    lv_label_set_text_fmt(humidity_label, "Humidity: %d.%d%%", hum_int, hum_dec);
    lv_label_set_text_fmt(pressure_label, "Pressure: %d.%d hPa", press_int, press_dec);
    lv_label_set_text_fmt(accel_label, "Accel: X:%d Y:%d Z:%d", ax_int, ay_int, az_int);
}

void scr_sensors_destroy(void)
{
    lv_obj_clean(ui_get_content_container());
    printk("Sensors screen destroyed\n");
}