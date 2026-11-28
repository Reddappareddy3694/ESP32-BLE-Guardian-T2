#!/usr/bin/env python3
"""Display ESP32 BLE Guardian JSON serial events and optionally save JSONL."""
import argparse
import json
import sys
from pathlib import Path

import serial


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True, help="Serial port, e.g. COM5 or /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--log", type=Path, help="Optional JSON Lines output file")
    args = parser.parse_args()

    log_file = None
    try:
        if args.log:
            args.log.parent.mkdir(parents=True, exist_ok=True)
            log_file = args.log.open("a", encoding="utf-8")
        with serial.Serial(args.port, args.baud, timeout=1) as port:
            print(f"Listening on {args.port} at {args.baud} baud. Press Ctrl+C to stop.")
            while True:
                raw = port.readline()
                if not raw:
                    continue
                line = raw.decode("utf-8", errors="replace").strip()
                if not line:
                    continue
                try:
                    event = json.loads(line)
                    print(json.dumps(event, ensure_ascii=False))
                    if log_file:
                        log_file.write(json.dumps(event, ensure_ascii=False) + "\n")
                        log_file.flush()
                except json.JSONDecodeError:
                    print(f"[serial] {line}")
    except KeyboardInterrupt:
        print("\nStopped.")
    except serial.SerialException as exc:
        print(f"Serial error: {exc}", file=sys.stderr)
        return 2
    finally:
        if log_file:
            log_file.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
