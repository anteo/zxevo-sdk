#if defined(__TSCONF)
#include <tsconf.h>
#include <zx_test.h>
#else
#include "bc_case.h"
#endif

/* Render through both console entry points on a mapped ZX-layout bitmap. */
static void check_console_glyph(volatile uint8_t *bitmap, uint8_t code, const uint8_t *glyph,
                                uint8_t mask) {
    char text[] = {(char)code, '\0'};
    uint8_t row;

    for (row = 0; row < 8; ++row) {
        volatile uint8_t *scanline = bitmap + 256u * row;
        scanline[0] = scanline[0x20] = 0xff;
        scanline[1] = scanline[0x21] = 0x5a;
    }

    ZX_ASSERT(zx_console_draw_op(0, 0, text, ZX_TEXT_OPAQUE) == ZX_OK);
    ZX_ASSERT(zx_console_gotoxy(0, 1) == ZX_OK);
    ZX_ASSERT(zx_console_putc(text[0]) == ZX_OK);

    for (row = 0; row < 8; ++row) {
        volatile uint8_t *scanline = bitmap + 256u * row;
        uint8_t expected = (glyph[row] & mask) | (uint8_t)~mask;
        ZX_ASSERT(scanline[0] == expected && scanline[0x20] == expected);
        ZX_ASSERT(scanline[1] == 0x5a && scanline[0x21] == 0x5a);
    }
}

static void check_console_font_codes(volatile uint8_t *bitmap) {
    static const uint8_t space[8] = {0};
    static const uint8_t horizontal[8] = {0, 0, 0, 0, 0xfc, 0, 0, 0};
    static const uint8_t custom_glyphs[224][8] = {
        ['?' - 32] = {0x40, 0x20, 0x10, 0x08, 0x04, 0, 0, 0},
        [0x80 - 32] = {0x84, 0, 0x84, 0, 0x84, 0, 0x84, 0},
        [0xff - 32] = {0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0, 0},
    };
    const zx_font_t *original = zx_console_get_font();
    const uint8_t *question = zx_font8.glyphs + ('?' - 32) * 8;
    zx_font_t custom = zx_font6;

    ZX_ASSERT(zx_console_set_text_bg(ZX_TEXT_OPAQUE) == ZX_OK);
    ZX_ASSERT(zx_console_set_font(&zx_font6) == ZX_OK);
    check_console_glyph(bitmap, 0x80, zx_font6_data[0x80 - 32], 0xfc);
    check_console_glyph(bitmap, 0xf0, zx_font6_data[0xf0 - 32], 0xfc);
    check_console_glyph(bitmap, 0xf1, zx_font6_data[0xf1 - 32], 0xfc);
    check_console_glyph(bitmap, 0xff, space, 0xfc);
    check_console_glyph(bitmap, 0xc4, horizontal, 0xfc);

    ZX_ASSERT(zx_console_set_font(&zx_font8) == ZX_OK);
    check_console_glyph(bitmap, 0x80, question, 0xff);
    check_console_glyph(bitmap, 0xff, question, 0xff);

    custom.glyphs = custom_glyphs[0];
    custom.flags |= ZX_FONT_EXTENDED;
    ZX_ASSERT(zx_console_set_font(&custom) == ZX_OK);
    check_console_glyph(bitmap, 0x80, custom_glyphs[0x80 - 32], 0xfc);
    check_console_glyph(bitmap, 0xff, custom_glyphs[0xff - 32], 0xfc);

    custom.flags &= (uint8_t)~ZX_FONT_EXTENDED;
    ZX_ASSERT(zx_console_set_font(&custom) == ZX_OK);
    check_console_glyph(bitmap, 0x80, custom_glyphs['?' - 32], 0xfc);
    check_console_glyph(bitmap, 0xff, custom_glyphs['?' - 32], 0xfc);
    ZX_ASSERT(zx_console_set_font(original) == ZX_OK);
}

int main(void) {
    volatile uint8_t *const bitmap = (volatile uint8_t *)0xc000u;

#if defined(__TSCONF)
    zx_test_init();
    ts_map_ram_page(ZX_WINDOW_3, 0x60);
    ZX_ASSERT(zx_set_draw_buffer(TS_VIDEO_ZX_256X192, 0x60, bitmap) == ZX_OK);
#else
    ZX_ASSERT(bc_case_init() == ZX_OK);
    ZX_ASSERT(bc_map_ram_page(ZX_WINDOW_3, 5) == ZX_OK);
    ZX_ASSERT(zx_set_draw_buffer(BC_VIDEO_ZX_MULTICOLOR, 5, ZX_WINDOW_3) == ZX_OK);
#endif
    zx_set_ink(7);
    zx_set_paper(0);
    check_console_font_codes(bitmap);
    zx_test_step_marker("codes");
    zx_test_finish();
    return 0;
}
