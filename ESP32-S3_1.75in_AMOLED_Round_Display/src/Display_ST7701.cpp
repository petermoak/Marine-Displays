#include "Display_ST7701.h"
#include "esp_log.h"

static const char *TAG_LCD = "AMOLED";

esp_lcd_panel_handle_t panel_handle = NULL;
uint8_t LCD_Backlight = 50;

static Arduino_DataBus *bus = new Arduino_ESP32QSPI(
    LCD_CS, LCD_SCLK, LCD_SDIO0, LCD_SDIO1, LCD_SDIO2, LCD_SDIO3);
// col_offset1 = 6: the 466 px CO5300 window is shifted 6 columns inside the controller RAM
Arduino_CO5300 *gfx = new Arduino_CO5300(bus, LCD_RESET, 0, false, PANEL_WIDTH, PANEL_HEIGHT, 6, 0, 0, 0);

// vsync statistics don't exist on a QSPI panel
uint32_t get_vsync_count() { return 0; }
uint32_t get_vsync_max_gap_us() { return 0; }
void reset_vsync_stats() {}

void Backlight_Init() { Set_Backlight(LCD_Backlight); }

// App uses 0..100 (%); the AMOLED controller takes 0..255
void Set_Backlight(uint8_t Light) {
  if (Light > 100) Light = 100;
  LCD_Backlight = Light;
  if (gfx) gfx->setBrightness((uint8_t)((uint32_t)Light * 255 / 100));
}

void LCD_Init() {
  if (!gfx->begin()) {
    ESP_LOGE(TAG_LCD, "CO5300 init failed");
  }
  gfx->fillScreen(0x0000);
  Touch_Init();
  Backlight_Init();
}

// Push a block of RGB565 pixels given in LOGICAL (480x480) coordinates.
// Crops to the physical panel; `color` is modified in place when cropping is needed.
void LCD_addWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint8_t* color) {
  int aw = x2 - x1 + 1;
  int cx1 = ((int)x1 > LCD_CROP_X ? (int)x1 : LCD_CROP_X);
  int cx2 = ((int)x2 < LCD_CROP_X + PANEL_WIDTH - 1 ? (int)x2 : LCD_CROP_X + PANEL_WIDTH - 1);
  int cy1 = ((int)y1 > LCD_CROP_Y ? (int)y1 : LCD_CROP_Y);
  int cy2 = ((int)y2 < LCD_CROP_Y + PANEL_HEIGHT - 1 ? (int)y2 : LCD_CROP_Y + PANEL_HEIGHT - 1);
  if (cx1 > cx2 || cy1 > cy2) return;
  int cw = cx2 - cx1 + 1, ch = cy2 - cy1 + 1;

  uint16_t *src = (uint16_t *)color;
  if (cw != aw || cy1 != (int)y1) {
    // compact the visible part to the front of the buffer (dest is never after src)
    for (int r = 0; r < ch; r++) {
      uint16_t *s = src + (size_t)(cy1 - y1 + r) * aw + (cx1 - x1);
      uint16_t *d = src + (size_t)r * cw;
      if (d != s) memmove(d, s, cw * sizeof(uint16_t));
    }
  }
  gfx->draw16bitRGBBitmap(cx1 - LCD_CROP_X, cy1 - LCD_CROP_Y, src, cw, ch);
}
