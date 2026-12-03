#include "builtin_assets.h"
#include <string.h>
#include <strings.h>
#include <SD_MMC.h>
#include "esp32s3/rom/miniz.h"   // tinfl in ROM

// Gauge faces are stored zlib-compressed (LV_IMG_CF_USER_ENCODED_0) and unpacked to
// plain RGB565 in PSRAM when LVGL opens them. LVGL's image cache keeps them unpacked.

static bool is_ours(const void *src) {
    if (lv_img_src_get_type(src) != LV_IMG_SRC_VARIABLE) return false;
    return ((const lv_img_dsc_t *)src)->header.cf == LV_IMG_CF_USER_ENCODED_0;
}

static lv_res_t bi_info(lv_img_decoder_t *dec, const void *src, lv_img_header_t *header) {
    LV_UNUSED(dec);
    if (!is_ours(src)) return LV_RES_INV;
    *header = ((const lv_img_dsc_t *)src)->header;
    header->cf = LV_IMG_CF_TRUE_COLOR;
    return LV_RES_OK;
}

static lv_res_t bi_open(lv_img_decoder_t *dec, lv_img_decoder_dsc_t *dsc) {
    LV_UNUSED(dec);
    if (!is_ours(dsc->src)) return LV_RES_INV;
    const lv_img_dsc_t *img = (const lv_img_dsc_t *)dsc->src;
    size_t out_len = (size_t)img->header.w * img->header.h * sizeof(lv_color_t);
    uint8_t *buf = (uint8_t *)lv_mem_alloc(out_len);
    if (!buf) {
        LV_LOG_ERROR("builtin face: no memory for %u bytes", (unsigned)out_len);
        return LV_RES_INV;
    }
    size_t n = tinfl_decompress_mem_to_mem(buf, out_len, img->data, img->data_size,
                                           TINFL_FLAG_PARSE_ZLIB_HEADER);
    if (n != out_len) {
        LV_LOG_ERROR("builtin face: decompress failed (%d of %u bytes)", (int)n, (unsigned)out_len);
        lv_mem_free(buf);
        return LV_RES_INV;
    }
    dsc->img_data = buf;
    return LV_RES_OK;
}

static void bi_close(lv_img_decoder_t *dec, lv_img_decoder_dsc_t *dsc) {
    LV_UNUSED(dec);
    if (dsc->img_data) {
        lv_mem_free((void *)dsc->img_data);
        dsc->img_data = NULL;
    }
}

void builtin_assets_init(void) {
    lv_img_decoder_t *d = lv_img_decoder_create();
    lv_img_decoder_set_info_cb(d, bi_info);
    lv_img_decoder_set_open_cb(d, bi_open);
    lv_img_decoder_set_close_cb(d, bi_close);
}

static const lv_img_dsc_t *find_builtin(const char *name, size_t len) {
    for (int i = 0; i < builtin_asset_count; ++i) {
        const char *n = builtin_assets[i].name;
        if (strlen(n) == len && strncasecmp(n, name, len) == 0) return builtin_assets[i].dsc;
    }
    return NULL;
}

const void *builtin_img_resolve(const char *path) {
    if (!path || !path[0]) return NULL;
    if (strncmp(path, "color:", 6) == 0) return NULL;
    size_t plen = strlen(BUILTIN_PREFIX);
    if (strncmp(path, BUILTIN_PREFIX, plen) == 0) {
        return find_builtin(path + plen, strlen(path + plen));
    }
    // Old SD paths: match on the file's base name without extension.
    const char *base = strrchr(path, '/');
    base = base ? base + 1 : path;
    const char *dot = strrchr(base, '.');
    const lv_img_dsc_t *d = find_builtin(base, dot ? (size_t)(dot - base) : strlen(base));
    if (d) return d;
    return SD_MMC.cardType() != CARD_NONE ? path : NULL;
}
