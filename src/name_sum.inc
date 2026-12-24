; name_sum.inc: a name's total added up, the answer, its menu, and the five
; systems. The kit's room 5. name_shared.inc says how it all goes.

        include "name_shared.inc"
OwnCol  jmp SumCol
OwnDraw jmp SumDraw
OwnLine jmp Differ

; SumCol: the colour of zone X, in A: the sum's, or a colour for each system.
        SUBROUTINE
SumCol  lda nmode
        cmp #4
        beq .sys
        lda NGrad,x
        ora #$50
        rts
.sys    lda NSysCol,x
        rts

NGrad   .byte $04, $04, $06, $06, $08, $08, $0A, $0C, $0E, $0E, $0C, $0A, $08, $08, $06, $06, $04, $04
NSysCol .byte $1C, $1C, $1C, $3A, $3A, $3A, $5A, $5A, $5A, $9A, $9A, $9A, $CA, $CA, $CA, $0C, $0C, $0C

; SumDraw: half a line of the systems.
        SUBROUTINE
SumDraw lda nbody
        beq .none
        TIME_LEFT LINE_TICKS+11
        bcc .late
        jsr SysLine
        clc
        lda #0
        rts
.late   lda #$FF
        rts
.none   sec
        rts

; ---------------------------------------------------------------- the controls
; Menu: the answer's menu, and the way back from the systems.
        SUBROUTINE
Menu    cpx #4
        beq .sys
        jsr Along
        bit btnNew
        bmi .choose
        lda joyNew
        and #$30
        beq .top
        ldx nsel
        and #$20
        beq .up
        inx
        bne .set
.up     dex
.set    txa
        and #3
        sta nsel
        lda #SFX_MOVE
        jmp Play0
.choose ldx nsel
        bne .c
        lda #SFX_COIN
        jsr Play0
        ldx #0
        beq .cc
.c      lda #SFX_MOVE
        jsr Play0
        ldx nsel
        cpx #2                  ; another name
        bne .cc
        lda #0
        sta nlen
.cc     lda MenuSt,x
.shut   sta nst
        lda #0
        sta irisT
        rts
.sys    bit btnNew              ; the systems: fire goes back to the answer
        bpl .none2
        lda #SFX_MOVE
        jsr Play0
        lda #8
        bne .shut
.top    inc endt                ; the top line takes turns
        lda endt
        and #$7F
        bne .none2
        lda head
        eor #N_FOR^N_HOW
        sta head
        lda nl
        ora #1
        sta nl
.none2  rts

MenuSt  .byte 10, 9, 0, 11

; ---------------------------------------------------------------- what is due
; Along: a name too long for the middle line moves along it a letter at a
; time, waiting each time it is back at its start.
        SUBROUTINE
Along   lda nlen
        cmp #13
        bcc .out
        dec krep
        bne .out
        ldx ni
        inx
        adc #2                  ; carry is set: three spaces after its end
        sta bi
        cpx bi
        bcc .n
        ldx #0
.n      lda #16
Show    cpx #0
        bne .w
        lda #90
.w      sta krep
        stx ni
; the name in the middle line, from letter ni. A short one is in the middle.
        ldx #0
.c      txa
        clc
        adc ni
        ldy nlen
        cpy #13
        bcc .short
        sbc nlen                ; past the end and its spaces? Carry is set
        bcc .back
        sbc #3
        bcs .short
        adc #3
.back   adc nlen                ; carry is clear
.short  tay
        lda #M_BLANK
        cpy nlen
        bcs .put
        stx bi
        jsr NamePeek
        ldx bi
        clc
        adc #M_A
        cmp #M_A+27             ; a space
        bne .put
        lda #M_BLANK
.put    sta nmid,x
        inx
        cpx #12
        bne .c
        jmp Mid
.out    rts

; 3: dark, to change the picture.
NShut   lda #0
        sta irisT
        lda #4
        tax
        jmp NNext

; 4: the giant total, and its digits added up in the middle line.
        SUBROUTINE
NSum    jsr Blank
        lda gnum
        jsr SetN
        lda gnum
        jsr IsDone
        bne .more
        lda #SFX_DING
        jsr Play0
        lda #10
        sta flash
        lda #45
        ldx #6
        bne .open
.more   jsr Digits
        ldx #3
        cpy #0
        bne .d
        dex
.d      lda bi,y
        sta nmid,x
        inx
        lda #M_PLUS
        iny
        cpy #3
        bcc .p
        lda #M_EQ
.p      sta nmid,x
        inx
        cpy #3
        bcc .d
        stx t0
        lda gnum
        jsr Once
        jsr Digits
        ldx t0
.r      lda bi,y
        sta nmid,x
        inx
        iny
        cpy #3
        bcc .r
        lda #70
        ldx #5
.open   jsr NNext
        lda #N_ADD
        ldx #2
        jmp Scene

; 5: it falls apart.
NFall   lda gnum
        jsr Once
        sta gnum
        lda #SFX_FALL
        jsr Play0
        jmp NShut

; 6: dark and quiet for a moment.
NDark   lda #0
        sta irisT
        lda #SFX_ROLL
        jsr Play1
        lda #40
        ldx #7
        jmp NNext

; 7: the answer, with a fanfare. 8: without.
        SUBROUTINE
NWin    lda #SFX_WIN
        jsr Play0
        lda #SFX_WIN2
        jsr Play1
        lda #24
        sta flash
NAnswer lda nlen
        ldy #NA_DONE
        jsr NamePoke
        ldy #NA_NUMS
        jsr NamePeek
        jsr SetN
        lda #12                 ; a short name starts this far before its first letter
        sec
        sbc nlen
        bcs .s
        lda #0
.s      lsr
        eor #$FF
        tax
        inx
        jsr Show
        lda #$FF
        sta nst
        lda #0
        sta endt
        sta nsel
        lda #N_FOR
        ldx #3
.scene  jmp Scene

; 9: the five systems.
NSys    ldx #11
.t      lda NMidText,x
        sta nmid,x
        dex
        bpl .t
        jsr Mid
        lda #12
        sta nbody
        lda #$FF
        sta nst
        lda #N_SAME
        ldx #4
        bne .scene

; 10: to the reading in report.inc. 11: to its menu.
        SUBROUTINE
NRead   lda #$80
        sta first
        lda #ST_READ
        bne .go
NBack   lda #ST_MENU
.go     sta state
        lda #1
        sta room
        lda #$FF
        sta nmode
        rts

; ---------------------------------------------------------------- the systems
; SysLine: half a line of the systems: its name, dots, and the name's number.
        SUBROUTINE
SysLine lda #12
        sec
        sbc nbody
        dec nbody
        lsr
        sta bj                  ; which line. Carry: the right half
        lda #0
        bcc .l
        lda #12
.l      sta tcol
        ldx #23
        lda #"."
        ldy bj
        cpy #5
        bcc .f
        lda #32                 ; the sixth line is empty
.f      sta buf,x
        dex
        bpl .f
        bcs .draw
        ldx SysAt,y
        ldy #0
.n      lda NSystem,x
        sta.wy buf,y
        inx
        iny
        cpy #11
        bne .n
        lda #32
        sta buf+21
        ldx bj
        ldy SysNum,x
        jsr NamePeek
        jsr Digits
        lda bk
        ora #"0"
        sta buf+23
        lda bj
        beq .one
        ora #"0"
        bne .t
.one    lda #32
.t      sta buf+22
        lda #11                 ; which line is it? Digits has used bj
        sec
        sbc nbody
        lsr
        sta bj
.draw   ldy bj
        lda SysRow,y
        sta trow
        lda #12
        sta tlen
        lda #buf
        clc
        adc tcol
        sta tptr
        lda #0
        sta tptr+1
        jmp DrawStr

SysAt   .byte 0, 11, 22, 33, 44
SysNum  .byte NA_NUMS, NA_NUMS+3, NA_NUMS+4, NA_NUMS, NA_NUMS+4
SysRow  .byte 20, 26, 32, 38, 44, 50

; Differ: N_AGREE if all five numbers are the same, or N_DIFFER. X is 1, the line.
        SUBROUTINE
Differ  ldy #NA_NUMS
        jsr NamePeek
        sta bi
        ldy #NA_NUMS+3
        jsr NamePeek
        cmp bi
        bne .no
        iny
        jsr NamePeek
        cmp bi
        bne .no
        lda #N_AGREE
        bne .out
.no     lda #N_DIFFER
.out    ldx #1
        rts

        include "name_systems.inc"
