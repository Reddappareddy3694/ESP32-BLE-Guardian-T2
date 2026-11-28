# PCB and enclosure notes

## Current status

The current release is a starter firmware and documentation project. A verified custom PCB design, production-ready schematic, and 3D enclosure are not included yet.

The reference hardware photos are useful for documenting the physical build, but a photo alone is not sufficient to infer net connections, component values, antenna feed routing, or board dimensions.

## Design documentation planned

Once the exact hardware revision is confirmed, this folder can be expanded with:
- A labelled top-side and underside photo
- A dimensioned board outline
- A schematic for the supported, non-interfering peripherals
- A connector and pinout table
- A 3D enclosure model and print settings, if one is designed
- Assembly photos showing each verified step

## Design constraints

- Keep antenna and RF-module details tied to the exact module datasheet.
- Check ESP32 board dimensions and connector clearance before designing an enclosure.
- Confirm battery chemistry, protection, charging module and current draw before publishing battery wiring.
- Do not publish guessed pin maps or component values.

## nRF24L01+ modules

The nRF24L01+ is a separate 2.4 GHz transceiver and is not used by the BLE Guardian firmware. This project does not document an RF-disruption circuit or provide an interference-oriented PCB layout.
