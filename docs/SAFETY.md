# Safety and responsible use

ESP32 BLE Guardian is intended for passive observation and education.

## In scope

- Receiving BLE advertisements with the ESP32 BLE radio
- Viewing RSSI and optional advertised local names
- Logging locally for an authorized lab exercise
- Learning about BLE discovery and radio-environment variability

## Out of scope

- Jamming or generating intentional radio interference
- Deauthentication, disconnection, or denial-of-service behavior
- Flooding channels or disrupting nearby devices
- Capturing or publishing device identifiers or raw payloads for tracking

## Privacy

BLE names can reveal device models, owners, or usage patterns. Keep captures local, limit retention, and redact sensitive names before sharing. The starter firmware omits device addresses and raw advertisement payloads.

## Legal and operational note

Only conduct tests in environments where you have permission. Radio transmission and interference are regulated; this project is receive-only and should remain so.
