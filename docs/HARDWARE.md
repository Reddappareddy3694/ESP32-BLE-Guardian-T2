# Hardware guide

## Required parts

| Part | Purpose |
|---|---|
| ESP32 development board with BLE | BLE reception and event processing |
| USB data cable | Power, programming and serial output |
| Computer | Build, flash and view events |

## Optional additions

| Part | Purpose | Notes |
|---|---|---|
| 0.96-inch I2C OLED | Local status display | Not used by the starter firmware |
| LED + suitable resistor | Visual status indicator | Choose a GPIO appropriate for your exact board |
| Breadboard and jumper wires | Prototyping | Check board pinout before wiring |

## Important note about nRF24L01+

The reference hardware may include one or more nRF24L01+ PA/LNA radio modules. They are not required by this BLE scanner and are not connected in the supplied firmware. The ESP32's integrated BLE radio performs the BLE scan. Do not assume an nRF24L01+ is a drop-in Bluetooth adapter.

## Wiring

For the starter build, connect only the ESP32 to the computer using a USB data cable. No external radio module or display is required.

Before adding optional peripherals:
1. Identify the exact ESP32 board variant.
2. Check its official pinout and voltage limits.
3. Use 3.3 V logic where required.
4. Avoid powering PA/LNA modules from an overloaded 3.3 V regulator.

No board-specific pin mapping is published here because the exact ESP32 variant and peripheral wiring have not yet been confirmed.
