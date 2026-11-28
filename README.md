# ESP32 BLE Guardian

<p align="center">
  <strong>ESP32 • BLE discovery • RF environment observation</strong><br>
  A practical, receive-only wireless diagnostics and learning project.
</p>

<p align="center">
  <img src="assets/hardware-front.jpg" alt="Project hardware front view" width="420">
</p>

> **Important:** This is a passive monitoring and educational project. It does not jam, flood, deauthenticate, disrupt, or disconnect wireless devices. Use it only in environments where you are authorized to observe.

## Project overview

ESP32 BLE Guardian is designed around an ESP32 development board and a simple host-side serial monitor. It listens for nearby Bluetooth Low Energy (BLE) advertisements, reports received signal strength (RSSI), and emits structured JSON events over USB serial.

The repository is organized as a hardware-oriented project guide: component overview, assembly notes, firmware setup, operating instructions, documentation, and a hardware gallery. The supplied starter firmware uses the ESP32's integrated BLE radio. The nRF24L01+ modules sometimes found in similar ESP32 RF builds are separate 2.4 GHz transceivers and are **not used by this BLE scanner**.

## Project sections

| Section | What you'll find |
|---|---|
| [Hardware & parts](docs/HARDWARE.md) | Required parts, optional modules, compatibility notes |
| [Assembly guide](docs/BUILD_GUIDE.md) | Safe starter assembly and wiring overview |
| [Firmware installation](docs/FLASHING.md) | PlatformIO setup, build and upload |
| [Architecture](docs/ARCHITECTURE.md) | Data flow and event format |
| [PCB & enclosure notes](docs/PCB_AND_ENCLOSURE.md) | Layout planning and documentation status |
| [Troubleshooting](docs/TROUBLESHOOTING.md) | Common build and serial-port problems |
| [Safety & privacy](docs/SAFETY.md) | Receive-only scope and responsible use |
| [Hardware gallery](assets/README.md) | Project photos and image notes |

## Features

- Passive BLE advertisement scanning
- RSSI readings for relative signal-strength observation
- Optional advertised local-name display
- JSON event output over USB serial at 115200 baud
- Python serial monitor with optional JSONL logging
- No BLE connection attempts
- Device addresses and raw advertisement payloads omitted from output

## Hardware

### Starter build

| Component | Qty. | Purpose |
|---|---:|---|
| ESP32 development board with BLE support | 1 | BLE reception and event processing |
| USB data cable | 1 | Power, firmware upload and serial data |
| Computer | 1 | Build, flash and view scan events |

### Optional project additions

| Component | Purpose | Status |
|---|---|---|
| 0.96-inch I2C OLED | Local status and scan summary | Not enabled in starter firmware |
| Status LED + resistor | Visual status indication | GPIO must be selected for the exact board |
| Breadboard / prototype PCB | Physical assembly | Board-specific layout not yet validated |
| nRF24L01+ PA/LNA module(s) | Separate 2.4 GHz radio experiments | Not used for BLE scanning |

**Do not treat an nRF24L01+ module as a Bluetooth adapter.** BLE scanning in this project is performed by the ESP32's built-in BLE radio. No nRF24 wiring or transmission firmware is included.

## Hardware gallery

<p align="center">
  <img src="assets/hardware-front.jpg" alt="Hardware front view" width="420">
</p>
<p align="center"><em>Front view — see the assets folder for available original project photos.</em></p>

<p align="center">
  <img src="assets/hardware-detail.jpg" alt="Hardware detail view" width="420">
</p>
<p align="center"><em>Detail view.</em></p>

> Photos document the hardware provided with this project. They are not a verified schematic or a substitute for checking the exact board revision and pin labels.

## Assembly and connections

For the starter build, connect the ESP32 board to your computer using a USB data cable. No external RF module, OLED, battery, or custom PCB is required to run the supplied scanner.

Before adding optional hardware:
1. Identify the exact ESP32 board model and revision.
2. Confirm the pinout from the board manufacturer.
3. Check voltage and current requirements for each peripheral.
4. Do not connect a peripheral based only on wire color or physical connector position.

See the [assembly guide](docs/BUILD_GUIDE.md) and [hardware notes](docs/HARDWARE.md). Board-specific wiring diagrams will be added after the exact board and module revisions are confirmed.

## Firmware installation

### Requirements

- ESP32 development board with BLE support
- USB data cable
- Visual Studio Code with PlatformIO IDE, or PlatformIO Core
- Python 3.9+ (only for the optional host serial monitor)

### Build and upload

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

The default PlatformIO environment is `esp32dev`. If your board is a different ESP32 variant, update the board setting in `platformio.ini`.

See the complete [flashing guide](docs/FLASHING.md).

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

Save a local JSON Lines capture:

```bash
python tools/serial_monitor.py --port COM5 --log captures/session.jsonl
```

Each detected advertisement is emitted as a JSON line:

```json
{"type":"ble_advertisement","rssi":-67,"has_name":true,"name":"Example","timestamp_ms":12345}
```

BLE names can reveal information about nearby devices. Keep captures private and delete them when they are no longer needed.

## How it works

```text
Nearby BLE advertisements
          |
          v
ESP32 integrated BLE radio
     (passive scan)
          |
          v
NimBLE callback
          |
          v
Minimal JSON event
          |
          v
USB serial (115200 baud)
          |
          +------> Serial terminal
          |
          +------> Python monitor --> optional JSONL file
```

RSSI is affected by walls, reflections, antenna orientation, interference and device transmit power. It is a rough relative indicator—not a reliable distance measurement.

## Troubleshooting

- **Board not detected:** try a known data-capable USB cable and check the USB-UART driver for your board.
- **Upload fails:** verify the selected PlatformIO board and port; try holding BOOT during connection if your board requires it.
- **No serial output:** select 115200 baud and close other applications using the serial port.
- **Python cannot open the port:** confirm the port name and ensure the PlatformIO monitor is closed.
- **No BLE events:** test with a nearby BLE advertiser and remember that devices do not necessarily advertise continuously.

More detail: [Troubleshooting guide](docs/TROUBLESHOOTING.md).

## Safety and privacy

This project is receive-only. It is intended for learning how BLE advertisements and RSSI behave in a controlled environment. It must not be used to interfere with communications, track people, or collect identifiers without permission. See [SAFETY.md](docs/SAFETY.md).

## Roadmap

- [x] Passive BLE discovery firmware
- [x] JSON serial output
- [x] Python serial monitor and optional logging
- [x] Hardware and safety documentation
- [ ] Confirm exact ESP32 board and peripheral revisions
- [ ] Add verified board-specific wiring illustration
- [ ] Optional OLED status display
- [ ] Add original assembly and enclosure photographs
- [ ] Validate firmware build and operation on the owner's physical hardware

## Credits and references

This is an original project and documentation set. The repository's organization is inspired by the way hardware projects publish build information, parts lists, galleries, and flashing guides. No code, images, or proprietary firmware are copied from the reference project.

- [Espressif Arduino-ESP32](https://github.com/espressif/arduino-esp32)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [PlatformIO ESP32 platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)
- [Reference project: ESP32-BlueJammer](https://github.com/EmenstaNougat/ESP32-BlueJammer)

## License

MIT — see [LICENSE](LICENSE).
