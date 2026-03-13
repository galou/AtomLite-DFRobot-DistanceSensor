# Atom Lite DFRobot Distance Sensor

ESPHome firmware for an [M5Stack Atom Lite](https://docs.m5stack.com/en/core/ATOM%20Lite) with a [DFRobot SEN0492](https://www.dfrobot.com/product-2372.html) laser distance sensor (RS-485 version).

A local ESPHome external component reads the sensor's output via the [RS-485 module](https://docs.m5stack.com/en/atom/Atomic%20RS485%20Base) and exposes distance (in millimeters) and sensor status as Home Assistant entities.

## Hardware

- **M5Stack Atom Lite** (ESP32-PICO-D4, 240MHz, 4MB flash)
- **DFRobot SEN0492** TOF laser distance sensor
  - TX: GPIO19
  - RX: GPIO22
  - Baud rate: 115200

## Prerequisites

- [pixi](https://pixi.sh) package manager

## Building and Flashing

```bash
# Install dependencies
pixi install

# Compile firmware
pixi run compile

# Compile, upload and show logs (device connected via USB)
pixi run run

# Upload pre-compiled firmware
pixi run upload

# View device logs
pixi run logs

# Clean build artifacts
pixi run clean
```

## WiFi Setup

On first boot (or when no saved WiFi network is available), the device starts a captive portal AP. Connect to it with your phone or laptop, then configure your WiFi credentials through the portal. The credentials are saved and used on subsequent boots.

The AP and captive portal should be also started if the device fails to connect to the saved WiFi network (e.g. due to network not available), after 90 seconds. You can use it to reconfigure WiFi settings.

The Improv via serial is also supported for WiFi configuration. To use it, connect to the serial port (provided via USB) and use [ESPHome Web](https://web.esphome.io/) tool to change WiFi settings.

## Sensors

Once connected to WiFi and Home Assistant, the device exposes:

- **Distance** — measured distance in millimeters (from SEN0492 sensor)
- **Sensor status** — 0x07 (No Update), 0x00 (Valid), 0x01 (Sigma Fail), 0x02 (Signal Fail), 0x03 (Min Range Fail), 0x04 (Phase Fail), 0x05 (Hardware Fail)

Additional diagnostic sensors (WiFi signal, uptime, heap free, etc.) are also available.

## Web Server

The device runs a web server on port 80 (`http://<device-ip>/`). It provides:

- Sensor readings (distance, status)
- WiFi signal strength, IP address, SSID, and MAC address
- Device uptime
- Debug info (heap free, loop time, internal temperature)
- OTA firmware update capability

## Configuration

Main config: `atomlite-distance.yaml`

Shared packages in `packages/common/`: `wifi.yaml`, `uptime.yaml`, `debug.yaml`
