; This cartridge's own routines in the fixed slice: what must run while the
; cartridge's RAM, or a slice of data, is in the window instead of the program.
; The kernel and copies are Many Worlds' (retroverse-studios/many-worlds).
;
;   NuKernel  the picture, with a colour for every row, in scanlines
;   NuCol     a column of a picture, from a data slice to the RAM
;   NuStr     words from a data slice to the picture
;   NuPut     one byte to the picture
;   Peek      one byte of a data slice
;   NamePeek, NamePoke   one byte of the second bank of RAM, where name.inc keeps the name
;   Sound, Play0, Play1   the two voices, for every part of the program. Sound
;             also goes to the title when nothing has been touched for two minutes
;   Mine      the first person's date and number back, after a friend's

; The zone of each row, by the kernel's index: 79 - row.
; Rows 0-5 the top line; 6-17 the middle line; 18-19 the mark; 20-55 the
; giant number; 56-79 the four small lines, six rows each.
        IF >* != >(* + 79)
            ALIGN 256
        ENDIF
ZoneOf  ds 6, Z_LINE+3
        ds 6, Z_LINE+2
        ds 6, Z_LINE+1
        ds 6, Z_LINE
.z      SET 17
        REPEAT 18
        .byte .z, .z
.z      SET .z - 1
        REPEND
        ds 2, Z_UND
        ds 12, Z_MID
        ds 6, Z_HEAD
        IF >ZoneOf != >(ZoneOf + 79)
            ECHO "ZoneOf crosses a page: the kernel's ldx would take a cycle more"
            ERR
        ENDIF

; ---------------------------------------------------------------- the kernel
; The kit's scanline picture (kit/KIT.md, "Scanlines, not flicker") with a
; colour for each row, set while the beam is still left of the picture. The
; top line of a row shows the even strips and the bottom line the odd ones,
; so nothing flickers. An HMOVE at the start of the bottom line moves the
; players 8 dots right, and one at its very end, cycle 73, moves them back.
NuKernel
        lda #RAM_PIC
        sta $3E
        ldy #79
        IF (<*) > $94           ; the loop must not cross a page
            jmp .go
            ALIGN 256
        ENDIF
.go     sta WSYNC
NuS     ldx ZoneOf,y            ; 4
        lda zc,x                ; 8
        sta COLUP0              ; 11
        sta.w COLUP1            ; 15
        lda COL0,y              ; 19
        sta GRP0                ; 22
        lda COL2,y              ; 26
        sta GRP1                ; 29
        ldx COL8,y              ; 33
        lda COL4,y              ; 37
        sta GRP0                ; 40
        lda COL6,y              ; 44
        sta GRP1                ; 47
        stx GRP0                ; 50
        lda COL10,y             ; 54
        sta GRP1                ; 57
        lda #$80                ; 59
        sta HMP0                ; 62
        sta HMP1                ; 65
        sta WSYNC
        sta HMOVE               ; 3
        lda COL1,y              ; 7
        sta GRP0                ; 10
        lda COL3,y              ; 14
        sta GRP1                ; 17
        ldx COL9,y              ; 21
        jsr Return              ; 33: time to pass. The stack is empty here
        bit frame               ; 36
        lda COL5,y              ; 40
        sta GRP0                ; 43
        lda COL7,y              ; 47
        sta GRP1                ; 50
        stx GRP0                ; 53
        lda COL11,y             ; 57
        sta GRP1                ; 60
        lda #0                  ; 62
        sta HMP0                ; 65
        sta HMP1                ; 68
        dey                     ; 70
        sta HMOVE               ; 73: late, so 0 is 8 dots left
        bpl NuS                 ; 76, the next line's 0
        IF >NuS != >*
            ECHO "NuKernel's loop crosses a page: the branch back would take a cycle more"
            ERR
        ENDIF
        jmp HiOff

; ---------------------------------------------------------------- copies
; NuCol: rows+1 bytes from sptr, in slice dslice, to column X (0-11) of the
; picture, bottom row first, from the kernel's index `low` up.
        SUBROUTINE
NuCol   lda ColWLo,x
        clc
        adc low
        sta wp
        lda ColWHi,x
        sta wp+1
        ldy rows
.c      ldx dslice
        stx $3F
        lda (sptr),y
        ldx #RAM_PIC
        stx $3E
        sta (wp),y
        dey
        bpl .c
NuBack  lda curslice
        sta $3F
        rts

; NuStr: tlen characters from tptr, in slice dslice, at tcol, trow. DrawStr
; puts curslice back after every pair, so for this call curslice is dslice.
        SUBROUTINE
NuStr   lda curslice
        pha
        lda dslice
        sta curslice
        sta $3F
        jsr DrawStr
        pla
        sta curslice
        sta $3F
        rts

; NuPut: byte A to column X (0-11), kernel index Y (79 - row).
        SUBROUTINE
NuPut   pha
        lda ColWLo,x
        sta wp
        lda ColWHi,x
        sta wp+1
        lda #RAM_PIC
        sta $3E
        pla
        sta (wp),y
        jmp NuBack

; Peek: A = the byte at sptr,Y in slice dslice. Changes X.
Peek    ldx dslice
        stx $3F
        lda (sptr),y
        ldx curslice
        stx $3F
        rts

; NamePeek: A = byte Y of the second bank. NamePoke: A to it. Both change X.
NamePeek
        ldx #1
        stx $3E
        lda $F000,y
        ldx curslice
        stx $3F
        rts
NamePoke
        ldx #1
        stx $3E
        sta $F400,y
        ldx curslice
        stx $3F
        rts

; ---------------------------------------------------------------- sound
; Two voices. A sound is a list of steps: tone, pitch, volume, frames. 0 frames ends it.
        SUBROUTINE
Play0   ldx #0
        beq .p
Play1   ldx #1
.p      sta sfx,x
        lda #0
        sta sfxt,x
        rts

        SUBROUTINE
Sound   lda joy
        ora btn
        bne .busy
        lda frame
        bne .go
        inc idle
        lda idle
        cmp #IDLE_TURNS
        bcc .go
        lda room                ; the title is where it goes
        cmp #2
        beq .busy
        lda #2
        sta room
        lda #$FF
        sta step
        pla                     ; and this room does no more: back to the kit
        pla
        rts
.busy   lda #0
        sta idle
.go     ldx #1
.v      lda sfxt,x
        beq .next
        dec sfxt,x
        jmp .n
.next   ldy sfx,x
        beq .n
        lda SfxTab+3,y
        beq .stop
        sta sfxt,x
        lda SfxTab,y
        sta AUDC0,x
        lda SfxTab+1,y
        sta AUDF0,x
        lda SfxTab+2,y
        sta AUDV0,x
        tya
        clc
        adc #4
        sta sfx,x
        bne .n
.stop   sta AUDV0,x
        sta sfx,x
.n      dex
        bpl .v
        rts

SfxTab  .byte 0
SFX_HUSH  = * - SfxTab
        .byte 0, 0, 0, 0
SFX_TICK  = * - SfxTab
        .byte 4, 17, 5, 1,   0, 0, 0, 0
SFX_MOVE  = * - SfxTab
        .byte 12, 14, 6, 2,  0, 0, 0, 0
SFX_GO    = * - SfxTab
        .byte 4, 29, 6, 5,   4, 23, 6, 5,   4, 19, 6, 9,   0, 0, 0, 0
SFX_LAND  = * - SfxTab          ; a digit lands
        .byte 6, 10, 10, 2,  6, 20, 7, 3,   6, 30, 4, 3,   0, 0, 0, 0
SFX_FALL  = * - SfxTab          ; the total falls apart
        .byte 12, 9, 8, 3,   12, 12, 8, 3,  12, 15, 7, 3,  12, 19, 7, 3,  12, 24, 6, 3,  12, 30, 5, 5,  0, 0, 0, 0
SFX_DING  = * - SfxTab          ; one digit left
        .byte 4, 14, 8, 4,   4, 9, 8, 6,    4, 9, 4, 6,    4, 9, 2, 8,    0, 0, 0, 0
SFX_ROLL  = * - SfxTab          ; the dark before the answer
        .byte 8, 20, 2, 12,  8, 18, 3, 12,  8, 16, 4, 12,  8, 14, 6, 12,  8, 12, 8, 14,  0, 0, 0, 0
SFX_COIN  = * - SfxTab          ; the fortune machine takes a coin
        .byte 4, 7, 8, 3,    4, 5, 8, 8,    4, 5, 3, 6,    8, 12, 5, 3,   0, 0, 0, 0
SFX_DROP  = * - SfxTab          ; the title's coin: it rings, falls and rattles in
        .byte 4, 5, 8, 3,    4, 3, 8, 7,    4, 3, 4, 8,    0, 0, 0, 9,    12, 6, 7, 2,  12, 9, 6, 2,  8, 6, 6, 2,   12, 14, 6, 3, 0, 0, 0, 0
SFX_PAGE  = * - SfxTab          ; a page turns
        .byte 8, 4, 4, 2,    8, 8, 5, 2,    8, 14, 3, 3,   0, 0, 0, 0
SFX_STOP  = * - SfxTab          ; there is no page that way
        .byte 6, 24, 6, 5,   0, 0, 0, 0
SFX_WIN   = * - SfxTab
        .byte 4, 29, 8, 7,   4, 23, 8, 7,   4, 19, 8, 7,   4, 14, 9, 14,  4, 19, 7, 7,   4, 14, 9, 30,  4, 14, 4, 14,  0, 0, 0, 0
SFX_WIN2  = * - SfxTab          ; under it
        .byte 12, 19, 7, 14, 12, 15, 7, 14, 12, 19, 7, 21, 12, 9, 7, 30,  12, 9, 3, 14,  0, 0, 0, 0

IDLE_TURNS = 28                 ; of 256 frames: two minutes

; Mine: if there is a friend, `first` and the date kept in the second bank are
; the first person's. Put them back. Either way there is only one person now.
        SUBROUTINE
Mine    lda first
        beq .out
        bmi .one                ; a name's reading, and no friend
        sta total
        ldy #NA_MINE+3
.d      jsr NamePeek
        sta.wy day-NA_MINE,y
        dey
        cpy #NA_MINE
        bcs .d
.one    lda #0
        sta first
.out    rts

; ---------------------------------------------------------------- for a name (name_shared.inc)
; Digits: A as hundreds, tens and units in bi, bj and bk. Y = where the first is, 0-2.
        SUBROUTINE
Digits  ldx #0
        stx bi
        stx bj
.h      cmp #100
        bcc .t
        sbc #100
        inc bi
        bne .h
.t      cmp #10
        bcc .u
        sbc #10
        inc bj
        bne .t
.u      sta bk
        ldy #0
        lda bi
        bne .out
        iny
        lda bj
        bne .out
        iny
.out    rts

; Every room's colours use these two: how far each zone is from the middle, and the rainbow.
NDist   .byte 8, 7, 6, 5, 4, 3, 2, 1, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8
NRain   .byte $1A, $2A, $3A, $4A, $5A, $6A, $7A, $8A, $9A, $AA, $BA, $CA, $DA, $EA, $FA, $1C
BigAt   .byte 0, 2, 4           ; the first column of three digits, two, or one
NT36    .byte 0, 36, 72, 108
        include "name_fixed.inc"
