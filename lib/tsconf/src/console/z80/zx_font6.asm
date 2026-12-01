        MODULE zx_font6
INCLUDE "font/z80/zx_font.inc"
SECTION rodata_clib
PUBLIC _zx_font6
EXTERN _zx_font6_data
EXTERN ts_font6_draw

_zx_font6:
        ZX_FONT6_DESCRIPTOR _zx_font6_data,ts_font6_draw,0
