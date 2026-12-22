; NUMERON for the Atari 2600: a birth date, and its digits added up until one is left.
;
; Built on the lab kit (kit/KIT.md): a 3E cartridge of 2K ROM slices with 1K
; of RAM for a picture of 96 by 80 dots. The program is the kit's room 0, in
; slice 0. Slices 1 and 2 are pictures and words, made by tools/data.py.

        processor 6502

SLICES          = 16            ; 32K. Each slice is 2K; the last is the kit's fixed slice
SL_MENU         = 0             ; room 0: here, the whole program
SL_PICS         = 1
SL_WORDS        = 2

KIT_SCANLINES   = 1             ; a picture that does not flicker
KIT_NO_MULTIPLY = 1
KIT_NO_MULSA    = 1
KIT_NO_CELLS    = 1
KIT_NO_DOTS     = 1
KIT_NO_HELP     = 1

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
        ECHO "slice 2, the words:", [$F800 - *]d, "bytes free"

        org (SL_WORDS + 1) * $800
        rorg $F000
        ds (SLICES - 2 - SL_WORDS) * $800, $FF

        include "kit_fixed.inc"
