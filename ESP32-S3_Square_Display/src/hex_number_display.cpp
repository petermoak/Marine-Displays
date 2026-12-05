// hex_number_display.cpp - six values on one screen, 2 across x 3 down.
// Each 240 x 160 cell has a description (top left), the value (centred) and
// the unit (bottom right), like the Quad screen. Values use Small (48pt) or
// Medium (72pt); larger sizes don't fit a 160 px cell.

#include "psram_alloc.h"
#include "hex_number_display.h"
#include "screen_config_c_api.h"
#include "ui.h"
#include "value_label.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

#define CELL_W 240
#define CELL_H 160
#define VALUE_W 220
#define DESC_H 24          // description label height (inter_16)
#define UNIT_H 24

struct HexScreen {
    lv_obj_t* container;
    lv_obj_t* value[HEX_CELLS];
    lv_obj_t* unit[HEX_CELLS];
    lv_obj_t* desc[HEX_CELLS];
    const lv_font_t* font[HEX_CELLS];
};

static HexScreen hx[NUM_SCREENS] = {};

// Previous texts for change detection (PSRAM, see psram_alloc.h)
static char (*prev_text)[HEX_CELLS][64]  = psram_array<char[HEX_CELLS][64]>(NUM_SCREENS);
static char (*prev_unit)[HEX_CELLS][32]  = psram_array<char[HEX_CELLS][32]>(NUM_SCREENS);
static char (*prev_desc)[HEX_CELLS][128] = psram_array<char[HEX_CELLS][128]>(NUM_SCREENS);

static const lv_font_t* font_for_size(uint8_t size) {
    return size == 1 ? &inter_72 : &inter_48;   // Medium : Small
}

static lv_color_t parse_hex_color(const char* hex) {
    unsigned int r, g, b;
    if (hex && hex[0] == '#' && sscanf(hex, "#%02x%02x%02x", &r, &g, &b) == 3) return lv_color_make(r, g, b);
    return lv_color_white();
}

static inline lv_coord_t cell_x(int c) { return (c % 2) * CELL_W; }
static inline lv_coord_t cell_y(int c) { return (c / 2) * CELL_H; }

// Value label y for font f: centred between the description and the unit
static lv_coord_t value_y(int c, const lv_font_t* f) {
    lv_coord_t top = DESC_H + 5, bottom = CELL_H - UNIT_H - 2;
    return cell_y(c) + (top + bottom) / 2 - f->line_height / 2;
}

static lv_obj_t* make_label(lv_obj_t* parent, const char* txt, const lv_font_t* f, lv_color_t col) {
    lv_obj_t* l = lv_label_create(parent);
    lv_label_set_text(l, txt);
    lv_label_set_long_mode(l, LV_LABEL_LONG_CLIP);
    lv_obj_set_style_text_font(l, f, 0);
    lv_obj_set_style_text_color(l, col, 0);
    lv_obj_add_flag(l, LV_OBJ_FLAG_IGNORE_LAYOUT);
    return l;
}

void hex_number_display_create(int screen_num, const char* bg_color) {
    if (screen_num < 0 || screen_num >= NUM_SCREENS) return;
    lv_obj_t* screen = ui_screen_obj(screen_num);
    if (!screen) return;

    hex_number_display_destroy(screen_num);
    HexScreen& h = hx[screen_num];
    const ScreenConfig& cfg = screen_configs[screen_num];

    bool use_custom_bg = (bg_color && bg_color[0] != '\0');
    h.container = lv_obj_create(screen);
    lv_obj_t* box = h.container;
    lv_obj_set_size(box, 480, 480);
    lv_obj_align(box, LV_ALIGN_CENTER, 0, 0);
    lv_obj_clear_flag(box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(box, LV_OBJ_FLAG_CLICKABLE);   // let swipes and taps through
    lv_obj_set_style_pad_all(box, 0, 0);
    lv_obj_set_style_border_width(box, 0, 0);
    lv_obj_set_style_radius(box, 0, 0);
    lv_obj_set_style_bg_color(box, use_custom_bg ? parse_hex_color(bg_color) : lv_color_black(), 0);
    lv_obj_set_style_bg_opa(box, use_custom_bg ? LV_OPA_COVER : LV_OPA_TRANSP, 0);

    // Thin dividers between the cells
    static const lv_coord_t lines[3][4] = {          // x, y, w, h
        {CELL_W, 8, 1, 480 - 16},                    // vertical
        {8, CELL_H, 480 - 16, 1},                    // horizontal 1
        {8, 2 * CELL_H, 480 - 16, 1},                // horizontal 2
    };
    for (int i = 0; i < 3; i++) {
        lv_obj_t* d = lv_obj_create(box);
        lv_obj_remove_style_all(d);
        lv_obj_set_pos(d, lines[i][0], lines[i][1]);
        lv_obj_set_size(d, lines[i][2], lines[i][3]);
        lv_obj_set_style_bg_color(d, lv_color_hex(0x404040), 0);
        lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
        lv_obj_clear_flag(d, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    }

    for (int c = 0; c < HEX_CELLS; c++) {
        lv_color_t col = parse_hex_color(cfg.hex_font_color[c]);
        h.font[c] = font_for_size(cfg.hex_font_size[c]);

        h.desc[c] = make_label(box, "", &inter_16, col);
        lv_obj_set_size(h.desc[c], CELL_W - 10, DESC_H);
        lv_obj_set_pos(h.desc[c], cell_x(c) + 5, cell_y(c) + 5);

        h.value[c] = make_label(box, "---", h.font[c], col);
        lv_obj_set_size(h.value[c], VALUE_W, LV_SIZE_CONTENT);
        lv_obj_set_style_text_align(h.value[c], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_pos(h.value[c], cell_x(c) + (CELL_W - VALUE_W) / 2, value_y(c, h.font[c]));

        h.unit[c] = make_label(box, "", &inter_16, col);
        lv_obj_set_size(h.unit[c], 100, UNIT_H);
        lv_obj_set_style_text_align(h.unit[c], LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_pos(h.unit[c], cell_x(c) + CELL_W - 105, cell_y(c) + CELL_H - UNIT_H - 2);
    }
}

void hex_number_display_destroy(int screen_num) {
    if (screen_num < 0 || screen_num >= NUM_SCREENS) return;
    HexScreen& h = hx[screen_num];
    if (h.container) lv_obj_del(h.container);   // deletes all its labels too
    h = HexScreen{};
    for (int c = 0; c < HEX_CELLS; c++) {
        prev_text[screen_num][c][0] = '\0';
        prev_unit[screen_num][c][0] = '\0';
        prev_desc[screen_num][c][0] = '\0';
    }
}

static void hex_apply(int screen_num, int c, const char* text, bool is_text,
                      const char* unit, const char* description) {
    if (screen_num < 0 || screen_num >= NUM_SCREENS || c < 0 || c >= HEX_CELLS) return;
    HexScreen& h = hx[screen_num];
    if (!h.value[c]) return;
    if (!unit) unit = "";
    if (!description) description = "";

    char* pt = prev_text[screen_num][c];
    if (strcmp(text, pt) != 0) {
        const lv_font_t* f = set_value_label(h.value[c], text, is_text, h.font[c], VALUE_W);
        lv_obj_set_y(h.value[c], value_y(c, f));
        strncpy(pt, text, 63); pt[63] = '\0';
    }
    char* pu = prev_unit[screen_num][c];
    if (strcmp(unit, pu) != 0) {
        lv_label_set_text(h.unit[c], unit);
        strncpy(pu, unit, 31); pu[31] = '\0';
    }
    char* pd = prev_desc[screen_num][c];
    if (strcmp(description, pd) != 0) {
        lv_label_set_text(h.desc[c], description);
        strncpy(pd, description, 127); pd[127] = '\0';
    }
}

void hex_number_display_update(int screen_num, int cell, float value, const char* unit, const char* description) {
    char txt[64];
    if (isnan(value)) strcpy(txt, "--");     // no data
    else if (format_if_percent(txt, sizeof(txt), value, unit)) {}
    else snprintf(txt, sizeof(txt), "%.1f", value);
    hex_apply(screen_num, cell, txt, false, unit, description);
}

void hex_number_display_update_text(int screen_num, int cell, const char* text, const char* unit, const char* description) {
    hex_apply(screen_num, cell, text ? text : "--", true, unit, description);
}
