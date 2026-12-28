; report.inc: what comes after the answer. The kit's room 1.
;
; The menu keeps the giant number on show, with its choices under it. The first
; two are the same reading in two voices, tools/fortune.py and tools/dry.py. The
; reading has three cards, LIGHT, TRUTH and SHADOW, of two pages each. Down
; and up turn the pages, and run on from card to card; left and right change
; the card. The words are packed: tools/fortune.py. For two people, match.inc
; sends for a reading of one card, YOU TWO; for a name, name_sum.inc sends for
; one of three cards, a page each: NAME, HEART and FACE.
;
; game.inc gets here by adding 1 to `room`, with rmode $FF, and Leave goes
; back. The picture is not cleared between them. The sums are over by now,
; so most of their variables are used again here.

rmode   = step                  ; $FF just arrived, 0 the menu, 1 a reading
rpend   = w                     ; what to draw once the picture has shut: 1 a page, 2 the menu, 3 the title
rl      = nt                    ; bit n: small line n is to draw, as dl
rlh     = term                  ; and its right half is next
rbl     = term+1                ; the reading's line to draw next, 0-5. 6: none
rbs     = term+2                ; 0 unpack it, 1 its left half, 2 its right
rm      = term+3                ; columns of the middle line still to draw
rsel    = ti                    ; the menu's choice, 0-6. Four show at a time
rcard   = field                 ; 0 light, 1 truth, 2 shadow, 3 the two of you, 4-6 a name
rpage   = rep                   ; 0 or 1
rdry    = both                  ; 1: your own reading is the dry one. A pair and a name need `both`, but not then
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
        beq .one
        lda state               ; two people: from match.inc, for their reading,
        cmp #ST_READ
        bne .match
        lda #3
        bit first
        bpl .card
        lda #4                  ; or a name, from name_sum.inc
.card   sta rcard
        stx rpage
        stx rl
        inc rpend
.out    rts
.one    lda state               ; back from a name or a friend: draw the menu
        cmp #ST_MENU
        bne .out
        lda #ST_END
        sta state
        stx rl
        stx irisT
        lda #2
        sta rpend
        rts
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
        bit btn                 ; fire held for a second: back to the date, or to
                                ; your own menu from a friend's reading or a name's
        bmi .held
        lda #0
        sta hold
        beq .go
.held   inc hold
        lda hold
        cmp #60
        bne .go
        lda first
        bne .me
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
.me     jsr Mine
        lda #ST_MENU
        sta state
        jmp Arrive
.go     lda rmode
        beq .menu
        jmp Reading


; The menu.
.menu   bit btnNew
        bmi .choose
        lda joyNew
        and #$30
        bne .move
        jmp Turnover
.move   ldx rsel
        and #$20
        beq .up
        inx
        cpx #7
        bcc .set
        ldx #0
        beq .set
.up     dex
        bpl .set
        ldx #6
.set    stx rsel
        lda rl
        ora #$1E
        jsr Redraw
        lda #SFX_MOVE
        jmp Play0
.choose ldx rsel
        stx rdry
        cpx #2
        bcc .read
        dex
        dex
        beq .name
        dex
        beq .match
        dex
        bne .next
        lda #ST_AGAIN
        bne Leave
.next   dex
        bne .phone
        lda #SFX_MOVE           ; someone else's turn: the title, and another coin
        ldx #3
        bne Shut
.match  lda total               ; your number and date are kept while a friend's are asked for
        sta first
        ldy #NA_MINE+3
.k      lda.wy day-NA_MINE,y
        jsr NamePoke
        dey
        cpy #NA_MINE
        bcs .k
        lda #ST_PAIR
        jmp Leave
.phone  lda #6                  ; to qr.inc
        bne .far
.name   lda #4                  ; to name.inc
.far    sta room
        lda #$FF
        sta rmode
        lda #SFX_COIN
        jmp Play0
.read   lda #0
        sta rcard
        sta rpage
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
        bit first
        bmi .three
        and #$A0                ; right or down: the second
        beq .p
        lda #1
.p      cmp rpage
        beq .stop
        bne .new

; A name: three cards, and every way goes on or back by one.
.three  and #$A0
        beq .less
        inx
        cpx #7
        bcs .stop
        bcc .first
.less   dex
        cpx #4
        bcs .first
        bcc .stop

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
; Redraw: the lines in A, from their left halves. Another line may be half
; drawn already, and its other half is not this one's.
Redraw  sta rl
        lda #0
        sta rlh
.out    rts

; MainHead: the top line's own words.
        SUBROUTINE
MainHead
        lda #R_CHOOSE
        ldx rmode
        beq .put
        lda #R_PAIR
        ldx first
        beq .num
        bpl .put
        lda #R_NAME
        bne .put
.num    lda total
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
.menu   dex
        bne .title
        sta rmode
        lda first
        beq .one
        asl
        lda #3                  ; two people: back to match.inc's menu
        adc #0                  ; a name: to name_sum.inc's, by way of name.inc
        sta room
        lda #$FF
        sta rmode
        rts
.title  lda #2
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
.z      lda NDist,x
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
        lda NRain,x
        ldx bi
        jmp .put
.dark   lda #0
.put    sta zc+Z_BIG,x
        dex
        bpl .z
        lda #0
        sta zc+Z_UND
        lda #$0E                ; white, but yellow for what the stick and fire do: the last two of the words
        ldx head
        cpx #R_HOW
        bcc .w
        lda #$1C
.w      sta zc+Z_HEAD
        lda #$08
        ldx #3
.l      sta zc+Z_LINE,x
        dex
        bpl .l
        lda rmode
        bne .read
        lda #$0E
        sta zc+Z_MID
        jsr Above
        lda rsel
        sec
        sbc bi
        tax
        lda frame
        and #$10
        lsr
        lsr
        ora #$1A                ; or $1E
        sta zc+Z_LINE,x
        rts
.read   lda CardHue,y
        ora #$0C
        sta zc+Z_MID
        sta zc+Z_LINE+1
        lda #$1C
        sta zc+Z_LINE+2
        sta zc+Z_LINE+3
        rts

; Above: how many of the menu's choices are off the top, in bi. X is kept.
        SUBROUTINE
Above   lda rsel
        sec
        sbc #3
        bcs .a
        lda #0
.a      sta bi
        rts

CardHue .byte $20, $90, $50, $C0, $20, $40, $90 ; gold, blue, purple, green; gold, red, blue
RpLum   .byte $0E, $0E, $0E, $0C, $0C, $0C, $0E, $0E, $0E, $0C, $0C, $0C, $0E, $0E, $0E, $0C, $0C, $0C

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
        TIME_LEFT LINE_TICKS+5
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
        ldy rm
        cpy #9
        bcc .t
        bit first
        bmi .num
.t      clc
        adc rm
        tay
        lda Tile,y
.med    sta sptr                ; ten bytes each, from Med
        asl
        asl
        adc sptr                ; 40 at most: carry is clear
        asl
        sta sptr
        lda #>Med
        adc #0
        sta sptr+1
        lda #SL_WORDS
        sta dslice
        lda #9
        sta rows
        lda #79-17
        sta low
        ldx rm
        jmp NuCol

.num    lda #M_BLANK            ; a name's number, in columns 9 and 10, or 9 alone
        cpy #11
        bcs .med
        jsr CardNum
        cmp #10
        bcc .one
        ldy #0                  ; 11, 22 or 33: the same digit twice
.e      iny
        sbc #11
        bne .e
        tya
        bpl .med
.one    ldy rm
        cpy #9
        beq .med
        lda #M_BLANK
        bne .med

; CardNum: the number of a name's card, in A.
CardNum lda rcard
        clc
        adc #NA_NUMS-4
        tay
        jmp NamePeek

Times12 .byte 0, 12, 24, 36, 48, 60, 72, 84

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
        lda NGLo,x
        clc
        adc NT36,y
        sta sptr
        lda NGHi,x
        adc #0
        bne .go
.none   lda #<Empty36
        sta sptr
        lda #>Empty36
.go     sta sptr+1
        ldx dg
        jmp NuCol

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
        ldx rdry
        beq .got
        adc #PG_DRY             ; carry is clear
        bne .got
.two    bmi .name
        lda rpage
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
        bne .got
.name   jsr CardNum             ; twelve pages to a card, then two for no such letters
        cmp #0
        beq .no
        jsr NumIdx
        ldy rcard
        txa
        clc
        adc NameCard-4,y
        bne .got
.no     lda rcard               ; 5, the heart, or 6, the face
        clc
        adc #PG_NAME+36-5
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

NameCard .byte PG_NAME, PG_NAME+12, PG_NAME+24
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
        jsr Above
        txa
        clc
        adc bi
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
        bit first
        bpl .p
        lda rcard
        clc
        adc #R_NPAGE1-4
        bne .words
.p      clc
        adc rpage
.words  sta tptr                ; 24 characters each, from RWords
        ldy #0
        sty tptr+1
        asl
        adc tptr                ; 117 at most, so the carry is clear, and stays so
        asl
        asl
        rol tptr+1
        asl
        rol tptr+1
        adc #<RWords
        sta tptr
        lda tptr+1
        adc #>RWords
        sta tptr+1
        lda #SL_RWORDS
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
        jsr NuStr
; An arrow at the end of the menu's first or last line, if there is more that way.
        lda rmode
        ora rlh                 ; not until the line's right half is drawn
        bne .none
        jsr Above
        ldx trow
        cpx #56
        beq .first
        cpx #74
        bne .none
        cmp #3
        beq .none
        ldy #79-77              ; the bottom row of a down arrow
        ldx #0
        beq .at
.first  cmp #0
        beq .none
        ldy #79-59              ; or of an up arrow
        ldx #2
.at     stx bi
        lda #3
        sta bj
.a      ldx bi
        lda Arrow,x
        ldx #11
        jsr NuPut
        inc bi
        iny
        dec bj
        bne .a
.none   rts

Arrow   .byte $10, $38, $7C, $38, $10

RpRow   .byte 0, 56, 62, 68, 74
RpClr   .byte $FE, $FD, $FB, $F7, $EF
ReadStr .byte R_NONE, R_PAGE1, R_HELP1, R_HELP2

        include "report_tables.inc"
