# Architecture

## Data flow

```text
Nearby BLE advertisers
        |
        v
ESP32 integrated BLE radio (passive scan)
        |
        v
NimBLE-Arduino callback
        |
        v
Privacy-conscious JSON event
        |
        v
USB serial at 115200 baud
        |
        +--> Serial Monitor
        |
        +--> tools/serial_monitor.py --> optional JSONL log
```

## Design decisions

- **Passive scanning:** active scan requests are disabled; the firmware listens for advertisements and does not initiate BLE connections.
- **Minimal collection:** device addresses and raw advertising payloads are not printed.
- **Local processing:** events are emitted over USB serial; the firmware does not upload data to a server.
- **RSSI:** received signal strength is a rough, environment-dependent indicator, not a precise distance measurement.

## Event schema

Advertisement event fields: `type`, `rssi`, `has_name`, `name`, and `timestamp_ms`.

Status and heartbeat events are simple JSON objects with a `type` and `state`.
