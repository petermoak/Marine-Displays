#pragma once
// Display driver for the Waveshare ESP32-S3-Touch-AMOLED-1.75
// (CO5300 AMOLED, 466x466, QSPI). File name kept from the 2.1" project so the rest of the
// code base keeps compiling unchanged.
#include <Arduino.h>
#include <inttypes.h>
#include "esp_lcd_panel_ops.h"
#include "Arduino_GFX_Library.h"
#include "Touch_CST9217.h"

// ---- Physical panel -------------------------------------------------------
#define LCD_SDIO0   4
#define LCD_SDIO1   5
#define LCD_SDIO2   6
#define LCD_SDIO3   7
#define LCD_SCLK    38
#define LCD_CS      12
#define LCD_RESET   39
#define PANEL_WIDTH   466
#define PANEL_HEIGHT  466

// ---- Logical (LVGL) canvas ---------------------------------------------------
// The UI was designed for 480x480. We keep that coordinate system (needle centres at
// 240,240, 480x480 backgrounds, ...) and simply crop 7 px from each edge when sending to
// the 466x466 round panel. Nothing important lives in the outer 7 px of a round screen.
// The crop is 6 px left/top and 8 px right/bottom, not 7/7: the CO5300 needs windows to
// start on an even panel row, and an EVEN offset keeps panel parity equal to logical
// parity. With 7, LVGL's partial-render strips came out odd-height and every other strip
// boundary landed on an odd row, drawing thin horizontal lines across the screen.
#define ESP_PANEL_LCD_WIDTH   (480)
#define ESP_PANEL_LCD_HEIGHT  (480)
#define LCD_CROP_X  (6)
#define LCD_CROP_Y  (6)

#define ESP_PANEL_LCD_RGB_TIMING_FREQ_HZ  (0)   // unused (QSPI panel); kept for log text

extern uint8_t LCD_Backlight;                  // 0..100
extern Arduino_CO5300 *gfx;
extern esp_lcd_panel_handle_t panel_handle;    // always NULL on this board

uint32_t get_vsync_count();
uint32_t get_vsync_max_gap_us();
void reset_vsync_stats();

void LCD_Init();
void LCD_addWindow(uint16_t Xstart, uint16_t Ystart, uint16_t Xend, uint16_t Yend, uint8_t* color);

void Backlight_Init();
void Set_Backlight(uint8_t Light);
