#include "time_state.h"

static time_state_t shared_time = {
    .hours = 10,
    .minutes = 36,
    .seconds = 0,
    .day = 25,
    .month = 12,
    .year = 25,
    .day_of_week = 4
};

static const char *days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
static const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

time_state_t *time_state_get(void)
{
    return &shared_time;
}

void time_state_tick(void)
{
    shared_time.seconds++;
    if (shared_time.seconds >= 60) {
        shared_time.seconds = 0;
        shared_time.minutes++;
        if (shared_time.minutes >= 60) {
            shared_time.minutes = 0;
            shared_time.hours++;
            if (shared_time.hours >= 24) {
                shared_time.hours = 0;
                shared_time.day_of_week = (shared_time.day_of_week + 1) % 7;
                shared_time.day++;
            }
        }
    }
}

const char *time_state_get_day_name(int day_of_week)
{
    if (day_of_week >= 0 && day_of_week < 7) {
        return days[day_of_week];
    }
    return "???";
}

const char *time_state_get_month_name(int month)
{
    if (month >= 1 && month <= 12) {
        return months[month - 1];
    }
    return "???";
}