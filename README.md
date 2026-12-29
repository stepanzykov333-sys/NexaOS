# nexaOS

**nexaOS** is a modular, experimental firmware project for the **ESP32-S3 N16R8** (16 MB flash, 8 MB PSRAM). The goal is to provide a small, extensible device environment with a consistent application lifecycle, hardware abstractions, first-boot setup, and display-aware user interfaces.

> **Project status:** early foundation / active development. This repository is not yet a complete, flash-ready firmware. Hardware-dependent features must be validated on the target board.

## Target hardware

- MCU: ESP32-S3
- Memory target: 16 MB flash, 8 MB PSRAM
- Main display target: 240×320 TFT
- Secondary display target: 0.96-inch 128×64 OLED
- Input: analog/digital joystick, with a button-only configuration as an alternative
- Optional peripherals: microSD, IR, PN532 NFC, CC1101, nRF24, and other modules

Pin assignments depend on the exact board and attached peripherals. **Do not assume a generic ESP32-S3 pinout.** Confirm the schematic and avoid flash/PSRAM-reserved pins before wiring.

## Product direction

### Display modes

- **TFT:** graphical interface for menus and applications.
- **128×64 OLED:** compact text interface; avoid trying to squeeze the full graphical layout onto the small display.
- Display detection and orientation selection belong to the first-boot setup flow. Automatic detection may require a known controller profile or user confirmation.

### First-boot setup

The planned setup wizard will guide the user through:

1. Selecting joystick or button input.
2. Calibrating joystick axes and identifying directions / OK / Back.
3. Assigning and validating GPIO pins, with a manual Pin Manager fallback.
4. Selecting a display profile, orientation, and UI mode.
5. Running hardware diagnostics and saving configuration in NVS.

Automatic GPIO discovery is limited: firmware can probe only electrically safe, explicitly supported pins and cannot infer every board's wiring reliably. The wizard must never drive unknown pins blindly.

### Boot diagnostics

The boot sequence is intended to show concise status lines, for example:

```text
nexaOS boot
Display       [OK]
Input         [OK]
NVS           [OK]
microSD       [..] not installed
Optional RF   [..] not detected
Setup         [OK]
```

Status meanings:
- `[OK]` — detected and initialized.
- `[ER]` — initialization failed or hardware error.
- `[..]` — optional hardware not installed / not configured.

## Planned architecture

The codebase is organized around small modules with explicit interfaces:

| Area | Responsibility |
| --- | --- |
| `core/` | Application lifecycle, services, event routing |
| `boot/` | Startup sequence and diagnostics |
| `display/` | TFT/OLED abstraction and UI mode selection |
| `input/` | Joystick and button input |
| `setup/` | First-boot wizard and calibration |
| `hardware/` | Peripheral interfaces and board profiles |
| `storage/` | NVS settings and optional filesystem |
| `apps/` | Built-in applications |
| `compatibility/` | Carefully scoped compatibility layers |

The exact source layout and build system may evolve as the foundation is implemented. Public interfaces should remain hardware-independent where practical, with ESP32-specific implementations behind them.

## Bruce integration

Bruce is intended to be an **application within nexaOS**, not a second firmware whose global `setup()` and `loop()` take over the device. Integration should use nexaOS application lifecycle, display, input, and hardware services.

Upstream project: [Bruce firmware](https://github.com/BruceDevices/firmware)

Bruce is licensed under **AGPL-3.0-or-later**. Any copied or adapted Bruce code must retain applicable copyright and license notices, identify modifications, and comply with source-availability obligations when distributing covered binaries. Dependencies may have separate licenses; review their notices individually.

The intended initial scope is device-owner diagnostics and legitimate lab tooling: Wi-Fi scanning and own-network connectivity, BLE discovery, IR control of owned devices using known codes, NFC/NDEF testing with permitted tags, peripheral diagnostics, GPIO checks, and file management. Features intended for credential theft, unauthorized access, interference, or covert disruption are out of scope.

## Build and test

The target firmware build is being established. Before compiling for hardware:

1. Install the ESP32 Arduino core or PlatformIO Espressif32 platform.
2. Confirm the exact board variant and flash/PSRAM settings.
3. Add the board-specific display and input drivers.
4. Verify the pin map against the board schematic.
5. Build and test on the actual hardware.

Host-side tests should be used for hardware-independent C++ modules where possible. A successful host compile does **not** prove that a board driver or peripheral works on the ESP32-S3.

## Development principles

- Keep hardware access behind interfaces.
- Keep optional peripherals optional; absence should not prevent boot.
- Persist user configuration in NVS with versioning and safe defaults.
- Make the OLED interface text-first and low-memory.
- Never claim hardware support until it has been tested on the target.
- Keep third-party licenses and notices with redistributed code.

## Roadmap

- [ ] Establish the core application lifecycle and service interfaces.
- [ ] Add ESP32-S3 board profile and validated memory/build configuration.
- [ ] Implement TFT and OLED display backends.
- [ ] Implement joystick and button input backends.
- [ ] Add first-boot setup, calibration, and persistent settings.
- [ ] Add safe GPIO Pin Manager and boot diagnostics.
- [ ] Add storage and optional peripheral detection.
- [ ] Integrate Bruce application shell, then port compatible features incrementally.
- [ ] Add CI / host compile tests and hardware test records.

## Contributing

Changes should be small and buildable. Document the board, wiring, library versions, and test method for hardware-dependent contributions. Do not commit credentials, Wi-Fi passwords, private keys, or device-specific secrets.

## License

The license for original nexaOS code should be stated in the repository's `LICENSE` file. Third-party components retain their own licenses; see the relevant notices and upstream projects. Do not assume that all dependencies share the nexaOS license.
