#include <stdio.h>
#include <string.h>
#include <tsconf.h>
#include <zx_test.h>

#define SCREEN_BASE 0xc000u
#include "console_screen_setup.h"

static volatile uint8_t *const screen = (volatile uint8_t *)SCREEN_BASE;
extern const uint8_t font_8x8_zx_system[96][8];

static void check_zx(void) {
    const uint8_t *narrow_a = zx_font6_data['A' - 32];
    uint8_t row;

    ts_map_ram_page(ZX_WINDOW_3, 0x60);
    memset((void *)screen, 0, 0x1b00);
    ZX_ASSERT(zx_set_video_mode(TS_VIDEO_ZX_256X192 | TS_VIDEO_FLAG_HIDE_TSU) == ZX_OK);
    ZX_ASSERT(zx_display_page(0x60) == ZX_OK);
    ZX_ASSERT(zx_prepare_draw_buffer(1, TS_VIDEO_ZX_256X192, 0x60, ZX_WINDOW_3) == ZX_OK);
    ZX_ASSERT(zx_select_draw_buffer(1) == ZX_OK);
    ZX_ASSERT(zx_graphics_begin() == ZX_OK);
    ZX_ASSERT(zx_display_buffer(1) == ZX_BUSY);
    ZX_ASSERT(zx_graphics_end() == ZX_OK);
    ZX_ASSERT(zx_display_page(7) == ZX_OK && ts_memory_get_page3() == 0x60);
    ts_console_set_attribute(0x42);
    ZX_ASSERT(zx_console_gotoxy(3, 2) == ZX_OK);
    ZX_ASSERT(zx_console_gotoxy(32, 0) != ZX_OK);
    printf("A%d\n", 42);
    zx_console_putc('Z');
    for (row = 0; row < 8; ++row) {
        ZX_ASSERT(screen[0x43 + 256u * row] == font_8x8_zx_system['A' - 32][row]);
        ZX_ASSERT(screen[0x44 + 256u * row] == font_8x8_zx_system['4' - 32][row]);
        ZX_ASSERT(screen[0x45 + 256u * row] == font_8x8_zx_system['2' - 32][row]);
        ZX_ASSERT(screen[0x60 + 256u * row] == font_8x8_zx_system['Z' - 32][row]);
    }
    ZX_ASSERT(screen[0x1843] == 0x42 && screen[0x1845] == 0x42 && screen[0x1860] == 0x42);
    ZX_ASSERT(screen[0x1842] == 0 && screen[0x1846] == 0);
    ZX_ASSERT(zx_display_buffer(1) == ZX_OK && ts_memory_get_page3() == 0x60);
    zx_test_step_shot("zx-printf");

    screen[0x1b00] = 0x69;
    ZX_ASSERT(zx_console_clear() == ZX_OK);
    ZX_ASSERT(screen[0] == 0 && screen[0x17ff] == 0 && screen[0x1800] == 0x42 &&
              screen[0x1aff] == 0x42 && screen[0x1b00] == 0x69);

    ZX_ASSERT(zx_console_set_font(&zx_font6) == ZX_OK);
    ZX_ASSERT(zx_console_gotoxy(1, 1) == ZX_OK);
    ts_console_set_attribute(0x47);
    zx_console_putc('A');
    for (row = 0; row < 8; ++row) {
        uint16_t offset = 0x20 + 256u * row;
        uint8_t bits = narrow_a[row] & 0x7e;
        ZX_ASSERT(screen[offset] == bits >> 5);
        ZX_ASSERT(screen[offset + 1] == (uint8_t)(bits << 3));
    }
    ZX_ASSERT(screen[0x1820] == 0x47 && screen[0x1821] == 0x47);
    for (row = 0; row < 8; ++row) {
        screen[0x20 + 256u * row] = 0x80;
        screen[0x21 + 256u * row] = 0x01;
    }
    ts_console_set_attribute(0x46);
    ZX_ASSERT(zx_console_draw_op(1, 1, "A", ZX_TEXT_TRANSPARENT) == ZX_OK);
    for (row = 0; row < 8; ++row) {
        uint16_t offset = 0x20 + 256u * row;
        uint8_t bits = narrow_a[row] & 0x7e;
        ZX_ASSERT(screen[offset] == (uint8_t)(0x80 | (bits >> 5)));
        ZX_ASSERT(screen[offset + 1] == (uint8_t)(1 | (bits << 3)));
    }
    ZX_ASSERT(screen[0x1820] == 0x47 && screen[0x1821] == 0x47);
    ts_console_set_attribute(0xc7);
    zx_set_ink(2);
    zx_set_paper(12);
    ZX_ASSERT(zx_console_gotoxy(0, 1) == ZX_OK);
    zx_console_putc('A');
    ZX_ASSERT(screen[0x1820] == 0xe2);
    ts_console_set_attribute(0x47);
    ZX_ASSERT(zx_console_set_font(&zx_font8) == ZX_OK);
}

static void check_offscreen(void) {
    ts_map_ram_page(ZX_WINDOW_3, 0x61);
    memset((void *)screen, 0, 0x1b00);
    zx_set_ink(15);
    zx_set_paper(0);
    ZX_ASSERT(zx_set_draw_buffer(TS_VIDEO_ZX_256X192, 0x61, screen) == ZX_OK);
    zx_set_video_mode(TS_VIDEO_16C_256X192 | TS_VIDEO_FLAG_HIDE_GFX | TS_VIDEO_FLAG_HIDE_TSU);
    ZX_ASSERT(zx_display_page(0x60) == ZX_OK);
    ZX_ASSERT(zx_display_page(0x61) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_set_draw_buffer(TS_VIDEO_ZX_256X192, 0x61, NULL) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_set_draw_buffer(TS_VIDEO_ZX_256X192, 0x61, screen + 1) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_console_gotoxy(32, 0) != ZX_OK);
    ZX_ASSERT(zx_console_gotoxy(5, 0) == ZX_OK);
    ZX_ASSERT(zx_console_puts("\tZ") == ZX_OK);
    ZX_ASSERT(screen[0x1804] == 0 && screen[0x1805] == 0x47 && screen[0x1807] == 0x47 &&
              screen[0x1808] == 0x47 && screen[0x1809] == 0);
    ZX_ASSERT(screen[8] == font_8x8_zx_system['Z' - 32][0]);
}

int main(void) {
    zx_test_init();
    ZX_ASSERT(zx_console_clear() == ZX_NOT_INITIALIZED);
    ZX_ASSERT(zx_console_putc('A') == ZX_NOT_INITIALIZED);
    ZX_ASSERT(zx_console_puts("A") == ZX_NOT_INITIALIZED);
    ZX_ASSERT(zx_console_puts("") == ZX_OK && zx_console_puts(NULL) == ZX_INVALID_ARGUMENT);
    ZX_ASSERT(zx_set_video_mode(ZX_VIDEO_ZX_256 | TS_VIDEO_FLAG_HIDE_GFX |
                                TS_VIDEO_FLAG_HIDE_TSU) == ZX_OK);
    ZX_ASSERT(zx_get_video_mode() == (TS_VIDEO_FLAG_HIDE_GFX | TS_VIDEO_FLAG_HIDE_TSU));
    setup_console_screen();
    check_zx();
    check_offscreen();
    zx_test_finish();
    return 0;
}
