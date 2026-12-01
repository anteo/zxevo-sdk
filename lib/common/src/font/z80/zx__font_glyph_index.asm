        MODULE zx__font_glyph_index
INCLUDE "font/z80/zx_font.inc"

SECTION code_clib
PUBLIC zx__font_glyph_index

; Translate a code to an eight-row glyph index, using '?' outside the
; descriptor's range.
;
; A=code, HL=font descriptor. Return A=index. Preserve BC/HL/IX/IY;
; clobber F and DE.
zx__font_glyph_index:
        sub 32
        cp 96
        ret c
        cp 224
        jr nc,@fallback
        push hl
        ld de,ZX_FONT_FLAGS_OFFSET
        add hl,de
        bit ZX_FONT_EXTENDED_BIT,(hl)
        pop hl
        ret nz
@fallback:
        ld a,'?'-32
        ret
