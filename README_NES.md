# Dendy / NES port for ESP32-2432S028 CYD

This branch is isolated from the Mega Drive work. The existing `esp32-cyd` branch is unchanged.

## Hardware target

- ESP32-2432S028 CYD, original ESP32-D0WD-V3, 4 MB flash, no PSRAM.
- ILI9341 TFT, 320x240 landscape; keep the proven orientation and MADCTL value from the existing CYD port.
- XPT2046 touch controller on the separate HSPI bus:
  - CLK GPIO25, MOSI GPIO32, MISO GPIO39, CS GPIO33, IRQ GPIO36.
- microSD on SPI3:
  - SCK GPIO18, MISO GPIO19, MOSI GPIO23, CS GPIO5.
- TFT pins remain: SCK GPIO14, MOSI GPIO13, CS GPIO15, DC GPIO2, BL GPIO21.

## Emulator core

Pinned Espressif `esp32-nesemu` source is included as a Git submodule at `components/esp32-nesemu`.
It contains the Nofrendo NES core and Espressif's original ESP32 port. The original port assumes a different TFT pinout and a PSX controller, so those hardware adapters must not be reused unchanged. We will provide CYD-specific display, touch and SD adapters.

Upstream project: https://github.com/espressif/esp32-nesemu
Pinned upstream commit: `693e378643dd4810665e52c0ec02bd9f64559c50`

## Development stages

1. Build the Nofrendo core with ESP-IDF 5.5.6 for the original ESP32.
2. Keep the proven CYD TFT and SD wiring; enumerate `.nes` ROMs from `/sdcard`.
3. Integrate XPT2046 touch on HSPI and implement virtual D-pad, A/B, Start/Select.
4. Run a first compatible mapper game and measure frame rate / heap.
5. Add battery-backed SRAM persistence, then investigate save states.
6. Add audio only after stable video and input.

## ROM storage constraint

The Espressif Nofrendo port expects a contiguous ROM image returned by `osd_getromdata()` and the original demo stores it in a dedicated flash partition mapped with `esp_partition_mmap`. The CYD has no PSRAM and only 4 MB flash, so the CYD port must preserve the SD browser but stage the selected ROM into a dedicated data partition before starting the core. The partition layout and maximum supported ROM size must be calculated against the actual firmware size; do not assume every NES ROM fits. A direct SD page cache is not a drop-in replacement because Nofrendo expects contiguous PRG/CHR ROM pointers.

## Important

- This branch is a work-in-progress port, not yet a playable firmware.
- Do not flash until the ESP-IDF build succeeds and the board-specific display/SD/touch adapters are verified.
- Nofrendo carries its upstream license notices. Preserve them in redistributed builds.
