// ui_screens.h - the gauge screens (NUM_SCREENS of them), built in a loop.
// Replaces the five SquareLine files ui_Screen1..5. Index 0 = screen 1.
#ifndef UI_SCREENS_H
#define UI_SCREENS_H

#include "screen_config_c_api.h"   // NUM_SCREENS

#ifdef __cplusplus
extern "C" {
#endif

extern lv_obj_t *ui_Screens[NUM_SCREENS];        // the screen objects
extern lv_obj_t *ui_ScreenBgs[NUM_SCREENS];      // background image of each screen
extern lv_obj_t *ui_TopIcons[NUM_SCREENS];       // top gauge icon
extern lv_obj_t *ui_BottomIcons[NUM_SCREENS];    // bottom gauge icon
extern lv_obj_t *ui_TopNeedles[NUM_SCREENS];     // top gauge needle
extern lv_obj_t *ui_BottomNeedles[NUM_SCREENS];  // bottom gauge needle

void ui_screen_init(int idx);
void ui_screen_destroy(int idx);

// Screen object for index 0..NUM_SCREENS-1, or NULL.
static inline lv_obj_t *ui_screen_obj(int idx) {
    return (idx >= 0 && idx < NUM_SCREENS) ? ui_Screens[idx] : NULL;
}

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
