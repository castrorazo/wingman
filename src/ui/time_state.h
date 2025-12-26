#ifndef TIME_STATE_H
#define TIME_STATE_H

#include <stdint.h>

typedef struct {
    int hours;
    int minutes;
    int seconds;
    int day;
    int month;
    int year;
    int day_of_week;
} time_state_t;

time_state_t *time_state_get(void);
void time_state_tick(void);
const char *time_state_get_day_name(int day_of_week);
const char *time_state_get_month_name(int month);

#endif