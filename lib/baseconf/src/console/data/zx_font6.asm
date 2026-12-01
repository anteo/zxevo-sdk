        MODULE zx_font6
INCLUDE "font/z80/zx_font.inc"
INCLUDE "console/font_flags.inc"

SECTION rodata_clib
PUBLIC _zx_font6
EXTERN _zx_font6_data
EXTERN _bc__font6_draw

_zx_font6:
        ZX_FONT6_DESCRIPTOR _zx_font6_data,_bc__font6_draw,BC_FONT_TEXT_BACKEND
