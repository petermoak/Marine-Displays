#pragma once
// CST9217 capacitive touch (Waveshare ESP32-S3-Touch-AMOLED-1.75) via SensorLib.
#include "Arduino.h"

#define TOUCH_RST_PIN  40
#define TOUCH_INT_PIN  11
#define TOUCH_I2C_ADDR 0x5A

struct CST_Touch {
  uint8_t  points;   // 0 or 1 (first finger only)
  uint16_t x;        // LVGL (480x480) coordinates
  uint16_t y;
};
extern struct CST_Touch touch_data;

uint8_t Touch_Init();
bool    Touch_Present(void);
uint8_t Touch_Read_Data(void);
