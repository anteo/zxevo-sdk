        MODULE zx__font_rows
SECTION code_clib
PUBLIC zx__font_rows
EXTERN zx__font_glyph_index

; Locate the selected eight-row glyph in the descriptor's table.
;
; A=code, HL=font descriptor. Return HL. Preserve BC/IX/IY, clobber AF/DE.
zx__font_rows:
        call zx__font_glyph_index
        ld e,(hl)
        inc hl
        ld d,(hl)
        ld l,a
        ld h,0
        add hl,hl
        add hl,hl
        add hl,hl
        add hl,de
        ret
