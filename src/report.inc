; report.inc: what comes after the answer. The kit's room 1.
;
; The menu keeps the giant number on show, with three choices under it. The
; reading has three cards, LIGHT, TRUTH and SHADOW, of two pages each. Down
; and up turn the pages, and run on from card to card; left and right change
; the card. The words are packed: tools/fortune.py. For two people, match.inc
; sends for a reading of one card, YOU TWO.
;
; game.inc gets here by adding 1 to `room`, with rmode $FF, and Leave goes
; back. The picture is not cleared between them. The sums are over by now,
; so most of their variables are used again here.

rmode   = step                  ; $FF just arrived, 0 the menu, 1 a reading
rpend   = w                     ; what to draw once the picture has shut: 1 a page, 2 the menu
rl      = nt                    ; bit n: small line n is to draw, as dl
rlh     = term                  ; and its right half is next
rbl     = term+1                ; the reading's line to draw next, 0-5. 6: none
rbs     = term+2                ; 0 unpack it, 1 its left half, 2 its right
rm      = term+3                ; columns of the middle line still to draw
rsel    = ti                    ; the menu's choice, 0-3
rcard   = field                 ; 0 light, 1 truth, 2 shadow, 3 the two of you
rpage   = rep                   ; 0 or 1
buf     = target                ; 24 bytes, to du: a line of the reading, unpacked
        IF buf + 24 > dg
            ECHO "the line's buffer runs into dg"
            ERR
        ENDIF

EXP_TICKS = 42                  ; unpacking a line
RBIG_TICKS = 24                 ; a column of the giant number

        SUBROUTINE
RpWork  cmp #0
        bne .units
        jsr Sound
        lda rmode
        bpl .here
        jsr Arrive
.here   jsr RpInput
        lda room                ; gone back?
        cmp #1
        bne .out
        jsr RpStep
        jsr RpColours
.units  lda rmode               ; $FF: here for half a frame, and nothing is set yet
        bmi .out
        jmp RpUnits
.out    rts

        SUBROUTINE
Arrive  ldx #0
        stx rmode
        stx rsel
        stx rpend
        stx rlh
        stx rm
        stx dg
        stx endt
        lda #6
        sta rbl
        lda #$1F
        sta rl
        lda #R_CHOOSE
        sta head
        lda first
        beq .out
        lda state               ; two people: from match.inc, for their reading,
        cmp #ST_READ
        bne .match
        lda #3
        sta rcard
        stx rpage
        stx rl
        inc rpend
.out    rts
.match  lda #3                  ; or on the way there, after the second answer
        sta room
        lda #$FF
        sta rmode
        rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
RpInput lda btnNew
        and #$03
        bne .date
        bit btn                 ; fire held for a second: back to the date
        bmi .held
        lda #0
        sta hold
        beq .go
.held   inc hold
        lda hold
        cmp #60
        bcc .go
.date   lda #ST_BACK
; Leave: to room 0, which does what state A asks.
Leave   sta state
        ldx #0
        stx room
        stx dl
        stx lhalf
        stx dch
        stx dm
        stx du
        stx dg
        rts
.go     lda rmode
        bne Reading

; The menu.
        bit btnNew
        bmi .choose
        lda joyNew
        and #$30
        bne .move
        jmp Turnover
.move   ldx rsel
        and #$20
        beq .up
        inx
        cpx #4
        bcc .set
        ldx #0
        beq .set
.up     dex
        bpl .set
        ldx #3
.set    stx rsel
        lda #SFX_MOVE
        jmp Play0
.choose ldx rsel
        beq .read
        dex
        beq .match
        dex
        bne .date
        lda #ST_AGAIN
        bne Leave
.match  lda total
        sta first
        lda #ST_PAIR
        bne Leave
.read   stx rcard
        stx rpage
        lda #SFX_COIN
        ldx #1
Shut    stx rpend
        ldx #0
        stx irisT
        stx endt
        jmp Play0

; The reading.
        SUBROUTINE
Reading bit btnNew
        bpl .stick
        ldx #2                  ; fire: back to the menu
        lda #SFX_MOVE
        bne Shut
.stick  ldx rcard
        lda joyNew
        cpx #3
        bcs .pair
        asl
        bcs .right
        bmi .left
        asl                     ; carry: down. Bit 7: up
        asl
        bcs .down
        bmi .up
        jmp Turnover
.right  inx
        cpx #3
        bcc .first
        ldx #0
        beq .first
.left   dex
        bpl .first
        ldx #2
.first  lda #0
        beq .new
.down   lda rpage
        beq .second
        inx                     ; the next card
        cpx #3
        bcc .first
.stop   lda #SFX_STOP           ; no more that way
        jmp Play0
.up     lda rpage
        bne .first
        dex
        bmi .stop
.second lda #1
.new    stx rcard
        sta rpage
        lda #SFX_PAGE
        ldx #1
        bne Shut

; Two people: one card, and every way turns its page.
.pair   and #$F0
        beq Turnover
        and #$A0                ; right or down: the second
        beq .p
        lda #1
.p      cmp rpage
        beq .stop
        bne .new

; Turnover: the top line takes turns.
Turnover
        inc endt
        lda endt
        and #$7F
        bne .out
        ldx #R_BACK
        lda rmode
        bne .read
        ldx #R_HOW
.read   cpx head
        beq .main
        stx head
        bne .put
.main   jsr MainHead
.put
        lda rl
        ora #1
        sta rl
.out    rts

; MainHead: the top line's own words.
        SUBROUTINE
MainHead
        lda #R_CHOOSE
        ldx rmode
        beq .put
        lda #R_PAIR
        ldx first
        bne .put
        lda total
        jsr NumIdx
        txa
        clc
        adc #R_NUM
.put    sta head
        rts

; NumIdx: number A's place in the list of numbers, in X: 1 to 9, 11, 22, 33.
NumIdx  tax
        dex
        cpx #9
        bcc .x
        ldx #9
        cmp #22
        bcc .x
        inx
        cmp #33
        bcc .x
        inx
.x      rts

; ---------------------------------------------------------------- what is due
; RpStep: when the picture has shut, set the new one drawing. When all is
; drawn, open it.
        SUBROUTINE
RpStep  lda iris
        ora irisT
        bne .out
        ldx rpend
        beq .open
        sta rpend
        sta rbs
        sta rlh
        dex
        bne .menu
        lda #12
        sta rm
        lda rmode
        beq .all
        lda #$04                ; only the page's number, and the top line if it is late
        ora rl
        bne .lines
.all    inc rmode
        jsr MainHead
        lda #$1F
.lines  sta rl
        lda #0
        sta rbl
        sta dg
        jmp FindPage
.menu   sta rmode
        lda first
        beq .one
        lda #3                  ; two people: back to match.inc's menu
        sta room
        lda #$FF
        sta rmode
        rts
.one    lda #6
        sta rbl
        lda #12
        sta dg
        sta rm
        lda #R_CHOOSE
        sta head
        lda #$1F
        sta rl
.out    rts
.open   lda rl
        ora rm
        ora dg
        bne .out
        lda rbl
        cmp #6
        bne .out
        lda #OPEN
        sta irisT
        rts

; ---------------------------------------------------------------- colour
        SUBROUTINE
RpColours
        lda iris                ; three steps a frame: a page should turn quickly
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
.still  ldy rcard
        ldx #17
.z      lda RpDist,x
        cmp iris
        bcs .dark
        lda rmode
        beq .rain
        lda RpLum,x
        ora CardHue,y
        bne .put
.rain   stx bi
        lda frame
        lsr
        lsr
        clc
        adc bi
        and #$0F
        tax
        lda RpRain,x
        ldx bi
        jmp .put
.dark   lda #0
.put    sta zc+Z_BIG,x
        dex
        bpl .z
        lda #0
        sta zc+Z_UND
        lda #$0C
        sta zc+Z_HEAD
        lda #$08
        ldx #3
.l      sta zc+Z_LINE,x
        dex
        bpl .l
        lda rmode
        bne .read
        lda #$1C
        sta zc+Z_MID
        ldx rsel
        lda frame
        and #$10
        beq .dim
        lda #$1E
        bne .s
.dim    lda #$1A
.s      sta zc+Z_LINE,x
        rts
.read   lda CardHue,y
        ora #$0C
        sta zc+Z_MID
        sta zc+Z_LINE+1
        rts

CardHue .byte $10, $90, $50, $C0 ; gold, blue, purple, green
RpLum   .byte $0E, $0E, $0E, $0C, $0C, $0C, $0E, $0E, $0E, $0C, $0C, $0C, $0E, $0E, $0E, $0C, $0C, $0C
RpDist  .byte 8, 7, 6, 5, 4, 3, 2, 1, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8
RpRain  .byte $1A, $2A, $3A, $4A, $5A, $6A, $7A, $8A, $9A, $AA, $BA, $CA, $DA, $EA, $FA, $1C

; ---------------------------------------------------------------- drawing, a piece at a time
; The middle line and the giant number come before the reading, because
; NuCol and the reading both read through sptr. The reading keeps its own place
; in rsrc.
        SUBROUTINE
RpUnits lda rm
        beq .big
        TIME_LEFT MID_TICKS
        bcc .out
        jsr RpMid
        jmp RpUnits
.big    lda dg
        beq .body
        TIME_LEFT RBIG_TICKS
        bcc .out
        jsr RpBig
        jmp RpUnits
.body   lda rbl
        cmp #6
        beq .lines
        lda rbs
        bne .draw
        TIME_LEFT EXP_TICKS
        bcc .out
        jsr Unpack
        jmp RpUnits
.draw   TIME_LEFT LINE_TICKS
        bcc .out
        jsr RpBody
        jmp RpUnits
.lines  lda rl
        beq .out
        TIME_LEFT LINE_TICKS
        bcc .out
        jsr RpLine
        jmp RpUnits
.out    rts

; RpMid: the next column of the middle line: LIFE PATH, or the card's name.
        SUBROUTINE
RpMid   dec rm
        lda rmode
        beq .t                  ; 0: LIFE PATH
        ldx rcard
        lda Times12+1,x
.t      clc
        adc rm
        tay
        lda TileLo,y
        sta sptr
        lda TileHi,y
        sta sptr+1
        lda #SL_WORDS
        sta dslice
        lda #9
        sta rows
        lda #79-17
        sta low
        ldx rm
        jmp NuCol

Times12 .byte 0, 12, 24, 36, 48

; RpBig: the next column of the giant number, as BigUnit in game.inc.
        SUBROUTINE
RpBig   dec dg
        lda #SL_PICS
        sta dslice
        lda #35
        sta rows
        lda #79-55
        sta low
        ldy dg
        ldx total
        cpx #10
        bcs .two
        tya
        sbc #3                  ; carry is clear: less 4. One digit, in columns 4-7
        jmp .col
.two    ldx #1                  ; 11 or 22: the same digit twice, in columns 2-9
        lda total
        cmp #22
        bne .d
        inx
.d      tya
        sec
        sbc #2
        bcc .none
        cmp #4
        bcc .got
        sbc #4
.col    bcc .none
        cmp #4
        bcs .none
.got    tay
        lda RpGLo,x
        clc
        adc RpT36,y
        sta sptr
        lda RpGHi,x
        adc #0
        bne .go
.none   lda #<Empty36
        sta sptr
        lda #>Empty36
.go     sta sptr+1
        ldx dg
        jmp NuCol

RpT36   .byte 0, 36, 72, 108

; FindPage: rsrc to the page's words, and rslice to their slice. Pages come
; six to a number; then one to a pair, 1 and 1, 1 and 2, 2 and 2, 1 and 3 and
; so on; then one to each number a pair can make.
        SUBROUTINE
FindPage
        lda first
        bne .two
        lda total
        jsr NumIdx
        stx bi
        txa
        asl
        adc bi
        adc rcard
        asl
        adc rpage
        bpl .got
.two    lda rpage
        beq .pair
        lda both
        jsr NumIdx
        txa
        clc
        adc #PG_TOGETHER
        bne .got
.pair   lda first
        jsr NumIdx
        stx bi
        lda total
        jsr NumIdx
        cpx bi                  ; the larger to X, the smaller to bi
        bcs .big
        lda bi
        stx bi
        tax
.big    lda #PG_PAIRS
        clc
        adc bi
        adc Triangle,x
.got    tay                     ; the lists of where pages are lead the first slice
        lda #SL_FORTUNE
        sta dslice
        ldx #2
.l      lda ListLo,x
        sta sptr
        lda ListHi,x
        sta sptr+1
        stx bj
        jsr Peek
        ldx bj
        sta rsrc,x              ; rsrc, rsrc+1 and rslice
        dex
        bpl .l
        rts

Triangle .byte 0, 1, 3, 6, 10, 15, 21, 28, 36, 45, 55
ListLo  .byte <PageLo, <PageHi, <PageSl
ListHi  .byte >PageLo, >PageHi, >PageSl

; Unpack: the reading's next line, to buf. tools/fortune.py packs it.
        SUBROUTINE
Unpack  lda #32
        ldx #23
.s      sta buf,x
        dex
        bpl .s
        lda rsrc
        sta sptr
        lda rsrc+1
        sta sptr+1
        lda rslice
        sta dslice
        ldy #0
        sty bi                  ; where in the line
        sty bj                  ; and in its packed bytes
.n      ldy bj
        inc bj
        jsr Peek
        tax
        beq .end
        ldy bi
        cmp #96
        bcc .one
        lda PairA-96,x
        sta.wy buf,y
        iny
        lda PairB-96,x
.one    sta.wy buf,y
        iny
        sty bi
        bne .n
.end    lda rsrc
        clc
        adc bj
        sta rsrc
        bcc .nc
        inc rsrc+1
.nc     inc rbs
        rts

; RpBody: half of the unpacked line.
        SUBROUTINE
RpBody  ldx rbl
        lda BodyRow,x
        sta trow
        lda #12
        sta tlen
        ldx #0
        lda rbs
        lsr                     ; 1: the left half
        bcs .l
        ldx #12
.l      stx tcol
        txa
        clc
        adc #buf
        sta tptr
        lda #0
        sta tptr+1
        inc rbs
        lda rbs
        cmp #3
        bne .go
        lda #0
        sta rbs
        inc rbl
.go     jmp DrawStr

BodyRow .byte 20, 26, 32, 38, 44, 50

; RpLine: half of the lowest small line that rl asks for.
        SUBROUTINE
RpLine  ldx #0
        lda rl
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda RpRow,x
        sta trow
        lda head
        cpx #0
        beq .words
        lda rmode
        bne .read
        txa
        clc
        adc #R_MENU1-1
        bne .words
.read   lda ReadStr-1,x
        cpx #4
        bne .r
        ldy first               ; there is no other card for two people
        beq .words
        lda #R_NONE
        beq .words
.r      cpx #2
        bne .words
        clc
        adc rpage
.words  tay
        lda RWordLo,y
        sta tptr
        lda RWordHi,y
        sta tptr+1
        lda #SL_WORDS
        sta dslice
        lda #12
        sta tlen
        lda rlh
        sta tcol
        beq .left
        clc
        adc tptr
        sta tptr
        bcc .nc
        inc tptr+1
.nc     lda rl
        and RpClr,x
        sta rl
        lda #0
        beq .h
.left   lda #12
.h      sta rlh
        jmp NuStr

RpRow   .byte 0, 56, 62, 68, 74
RpClr   .byte $FE, $FD, $FB, $F7, $EF
ReadStr .byte R_NONE, R_PAGE1, R_HELP1, R_HELP2

        include "report_tables.inc"
