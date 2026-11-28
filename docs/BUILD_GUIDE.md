# Assembly and build guide

This guide covers the safe starter configuration for ESP32 BLE Guardian. It intentionally avoids assuming a particular PCB revision or GPIO layout.

## Starter configuration

You need:
- One ESP32 development board with BLE support
- One USB data cable that supports data
- A computer with PlatformIO installed

### Connection

For the starter build, connect the ESP32 to the computer over USB. The same cable supplies power, uploads firmware, and carries serial output.

```text
Computer USB port  <---- USB data cable ---->  ESP32 development board
                                               |
                                               +-- integrated BLE radio
```

No external nRF24L01+ module is required. The scanner uses the ESP32's built-in BLE radio.

## Before assembling optional peripherals

1. Read the exact board's pinout.
2. Confirm the logic voltage and current limits.
3. Identify the OLED controller and I2C address before connecting it.
4. Check LED polarity and use a suitable current-limiting resistor.
5. Do not power high-current RF modules from a weak on-board regulator.

## nRF24L01+ clarification

Some visually similar ESP32 RF projects use nRF24L01+ PA/LNA modules. These modules are not BLE radios and are not part of this BLE scanning firmware. This repository does not provide wiring or firmware for RF interference.

## Hardware validation checklist

- [ ] Exact ESP32 board model recorded
- [ ] USB data connection confirmed
- [ ] Firmware uploads successfully
- [ ] Serial output visible at 115200 baud
- [ ] BLE advertisements observed from a permitted test device
- [ ] Optional peripherals individually checked against their datasheets

A board-specific wiring diagram should only be published after the exact board and peripheral revisions have been identified and physically checked.
