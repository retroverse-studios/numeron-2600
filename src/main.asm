; NUMERON for the Atari 2600: a birth date, and its digits added up until one is left.
;
; Built on the lab kit (kit/KIT.md): a 3E cartridge of 2K ROM slices with 1K
; of RAM for a picture of 96 by 80 dots. The program is the kit's room 0, in
; slice 0; what follows the answer is room 1, in slice 3. Slices 1 and 2 are
; pictures and words, made by tools/data.py, the
; title screen is room 2, in slice 4, two people compared are room 3, in
; slice 5, and the words of every fortune start at slice 6.

        processor 6502

SLICES          = 16            ; 32K. Each slice is 2K; the last is the kit's fixed slice
SL_MENU         = 0             ; room 0: the date, the sums and the answer
SL_PICS         = 1
SL_WORDS        = 2
SL_REPORT       = 3             ; room 1: the menu and the reading
SL_TITLE        = 4             ; room 2: the title screen
SL_MATCH        = 5             ; room 3: two people compared
SL_FORTUNE      = 6             ; and the reading's words, from here on

KIT_SCANLINES   = 1             ; a picture that does not flicker
KIT_NO_MULTIPLY = 1
KIT_NO_MULSA    = 1
KIT_NO_CELLS    = 1
KIT_NO_DOTS     = 1
KIT_NO_HELP     = 1
KIT_KEEP_SELECT = 1             ; SELECT goes back to the date without starting afresh

        include "kit_defs.inc"

        org ROOMZP
        include "game_zp.inc"
ZPEND
        IF ZPEND > $F4
            ECHO "the variables leave under 12 bytes for the stack"
            ERR
        ENDIF

        seg code

        org SL_MENU * $800
        rorg $F000
        include "game.inc"
        ECHO "slice 0, the program:", [$F800 - *]d, "bytes free"

        org SL_PICS * $800
        rorg $F000
        include "pics.inc"
        ECHO "slice 1, the pictures:", [$F800 - *]d, "bytes free"

        org SL_WORDS * $800
        rorg $F000
        include "words.inc"
        include "title_pieces.inc"
        ECHO "slice 2, the words:", [$F800 - *]d, "bytes free"

        org SL_REPORT * $800
        rorg $F000
        include "report.inc"
        ECHO "slice 3, the reading:", [$F800 - *]d, "bytes free"

        org SL_TITLE * $800
        rorg $F000
        include "title.inc"
        ECHO "slice 4, the title:", [$F800 - *]d, "bytes free"

        org SL_MATCH * $800
        rorg $F000
        include "match.inc"
        ECHO "slice 5, two people:", [$F800 - *]d, "bytes free"

        include "fortune.inc"   ; its own slices

        org (SL_FORTUNE + FORTUNE_SLICES) * $800
        rorg $F000
        ds (SLICES - 1 - SL_FORTUNE - FORTUNE_SLICES) * $800, $FF

        SUBROUTINE              ; the kit's local labels start afresh
        include "kit_fixed.inc"
