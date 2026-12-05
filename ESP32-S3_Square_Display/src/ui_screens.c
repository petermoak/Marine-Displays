// ui_screens.c - builds the gauge screens. Each screen starts as a gauge
// (background, two icons, two needles) with a transparent touch layer on top
// that turns swipes into screen changes. Other layouts are drawn over this
// by their own *_display.cpp files.

#include "ui.h"
#include "screen_config_c_api.h"
#include <stdint.h>
#include <stdlib.h>

lv_obj_t *ui_Screens[NUM_SCREENS];
lv_obj_t *ui_ScreenBgs[NUM_SCREENS];
lv_obj_t *ui_TopIcons[NUM_SCREENS];
lv_obj_t *ui_BottomIcons[NUM_SCREENS];
lv_obj_t *ui_TopNeedles[NUM_SCREENS];
lv_obj_t *ui_BottomNeedles[NUM_SCREENS];

// Starting points for the needles (main.cpp moves them later).
static lv_point_t needle_points[NUM_SCREENS][2][2];

// Swipe tracking (one finger, so one set is enough)
static int16_t swipe_start_x = 0;
static int16_t swipe_start_y = 0;
static bool swipe_in_progress = false;

static void screen_swipe_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    int idx = (int)(intptr_t)lv_event_get_user_data(e);

    if (code == LV_EVENT_PRESSED) {
        lv_point_t point;
        lv_indev_get_point(lv_indev_get_act(), &point);
        swipe_start_x = point.x;
        swipe_start_y = point.y;
        swipe_in_progress = true;
    } else if (code == LV_EVENT_RELEASED && swipe_in_progress) {
        lv_point_t point;
        lv_indev_get_point(lv_indev_get_act(), &point);
        int16_t dx = point.x - swipe_start_x;
        int16_t dy = point.y - swipe_start_y;

        // Need at least 50 px of movement
        if (dx < -50 && abs(dx) > abs(dy)) {
            ui_next_screen();
        } else if (dx > 50 && abs(dx) > abs(dy)) {
            ui_prev_screen();
        } else if (dy > 50 && abs(dy) > abs(dx)) {
            // Swipe down: settings
            extern lv_obj_t *ui_Settings;
            extern int previous_screen_before_settings;
            if (ui_Settings) {
                ui_nav_hide();
                previous_screen_before_settings = idx + 1;
                lv_scr_load_anim(ui_Settings, LV_SCR_LOAD_ANIM_MOVE_BOTTOM, 300, 0, false);
            }
        } else if (abs(dx) < 15 && abs(dy) < 15) {
            // A tap: show or hide the jump buttons
            ui_screen_tapped();
        }
        swipe_in_progress = false;
    }
}

static lv_obj_t *make_icon(lv_obj_t *scr, int idx, int gauge)
{
    lv_obj_t *img = lv_img_create(scr);
    const char *path = screen_configs[idx].icon_paths[gauge];
    if (path[0] != '\0') {
        lv_img_set_src(img, path);
        lv_obj_clear_flag(img, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
    }
    _ui_apply_icon_style(img, idx, gauge);
    lv_obj_set_width(img, LV_SIZE_CONTENT);
    lv_obj_set_height(img, LV_SIZE_CONTENT);
    lv_obj_set_x(img, 0);
    lv_obj_set_y(img, gauge == 0 ? -70 : 70);
    lv_obj_set_align(img, LV_ALIGN_CENTER);
    lv_obj_add_flag(img, LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_clear_flag(img, LV_OBJ_FLAG_SCROLLABLE);
    lv_img_set_zoom(img, 250);
    return img;
}

static lv_obj_t *make_needle(lv_obj_t *scr, int idx, int gauge)
{
    lv_obj_t *line = lv_line_create(scr);
    lv_point_t *pts = needle_points[idx][gauge];
    pts[0].x = pts[1].x = 240;
    pts[0].y = pts[1].y = 240;
    lv_line_set_points(line, pts, 2);
    lv_obj_set_style_line_width(line, gauge == 0 ? 10 : 8, 0);
    lv_obj_set_style_line_color(line, lv_color_hex(gauge == 0 ? 0xFFFFFF : 0xFF8800), 0);
    lv_obj_set_style_line_rounded(line, false, 0);
    return line;
}

void ui_screen_init(int idx)
{
    if (idx < 0 || idx >= NUM_SCREENS) return;

    lv_obj_t *scr = lv_obj_create(NULL);
    lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    ui_Screens[idx] = scr;

    lv_obj_t *bg = lv_img_create(scr);
    if (screen_configs[idx].background_path[0] != '\0') lv_img_set_src(bg, screen_configs[idx].background_path);
    else lv_img_set_src(bg, &ui_img_default_png);   // built-in default background
    lv_obj_set_width(bg, LV_SIZE_CONTENT);
    lv_obj_set_height(bg, LV_SIZE_CONTENT);
    lv_obj_set_align(bg, LV_ALIGN_CENTER);
    lv_obj_add_flag(bg, LV_OBJ_FLAG_ADV_HITTEST);
    lv_obj_clear_flag(bg, LV_OBJ_FLAG_SCROLLABLE);
    ui_ScreenBgs[idx] = bg;

    ui_TopIcons[idx] = make_icon(scr, idx, 0);
    ui_BottomIcons[idx] = make_icon(scr, idx, 1);
    ui_TopNeedles[idx] = make_needle(scr, idx, 0);
    ui_BottomNeedles[idx] = make_needle(scr, idx, 1);

    // Transparent touch layer for swipes
    lv_obj_t *touch_overlay = lv_obj_create(scr);
    lv_obj_set_size(touch_overlay, 480, 480);
    lv_obj_set_align(touch_overlay, LV_ALIGN_CENTER);
    lv_obj_set_style_bg_opa(touch_overlay, 0, 0);
    lv_obj_set_style_border_opa(touch_overlay, 0, 0);
    lv_obj_clear_flag(touch_overlay, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(touch_overlay, screen_swipe_event_cb, LV_EVENT_ALL, (void *)(intptr_t)idx);
}

void ui_screen_destroy(int idx)
{
    if (idx < 0 || idx >= NUM_SCREENS) return;
    if (ui_Screens[idx]) lv_obj_del(ui_Screens[idx]);
    ui_Screens[idx] = NULL;
    ui_ScreenBgs[idx] = NULL;
    ui_TopIcons[idx] = NULL;
    ui_BottomIcons[idx] = NULL;
    ui_TopNeedles[idx] = NULL;
    ui_BottomNeedles[idx] = NULL;
}
