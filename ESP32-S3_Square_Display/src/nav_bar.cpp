// nav_bar.cpp - jump buttons along the bottom of the gauge screens.
//
// A tap on a screen (press and release without moving) shows a strip with
// one button per shown screen; the buttons share the width equally. Tapping
// a button jumps to that screen. The strip hides itself after NAV_HIDE_MS,
// on another tap, or when the screen changes. Swipes work as before.
//
// The strip is built when it is shown and deleted when it hides, so it
// always matches the current "Show this screen" settings.

#include "nav_bar.h"
#include <stdio.h>
#include "ui.h"
#include "ui_Settings.h"
#include "screen_config_c_api.h"

#define NAV_HIDE_MS    4000
#define NAV_HEIGHT     64     // strip height (px)
#define NAV_GAP        4      // gap between buttons (px)
#define SCREEN_W       480

extern void tap_reset_ignore_press();   // LVGL_Driver.cpp: press is not a brightness tap

static lv_obj_t *nav_strip = NULL;
static lv_timer_t *nav_hide_timer = NULL;

static void hide_timer_cb(lv_timer_t *t)
{
    (void)t;
    nav_hide_timer = NULL;   // one-shot: LVGL deletes it after this call
    ui_nav_hide();
}

static void nav_btn_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_PRESSED) {
        tap_reset_ignore_press();
    } else if (code == LV_EVENT_CLICKED) {
        int idx = (int)(intptr_t)lv_event_get_user_data(e);
        ui_nav_hide();
        if (idx != ui_get_current_screen() - 1) ui_set_screen(idx + 1);
    }
}

extern "C" void ui_nav_hide(void)
{
    if (nav_hide_timer) {
        lv_timer_del(nav_hide_timer);
        nav_hide_timer = NULL;
    }
    if (nav_strip) {
        // Async: this can run inside one of the strip's own button events
        lv_obj_del_async(nav_strip);
        nav_strip = NULL;
    }
}

static void nav_show(void)
{
    int active = ui_get_current_screen() - 1;
    lv_obj_t *scr = ui_screen_obj(active);
    if (!scr || lv_scr_act() != scr) return;

    int shown[NUM_SCREENS];
    int n = 0;
    for (int i = 0; i < NUM_SCREENS; i++) if (ui_screen_visible(i)) shown[n++] = i;
    if (n < 2) return;   // nowhere to jump to

    nav_strip = lv_obj_create(scr);
    lv_obj_remove_style_all(nav_strip);
    lv_obj_set_size(nav_strip, SCREEN_W, NAV_HEIGHT);
    lv_obj_align(nav_strip, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(nav_strip, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(nav_strip, LV_OPA_70, 0);
    // Not clickable: a tap between buttons reaches the screen and hides the strip
    lv_obj_clear_flag(nav_strip, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(nav_strip, LV_OBJ_FLAG_IGNORE_LAYOUT);

    // Equal widths; any leftover pixels go to the outer margins
    int btn_w = (SCREEN_W - NAV_GAP * (n + 1)) / n;
    int x = (SCREEN_W - (btn_w * n + NAV_GAP * (n - 1))) / 2;
    int btn_h = NAV_HEIGHT - 2 * NAV_GAP;
    for (int k = 0; k < n; k++) {
        int idx = shown[k];
        bool is_active = (idx == active);
        lv_obj_t *btn = lv_btn_create(nav_strip);
        lv_obj_set_size(btn, btn_w, btn_h);
        lv_obj_set_pos(btn, x, NAV_GAP);
        lv_obj_set_style_radius(btn, 8, 0);
        lv_obj_set_style_shadow_width(btn, 0, 0);
        lv_obj_set_style_bg_color(btn, is_active ? lv_color_hex(0x1E6FD9) : lv_color_hex(0x303030), 0);
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x5A5A5A), LV_STATE_PRESSED);
        lv_obj_set_style_border_width(btn, is_active ? 0 : 1, 0);
        lv_obj_set_style_border_color(btn, lv_color_hex(0x707070), 0);
        lv_obj_add_event_cb(btn, nav_btn_cb, LV_EVENT_ALL, (void *)(intptr_t)idx);

        // Label from the screen's settings, or its number. Labels use the
        // small font and wrap onto a second line on narrow buttons.
        lv_obj_t *lbl = lv_label_create(btn);
        const char *name = screen_configs[idx].screen_label;
        lv_obj_set_style_text_color(lbl, lv_color_white(), 0);
        lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_CENTER, 0);
        if (name[0]) {
            lv_label_set_text(lbl, name);
            lv_obj_set_style_text_font(lbl, &inter_16, 0);
            lv_obj_set_style_text_line_space(lbl, -2, 0);
            lv_obj_set_width(lbl, btn_w - 6);
            lv_label_set_long_mode(lbl, LV_LABEL_LONG_WRAP);
            // More than two lines won't fit: cut short with dots
            lv_obj_update_layout(lbl);
            if (lv_obj_get_height(lbl) > btn_h - 4) {
                lv_obj_set_height(lbl, btn_h - 4);
                lv_label_set_long_mode(lbl, LV_LABEL_LONG_DOT);
            }
        } else {
            char txt[4];
            snprintf(txt, sizeof(txt), "%d", idx + 1);
            lv_label_set_text(lbl, txt);
            lv_obj_set_style_text_font(lbl, &inter_24, 0);
        }
        lv_obj_center(lbl);

        x += btn_w + NAV_GAP;
    }

    // Above the screen's layout, but under the dim/night overlay
    lv_obj_move_foreground(nav_strip);
    night_mode_raise_overlay(scr);

    nav_hide_timer = lv_timer_create(hide_timer_cb, NAV_HIDE_MS, NULL);
    lv_timer_set_repeat_count(nav_hide_timer, 1);
}

extern "C" void ui_screen_tapped(void)
{
    if (nav_strip) ui_nav_hide();
    else nav_show();
}
