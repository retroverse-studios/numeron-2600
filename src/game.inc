; game.inc: the whole program. The kit's room 0.
;
; Three states, and two more that report.inc hands back. Entering a date: up and down change the day, month or year,
; left and right move between them, fire goes on. The sums: the digits of the
; day, the month and the year are added up in turn, each until one digit is
; left, and then the three together. The answer: the Life Path number.
; Fire during the sums hurries them; held, it goes back to the date. Fire on
; the answer goes to the menu and the reading, in report.inc.
;
; The rules are the NUMERON app's (packages/core, lifePath). The day, month
; and year always go down to one digit. The last sum stops at 11 or 22.
; tools/model.py has the same rules in Python.
;
; The screen, 96 dots by 80 rows:
;   rows  0-4   a small line      8-17  the middle line: the date, or the sum
;        18     the mark         20-55  the giant number
;        56-78  four small lines: the steps so far
; Nothing is drawn all at once: see Units.

ST_DATE = 0
ST_SUMS = 1
ST_END  = 2
ST_BACK = 3                     ; from report.inc: ask for a date
ST_AGAIN = 4                    ; from report.inc: the same sums again
ST_PAIR = 5                     ; ask for a friend's date, and keep `first`
ST_MENU = 7                     ; from name.inc: the menu again
ST_READ = 6                     ; between match.inc and report.inc: the pair's reading
G_NONE  = $FF
G_LOGO  = $FE
OPEN    = 9
M_BLANK = 10                    ; the middle line's letters: tools/data.py's MED_ORDER
M_PLUS  = 11
M_EQ    = 12
C_TELLS = $0E                   ; small words: white tells you something, and yellow is about the stick and fire.
C_DOES  = $1C                   ; tools/ink.py has the rule

LINE_TICKS = TEXT_TICKS + 4     ; half a small line
CHAIN_TICKS = 42                ; the chain
MID_TICKS = 10                  ; a column of the middle line
UND_TICKS = 34                  ; the mark
BIG_TICKS = 21                  ; a column of the giant number

        SUBROUTINE
NuInit  lda #2                  ; to title.inc, which comes back for a date
        sta room
        lda #$FF
        sta step
        rts

; EnterDate: ask for a date, starting from the last one, and forget the name.
; EnterPair: a friend's.
EnterDate
        jsr Mine
        lda #0
        ldy #NA_KEEP
        jsr NamePoke
        iny                     ; NA_PAL: and the friend
        jsr NamePoke
EnterPair
        lda #0
        sta state
        sta field
        sta rep
        sta fast
        sta flash
        sta iris
        sta lhalf
        sta dch
        sta sfx
        sta sfx+1
        sta sfxt
        sta sfxt+1
        sta AUDV0
        sta AUDV1
        ldx #W_BORN
        lda first
        beq .you
        ldx #W_THEY
.you    stx head
        lda #$1F
        sta dl
        lda #G_LOGO
        sta gnum
        lda #12
        sta dg
        lda #OPEN
        sta irisT
; NewDate: the day no later than its month's last, the year's digits, and draw.
NewDate jsr LastDay
        cmp day
        bcc .short
        lda day
.short  sta eday
        jsr YearDigits
        lda #12
        sta dm
        lda #1
        sta du
        rts

; YearDigits: the year's four digits to term.
        SUBROUTINE
YearDigits
        lda yr
        ldx #1
        ldy #9
        cmp #100
        bcc .c
        sbc #100
        ldx #2
        ldy #0
.c      stx term
        sty term+1
        jsr Split
        stx term+2
        sta term+3
        rts

; Split: A, under 100, as tens in X and units in A.
        SUBROUTINE
Split   ldx #0
.t      cmp #10
        bcc .out
        sbc #10
        inx
        bne .t
.out    rts

; ---------------------------------------------------------------- the frame
; Called twice a frame by the kit, with A = 0 when the controls are new.
        SUBROUTINE
NuWork  cmp #0
        bne Units
        jsr Sound
        jsr Input
        jsr Colours
; Units: pieces of drawing, while there is time for one.
Units   lda dl
        beq .chain
        TIME_LEFT LINE_TICKS
        bcc .out
        jsr LineUnit
        jmp Units
.chain  lda dch
        beq .mid
        TIME_LEFT CHAIN_TICKS
        bcc .out
        jsr ChainUnit
        jmp Units
.mid    lda dm
        beq .und
        TIME_LEFT MID_TICKS
        bcc .out
        jsr MidUnit
        jmp Units
.und    lda du
        beq .big
        TIME_LEFT UND_TICKS
        bcc .out
        jsr UndUnit
        jmp Units
.big    lda dg
        beq .out
        TIME_LEFT BIG_TICKS
        bcc .out
        jsr BigUnit
        jmp Units
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
Input   lda btnNew
        and #$03                ; RESET or SELECT: back to the date
        beq .sw
.date   jmp EnterDate
.sw     lda state
        cmp #ST_BACK
        bcc .show
        beq .date
        lsr                     ; ST_PAIR is odd, ST_AGAIN is not
        bcs .pair
        jmp StartSums
.pair   jmp EnterPair
.show   bit btn                 ; fire held for a second goes back
        bmi .held
        lda #0
        sta hold
        beq .run
.held   inc hold
        lda hold
        cmp #60                 ; just once: it may still be held when it gets there
        bne .run
        lda first
        bne .me
        lda state               ; to the date, unless that is where it is
        bne .date
        beq .run
.me     jsr Mine                ; or from a friend's date or sums to your own menu
        lda #ST_MENU
        sta state
        bne .report
.run    lda state
        bne .on
        jmp DateInput
.on     cmp #ST_END
        beq .end
        bit btnNew
        bpl .step
        lda #1
        sta fast
        lda #0
        sta w
.step   jmp Steps
.end    bit btnNew
        bpl .nofire
        lda #1                  ; to the menu, once everything is drawn
        sta fast
.nofire lda fast
        beq .wait
        lda dl
        ora dm
        ora dg
        bne .out
.report inc room
        lda #$FF
        sta step                ; report.inc's rmode: just arrived
        rts
.wait   inc endt                ; the top line takes turns
        lda endt
        and #$7F
        bne .out
        ldx #W_HAGAIN
        lda head
        cmp #W_HEND
        beq .master
        cmp #W_HMASTER
        beq .put
        ldx #W_HEND
        bne .put
.master lda total
        cmp #10
        bcc .put
        ldx #W_HMASTER
.put    stx head
        lda #1
        sta dl
.out    rts

        SUBROUTINE
DateInput
        bit btnNew
        bpl .nofire
        ldx field
        cpx #2
        bcc .on
        jmp StartSums
.on     inc field
        jmp .moved
.nofire lda joyNew
        asl
        bcs .right
        bmi .left
        lda joy
        and #$30                ; up or down?
        beq .none
        inc rep
        ldx rep
        cpx #1
        beq .change
        cpx #24                 ; held: again after 24 frames, then every 3
        bne .out
        ldx #21
        stx rep
        bne .change
.none   sta rep
.out    rts
.right  ldx field
        cpx #2
        bcs .out
        inc field
        bcc .moved
.left   lda field
        beq .out
        dec field
.moved  lda #1
        sta du
        lda #SFX_MOVE
        jmp Play0
.change ldx field
        and #$10                ; up?
        beq .down
        lda DateMax,x           ; up: one more, and from the last to the first
        cpx #0
        bne .m
        ldy eday
        sty day
        jsr LastDay
.m      sec
        sbc day,x
        beq .wrap
        bcc .wrap
        inc day,x
        bne .done
.wrap   lda DateMin,x
        sta day,x
        jmp .done
.down   cpx #0
        bne .d
        lda eday
        sta day
.d      lda day,x
        cmp DateMin,x
        beq .top
        dec day,x
        jmp .done
.top    lda DateMax,x
        sta day,x               ; day 31 is cut to its month's last by NewDate
.done   lda #SFX_TICK
        jsr Play0
        jmp NewDate

; LastDay: the days in the month on show, in A. X is kept.
        SUBROUTINE
LastDay ldy mon
        lda MonLen-1,y
        cpy #2
        bne .out
        lda yr
        beq .feb
        and #3
        bne .feb
        lda #29
        rts
.feb    lda #28
.out    rts

DateMin .byte 1, 1, 0
DateMax .byte 31, 12, 199
MonLen  .byte 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31

; ---------------------------------------------------------------- the sums
        SUBROUTINE
StartSums
        lda eday
        sta day
        lda #ST_SUMS
        sta state
        lda #0
        sta part
        sta step
        sta irisT
        sta fast
        lda #20
        sta w
        lda #1
        sta du                  ; the mark goes
        lda #$1E
        sta dl                  ; and so do the instructions
        lda #SFX_GO
        jmp Play0

; Steps: when the wait is over, everything is drawn and the picture has
; stopped opening or closing, the next step.
        SUBROUTINE
Steps   lda w
        beq .ready
        dec w
        rts
.ready  lda dl
        ora dch
        ora dm
        ora du
        ora dg
        bne .out
        lda iris
        cmp irisT
        bne .out
        ldx step
        lda StepHi,x
        pha
        lda StepLo,x
        pha
.out    rts

StepLo  .byte <(SPart-1), <(STerm-1), <(SCount-1), <(SSum-1), <(SSplit-1), <(SShut-1), <(SNext-1), <(SLast-1), <(SAnswer-1)
StepHi  .byte >(SPart-1), >(STerm-1), >(SCount-1), >(SSum-1), >(SSplit-1), >(SShut-1), >(SNext-1), >(SLast-1), >(SAnswer-1)
S_PART  = 0
S_TERM  = 1
S_COUNT = 2
S_SUM   = 3
S_SPLIT = 4
S_SHUT  = 5
S_NEXT  = 6
S_LAST  = 7
S_ANSWER = 8

; Go: step X next, after A frames, or at once if fire was pressed.
        SUBROUTINE
Go      stx step
        ldx fast
        beq .w
        lda #0
.w      sta w
        rts

; SPart: begin the day, the month, the year, or the three together.
        SUBROUTINE
SPart   ldx #13
        lda #32
.b      sta chain,x
        dex
        bpl .b
        ldx #0
        stx cn
        lda part
        beq .day
        cmp #2
        beq .year
        bcs .all
        lda mon
        bne .two
.day    lda eday
.two    jsr SetTerms
        jmp .chain
.year   jsr YearDigits
        lda #4
        bne .n
.all    ldx #2
.v      lda val,x
        sta term,x
        dex
        bpl .v
        lda #3
.n      sta nt
.chain  ldx #0                  ; the digits as they stand, with + between if they are the three
.c      stx bi
        lda part
        cmp #3
        bne .d
        cpx #0
        beq .d
        lda #"+"
        jsr Add
.d      ldx bi
        lda term,x
        ora #"0"
        jsr Add
        ldx bi
        inx
        cpx nt
        bne .c
        lda part
        clc
        adc #W_HDAY
        sta head
        ldx part
        lda LineBit,x
        ora #1
        sta dl
        lda #1
        sta dch
        lda #45
Fresh   pha                     ; nothing added yet, and the picture opens
        lda #0
        sta ti
        sta total
        lda #G_NONE
        jsr SetBig
        lda #12
        sta dm
        lda #OPEN
        sta irisT
        pla
        ldx #S_TERM
        jmp Go

LineBit .byte $02, $04, $08, $10

; SetTerms: A, under 100, as one digit or two.
        SUBROUTINE
SetTerms
        jsr Split
        cpx #0
        beq .one
        stx term
        sta term+1
        lda #2
        bne .n
.one    sta term
        lda #1
.n      sta nt
        rts

; Add: a character to the chain.
        SUBROUTINE
Add     ldx cn
        sta chain,x
        inc cn
        rts

; SetBig: the giant number is A.
        SUBROUTINE
SetBig  sta gnum
        lda #12
        sta dg
        rts

; STerm: one more digit lands on the middle line.
        SUBROUTINE
STerm   ldx ti
        lda total
        clc
        adc term,x
        sta target
        inc ti
        lda #12
        sta dm
        lda #SFX_LAND
        jsr Play1
        lda #10
        ldx #S_COUNT
        jmp Go

; SCount: count up to the new total, a note higher each time.
        SUBROUTINE
SCount  lda total
        cmp target
        beq .there
        ldx fast
        beq .slow
        lda target
        bne .set
.slow   clc
        adc #1
.set    sta total
        jsr SetBig
        lda #31                 ; the note
        sec
        sbc total
        sta AUDF0
        lda #4
        sta AUDC0
        lda #6
        sta AUDV0
        lda #SFX_HUSH           ; and its end
        sta sfx
        lda #2
        sta sfxt
        lda #2
        ldx #S_COUNT
        jmp Go
.there  lda ti
        cmp nt
        beq .done
        lda #14
        ldx #S_TERM
        jmp Go
.done   lda #24
        ldx #S_SUM
        jmp Go

; SSum: every digit is in. Write the total down. If it has two digits, they
; are the next to add.
        SUBROUTINE
SSum    lda nt
        cmp #1
        beq .down
        lda #">"
        jsr Add
        lda total
        jsr Split
        pha
        txa
        beq .u
        ora #"0"
        jsr Add
.u      pla
        ora #"0"
        jsr Add
        lda #1
        sta dch
.down   lda total
        cmp #10
        bcc .one
        ldx part
        cpx #3
        bne .again
        cmp #11                 ; the last sum stops at a master number
        beq .one
        cmp #22
        beq .one
.again  lda #SFX_FALL
        jsr Play0
        lda #0
        sta irisT
        lda #30
        ldx #S_SPLIT
        jmp Go
.one    lda #10
        sta flash
        lda #SFX_DING
        jsr Play0
        ldx part
        cpx #3
        beq .last
        lda total
        sta val,x
        lda #45
        ldx #S_SHUT
        jmp Go
.last   lda #45
        ldx #S_LAST
        jmp Go

; SSplit: the picture has shut on the total. Its digits are the new sum.
SSplit  lda total
        jsr SetTerms
        lda #10
        jmp Fresh

SShut   lda #0
        sta irisT
        lda #4
        ldx #S_NEXT
        jmp Go

SNext   inc part
        lda #0
        ldx #S_PART
        jmp Go

; SLast: dark and quiet for a moment.
SLast   lda #0
        sta irisT
        lda #SFX_ROLL
        jsr Play1
        lda #60
        ldx #S_ANSWER
        jmp Go

SAnswer lda #ST_END
        sta state
        lda total
        jsr SetBig
        lda #12
        sta dm
        lda #1
        sta dl
        lda #W_HEND
        sta head
        lda #0
        sta endt
        sta fast
        lda #OPEN
        sta irisT
        lda #24
        sta flash
        lda #SFX_WIN
        jsr Play0
        lda #SFX_WIN2
        jmp Play1

; ---------------------------------------------------------------- colour
; Every frame: the picture opens or shuts by a step, and each zone is given
; its colour.
        SUBROUTINE
Colours lda iris
        cmp irisT
        beq .still
        bcs .shut
        inc iris
        bcc .still
.shut   dec iris
.still  lda flash
        beq .nf
        dec flash
.nf     ldy part
        ldx #17
.z      lda NDist,x
        cmp iris
        bcs .dark
        lda flash
        bne .white
        lda state
        cmp #ST_SUMS
        bne .rain
        lda Grad,x
        ora Hue,y
        bne .put
.white  lda #$0E
        bne .put
.rain   stx bi                  ; the date and the answer: a rainbow, moving up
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
        lda #C_DOES
        ldx head
        cpx #W_HAGAIN
        beq .h
        lda #C_TELLS
.h      sta zc+Z_HEAD
        ldx state               ; while the date is asked for, A is C_TELLS
        beq .date
        lda #0
        sta zc+Z_UND
        lda Hue,y               ; the middle line, and each sum in its own colour
        ora #$0C
        sta zc+Z_MID
        ldx #3
.l      lda Hue,x
        ora #$08
        cpx part
        bne .p
        ora #$04
.p      sta zc+Z_LINE,x
        dex
        bpl .l
        rts
.date   sta zc+Z_MID
        lda frame
        and #$10
        beq .m
        lda #C_DOES
.m      sta zc+Z_UND
        ldx #3
        lda #C_DOES
.i      sta zc+Z_LINE,x
        dex
        bpl .i
        rts

Grad    .byte $04, $04, $06, $06, $08, $08, $0A, $0C, $0E, $0E, $0C, $0A, $08, $08, $06, $06, $04, $04
Hue     .byte $30, $C0, $90, $00 ; the day, the month, the year, all together

; ---------------------------------------------------------------- drawing, a piece at a time
; LineUnit: half of the lowest small line that dl asks for.
        SUBROUTINE
LineUnit
        ldx #0
        lda dl
.f      lsr
        bcs .got
        inx
        bne .f
.got    lda LineRow,x
        sta trow
        txa                     ; which words?
        beq .top
        ldy state
        bne .sum
        cpx #4
        bcc .help
        ldy first               ; a friend's date has a fourth line: the way back
        beq .blank
        clc
.help   adc #W_HELP1-1
        bne .words
.sum    dex                     ; a sum's label, once it has begun
        cpx part
        beq .label
        bcs .blankx
.label  txa
        clc
        adc #W_LDAY
        inx
        bne .words
.blankx inx
.blank  lda #W_BLANK
        beq .words
.top    lda head
.words  tay
        lda WordLo,y
        sta tptr
        lda WordHi,y
        sta tptr+1
        lda #SL_WORDS
        sta dslice
        lda #12
        sta tlen
        lda lhalf
        sta tcol
        beq .left
        clc
        adc tptr
        sta tptr
        bcc .nc
        inc tptr+1
.nc     lda dl
        and LineClr,x
        sta dl
        lda #0
        beq .h
.left   lda #12
.h      sta lhalf
        jmp NuStr

LineRow .byte 0, 56, 62, 68, 74
LineClr .byte $FE, $FD, $FB, $F7, $EF

; ChainUnit: the steps so far, after the label of the sum being done.
        SUBROUTINE
ChainUnit
        ldx part
        lda LineRow+1,x
        sta trow
        lda #8
        sta tcol
        lda #chain
        sta tptr
        lda #0
        sta tptr+1
        sta dch
        lda #14
        sta tlen
        jmp DrawStr

; MidUnit: the next column of the middle line.
        SUBROUTINE
MidUnit dec dm
        ldx dm
        stx bk
        jsr MidChar
        tay
        lda MedLo,y
        sta sptr
        lda MedHi,y
        sta sptr+1
        lda #SL_WORDS
        sta dslice
        lda #9
        sta rows
        lda #79-17
        sta low
        ldx bk
        jmp NuCol

; MidChar: what column X of the middle line holds, in A.
        SUBROUTINE
MidChar lda state
        beq .date
        cmp #ST_END
        beq .end
        lda step                ; nothing until the first sum begins
        ora part
        beq .blank
        lda nt                  ; a digit on its own is not a sum
        lsr
        beq .blank
        txa                     ; the sum: digit, plus, digit ... equals, in the middle
        clc
        adc nt
        sec
        sbc #6
        bcc .blank
        lsr                     ; which digit. Carry: the sign after it
        tax
        bcs .sign
        cpx ti
        bcs .blank
        lda term,x
        rts
.sign   inx                     ; the digit after the sign
        cpx nt
        beq .eq
        bcs .blank
        cpx ti
        bcs .blank
        lda #M_PLUS
        rts
.eq     cpx ti
        bne .blank
        lda #M_EQ
        rts
.end    lda first               ; whose answer is it?
        bne .friend
        lda LifePath,x
        rts
.friend lda Friend,x
        rts
.date   cpx #3
        bcs .mon
        cpx #2
        beq .blank
        lda eday
        stx bi
        jsr Split
        ldy bi
        bne .out
        txa
        bne .out                ; no nought before a day of one digit
.blank  lda #M_BLANK
.out    rts
.mon    cpx #6
        beq .blank
        bcs .year
        lda mon                 ; three letters a month
        asl
        adc mon
        stx bi
        adc bi
        tay
        lda Mon3-6,y
        rts
.year   cpx #11
        beq .blank
        lda term-7,x
        rts

; UndUnit: the mark, two rows under the part of the date being changed.
        SUBROUTINE
UndUnit lda #0
        sta du
        ldx #11
.c      stx bi
        lda #0
        ldy state
        bne .put
        ldy field
        lda UndHi,y
        cmp bi
        lda #0
        bcc .put
        txa
        cmp UndLo,y
        lda #0
        bcc .put
        lda #$FE
.put    ldy #79-18
        jsr NuPut
        ldx bi
        dex
        bpl .c
        rts

UndLo   .byte 0, 3, 7
UndHi   .byte 1, 5, 10

; BigUnit: the next column of the giant number, or of the opening picture.
        SUBROUTINE
BigUnit dec dg
        lda #SL_PICS
        sta dslice
        lda #35
        sta rows
        lda #79-55
        sta low
        ldx dg
        stx bk
        lda gnum
        cmp #G_NONE
        beq .none
        cmp #G_LOGO
        beq .logo
        jsr Split               ; tens in X, units in A
        cpx #0
        beq .one
        ldy bk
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
        lda bk
        sec
        sbc #4
.col    bcc .none
        cmp #4
        bcs .none
        tay
        lda GiantLo,x
        clc
        adc Times36,y
        sta sptr
        lda GiantHi,x
        adc #0
        sta sptr+1
        bne .go
.none   ldx #10
        lda GiantLo,x
        sta sptr
        lda GiantHi,x
        sta sptr+1
        bne .go
.logo   ldx bk
        lda LogoLo,x
        sta sptr
        lda LogoHi,x
        sta sptr+1
.go     ldx bk
        jmp NuCol

Times36 .byte 0, 36, 72, 108

        include "tables.inc"
