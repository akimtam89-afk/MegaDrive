# MegaDrive ESP32-CYD

Target board: ESP32-2432S028 (CYD), ESP32, 4 MB flash, no PSRAM.
ESP-IDF version used during initial setup: 5.5.6.

## Current status

The `esp32-cyd` branch currently contains an ESP-IDF TFT test platform and an SD ROM browser.
It is **not yet a Mega Drive emulator**: the 68000/Z80 execution scheduler, ROM cache, VDP-to-TFT output path, audio output, and game controls are not integrated.

## Wiring used by the current SD browser

### ILI9341 TFT (SPI2)

- MOSI: GPIO13
- SCLK: GPIO14
- CS: GPIO15
- DC: GPIO2
- Backlight: GPIO21

The tested landscape MADCTL setting is retained in `main/main.c`.

### microSD (SPI3)

- MOSI: GPIO23
- MISO: GPIO19
- SCLK: GPIO18
- CS: GPIO5

ROM files with the `.gen` extension must be placed in the root of a FAT-formatted SD card.

## Build and flash (Windows CMD)

Open the ESP-IDF 5.5.6 Command Prompt, then run:

```cmd
cd /d C:\\MegaDrive\\gwenesis
idf.py set-target esp32
idf.py build
idf.py -p COM3 flash
idf.py -p COM3 monitor
```

Use the COM port assigned to your board if it is not COM3.

## Current ROM browser behavior

- Initializes the TFT.
- Mounts the SD card at `/sdcard`.
- Lists up to 32 `.gen` files in the card root (up to eight displayed at once).
- Accepts a game number from the serial monitor.
- Opens the selected ROM and reads its first 16 bytes.
- Does not execute the game yet.

## Important hardware constraint

This CYD board has no PSRAM. The upstream Gwenesis core reserves an 8 MiB ROM array, so the original whole-ROM loading method cannot be used. A bounded ROM cache and core memory-access refactor are required before game execution can be attempted.
