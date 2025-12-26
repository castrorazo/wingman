#ifndef SENSORS_H
#define SENSORS_H

#include <stdbool.h>

/* Sensor data structure */
typedef struct {
    float temperature;
    float humidity;
    float pressure;
    float accel_x;
    float accel_y;
    float accel_z;
} sensor_data_t;

/* Initialize all sensors (call once at startup) */
bool sensors_init(void);

/* Read all sensors into data struct */
void sensors_read(sensor_data_t *data);

#endif