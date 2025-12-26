# SPDX-License-Identifier: Apache-2.0

set(SHIELD adafruit_2_8_tft_touch_v2)

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(embsys-castro-testing)

target_sources(app PRIVATE src/counter.c)
target_sources(app PRIVATE
    src/main.c
    src/ui/ui_manager.c
    src/drivers/sensors.c
    src/ble/media_remote.c
    src/ui/screens/scr_dashboard.c
    src/ui/screens/scr_sensors.c
    src/ui/screens/scr_settings.c
    src/ui/screens/scr_about.c
    src/ui/screens/scr_media.c
    src/ui/time_state.c
    src/ui/screens/scr_terminal.c
    src/assets/logo.c
)

# Add custom linker section to relocate framebuffers to SRAM2
zephyr_linker_sources_ifdef(CONFIG_LV_Z_VBD_CUSTOM_SECTION
  SECTIONS dc_ram.ld)
