# Bruce Tools integration in nexaOS

Status: integration architecture and first application scaffold. This is not a claim that the upstream Bruce firmware has been fully ported or hardware-verified.

## Design

Bruce Tools is a normal nexaOS application. nexaOS owns the only Arduino setup()/loop(), scheduler, display, input router, storage services and hardware registry. Bruce-derived features are adapted behind nexaOS interfaces; the upstream Bruce firmware entry point and board-specific firmware main are not linked into the nexaOS application.

The upstream Bruce firmware is a complete firmware with its own setup()/loop(), global runtime state, display/input assumptions and main menu. It cannot safely be nested as a second application by simply linking its firmware main.

## Application lifecycle

1. Application Manager opens Bruce Tools.
2. Bruce Tools checks the Hardware Registry and lists available features.
3. onEvent receives nexaOS joystick/button events.
4. onUpdate performs non-blocking feature work.
5. onRender draws through the nexaOS Display Manager.
6. BACK calls onExit and returns to nexaOS Desktop.

Missing peripherals must be shown as unavailable and must never prevent nexaOS from booting.

## Initial supported feature scope

- Wi-Fi scan and connection diagnostics.
- BLE discovery and advertising metadata.
- IR receive/transmit for user-owned devices and supplied codes.
- NFC tag detection and permitted public/NDEF reads on owned test tags.
- CC1101 and NRF24L01+ module detection, SPI checks and controlled tests between owned lab devices.
- GPIO, I2C, SPI and UART diagnostics.
- microSD/LittleFS file manager and system logs.

Do not integrate jamming, credential theft, deauthentication, unauthorized interception, access-card cloning, or arbitrary malicious USB payload execution.

## Hardware profile

Target: ESP32-S3, planned 16 MB Flash / 8 MB PSRAM, TFT 240x320 and joystick. The upstream Bruce board profile named esp32-s3-n16r8-st7789v is only a reference: its wiring and touch-controller assumptions must not be copied until the exact user's board pinout is confirmed. Use NEXA SETUP and Pin Manager as the source of the actual GPIO map.

## Porting rules

- Keep one firmware setup()/loop(), owned by nexaOS.
- Do not link Bruce's original firmware main or conflicting board interface files.
- Port features incrementally behind adapters to nexaOS display/input/storage/hardware services.
- Add dependencies only when required by an enabled feature.
- Pin the upstream Bruce revision used for each port.
- Preserve upstream copyright headers, AGPL-3.0-or-later license and THIRD_PARTY notices; review each dependency license separately.
- Mark features NOT IMPLEMENTED, IN DEVELOPMENT, COMPILED, HARDWARE TESTED or VERIFIED. Compilation alone never means VERIFIED.

## Milestones

1. Establish nexaOS app/display/input interfaces.
2. Add Bruce Tools application shell and feature registry.
3. Port System Info and read-only Wi-Fi/BLE diagnostics.
4. Add IR, NFC, CC1101, NRF24 and storage features one at a time.
5. Build for the exact ESP32-S3 board profile.
6. Measure flash/RAM and verify each module on physical hardware.
