; title.inc: the title screen, the kit's room 2. A tin fortune teller in a
; glass booth, drawn by tools/title.py, waits for a coin. Its eyes move, the
; number in its ball changes, and the ball's rows glow in a moving rainbow.
; Fire drops the coin, and then the date is asked for.
;
; game.inc starts here at power on, with tmode $FF. The menu's last choice comes
; back here, and so does two minutes with nothing touched (Sound, in the fixed
; slice). Whoever is next starts afresh. Nothing here is needed
; later, so its variables are the sums' and the reading's.

tmode   = step                  ; $FF just arrived, 0 waiting, else frames since the coin
tcols   = w                     ; columns of the picture still to draw
tpatch  = nt                    ; to draw: bit 0 the eyes, bit 1 the number, bit 2 the coin, 3 the words
teyes   = term                  ; which eyes
tnum    = term+1                ; which number, 0-8
tcoin   = term+2                ; which coin
tsay    = term+3                ; which words
tright  = ti                    ; their right half is next
tdone   = target                ; the rows the date does not draw have been cleared

TCOL_TICKS = 42                 ; a column of 80 rows
TPATCH_TICKS = 18               ; a moving piece: two columns of up to 10 rows
TSAY_TICKS = 32                 ; half the words
TCLEAR_TICKS = 40               ; clearing three rows

        SUBROUTINE
TiWork  cmp #0
        bne .units
        jsr Sound
        lda tmode
        bpl .here
        ldx #0
        stx tmode
        stx iris
        stx teyes
        stx tnum
        stx tcoin
        stx tright
        stx tdone
        stx endt
        stx first
        inx                     ; the next person's date starts from 1 JAN 1980
        stx day
        stx mon
        ldx #80
        stx yr
        ldx #SAY_FIRE
        stx tsay
        ldx #12
        stx tcols
        ldx #$0F
        stx tpatch
        ldx #OPEN
        stx irisT
.here   jsr TiInput
        jsr TiColours
.units  lda tmode               ; $FF: here for half a frame, and nothing is set yet
        bmi .out
        jmp TiUnits
.out    rts

; ---------------------------------------------------------------- what happens
        SUBROUTINE
TiInput lda tmode
        bne .coin
        lda btnNew              ; fire, RESET or SELECT: the coin drops
        beq .wait
        lda #SAY_THANKS
        sta tsay
        lda #0
        sta tright
        lda tpatch
        ora #8
        sta tpatch
        lda #SFX_DROP
        jsr Play0
        inc tmode
.out    rts
; Waiting: a new number each second, new eyes twice a second, and new words
; every two seconds.
.wait   lda joyNew              ; down: how it works
        and #$20
        beq .stay
        lda #ROOM_HOW
        sta nextroom
        rts
.stay   inc endt
        lda endt
        and #$1F
        bne .out
        lda endt
        lsr
        lsr
        lsr
        lsr
        lsr                     ; 0-7: half seconds
        tax
        lda EyeSeq,x
        sta teyes
        lda tpatch
        ora #1
        sta tpatch
        txa
        lsr
        bcs .out
        ldy tnum
        iny
        cpy #9
        bcc .n
        ldy #0
.n      sty tnum
        lda tpatch
        ora #2
        sta tpatch
        txa
        and #3
        bne .out
        ldy tsay
        iny
        cpy #SAY_THANKS
        bcc .s
        ldy #0
.s      sty tsay
        lda #0
        sta tright
        lda tpatch
        ora #8
        sta tpatch
        rts
; The coin: seen flat, turned, on its edge, gone. Then the ball flashes, and
; the picture shuts.
.coin   inc tmode
        lda tmode
        ldx #4
.c      cmp CoinAt,x
        beq .at
        dex
        bpl .c
        cmp #46
        beq .flash
        cmp #72
        beq .shut
        cmp #84
        bcc .out2
        lda tdone               ; all dark, and the leftover rows cleared
        beq .late
        lda #ST_BACK
        sta state
        lda #0
        sta room
.out2   rts
.late   dec tmode               ; or wait for that
        rts
.at     lda CoinSeq,x
        sta tcoin
        lda tpatch
        ora #4
        sta tpatch
        rts
.flash  lda #20
        sta flash
        lda #SFX_DING
        jmp Play0
.shut   lda #0
        sta irisT
        rts

EyeSeq  .byte 0, 1, 1, 0, 3, 0, 2, 2
CoinAt  .byte 2, 12, 20, 28, 34
CoinSeq .byte 1, 2, 3, 2, 0

; ---------------------------------------------------------------- colour
        SUBROUTINE
TiColours
        lda iris
        cmp irisT
        beq .still
        bcs .dn
        lda tcols               ; opens once it is all drawn
        bne .still
        inc iris
        bne .still
.dn     dec iris
.still  lda flash
        beq .nf
        dec flash
.nf     ldx #17
.z      lda NDist,x
        cmp iris
        bcs .dark
        cpx #10
        bcc .booth
        lda flash
        bne .white
        stx bi                  ; the ball's rows
        lda frame
        lsr
        lsr
        clc
        adc bi
        and #$0F
        tay
        lda NRain,y
        bne .put
.white  lda #$0E
        bne .put
.booth  lda TiBooth,x
        bne .put
.dark   lda #0
.put    sta zc+Z_BIG,x
        dex
        bpl .z
        ldx #6                  ; the rest: dark until the booth is half open
        lda iris
        cmp #5
        bcs .lit
        lda #0
.d      sta zc+Z_HEAD,x
        dex
        bpl .d
        rts
.lit    lda TiRest,x
        sta zc+Z_HEAD,x
        dex
        bpl .lit
        ldx tsay                ; the words: white, or yellow for what fire does
        lda TiInk,x
        sta zc+Z_HEAD+5
        lda frame               ; the lamps blink
        and #$10
        beq .out
        lda #$16
        sta zc+Z_HEAD
.out    rts

TiRest  .byte $1E, $4A, $18, $18, $1C, $0E, $46 ; lamps, sign, rail, counter, slot, words, foot

; ---------------------------------------------------------------- drawing, a piece at a time
        SUBROUTINE
TiUnits
.next   lda tcols
        beq .patch
        TIME_LEFT TCOL_TICKS
        bcc .out
        lda #SL_TITLE
        sta dslice
        dec tcols
        ldx tcols
        lda TiColLo,x
        sta sptr
        lda TiColHi,x
        sta sptr+1
        lda #79
        sta rows
        lda #0
        sta low
        jsr NuCol
        jmp .next
.patch  lda tpatch
        beq .clear
        cmp #8
        bcs .words
        TIME_LEFT TPATCH_TICKS
        bcc .out
        jsr Patch
        jmp .next
.words  TIME_LEFT TSAY_TICKS
        bcc .out
        jsr Say
        jmp .next
.clear  lda tmode               ; going, and dark?
        beq .out
        lda iris
        ora tdone
        bne .out
        TIME_LEFT TCLEAR_TICKS
        bcc .out
        jsr Leftover
.out    rts

; Patch: the lowest piece that tpatch asks for, in columns 5 and 6.
        SUBROUTINE
Patch   ldx #SL_WORDS
        stx dslice
        ldx #0
        lsr
        bcs .got
        inx
        lsr
        bcs .got
        inx
.got    lda PatchOff,x
        clc
        adc teyes,x             ; teyes, tnum, tcoin
        tay
        lda PatchLo,y
        sta sptr
        lda PatchHi,y
        sta sptr+1
        lda PatchRows,x
        sta rows
        lda PatchLow,x
        sta low
        lda tpatch
        and PatchClr,x
        sta tpatch
        ldx #5
        jsr NuCol
        lda sptr                ; and the column after it
        sec
        adc rows
        sta sptr
        bcc .nc
        inc sptr+1
.nc     ldx #6
        jmp NuCol

PatchClr .byte $FE, $FD, $FB

; Say: half of the words, 10 characters.
        SUBROUTINE
Say     ldx tsay
        lda SayLo,x
        sta tptr
        lda SayHi,x
        sta tptr+1
        lda #68
        sta trow
        lda #10
        sta tlen
        lda #2
        ldx tright
        beq .left
        lda tptr
        clc
        adc #10
        sta tptr
        bcc .nc
        inc tptr+1
.nc     lda tpatch
        and #$F7
        sta tpatch
        lda #12
        ldx #0
        beq .go
.left   inx
.go     stx tright
        sta tcol
        jmp DrawStr

; Leftover: rows 6, 7 and 19 dark, which the date's screen does not draw.
        SUBROUTINE
Leftover
        ldx #11
.c      ldy #79-6
        lda #0
        jsr NuPut
        ldy #79-7
        lda #0
        jsr NuPut
        ldy #79-19
        lda #0
        jsr NuPut
        dex
        bpl .c
        inc tdone
        rts

        include "title_pic.inc"
