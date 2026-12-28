; NUMERON for the Atari 2600: a birth date, and its digits added up until one is left.
;
; Built on the lab kit (kit/KIT.md): a 3E cartridge of 2K ROM slices with 1K
; of RAM for a picture of 96 by 80 dots. The program is the kit's room 0, in
; slice 0; what follows the answer is room 1, in slice 3. Slices 1 and 2 are
; pictures and words, made by tools/data.py, the
; title screen is room 2, in slice 4, two people compared are room 3, in
; slice 5, and the words of every fortune start at slice 6. The numbers in a
; name are rooms 4 and 5, in slices 11 and 12. The QR code is room 6, in slices
; 15 and 16.

        processor 6502

SLICES          = 32            ; 64K. Each slice is 2K; the last is the kit's fixed slice
SL_MENU         = 0             ; room 0: the date, the sums and the answer
SL_PICS         = 1
SL_WORDS        = 2
SL_REPORT       = 3             ; room 1: the menu and the reading
SL_TITLE        = 4             ; room 2: the title screen
SL_MATCH        = 5             ; room 3: two people compared
SL_NAME         = 11            ; room 4: the numbers in a name,
SL_NAME2        = 12            ; and room 5
SL_FORTUNE      = 6             ; and the reading's words, from here to slice 10,
SL_MORE         = 13            ; and in 13 and 14
SL_QR           = 15            ; room 6: the QR code,
SL_QRPATH       = 16            ; and where its bits go
SL_RWORDS       = 17            ; the menus' and the reading's lines, and the kit's table of rooms
ROOMTAB_SLICE   = SL_RWORDS
SL_HOW          = 18            ; room 7: how it works, on one page
ROOM_HOW        = 7
HOW_BACK        = 0             ; where it goes back to: the first room, which shows the title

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
        include "name_far.inc"
        ECHO "slice 4, the title:", [$F800 - *]d, "bytes free"

        org SL_MATCH * $800
        rorg $F000
        include "match.inc"
        ECHO "slice 5, two people:", [$F800 - *]d, "bytes free"

        include "fortune.inc"   ; its own slices

        org SL_NAME * $800
        rorg $F000
        include "name.inc"
        ECHO "slice 11, a name:", [$F800 - *]d, "bytes free"

        org SL_NAME2 * $800
        rorg $F000
        include "name_sum.inc"
        ECHO "slice 12, its sum:", [$F800 - *]d, "bytes free"

        include "fortune_more.inc"

        include "qr.inc"
        ECHO "slice 15, the QR code:", [$F800 - *]d, "bytes free"

        org SL_QRPATH * $800
        rorg $F000
        include "qr_path.inc"
        ECHO "slice 16, its squares:", [$F800 - *]d, "bytes free"

        org SL_RWORDS * $800
        rorg $F000
        include "rwords.inc"
        include "cart_rooms.inc"
        ECHO "slice 17, more words:", [$F800 - *]d, "bytes free"

        org SL_HOW * $800
        rorg $F000
        include "how.inc"
        ECHO "slice 18, how it works:", [$F800 - *]d, "bytes free"

        SUBROUTINE              ; the kit's local labels start afresh
        include "kit_fixed.inc"
