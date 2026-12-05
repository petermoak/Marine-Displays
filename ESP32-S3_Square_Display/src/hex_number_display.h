#ifndef HEX_NUMBER_DISPLAY_H
#define HEX_NUMBER_DISPLAY_H

#include <lvgl.h>

#define HEX_CELLS 6

#ifdef __cplusplus
extern "C" {
#endif

// Six number display, 2 across x 3 down. Cells: 0 TL, 1 TR, 2 ML, 3 MR, 4 BL, 5 BR.
// Fonts and colours come from screen_configs[screen_num].hex_font_*.
// bg_color: "#RRGGBB", or "" for the screen's background image.
void hex_number_display_create(int screen_num, const char* bg_color);
void hex_number_display_destroy(int screen_num);
void hex_number_display_update(int screen_num, int cell, float value, const char* unit, const char* description);
void hex_number_display_update_text(int screen_num, int cell, const char* text, const char* unit, const char* description);

#ifdef __cplusplus
}
#endif

#endif // HEX_NUMBER_DISPLAY_H
