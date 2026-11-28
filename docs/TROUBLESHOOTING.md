# Troubleshooting

## PlatformIO cannot find the board

- Confirm the USB cable supports data.
- Check whether the board appears as a serial device.
- Install the correct USB-to-UART driver if required by your board.
- Verify the PlatformIO `board` identifier.

## Upload fails or times out

- Select the correct serial port.
- Close any other program using that port.
- Try a different USB port or cable.
- If your board requires it, hold BOOT while the uploader connects.

## Serial monitor is blank

- Set baud rate to 115200.
- Press the board's reset button.
- Confirm upload completed successfully.
- Check that the selected serial port belongs to the ESP32.

## Python monitor reports a serial error

Install the dependency:

```bash
python -m pip install -r requirements.txt
```

Then check the port name and permissions. Close PlatformIO's monitor before starting the Python monitor.

## No BLE advertisements appear

- Test near a device that is actively advertising BLE.
- Check with a BLE scanner app on a separate test device.
- Remember that many phones and accessories advertise intermittently or use privacy features.
- Try a short distance in an environment with fewer obstacles.

## Report a reproducible issue

Include:
- Exact ESP32 board model
- Operating system
- PlatformIO version
- Upload or build output
- Serial output with private device names removed
