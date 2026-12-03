#include "Touch_CST9217.h"
#include "I2C_Driver.h"
#include "Display_ST7701.h"
#include "TouchDrvCSTXXX.hpp"

struct CST_Touch touch_data = {0};
static TouchDrvCST92xx touch;
static bool touch_present = false;

bool Touch_Present(void) { return touch_present; }

uint8_t Touch_Init() {
  pinMode(TOUCH_RST_PIN, OUTPUT);
  digitalWrite(TOUCH_RST_PIN, LOW);  delay(30);
  digitalWrite(TOUCH_RST_PIN, HIGH); delay(50);

  touch.setPins(TOUCH_RST_PIN, TOUCH_INT_PIN);
  touch_present = touch.begin(Wire, TOUCH_I2C_ADDR, I2C_SDA_PIN, I2C_SCL_PIN);
  if (!touch_present) {
    printf("[TOUCH] CST9217 not found\n");
    return false;
  }
  printf("[TOUCH] Model: %s\n", touch.getModelName());
  touch.setMaxCoordinates(PANEL_WIDTH, PANEL_HEIGHT);
  touch.setMirrorXY(true, true);   // same orientation as Waveshare's LVGL example
  return true;
}

// Polled every LVGL read; sets touch_data.points = 1 while a finger is down.
uint8_t Touch_Read_Data(void) {
  if (!touch_present) return true;
  int16_t x[2], y[2];
  uint8_t n = touch.getPoint(x, y, 1);
  if (n > 0) {
    // panel coords -> logical 480x480 coords
    int lx = x[0] + LCD_CROP_X, ly = y[0] + LCD_CROP_Y;
    touch_data.x = constrain(lx, 0, ESP_PANEL_LCD_WIDTH - 1);
    touch_data.y = constrain(ly, 0, ESP_PANEL_LCD_HEIGHT - 1);
    touch_data.points = 1;
  } else {
    touch_data.points = 0;
  }
  return true;
}
