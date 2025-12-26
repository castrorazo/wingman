# WingMan Hub Project

A personal IoT dashboard built on the STM32L475 IoT Discovery board with touchscreen interface.

## Overview

PulseHub is an embedded personal hub featuring a touch-enabled graphical interface, sensor monitoring, Bluetooth media control, and UART communication. Built using Zephyr RTOS and LVGL graphics library.

## Hardware

- **Board**: STM32L475 IoT Discovery (B-L475E-IOT01A)
- **Display**: Adafruit 2.8" TFT Touch Shield v2 (320x240)

## Features

### 📊 Dashboard
- Real-time clock display (12-hour format with AM/PM)
- Temperature gauge visualization
- PWM-controlled brightness slider
- Date and day of week display

### 🔬 Sensors
- **HTS221**: Temperature & Humidity
- **LPS22HB**: Barometric Pressure
- **LSM6DSL**: Accelerometer & Gyroscope
- **LIS3MDL**: Magnetometer
- **VL53L0X**: Time-of-Flight Distance

### 🎵 Media Remote
- Bluetooth Low Energy (BLE) media control
- Play/Pause, Next, Previous track controls
- Pairs with smartphones and computers

### 💻 Terminal
- UART message display
- Color-coded messages:
  - 🔵 Blue: Incoming (RX)
  - ⚪ White: Outgoing (TX)
- Quick-send buttons for common commands

### ⚙️ Settings
- Manual time adjustment (Hours/Minutes)
- Simple button-based interface

### ℹ️ About
- System information display

## Navigation

Sidebar navigation with touch-enabled icons:
| Icon | Screen |
|------|--------|
| 🏠 | Dashboard |
| 👁️ | Sensors |
| 🔊 | Media Remote |
| ⌨️ | Terminal |
| ⚙️ | Settings |
| 📋 | About |

## Building

### Prerequisites
- Zephyr SDK
- West build tool

### Build Commands
```bash
cd app
west build -b disco_l475_iot1 --pristine
west flash
```

## Project Structure
```
app/
├── CMakeLists.txt
├── prj.conf
├── boards/
│   └── disco_l475_iot1.conf
└── src/
    ├── main.c
    ├── assets/
    │   ├── logo.c
    │   └── logo.h
    ├── ble/
    │   ├── media_remote.c
    │   └── media_remote.h
    ├── drivers/
    │   ├── sensors.c
    │   └── sensors.h
    └── ui/
        ├── ui_manager.c
        ├── ui_manager.h
        ├── time_state.c
        ├── time_state.h
        └── screens/
            ├── scr_dashboard.c/.h
            ├── scr_sensors.c/.h
            ├── scr_media.c/.h
            ├── scr_terminal.c/.h
            ├── scr_settings.c/.h
            └── scr_about.c/.h
```

## Technologies

- **RTOS**: Zephyr
- **Graphics**: LVGL
- **Connectivity**: Bluetooth Low Energy (BLE)
- **Language**: C

## License

MIT License
