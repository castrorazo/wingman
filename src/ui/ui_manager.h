#include <stdint.h>
#ifndef UI_MANAGER_H
#define UI_MANAGER_H


#include <lvgl.h>
#include <stdint.h>
/* Screen IDs */
typedef enum {
    SCREEN_DASHBOARD = 0,
    SCREEN_SENSORS,
    SCREEN_SETTINGS,
    SCREEN_TERMINAL,
    SCREEN_MEDIA,
    SCREEN_ABOUT,
    SCREEN_COUNT
} screen_id_t;

/* Initialize the UI system */
int ui_init(void);

/* Update UI (call from main loop) */
void ui_update(uint32_t tick_count);

/* Switch to a different screen */
void ui_switch_screen(screen_id_t screen);

/* Get the content container (screens add their widgets here) */
lv_obj_t *ui_get_content_container(void);

/* Apply consistent title style */
void ui_style_title(lv_obj_t *label);

#endif /* UI_MANAGER_H */