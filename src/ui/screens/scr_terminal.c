#include "scr_terminal.h"
#include "../ui_manager.h"
#include <zephyr/sys/printk.h>
#include <string.h>
#include <stdio.h>

#define MAX_LOG_LINES 8
#define MAX_LINE_LEN  32

static lv_obj_t *log_label;
static char log_buffer[MAX_LOG_LINES][MAX_LINE_LEN];
static bool log_is_rx[MAX_LOG_LINES];  /* true = RX (blue), false = TX (white) */
static int log_count = 0;

static void rebuild_log_display(void)
{
    if (log_label == NULL) return;
    
    static char display_buf[512];
    display_buf[0] = '\0';
    
    for (int i = 0; i < log_count; i++) {
        if (log_is_rx[i]) {
            strcat(display_buf, "#0080FF ");  /* Blue for RX */
        } else {
            strcat(display_buf, "#FFFFFF ");  /* White for TX */
        }
        strcat(display_buf, log_buffer[i]);
        strcat(display_buf, "#\n");
    }
    
    lv_label_set_text(log_label, display_buf);
}

static void add_log_line(const char *text, bool is_rx)
{
    /* Shift lines up if buffer full */
    if (log_count >= MAX_LOG_LINES) {
        for (int i = 0; i < MAX_LOG_LINES - 1; i++) {
            strncpy(log_buffer[i], log_buffer[i + 1], MAX_LINE_LEN - 1);
            log_is_rx[i] = log_is_rx[i + 1];
        }
        log_count = MAX_LOG_LINES - 1;
    }
    
    /* Add new line */
    strncpy(log_buffer[log_count], text, MAX_LINE_LEN - 1);
    log_buffer[log_count][MAX_LINE_LEN - 1] = '\0';
    log_is_rx[log_count] = is_rx;
    log_count++;
    
    rebuild_log_display();
}

void scr_terminal_add_rx(const char *text)
{
    add_log_line(text, true);
    printk("UART RX: %s\n", text);
}

void scr_terminal_add_tx(const char *text)
{
    add_log_line(text, false);
    printk("UART TX: %s\n", text);
}

/* Test buttons to simulate messages */
static void send_hello_cb(lv_event_t *e)
{
    scr_terminal_add_tx("Hello!");
}

static void send_ping_cb(lv_event_t *e)
{
    scr_terminal_add_tx("PING");
}

static void fake_rx_cb(lv_event_t *e)
{
    scr_terminal_add_rx("Response OK");
}

void scr_terminal_create(lv_obj_t *parent)
{
    printk("Terminal create START\n");
    
    /* Title */
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, LV_SYMBOL_KEYBOARD " Terminal");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 0);
    ui_style_title(title);

    /* Log display area */
    log_label = lv_label_create(parent);
    lv_label_set_recolor(log_label, true);  /* Enable color codes */
    lv_label_set_text(log_label, "");
    lv_obj_set_size(log_label, 240, 120);
    lv_obj_align(log_label, LV_ALIGN_TOP_LEFT, 0, 35);
    lv_obj_set_style_text_color(log_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    
    /* Rebuild display with existing log */
    rebuild_log_display();

    /* Send Hello button */
    lv_obj_t *hello_btn = lv_btn_create(parent);
    lv_obj_set_size(hello_btn, 70, 35);
    lv_obj_align(hello_btn, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_add_event_cb(hello_btn, send_hello_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *hello_lbl = lv_label_create(hello_btn);
    lv_label_set_text(hello_lbl, "Hello");
    lv_obj_center(hello_lbl);

    /* Send Ping button */
    lv_obj_t *ping_btn = lv_btn_create(parent);
    lv_obj_set_size(ping_btn, 70, 35);
    lv_obj_align(ping_btn, LV_ALIGN_BOTTOM_MID, -10, 0);
    lv_obj_add_event_cb(ping_btn, send_ping_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *ping_lbl = lv_label_create(ping_btn);
    lv_label_set_text(ping_lbl, "Ping");
    lv_obj_center(ping_lbl);

    /* Fake RX button (for testing) */
    lv_obj_t *rx_btn = lv_btn_create(parent);
    lv_obj_set_size(rx_btn, 70, 35);
    lv_obj_align(rx_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_add_event_cb(rx_btn, fake_rx_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_set_style_bg_color(rx_btn, lv_color_hex(0x0066AA), LV_PART_MAIN);
    lv_obj_t *rx_lbl = lv_label_create(rx_btn);
    lv_label_set_text(rx_lbl, "Fake RX");
    lv_obj_center(rx_lbl);

    printk("Terminal screen created\n");
}

void scr_terminal_update(uint32_t tick_count)
{
    /* Could poll UART here if needed */
}

void scr_terminal_destroy(void)
{
    log_label = NULL;
    lv_obj_clean(ui_get_content_container());
    printk("Terminal screen destroyed\n");
}