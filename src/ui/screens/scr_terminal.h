#ifndef SCR_TERMINAL_H
#define SCR_TERMINAL_H

#include <lvgl.h>

void scr_terminal_create(lv_obj_t *parent);
void scr_terminal_update(uint32_t tick_count);
void scr_terminal_destroy(void);

/* Call this from UART RX handler to display incoming data */
void scr_terminal_add_rx(const char *text);

/* Call this when sending data to show outgoing */
void scr_terminal_add_tx(const char *text);

#endif