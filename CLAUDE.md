# Marine-Displays (fork: petermoak/Marine-Displays)

Firmware for ESP32-S3 round and square gauge displays showing SignalK data on the boat network (192.168.34.x). This is Peter's fork of Boatingwiththebaileys/Marine-Displays. Upstream is the original author's repo; keep that in mind before changing shared files.

## Layout
- One PlatformIO project per display, each in its own folder (`ESP32-S3_Square_Display`, `ESP32-S3_1.75in_AMOLED_Round_Display`, `ESP32-S3_2.1in_IPS_LCD_Round_Display`, etc.). Open the **inner project folder** (the one containing `platformio.ini`) in VS Code, not the repo root.
- Shared at repo root: `inject_version.py`, `version.h`, `tools/`, `assets/`.
- Peter's two displays: the 4" square (`ESP32-S3_Square_Display`, env `waveshare_square`) and the 1.75" round AMOLED (`ESP32-S3_1.75in_AMOLED_Round_Display`, env `waveshare_amoled_175_round`). Confirm with Peter which folder is the 4" one before editing.

## Branches
- Never commit to `main`. Work on a feature branch (the AMOLED port is on `amoled-1.75-round`).
- Peter merges to `main` himself when a version is known good.

## Build and flash (done on the Mac with PlatformIO)
- Build: `pio run -e <env>` from the project folder. Firmware: `.pio/build/<env>/firmware.bin`.
- USB upload to the AMOLED board: unplug, hold BOOT, plug in, release BOOT, upload, then replug without BOOT. The board has BOOT and PWR buttons only, no RESET.
- OTA: the device serves `/update`. `OtaGuard` checks `OTA_BOARD_ID` (default `"waveshare-esp32-s3-touch-lcd-2.1"`, shared with the 2.1" project). Only upload firmware built from the matching project. Changing the tag needs one more USB flash.

## AMOLED 1.75" round: facts that bit us
- Panel CO5300 QSPI 466x466, touch CST9217 (I2C 0x5A), 16 MB flash, 8 MB OPI PSRAM.
- Library pins that matter: `moononournation/GFX Library for Arduino@1.5.9` (1.6.x breaks on Arduino core 2.0.17), SensorLib 0.3.x, LVGL 8.4.0, platform espressif32@^6.9.0.
- UI is built at 480x480 and cropped 7 px per side to the panel; `rounder_cb` keeps flush windows aligned. Don't change the logical size without redoing the crop code in `Display_ST7701.cpp` and `Touch_CST9217.cpp`.
- The TCA9554 expander pins go to RTC/PMIC/IMU interrupts. Never drive them as outputs (`TCA9554PWR.h` is a no-op stub on purpose).
- Backgrounds and icons are read from the SD card `/assets` (FAT32, 32 GB or smaller) and the card must stay inserted. Built-in solid colours are stored as `color:RRGGBB` in `background_path` and need no SD card.

## Rules
- Keep `LICENSE.md` (PolyForm Noncommercial 1.0.0) and the Required Notice intact.
- Pin library versions in `platformio.ini`; don't use unpinned `@^` ranges for display drivers.
- Before declaring something working, build it. If a board is attached, flash and check the serial log.
- Commit messages: short, imperative. Don't commit `.pio/`, `.DS_Store`, or SD card contents.
