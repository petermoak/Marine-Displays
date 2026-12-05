// nav_bar.h - tap-to-show jump buttons (see nav_bar.cpp)
#ifndef NAV_BAR_H
#define NAV_BAR_H

#ifdef __cplusplus
extern "C" {
#endif

// A tap (no swipe) on a gauge screen: show the jump buttons, or hide them.
void ui_screen_tapped(void);
// Hide the jump buttons (no-op if hidden).
void ui_nav_hide(void);

#ifdef __cplusplus
}
#endif

#endif
