Marine Display - 1.75" AMOLED round (Waveshare ESP32-S3-Touch-AMOLED-1.75)
============================================================================

Port of the 2.1" round display firmware to the Waveshare ESP32-S3-Touch-AMOLED-1.75
(466x466 CO5300 QSPI AMOLED, CST9217 touch, native USB-C).
Status: running on the author's board (display, WiFi, web setup and OTA update confirmed).
Touch, SD card assets and long-term behaviour are less tested.

What differs from the 2.1" build
- Display: CO5300 over QSPI (GFX Library for Arduino 1.5.9) instead of an ST7701 RGB panel.
  Files keep their old names (Display_ST7701.*) so the rest of the code is unchanged.
- UI stays 480x480; 7 px is cropped from each edge to fit the 466x466 panel.
- Touch: CST9217 (SensorLib) at 0x5A, RST=GPIO40, INT=GPIO11.
- I2C: SDA=15 SCL=14. SD card (1-bit): CMD=1 CLK=2 D0=3.
- Brightness: 0-100% mapped to the AMOLED brightness register.
- No buzzer: TCA9554PWR.h is a no-op stub (expander pins on this board are wired to
  RTC/PMIC/IMU interrupts and must not be driven).
- Added: built-in solid-colour backgrounds ("color:RRGGBB") in the Background dropdown, no SD card needed.
  Image backgrounds and icons still need an SD card with an /assets folder.

Build: install PlatformIO, then `pio run -e waveshare_amoled_175_round`.
Upload over USB: hold BOOT while plugging in the cable, then `pio run -t upload`.
After the first USB flash, updates can go over WiFi: upload .pio/build/waveshare_amoled_175_round/firmware.bin
on the display's /update page. Only upload builds from this folder (the OTA tag is shared with the 2.1" project).

Licence: PolyForm Noncommercial 1.0.0, see ../LICENSE.md. Based on Marine-Displays by Boating with the Baileys.
