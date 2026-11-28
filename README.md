# ESP32 BLE Guardian

<p align="center">
  <strong>Passive BLE discovery • Signal observation • Local serial logging</strong><br>
  An ESP32-based wireless-environment learning project.
</p>

<p align="center">
  <img src="assets/hardware-front.jpg" alt="ESP32 BLE Guardian hardware front view" width="420">
</p>

> **Project scope:** ESP32 BLE Guardian is a receive-only learning and diagnostics tool. It listens for Bluetooth Low Energy advertisements and reports basic metadata and received signal strength (RSSI). It does not jam, interfere with, deauthenticate, or disconnect wireless devices.

## Contents

- [Overview](#overview)
- [Features](#features)
- [Hardware](#hardware)
- [Hardware gallery](#hardware-gallery)
- [Assembly and connections](#assembly-and-connections)
- [Firmware installation](#firmware-installation)
- [Using the serial monitor](#using-the-serial-monitor)
- [Project structure](#project-structure)
- [How it works](#how-it-works)
- [Troubleshooting](#troubleshooting)
- [Safety and privacy](#safety-and-privacy)
- [Roadmap](#roadmap)
- [Credits and references](#credits-and-references)

## Overview

ESP32 BLE Guardian explores how nearby BLE devices advertise their presence and how received signal strength changes with distance, obstacles, antenna orientation, and the surrounding radio environment.

The firmware uses the ESP32's built-in BLE radio with passive scanning. Events are printed as JSON over USB serial so they can be viewed in a terminal or saved locally for later analysis.

## Features

- Passive BLE advertisement scanning
- RSSI readings for relative signal observation
- Optional advertised local-name display
- JSON serial output at 115200 baud
- Python serial monitor with optional JSONL capture
- No BLE connection attempts
- No device address or raw advertisement-payload logging in the starter firmware

## Hardware

### Required components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 board with BLE support | 1 | BLE receiver and controller |
| USB data cable | 1 | Power, firmware upload and serial data |
| Computer | 1 | Build and monitor the project |

### Optional components

| Component | Purpose | Status |
|---|---|---|
| 0.96-inch I2C OLED | Local status display | Not implemented in starter firmware |
| LED and suitable resistor | Status indication | Optional future enhancement |
| Breadboard and jumper wires | Prototyping | Optional |

**About external RF modules:** nRF24L01+ modules are separate 2.4 GHz transceivers; they are not BLE receivers and are not used by the current firmware. The BLE scan is performed by the ESP32's integrated radio. Do not connect external modules based on assumed pinouts. Confirm your exact board and module before building any optional expansion.

See [Hardware guide](docs/HARDWARE.md) and [Bill of materials](docs/BOM.md).

## Hardware gallery

<p align="center">
  <img src="assets/hardware-front.jpg" alt="Hardware front view" width="420">
</p>
<p align="center"><em>Hardware reference photo — confirm the pictured board and modules before wiring.</em></p>

<p align="center">
  <img src="assets/hardware-detail.jpg" alt="Hardware detail view" width="420">
</p>
<p align="center"><em>Hardware detail reference.</em></p>

If these photos show a different hardware revision, update the captions and hardware notes to match the assembled device.

## Assembly and connections

### Starter assembly

1. Place the ESP32 board on a non-conductive surface.
2. Connect it to your computer using a USB data cable.
3. Identify the serial port assigned by your operating system.
4. Upload the firmware using the instructions below.
5. Open the serial monitor at **115200 baud**.

No external RF module, OLED, battery, or additional wiring is needed for the starter BLE scan.

### Pinout and wiring status

The current firmware uses only the ESP32 board and its integrated BLE radio. A board-specific wiring diagram is intentionally not published until the exact ESP32 model, PCB revision, and optional peripheral connections are confirmed.

## Firmware installation

### Option A — PlatformIO (recommended)

1. Install [Visual Studio Code](https://code.visualstudio.com/).
2. Install the **PlatformIO IDE** extension.
3. Clone or download this repository.
4. Open the repository folder in VS Code.
5. Connect your ESP32 using a USB data cable.
6. Check the board type in `platformio.ini`.
7. Build, then upload the firmware.

Terminal commands:

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

### Option B — PlatformIO Core

Install PlatformIO Core, open a terminal in the project directory, and run the same commands above.

### Board selection

The default environment is `esp32dev`. If your hardware is an ESP32-S2, ESP32-S3, ESP32-C3, or another variant, select the correct PlatformIO board identifier before building.

## Using the serial monitor

Install the Python dependency:

```bash
python -m pip install -r requirements.txt
```

Windows example:

```bash
python tools/serial_monitor.py --port COM5
```

Linux example:

```bash
python tools/serial_monitor.py --port /dev/ttyUSB0
```

Save a local JSON Lines log:

```bash
python tools/serial_monitor.py --port COM5 --log captures/session.jsonl
```

Example event:

```json
{"type":"ble_advertisement","rssi":-67,"has_name":true,"name":"Example","timestamp_ms":12345}
```

RSSI is affected by walls, reflections, antenna orientation, device transmit power and other environmental factors. It should not be treated as a precise distance measurement.

## Project structure

```text
firmware/
  src/main.cpp            ESP32 passive BLE scanner
tools/
  serial_monitor.py       Serial JSON viewer and JSONL logger
docs/
  ARCHITECTURE.md         System design and event flow
  HARDWARE.md             Hardware notes and assembly
  BOM.md                  Parts and purchasing checklist
  SAFETY.md               Responsible-use and privacy notes
platformio.ini            PlatformIO build configuration
requirements.txt          Python dependencies
```

## How it works

```text
Nearby BLE advertisers
        |
        v
ESP32 integrated BLE radio
        |
        v
Passive scan callback
        |
        v
Minimal JSON event
        |
        v
USB serial (115200 baud)
        |
        +---- Serial monitor
        |
        +---- Python tool ----> optional local JSONL log
```

More detail: [Architecture documentation](docs/ARCHITECTURE.md).

## Troubleshooting

| Problem | What to check |
|---|---|
| ESP32 not detected | Try a known data-capable USB cable and another USB port |
| No serial output | Select the correct port and set 115200 baud |
| Upload fails | Check board selection, USB driver and boot/upload procedure for your board |
| Build cannot find NimBLE | Allow PlatformIO to install dependencies; check internet access |
| No BLE events appear | Test near a known BLE advertiser and allow time for advertisements |
| Python says module not found | Run `python -m pip install -r requirements.txt` |

See [Troubleshooting notes](docs/TROUBLESHOOTING.md).

## Safety and privacy

- Use the scanner only in environments where you are authorized to observe BLE advertisements.
- Do not use the project to identify, track, or profile people.
- BLE local names may reveal personal information; keep logs private and delete them when no longer needed.
- Do not modify the project to jam, disrupt, deauthenticate, or disconnect third-party devices.
- This repository is a receive-only educational project.

Read [SAFETY.md](docs/SAFETY.md).

## Roadmap

- [x] Passive BLE scan prototype
- [x] RSSI and serial JSON events
- [x] Python serial monitor
- [ ] Confirm exact hardware model and revision
- [ ] Add verified board-specific wiring illustrations
- [ ] Optional OLED status interface
- [ ] Add sample screenshots from a real hardware test
- [ ] Validate firmware build on the target board

## Credits and references

This project is independently documented and implemented using public development resources:

- [Espressif Arduino-ESP32](https://github.com/espressif/arduino-esp32)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [PlatformIO ESP32 platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)

The repository linked as inspiration is credited for its broad hardware-project presentation approach. This project does not copy its firmware, diagrams, images, or documentation.

## License

Released under the [MIT License](LICENSE).
