; IX points at the saved IX in the font callback. The dispatcher allocates
; the first five bytes. The ZX bitmap backend adds six more.
defc BC_FONT6_SOURCE      = -2      ; glyph[0], word
defc BC_FONT6_WIDTH       = -3
defc BC_FONT6_HEIGHT      = -4
defc BC_FONT6_BACKGROUND  = -5
defc BC_FONT6_ATTRIBUTE   = -6
defc BC_FONT6_SHIFT       = -7      ; x & 7
defc BC_FONT6_SPAN        = -8      ; shift + width
defc BC_FONT6_GLYPH_MASK  = -9      ; high width bits
defc BC_FONT6_KEEP_FIRST  = -10
defc BC_FONT6_KEEP_SECOND = -11

; The packed 6x8 backends push BC then HL from bc__font6_packed_colors.
; Two colors in each byte name the left and right pixel, respectively.
defc BC_FONT6_PAPER_PAPER = -6
defc BC_FONT6_INK_INK     = -7
defc BC_FONT6_INK_PAPER   = -8
defc BC_FONT6_PAPER_INK   = -9
