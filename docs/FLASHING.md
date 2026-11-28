# Firmware flashing guide

## 1. Install PlatformIO

Install Visual Studio Code and the PlatformIO IDE extension, or install PlatformIO Core using its official installation instructions.

## 2. Open the project

Open the repository folder in Visual Studio Code. PlatformIO reads the environment from `platformio.ini`.

Default environment:
- Environment: `esp32dev`
- Framework: Arduino
- Serial speed: 115200 baud

If your board is not a generic ESP32 DevKit, change the `board` value to the matching PlatformIO board identifier.

## 3. Connect the board

Use a USB cable that supports data. Check the operating system's device manager or serial-device list to identify the port.

## 4. Build

```bash
pio run
```

## 5. Upload

```bash
pio run --target upload
```

If upload cannot start, confirm the correct port and board. Some boards require the BOOT button to be held while the bootloader connects.

## 6. Open serial monitor

```bash
pio device monitor --baud 115200
```

You should see a startup status event followed by BLE advertisement events when nearby devices advertise.

## 7. Optional Python monitor

```bash
python -m pip install -r requirements.txt
python tools/serial_monitor.py --port COM5
```

Replace `COM5` with the actual port. On Linux, a common form is `/dev/ttyUSB0`.

## Notes

- Close other serial monitors before opening the same port.
- Do not assume every BLE device advertises continuously.
- Firmware has not been verified on every ESP32 board variant. Record your board model when reporting build issues.
