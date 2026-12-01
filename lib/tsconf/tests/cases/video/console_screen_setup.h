/* Use the same screen colors and viewport for the console reference images. */
static const uint16_t palette[16] = {[1] = TS_PALETTE_RGB555(0, 0, 16),
                                     [10] = TS_PALETTE_RGB555(31, 0, 0),
                                     [14] = TS_PALETTE_RGB555(31, 31, 0)};

static void setup_console_screen(void) {
    ts_map_ram_page(ZX_WINDOW_3, 0x72);
    ts_fmaps_enable(SCREEN_BASE);
    ts_fmaps_write_words(TS_FMAPS_CRAM(SCREEN_BASE), palette, 16);
    ts_fmaps_disable();
    ts_video_set_border(0);
    ts_video_set_palette_select(0);
    ts_video_set_scroll(0, 0);
}
