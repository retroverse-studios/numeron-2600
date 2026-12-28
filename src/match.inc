; match.inc: two people compared, the kit's room 3.
;
; `first` holds the first person's Life Path and `total` the second's. The
; two are added in giant digits, a note at a time, until one digit or a master
; number is left. Then the chart, the NUMERON app's resonance scope: each
; person's number is a wave with that many cycles across the screen (11 has 2
; and 22 has 4, as in the app), and under them is the wave the two make
; together. The same two people always make the same picture, and it is not a
; score. Under it is a menu. The words for a pair are pages in report.inc.
;
; Comes from report.inc with mmode $FF, after the second person's answer or
; back from the pair's reading (state ST_READ).

mmode   = step                  ; $FF just arrived, 0 adding up, 1 the chart and the menu
mst     = w                     ; adding up: what happens next, MtStage
mrl     = nt                    ; bit n: small line n is to draw
mrlh    = term                  ; and its right half is next
mm      = term+1                ; columns of the middle line still to draw
mbig    = term+2                ; the giant number. $FF: none
msel    = term+3                ; the menu's choice, 0-2
mwait   = ti                    ; frames to wait
mtop    = head                  ; the top line's words
mgo     = gnum                  ; 1: to the reading once the picture has shut
; adding up
ma      = buf                   ; the two numbers
mb_     = buf+1
msum    = buf+2                 ; what they come to
mcur    = buf+3                 ; and how far the count is
mlen    = buf+4                 ; the middle line's sum: how many characters
mmid    = buf+5                 ; and which, 8 at most
; the chart, which draws itself when adding up is over
wbuf    = buf                   ; 19 rows of a column of a wave
wy      = buf+20                ; where each of the three waves was last
scol    = buf+23                ; the column to draw next. 12: done
p1      = field                 ; how far through its cycle each person's wave is, 0-95
p2      = rep
strace  = mbig                  ; which wave is next, 0-2

MBIG_TICKS = 26
SCOPE_TICKS = 44

        SUBROUTINE
MtWork  cmp #0
        bne .units
        jsr Sound
        lda mmode
        bpl .here
        jsr MtArrive
.here   jsr MtInput
        lda room                ; gone back?
        cmp #3
        bne .out
        jsr MtRun
        lda room
        cmp #3
        bne .out
        jsr MtColours
.units  lda mmode               ; $FF: here for half a frame, and nothing is set yet
        bmi .out
        jmp MtUnits
.out    rts

        SUBROUTINE
MtArrive
        ldy #NA_THEIRS+3        ; the friend's date, for qr.inc
.k      lda.wy day-NA_THEIRS,y
        jsr NamePoke
        dey
        cpy #NA_THEIRS
        bcs .k
        lda #1
        ldy #NA_PAL
        jsr NamePoke
        ldx #0
        stx mrl
        stx mrlh
        stx mm
        stx dg
        stx msel
        stx mst
        stx mwait
        stx mgo
        stx endt
        stx mmode
        stx irisT
        stx fast
        lda first
        sta ma
        lda total
        sta mb_
        lda state
        cmp #ST_READ
        bne .out
        lda #ST_END             ; back from the reading: straight to the chart
        sta state
        lda #6
        sta mst
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
MtInput lda btnNew
        and #$03
        bne .date
        bit btn                 ; fire held for a second: back to your own menu
        bmi .held
        lda #0
        sta hold
        beq .go
.held   inc hold
        lda hold
        cmp #60
        bne .go
.me     jsr Mine                ; your number and date again, and your menu
        lda #ST_MENU
        sta state
        lda #1
        sta room
        lda #$FF
        sta mmode
        rts
.date   lda #ST_BACK
.leave  sta state
        lda #0
        sta room
        sta AUDV0
        sta AUDV1
        ldx #5                  ; dl to dg: nothing of room 0's is waiting to draw
.z      sta dl,x
        dex
        bpl .z
        rts
.go     lda mgo
        bne .none
        lda mmode
        bne .menu
        bit btnNew              ; fire hurries the sum
        bpl .none
        lda #1
        sta fast
        lda #0
        sta mwait
.none   rts
.menu   bit btnNew
        bmi .choose
        lda joyNew
        and #$30
        beq .top
        ldx msel
        and #$20
        beq .up
        inx
        cpx #3
        bcc .set
        ldx #0
        beq .set
.up     dex
        bpl .set
        ldx #2
.set    stx msel
        lda #SFX_MOVE
        jmp Play0
.choose ldx msel
        beq .read
        dex
        bne .back
        lda #ST_PAIR            ; another friend: the first person stays
        bne .leave
.back   lda #SFX_MOVE
        jsr Play0
        jmp .me
.read   inc mgo
        lda #0
        sta irisT
        lda #SFX_COIN
        jmp Play0
.top    inc endt                ; the top line takes turns
        lda endt
        and #$7F
        bne .none
        ldx mtop
        inx
        cpx #R_HOW+1
        bcc .t
        ldx #R_MTOP1
.t      stx mtop
        lda mrl
        ora #1
        sta mrl
        rts

; ---------------------------------------------------------------- what is due
        SUBROUTINE
MtRun   lda iris                ; every step waits for the picture to stop moving,
        cmp irisT
        bne .out
        lda mrl                 ; and for the drawing
        ora mm
        ora dg
        bne .out
        lda mmode
        bne .chart
        lda mwait
        beq .ready
        dec mwait
.out    rts
.ready  ldx mst
        lda StageHi,x
        pha
        lda StageLo,x
        pha
        rts
.chart  lda mgo
        beq .out
        lda iris
        bne .out
        lda #ST_READ            ; to the pair's reading
        sta state
        lda #1
        sta room
        lda #$FF
        sta mmode
        rts

StageLo .byte <(MShut-1), <(MShow-1), <(MCount-1), <(MThere-1), <(MSplit-1), <(MDark-1), <(MChart-1)
StageHi .byte >(MShut-1), >(MShow-1), >(MCount-1), >(MThere-1), >(MSplit-1), >(MDark-1), >(MChart-1)

; Next: stage X, after A frames, or at once if fire was pressed.
        SUBROUTINE
Next    stx mst
        ldx fast
        beq .w
        lda #0
.w      sta mwait
        rts

MShut   lda #0
        sta irisT
        lda #$1F                ; the friend's sums go, and the top line changes
        sta mrl
        lda #R_MADD
        sta mtop
        lda #4
        ldx #1
        jmp Next

; MShow: the two numbers, with a plus.
        SUBROUTINE
MShow   ldx #0
        lda ma
        jsr MidNum
        lda #M_PLUS
        sta mmid,x
        inx
        lda mb_
        jsr MidNum
        stx mlen
        lda ma
        sta mcur
        clc
        adc mb_
        sta msum
        lda #12
        sta mm
        lda ma
        jsr SetM
        lda #OPEN
        sta irisT
        lda #30
        ldx #2
        jmp Next

; SetM: the giant number is A.
SetM    sta mbig
        lda #12
        sta dg
        rts

; MidNum: number A on the end of the middle line, whose length is X.
        SUBROUTINE
MidNum  ldy #0
.t      cmp #10
        bcc .u
        sbc #10
        iny
        bne .t
.u      cpy #0
        beq .one
        sty mmid,x
        inx
.one    sta mmid,x
        inx
        rts

; MCount: one more, a note higher.
        SUBROUTINE
MCount  lda mcur
        cmp msum
        beq .there
        ldx fast
        beq .slow
        lda msum
        bne .set
.slow   adc #1                  ; carry is clear: mcur is less than msum
.set    sta mcur
        jsr SetM
        lda mcur
        cmp #30
        bcc .n
        lda #29
.n      eor #$1F                ; 31 less the count
        sta AUDF0
        lda #4
        sta AUDC0
        lda #6
        sta AUDV0
        lda #SFX_HUSH
        sta sfx
        lda #2
        sta sfxt
        lda #1
        ldx #2
        jmp Next
.there  lda #10
        ldx #3
        jmp Next

; MThere: and what they come to.
        SUBROUTINE
MThere  ldx mlen
        lda #M_EQ
        sta mmid,x
        inx
        lda msum
        jsr MidNum
        stx mlen
        lda #12
        sta mm
        lda #10
        sta flash
        lda #SFX_DING
        jsr Play0
        lda #50
        ldx #4
        jmp Next

; MSplit: two digits, and not a master number: add those.
        SUBROUTINE
MSplit  lda #0
        sta irisT
        lda msum
        cmp #10
        bcc .done
        cmp #11
        beq .done
        cmp #22
        beq .done
        cmp #33
        beq .done
        ldx #0
.t      cmp #10
        bcc .u
        sbc #10
        inx
        bne .t
.u      stx ma
        sta mb_
        lda #SFX_FALL
        jsr Play0
        lda #10
        ldx #1
        jmp Next
.done   lda msum
        sta both
        lda #SFX_ROLL
        jsr Play1
        lda #40
        ldx #5
        jmp Next

MDark   lda #SFX_WIN
        jsr Play0
        lda #SFX_WIN2
        jsr Play1
        lda #24
        sta flash
; MChart: dark, and the number for the pair is known. The menu and an empty
; chart, which then draws itself.
        SUBROUTINE
MChart  lda #1
        sta mmode
        lda #R_MTOP1
        sta mtop
        lda #$1F
        sta mrl
        lda #12
        sta mm
        lda #$FF
        jsr SetM
        lda #OPEN
        sta irisT
        lda #0
        sta endt
        sta scol
        sta p1
        sta p2
        lda WSmall              ; every wave starts from its middle
        sta wy
        sta wy+1
        lda WHalf
        asl
        sta wy+2
        rts

; ---------------------------------------------------------------- colour
        SUBROUTINE
MtColours
        lda iris
        cmp irisT
        beq .still
        bcs .shut
        adc #3
        cmp #OPEN
        bcc .set
        lda #OPEN
        bne .set
.shut   sbc #3
        bcs .set
        lda #0
.set    sta iris
.still  lda flash
        beq .nf
        dec flash
.nf     jsr Verdict
        sty bj                  ; 0 the same number, 1 a clash, 2 neither
        ldx #17
.z      lda NDist,x
        cmp iris
        bcs .dark
        lda flash
        bne .white
        lda mmode
        bne .chart
        lda MtGrad,x
        ora #$C0
        bne .put
.white  lda #$0E
        bne .put
.chart  lda #$1C                ; yours, gold
        cpx #4
        bcc .put
        lda #$9A                ; theirs, blue
        cpx #8
        bcc .put
        lda bj                  ; both together: a rainbow if they are the same,
        beq .rain
        lsr
        bcc .green
        lda frame               ; a red glow, once a second, if they clash,
        lsr
        lsr
        lsr
        lsr
        and #$03
        tay
        lda Glow,y
        bne .put
.green  lda #$CA                ; and green if not
        bne .put
.rain   stx bi
        lda frame
        lsr
        lsr
        clc
        adc bi
        and #$0F
        tay
        lda NRain,y
        bne .put
.dark   lda #0
.put    sta zc+Z_BIG,x
        dex
        bpl .z
        lda #0
        sta zc+Z_UND
        lda #$0E                ; white, but yellow for what the stick does
        sta zc+Z_MID
        ldx mtop
        cpx #R_HOW
        bne .w
        lda #$1C
.w      sta zc+Z_HEAD
        lda #$08
        ldx #3
.l      sta zc+Z_LINE,x
        dex
        bpl .l
        ldy bj
        lda VerdictCol,y
        sta zc+Z_LINE
        lda mmode
        beq .out
        ldx msel
        lda frame
        and #$10
        lsr
        lsr
        ora #$1A                ; or $1E
        sta zc+Z_LINE+1,x
.out    rts

Glow    .byte $46, $48, $4A, $48
VerdictCol .byte $0E, $4A, $CA
MtGrad  .byte $04, $04, $06, $06, $08, $08, $0A, $0C, $0E, $0E, $0C, $0A, $08, $08, $06, $06, $04, $04

; Verdict: Y = 0 if the two numbers are the same, 1 if they clash by
; tradition (1 and 8, 3 and 7, 4 and 5), 2 if neither.
        SUBROUTINE
Verdict ldy #0
        ldx total
        cpx first
        beq .out
        iny
        cpx #9
        bcs .no
        lda Foe,x
        cmp first
        beq .out
.no     iny
.out    rts

Foe     .byte 0, 8, 0, 7, 5, 4, 0, 3, 1

; ---------------------------------------------------------------- drawing, a piece at a time
        SUBROUTINE
MtUnits lda mm
        beq .big
        TIME_LEFT MID_TICKS+4
        bcc .out
        jsr MtMid
        jmp MtUnits
.big    lda dg
        beq .lines
        TIME_LEFT MBIG_TICKS
        bcc .out
        jsr MtBig
        jmp MtUnits
.lines  lda mrl
        beq .scope
        TIME_LEFT LINE_TICKS
        bcc .out
        jsr MtLine
        jmp MtUnits
.scope  lda mmode
        beq .out
        lda scol
        cmp #12
        bcs .out
        lda iris                ; the chart draws once it can be seen
        cmp #OPEN
        bne .out
        lda strace              ; the giant number's $FF is still there at first
        beq .quiet
        bpl .go
        lda #0
        sta strace
.quiet  lda sfx                 ; a column waits for the last sound to end
        ora sfx+1
        bne .out
.go     TIME_LEFT SCOPE_TICKS
        bcc .out
        jmp Scope               ; one wave of one column, and no more this time
.out    rts

; MtMid: the next column of the middle line: the sum, in the middle, or
; YOU TWO and the pair's number.
        SUBROUTINE
MtMid   dec mm
        lda mmode
        bne .two
        lda #12
        sec
        sbc mlen
        lsr
        sta bi
        lda mm
        sec
        sbc bi
        bcc .blank
        cmp mlen
        bcs .blank
        tax
        lda mmid,x
        bpl .t
.two    ldx mm
        cpx #9
        beq .num
        cpx #10
        beq .num
        lda YouTwo,x
        bpl .t
.num    lda both                ; its number, in columns 9 and 10, or 9 alone
        ldx #0
.d      cmp #10
        bcc .u
        sbc #10
        inx
        bne .d
.u      ldy mm
        cpy #9
        bne .right
        cpx #0
        beq .t                  ; one digit
        txa
        bpl .t
.right  cpx #0
        bne .t
.blank  lda #M_BLANK
.t      tay
        lda MMedLo,y
        sta sptr
        lda MMedHi,y
        sta sptr+1
        lda #SL_WORDS
        sta dslice
        lda #9
        sta rows
        lda #79-17
        sta low
        ldx mm
        jmp NuCol

; MtBig: the next column of the giant number, as BigUnit in game.inc.
        SUBROUTINE
MtBig   dec dg
        lda #SL_PICS
        sta dslice
        lda #35
        sta rows
        lda #79-55
        sta low
        lda mbig
        bmi .none
        ldx #0
.d      cmp #10
        bcc .u
        sbc #10
        inx
        bne .d
.u      ldy dg
        cpx #0
        beq .one
        cpy #6
        bcs .units
        tya                     ; tens in columns 2-5
        sec
        sbc #2
        jmp .col
.units  tax                     ; units in 6-9
        tya
        sbc #6                  ; carry is set
        jmp .col
.one    tax                     ; one digit, in columns 4-7
        tya
        sec
        sbc #4
.col    bcc .none
        cmp #4
        bcs .none
        tay
        lda MGLo,x
        clc
        adc MT36,y
        sta sptr
        lda MGHi,x
        adc #0
        bne .go
.none   lda #<Empty36
        sta sptr
        lda #>Empty36
.go     sta sptr+1
        ldx dg
        jmp NuCol

MT36    .byte 0, 36, 72, 108

; MtLine: half of the lowest small line that mrl asks for.
        SUBROUTINE
MtLine  ldx #0
        lda mrl
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda MtRow,x
        sta trow
        lda mtop
        cpx #0
        beq .words
        ldy mmode
        beq .blank
        cpx #1
        beq .verdict
        txa
        clc
        adc #R_MMENU1-2
        bne .words
.blank  lda #R_NONE
        beq .words
.verdict stx bi
        jsr Verdict
        ldx bi
        tya
        clc
        adc #R_SAME
.words  tay
        lda MWordLo,y
        sta tptr
        lda MWordHi,y
        sta tptr+1
        lda #SL_RWORDS
        sta dslice
        lda #12
        sta tlen
        lda mrlh
        sta tcol
        beq .left
        clc
        adc tptr
        sta tptr
        bcc .nc
        inc tptr+1
.nc     lda mrl
        and MtClr,x
        sta mrl
        lda #0
        beq .h
.left   lda #12
.h      sta mrlh
        jmp NuStr

MtRow   .byte 0, 56, 62, 68, 74
MtClr   .byte $FE, $FD, $FB, $F7, $EF

; Scope: 8 dots of one wave. A wave is joined up: each dot's column is lit
; from where the wave was to where it is.
        SUBROUTINE
Scope   ldx first               ; cycles across the screen
        lda Cycles,x
        sta bi
        ldx total
        lda Cycles,x
        sta bj
        ldx #18
        lda #0
.c      sta wbuf,x
        dex
        bpl .c
        lda #$80
        sta bk
        lda p1                  ; each of a column's three waves starts from here
        pha
        lda p2
        pha
.x      ldx strace
        beq .yours
        dex
        beq .theirs
        ldx p1
        ldy p2
        lda WHalf,x
        clc
        adc WHalf,y
        bpl .y
.yours  ldx p1
        lda WSmall,x
        bpl .y
.theirs ldx p2
        lda WSmall,x
.y      ldx strace              ; from the old height to the new
        ldy wy,x
        sta wy,x
        sta t0
        tya
        tax
.run    lda wbuf,x
        ora bk
        sta wbuf,x
        cpx t0
        beq .there
        bcc .up
        dex
        bpl .run
.up     inx
        bne .run
.there  lda p1                  ; one dot right
        clc
        adc bi
        cmp #96
        bcc .a
        sbc #96
.a      sta p1
        lda p2
        clc
        adc bj
        cmp #96
        bcc .b
        sbc #96
.b      sta p2
        lsr bk
        bne .x
        pla
        tay
        pla
        tax
        lda strace
        cmp #2
        beq .last
        stx p1                  ; the next wave covers the same 8 dots
        sty p2
.last   tay
        lda WaveRows,y
        sta rows
        lda WaveLow,y
        sta low
        lda #<wbuf
        sta sptr
        lda #0
        sta sptr+1
        ldx scol
        jsr NuCol
        ldx strace
        inx
        cpx #3
        bcc .s
        inc scol
        ldx bi                  ; two notes, one for each number, while it draws
        lda Note,x
        sta AUDF0
        ldx bj
        lda Note,x
        sta AUDF1
        lda #12
        sta AUDC0
        sta AUDC1
        lda #5
        sta AUDV0
        sta AUDV1
        lda #SFX_HUSH           ; and their end
        sta sfx
        sta sfx+1
        lda #9
        sta sfxt
        sta sfxt+1
        ldx #0
.s      stx strace
        rts

WaveRows .byte 6, 6, 18
WaveLow  .byte 79-26, 79-34, 79-55
Cycles  .byte 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4
Note    .byte 0, 29, 26, 23, 21, 19, 17, 15, 14, 12

        include "match_tables.inc"
