# Dendy / NES port for ESP32-2432S028 CYD

This branch is isolated from the Mega Drive work. The existing `esp32-cyd` branch is unchanged.

## Hardware target

- ESP32-2432S028 CYD, original ESP32-D0WD-V3, 4 MB flash, no PSRAM.
- ILI9341 TFT, 320x240 landscape; keep the proven orientation and MADCTL value from the existing CYD port.
- XPT2046 touch controller:
  - CLK GPIO25, MOSI GPIO32, MISO GPIO39, CS GPIO33, IRQ GPIO36.
- microSD on SPI3:
  - SCK GPIO18, MISO GPIO19, MOSI GPIO23, CS GPIO5.
- TFT pins:
  - SCK GPIO14, MOSI GPIO13, CS GPIO15, DC GPIO2, BL GPIO21.

## Emulator core selected

Pinned upstream source: [Espressif esp32-nesemu](https://github.com/espressif/esp32-nesemu), commit `693e378643dd4810665e52c0ec02bd9f64559c50`.
The repository is included as a Git submodule at `components/esp32-nesemu`. It contains the Nofrendo C core and an ESP32 proof-of-concept port.

Important upstream limitations discovered during source review:

1. The upstream project uses the legacy ESP-IDF Make build (`project.mk`) and `component.mk`, not the CMake build used by this repository and ESP-IDF 5.5.6. A CMake component definition and platform adaptation are required.
2. The upstream display driver assumes a different pinout and uses direct low-level SPI register access. It must not be used unchanged; the CYD's already-working ILI9341 driver must remain authoritative.
3. The upstream controller adapter is for a PS1/PS2 gamepad. It will be replaced with XPT2046 touch input.
4. The upstream ROM loader expects a contiguous mapped ROM image. The selected `.nes` file will be staged from SD to a dedicated Flash data partition, then memory-mapped. The available Flash partition size will cap supported ROM size; this must be calculated against the final application size.
5. The upstream ROM cleanup calls `free()` on ROM pointers that refer to the mapped Flash image. That is invalid and must be corrected before adding game exit/reload.
6. The upstream save filename adapter is a stub. Battery-backed SRAM persistence needs a CYD-specific `.sav` file implementation.
7. The upstream proof-of-concept was tested against a 2016 ESP-IDF revision, not ESP-IDF 5.5.6. Compilation and runtime compatibility are not yet established.

## CYD bus plan

The board already uses both available general-purpose SPI hosts: SPI2 for the TFT and SPI3 for the SD card. The touch controller is wired to separate GPIOs, so it cannot be given a third hardware SPI host. The practical first implementation is software/bit-banged XPT2046 access on GPIO25/32/39/33, leaving the SD card on SPI3 and TFT on SPI2.

## Development stages

1. Create a modern ESP-IDF 5.5.6 CMake component for Nofrendo and get a clean build on the original ESP32 target.
2. Preserve the existing CYD TFT and SD initialization; enumerate `.nes` ROMs from `/sdcard`.
3. Stage a selected ROM in Flash and start the Nofrendo core.
4. Replace the PSX input adapter with XPT2046 touch: menu selection and virtual D-pad, A/B, Start/Select.
5. Test a simple mapper-0 game, then expand mapper coverage and measure frame rate / free heap.
6. Add battery-backed SRAM persistence to SD.
7. Investigate full save states separately; do not treat SRAM saves as save states.
8. Add audio only after stable video and touch input.

## Current status

This branch is a work-in-progress integration scaffold, not a playable firmware. The Nofrendo source is pinned but is not yet compiled into the ESP-IDF 5.5.6 application. Do not flash this branch until the CMake port builds successfully and the CYD display/SD/touch adapters are verified.

Nofrendo's original source carries its own GPL license notices; Espressif's platform adapter carries Apache-2.0 notices. Preserve both sets of notices in redistributed builds.
