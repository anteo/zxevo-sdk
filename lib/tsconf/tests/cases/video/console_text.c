#include <stdio.h>
#include <string.h>
#include <tsconf.h>
#include <zx_test.h>

#define SCREEN_BASE 0xc000u
#include "console_screen_setup.h"

static volatile uint8_t *const screen = (volatile uint8_t *)SCREEN_BASE;
extern const uint8_t font_8x8_zx_system[96][8];

static void check_text(void) {
    const uint16_t text_mode = TS_VIDEO_TEXT_640X240 | TS_VIDEO_FLAG_HIDE_TSU;
    uint16_t previous_mode;
    ts_map_ram_page(ZX_WINDOW_3, 0x71);
    memset((void *)screen, 0, 2048);
    ts_console_load_text_font(screen);
    ZX_ASSERT(!memcmp((const void *)(screen + 'A' * 8), font_8x8_zx_system['A' - 32], 8));
    ts_map_ram_page(ZX_WINDOW_3, 0x70);
    memset((void *)screen, 0, 0x4000);
    previous_mode = zx_get_video_mode();
    ZX_ASSERT(zx_set_draw_buffer(TS_VIDEO_TEXT_640X240, 0x70, screen) == ZX_OK);
    ZX_ASSERT(zx_get_video_mode() == previous_mode);
    ZX_ASSERT(zx_set_video_mode(text_mode) == ZX_OK);
    ZX_ASSERT(zx_display_page(0x70) == ZX_OK);
    ZX_ASSERT(zx_get_video_mode() == text_mode);
    ZX_ASSERT(zx_console_gotoxy(79, 29) == ZX_OK);
    ZX_ASSERT(zx_console_gotoxy(80, 29) != ZX_OK);
    ZX_ASSERT(zx_console_gotoxy(79, 30) != ZX_OK);
    ts_console_set_attribute(0x1e);
    ZX_ASSERT(zx_console_gotoxy(78, 28) == ZX_OK);
    printf("A%d\n", 42);
    zx_console_putc('Z');
    ZX_ASSERT(screen[0x1c4e] == 'A' && screen[0x1c4f] == '4' && screen[0x1d00] == 'Z' &&
              screen[0x1d01] == 0);
    ZX_ASSERT(screen[0x1cce] == 0x1e && screen[0x1ccf] == 0x1e && screen[0x1d80] == 0x1e);
    ZX_ASSERT(zx_console_gotoxy(3, 2) == ZX_OK);
    ZX_ASSERT(zx_console_puts("TSConf text ") == ZX_OK);
    printf("%d", 42);
    ZX_ASSERT(screen[0x203] == 'T' && screen[0x210] == '2');
    zx_test_step_shot("native-text-printf");

    ZX_ASSERT(zx_console_draw_op(3, 2, "A", ZX_TEXT_TRANSPARENT) == ZX_UNSUPPORTED);
    ZX_ASSERT(zx_console_set_text_bg(ZX_TEXT_TRANSPARENT) == ZX_OK);
    ZX_ASSERT(zx_console_putc('A') == ZX_UNSUPPORTED);
    ZX_ASSERT(zx_console_puts("AB") == ZX_UNSUPPORTED);
    ZX_ASSERT(zx_console_printf("AB") == -1);
    ZX_ASSERT(zx_console_set_text_bg(ZX_TEXT_OPAQUE) == ZX_OK);
    ZX_ASSERT(screen[0x203] == 'T' && screen[0x283] == 0x1e);

    ZX_ASSERT(zx_console_set_font(&zx_font5) == ZX_UNSUPPORTED);
    ZX_ASSERT(zx_console_clear() == ZX_OK);
    ZX_ASSERT(screen[0] == ' ' && screen[0x1d4f] == ' ' && screen[0x80] == 0x1e &&
              screen[0x1dcf] == 0x1e && screen[0x1d50] == 0 && screen[0x1dd0] == 0);
}

int main(void) {
    zx_test_init();
    ZX_ASSERT(zx_set_video_mode(TS_VIDEO_ZX_256X192 | TS_VIDEO_FLAG_HIDE_TSU) == ZX_OK);
    setup_console_screen();
    check_text();
    zx_test_finish();
    return 0;
}
