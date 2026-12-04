#ifndef ZX_FONT_H
#define ZX_FONT_H

#include <stdint.h>

typedef struct zx_font zx_font_t;
typedef enum { ZX_TEXT_OPAQUE, ZX_TEXT_TRANSPARENT } zx_text_bg_t;

/* Render at pixel coordinates x/y using the selected surface. The platform
 * defines the color bytes passed by its console. Transparent rendering
 * preserves background pixels and existing bitmap attributes. The callback
 * leaves the console state and selected surface intact. */
typedef void (*zx_font_draw_fn)(uint16_t x, uint16_t y, const zx_font_t *font, uint8_t code,
                                uint8_t ink, uint8_t paper, zx_text_bg_t background);

/* Full CP866 table, indexed directly by code 0..255. The narrow renderer
 * reads bits 6..1 of each row. Hardware text uses all eight bits. */
extern const uint8_t zx_font6_data[256][8];

/* Built-in bitmap fonts. The 8x8 font advances eight pixels, and
 * zx_font6 draws and advances six pixels. */
extern const zx_font_t zx_font8;
extern const zx_font_t zx_font6;

/* Accept codes 32..255. Table-based renderers require 224 eight-byte glyphs. */
#define ZX_FONT_EXTENDED 0x01u

/* The built-in 8x8 font covers codes 32..127. Both built-in tables use eight
 * bytes per glyph, top row first. The 8x8 renderer reads bits 7..0. Width and
 * height are 1..8, and advance is at least width. Console rows advance by
 * eight pixels. In a table-based descriptor, glyphs points to code 32.
 * Custom fonts use flags 0 for codes 32..127 or ZX_FONT_EXTENDED for 32..255. */
struct zx_font {
    const uint8_t *glyphs;
    uint8_t width;
    uint8_t height;
    uint8_t advance;
    uint8_t flags;
    zx_font_draw_fn draw;
};

#endif
