#include "sensors.h"
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/printk.h>
#include <stdlib.h>

/* Sensor device pointers */
static const struct device *hts221;
static const struct device *lps22hb;
static const struct device *lsm6dsl;

static bool initialized = false;

bool sensors_init(void)
{
    if (initialized) {
        return true;
    }

    /* Get device handles */
    hts221 = DEVICE_DT_GET_ONE(st_hts221);
    lps22hb = DEVICE_DT_GET_ONE(st_lps22hb_press);
    lsm6dsl = DEVICE_DT_GET_ONE(st_lsm6dsl);

    /* Check readiness */
    if (!device_is_ready(hts221)) {
        printk("ERROR: HTS221 not ready\n");
        return false;
    }
    if (!device_is_ready(lps22hb)) {
        printk("ERROR: LPS22HB not ready\n");
        return false;
    }
    if (!device_is_ready(lsm6dsl)) {
        printk("ERROR: LSM6DSL not ready\n");
        return false;
    }

    printk("✓ All sensors initialized\n");
    initialized = true;
    return true;
}

void sensors_read(sensor_data_t *data)
{
    struct sensor_value val;
    struct sensor_value accel[3];

    if (!initialized) {
        return;
    }

    /* HTS221: Temperature + Humidity */
    sensor_sample_fetch(hts221);
    sensor_channel_get(hts221, SENSOR_CHAN_AMBIENT_TEMP, &val);
    // Subtract an offset (e.g., 6.5 degrees Celsius) to account for board heat (self-induced)
    float raw_temp = sensor_value_to_float(&val);
    data->temperature = raw_temp - 6.5f;

    sensor_channel_get(hts221, SENSOR_CHAN_HUMIDITY, &val);
    data->humidity = sensor_value_to_float(&val);

    /* LPS22HB: Pressure */
    sensor_sample_fetch(lps22hb);
    sensor_channel_get(lps22hb, SENSOR_CHAN_PRESS, &val);
    data->pressure = sensor_value_to_float(&val);

    /* LSM6DSL: Accelerometer */
    sensor_sample_fetch(lsm6dsl);
    sensor_channel_get(lsm6dsl, SENSOR_CHAN_ACCEL_X, &accel[0]);
    sensor_channel_get(lsm6dsl, SENSOR_CHAN_ACCEL_Y, &accel[1]);
    sensor_channel_get(lsm6dsl, SENSOR_CHAN_ACCEL_Z, &accel[2]);

    data->accel_x = sensor_value_to_float(&accel[0]);
    data->accel_y = sensor_value_to_float(&accel[1]);
    data->accel_z = sensor_value_to_float(&accel[2]);
}