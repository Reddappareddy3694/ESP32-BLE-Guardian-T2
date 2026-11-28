# ESP32 BLE Guardian

A passive Bluetooth Low Energy (BLE) discovery and signal-observation project for ESP32. It scans nearby BLE advertisements, reports signal strength (RSSI), and streams privacy-conscious JSON events over USB serial.

> **Scope:** receive-only BLE observation. This project does not transmit interference, jam radio channels, deauthenticate devices, or interrupt wireless connections. Use it only where you have permission to observe the environment.

## Features

- Passive BLE advertisement scanning using the ESP32's built-in Bluetooth radio
- RSSI reporting to compare relative signal strength
- Serial JSON output for logging and analysis
- Optional Python serial monitor with JSON Lines logging
- Configurable scan interval and window
- No connection attempts and no advertisement payload dumping

## Hardware

**Required**
- ESP32 development board with BLE support
- USB data cable
- Computer with PlatformIO or Arduino-compatible tooling

**Optional**
- 0.96-inch I2C OLED (not required by the reference firmware)
- Status LED and current-limiting resistor

The firmware uses the ESP32's integrated BLE radio. An nRF24L01+ module is not required for BLE scanning; it is a separate 2.4 GHz transceiver and is not used by this firmware.

## Repository layout

```text
firmware/src/main.cpp     ESP32 passive BLE scanner
tools/serial_monitor.py   Serial JSON viewer and JSONL logger
docs/                    Architecture, hardware and safety notes
platformio.ini            PlatformIO build configuration
requirements.txt          Python tool dependencies
```

## Build and flash

1. Install [Visual Studio Code](https://code.visualstudio.com/) and the PlatformIO IDE extension, or install PlatformIO Core.
2. Connect the ESP32 by USB.
3. Open this repository in PlatformIO.
4. Select the environment matching your board (default: `esp32dev`).
5. Build and upload.

Command line:

```bash
pio run
pio run --target upload
pio device monitor --baud 115200
```

If your board uses a different ESP32 variant, update `board` in `platformio.ini`.

## Serial output

Each detected advertisement is emitted as one JSON line:

```json
{"type":"ble_advertisement","rssi":-67,"name":"Example","has_name":true,"timestamp_ms":12345}
```

Device addresses and raw advertisement payloads are intentionally omitted. BLE names may still identify a device, so treat logs as potentially sensitive.

## Python serial monitor

Install dependencies:

```bash
python -m pip install -r requirements.txt
```

Run (replace the port with the one shown by your operating system):

```bash
python tools/serial_monitor.py --port COM5
```

Linux example:

```bash
python tools/serial_monitor.py --port /dev/ttyUSB0
```

Save received JSON lines:

```bash
python tools/serial_monitor.py --port COM5 --log captures/session.jsonl
```

## Configuration

Edit the constants near the top of `firmware/src/main.cpp`:

- `SCAN_INTERVAL`: scan interval in BLE units (0.625 ms)
- `SCAN_WINDOW`: scan window in BLE units; must not exceed interval
- `REPORT_EVERY_MS`: periodic status message interval

## Responsible use

- Observe only devices and environments you are authorized to test.
- Do not attempt to identify, track, or profile people.
- Do not publish logs containing personal or sensitive device names.
- Do not modify this project to interfere with third-party communications.

See [docs/SAFETY.md](docs/SAFETY.md), [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), and [docs/HARDWARE.md](docs/HARDWARE.md).

## References

- [Espressif Arduino-ESP32](https://github.com/espressif/arduino-esp32)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [PlatformIO ESP32 platform](https://docs.platformio.org/en/latest/platforms/espressif32.html)

## License

MIT. See [LICENSE](LICENSE).
