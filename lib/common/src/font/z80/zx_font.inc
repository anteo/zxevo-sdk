; SDCC zx_font_t layout. The two presets share metrics and glyph data;
; each platform supplies the draw callback.
        DEFVARS 0 {
        ZX_FONT_GLYPHS_OFFSET  ds.w 1
        ZX_FONT_WIDTH_OFFSET   ds.b 1
        ZX_FONT_HEIGHT_OFFSET  ds.b 1
        ZX_FONT_ADVANCE_OFFSET ds.b 1
        ZX_FONT_FLAGS_OFFSET   ds.b 1
        ZX_FONT_DRAW_OFFSET    ds.w 1
        }
defc ZX_TEXT_BACKGROUND_ARG = 13    ; callback frame after saving IX
defc ZX_FONT_EXTENDED_BIT = 0       ; descriptor covers codes 32..255
defc ZX_FONT_EXTENDED = 1 << ZX_FONT_EXTENDED_BIT

        MACRO ZX_FONT8_DESCRIPTOR glyph_table, renderer, flags
        defw glyph_table
        defb 8,8,8,flags
        defw renderer
        ENDM

        MACRO ZX_FONT6_DESCRIPTOR glyph_table, renderer, flags
        defw glyph_table+32*8       ; Start the bitmap console at code 32.
        defb 6,8,6,flags+ZX_FONT_EXTENDED
        defw renderer
        ENDM

; DE=validated descriptor, B=advance. Publish both fields, refresh the
; platform's console geometry and home the adjacent column/row bytes.
; Font metrics can live separately so geometry need not link glyph data.
; A macro binds those addresses directly without a runtime pointer table.
; HL=0 on exit; AF/BC/DE volatile.
        MACRO ZX_FONT_INSTALL font_slot, advance_slot, update_geometry, cursor
        ld (font_slot),de
        ld a,b
        ld (advance_slot),a
        call update_geometry
        ld hl,0
        ld (cursor),hl
        ENDM
