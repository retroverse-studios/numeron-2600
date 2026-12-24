; name.inc: the keyboard, and the letters falling on their piles. The kit's
; room 4. name_shared.inc says how it all goes.

        include "name_shared.inc"
OwnCol  jmp KeyCol
OwnDraw jmp KeyDraw
OwnLine jmp KeyWords

; KeyCol: the colour of zone X, in A: one for each row of keys, bright where the stick is.
        SUBROUTINE
KeyCol  ldy NRow,x
        lda NKeyCol,y
        cpy ky
        bne .out
        ora #$0E
.out    rts

NRow    .byte 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2
NKeyCol .byte $16, $96, $C6     ; gold, blue, green

; KeyDraw: a piece of the keyboard, or the key under the stick, unless leaving.
        SUBROUTINE
KeyDraw lda nbody
        beq .lit
        TIME_LEFT KEY_TICKS
        bcc .late
        jsr NextKey
.done   clc
        lda #0
        rts
.lit    lda nmode
        bne .none
        lda nst
        bpl .none
        jsr KeyAt
        cmp kshown
        beq .none
        TIME_LEFT KEY_TICKS*2
        bcc .late
        jsr LitKey
        jmp .done
.late   lda #$FF
        rts
.none   lda #0
        sec
        rts

; KeyWords: what the key does.
KeyWords lda kkind
        clc
        adc #N_KEY
        rts

; KeyAt: the key under the stick, row * 16 + kx.
KeyAt   lda ky
        asl
        asl
        asl
        asl
        ora kx
        rts

        SUBROUTINE
NmArrive
        ldx #0
        stx nmode
        stx nst                 ; to the keyboard, once the picture has shut
        stx nl
        stx nlh
        stx nm
        stx nbody
        stx nsel
        stx nwait
        stx dg
        stx first
        stx fast
        stx irisT
        lda state
        cmp #ST_READ
        bne .new
        lda #8                  ; back from the reading: to the answer
        sta nst
        lda #ST_END
        sta state
        rts
.new    ldy #NA_KEEP            ; the name that was here before, or none
        jsr NamePeek
        sta nlen
        rts

; ---------------------------------------------------------------- the keyboard
; Keys: the stick moves about, and fire takes a letter.
        SUBROUTINE
Keys    bit btnNew
        bmi .take
        lda joy
        and #$F0
        beq .let
        inc krep
        ldx krep
        cpx #1
        beq .move
        cpx #18                 ; held: again after 17 frames, then every 5
        bne .out
        ldx #13
        stx krep
.move   ldx kx
        ldy ky
        asl
        bcc .nr
        inx
        cpx #10
        bcc .nr
        ldx #0
.nr     asl
        bcc .nle
        dex
        bpl .nle
        ldx #9
.nle    asl
        bcc .nd
        iny
        cpy #3
        bcc .nd
        ldy #0
.nd     asl
        bcc .nu
        dey
        bpl .nu
        ldy #2
.nu     stx kx
        sty ky
        lda #SFX_TICK
        jsr Play0
        jmp KeyLine
.let    sta krep
.out    rts

.take   lda nlen                ; if fire is being held to leave, this key does not count
        ldy #NA_KEEP
        jsr NamePoke
        ldx kx
        cpx #9
        bne .letter
        ldy ky
        beq .del
        dey
        beq .gap
        ldy nlen                ; END: is there a letter?
.any    dey
        bmi .stop
        jsr NamePeek
        cmp #26
        bcs .any
        lda #1
        sta nst
        lda #0
        sta irisT
        lda #SFX_GO
        jmp Play0
.del    lda nlen
        beq .stop
        dec nlen
        lda #SFX_LAND
        bne .done
.gap    lda #27
        bne .add
.letter jsr KeyLetter
.add    ldy nlen
        cpy #NAME_MAX
        bcs .stop
        inc nlen
        jsr NamePoke
        lda #SFX_MOVE
.done   jsr Play0
        jmp Typed
.stop   lda #SFX_STOP
        jmp Play0

; KeyLetter: the letter at kx, ky, in A. 26 is the dash.
KeyLetter
        lda ky
        asl
        asl
        asl
        adc ky
        adc kx
        rts

; KeyLine: line 1 says what the key does.
        SUBROUTINE
KeyLine ldx kx
        cpx #9
        bne .letter
        lda ky
        clc
        adc #2
        bne .kind
.letter jsr KeyLetter
        cmp #26
        lda #0
        rol                     ; 1: the dash
        bne .kind
        lda nl
        ora #$20
        sta nl
        lda #0
.kind   cmp kkind
        beq .out
        sta kkind
        lda #0                  ; its left half first, even if the old words were half drawn
        sta nlh
        lda nl
        ora #2
        sta nl
.out    rts

; Typed: the end of the name, and a place for the next letter, to the middle line.
        SUBROUTINE
Typed   ldx #0
        lda nlen
        sec
        sbc #11
        bcs .y
        lda #0
.y      tay
.c      cpy nlen
        beq .here
        lda #M_BLANK
        bcs .put
        stx bi
        jsr NamePeek
        ldx bi
        clc
        adc #M_A
        cmp #M_A+27
        bne .put
        lda #M_BLANK            ; a space
        bne .put
.here   lda #M_HERE
.put    sta nmid,x
        iny
        inx
        cpx #12
        bne .c
        jmp Mid

; 0: the keyboard.
        SUBROUTINE
NKeys   lda #$FF
        sta kshown
        sta kkind
        sta nst
        lda #0
        sta kx
        sta ky
        sta fast
        ldy #NA_DONE
        jsr NamePoke
        lda #1                  ; not until the stick has been let go
        sta krep
        lda #36
        sta nbody
        jsr KeyLine
        jsr Typed
        lda #N_ASK
        ldx #0
        jmp Scene

; 1: no letters yet.
        SUBROUTINE
NPiles  ldx #5
        lda #0
        sta ni
        sta fast
.s      sta sall,x
        dex
        bpl .s
        ldy #NA_PILE+8
.p      lda #0
        jsr NamePoke
        dey
        cpy #NA_PILE
        bcs .p
        jsr Blank
        lda #$FF
        jsr SetN
        lda #20
        ldx #2
        jsr NNext
        lda #N_FALL
        ldx #1
        jmp Scene

; 2: the next letter falls on its pile.
        SUBROUTINE
NLetter ldy ni
        cpy nlen
        bne .more
        jmp Totals
.more   inc ni
        jsr NamePeek
        cmp #26
        bcc .letter
        lda #8                  ; a space or a dash: a rest
        ldx #2
        jmp NNext
.letter sta bi
        tay
        lda Chaldean,y
        clc
        adc schal
        sta schal
        tya
        ldx #0                  ; which row of the keyboard to X, and the column to bj
.r      cmp #9
        bcc .c
        sbc #9
        inx
        bne .r
.c      sta bj
        tay
        iny                     ; the letter's worth
        sty bk
        tya                     ; Kabbalistic: the worth times 1, 10 or 100, in decimal
        dex
        bmi .one
        bne .hun
        asl
        asl
        asl
        asl
.one    ldx #0
        sed
        clc
        adc skab
        sta skab
        txa
        jmp .h
.hun    sed
        clc
.h      adc skab+1
        sta skab+1
        lda #0
        adc skab+2
        sta skab+2
        cld
        lda bk
        clc
        adc sall
        sta sall
        ldx #4                  ; a vowel?
        lda bi
.v      cmp Vowels,x
        beq .vow
        dex
        bpl .v
        bmi .pile
.vow    lda bk
        clc
        adc svow
        sta svow
.pile   lda bj                  ; four rows higher on its pile, which holds 9
        clc
        adc #NA_PILE
        tay
        jsr NamePeek
        cmp #9
        bcs .full
        pha
        adc #1
        jsr NamePoke
        pla
        asl
        asl
        adc #79-55
        sta low
        lda #<Block
        sta sptr
        lda #>Block
        sta sptr+1
        lda #SL_NAME
        sta dslice
        lda #3
        sta rows
        ldx bj
        jsr NuCol
.full   ldx bk
        lda NNote,x
        sta AUDF0
        lda #12
        sta AUDC0
        lda #8
        sta AUDV0
        lda #SFX_HUSH           ; and its end
        sta sfx
        lda #9
        sta sfxt
        lda bi                  ; the middle line: the letter, its worth, the total
        clc
        adc #M_A
        sta nmid+1
        lda #M_EQ
        sta nmid+3
        lda bk
        sta nmid+5
        lda sall
        jsr Digits
        ldx #2
.d      lda bi,x
        sta nmid+9,x
        dex
        bpl .d
        lda #M_BLANK            ; no noughts before it
        cpy #0
        beq .m
        sta nmid+9
        dey
        beq .m
        sta nmid+10
.m      jsr Mid
        lda #18
        ldx #2
        jmp NNext

Vowels  .byte 0, 4, 8, 14, 20
NNote   .byte 0, 29, 26, 23, 21, 19, 17, 15, 14, 12
Block   .byte $00, $3F, $3F, $3F     ; the lowest row first

; Totals: every letter is in. Every number the name will need, to the RAM.
        SUBROUTINE
Totals  lda sall
        ldy #NA_NUMS
        jsr .keep
        lda svow
        jsr .keep
        lda sall
        sec
        sbc svow
        jsr .keep
        lda schal
        jsr .keep
        lda skab+1              ; Kabbalistic: 11, 22 or 33 as it stands?
        ora skab+2
        bne .digits
        ldx skab
        lda #11
        cpx #$11
        beq .kab
        asl
        cpx #$22
        beq .kab
        lda #33
        cpx #$33
        beq .kab
.digits ldx #2                  ; or its digits added up
        lda #0
.d      pha
        lda skab,x
        lsr
        lsr
        lsr
        lsr
        sta bi
        lda skab,x
        and #$0F
        clc
        adc bi
        sta bi
        pla
        clc
        adc bi
        dex
        bpl .d
.kab    jsr .keep
        lda sall
        sta gnum
        lda #45
        ldx #3
        jmp NNext
.keep   sty t0
        jsr Reduce
        ldy t0
        jsr NamePoke
        iny
        rts

; NextKey: the next of the 36 pieces of the keyboard, unlit.
        SUBROUTINE
NextKey dec nbody
        lda nbody
        ldy #0
.r      cmp #12
        bcc .c
        sbc #12
        iny
        bne .r
.c      tax
        lda #0
        beq KeyTile

; LitKey: put out the key that was lit, or light the one that should be.
        SUBROUTINE
LitKey  ldx kshown
        inx
        beq .light
        dex
        lda #$FF
        sta kshown
        txa
        ldy #0
        beq .draw
.light  jsr KeyAt
        sta kshown
        ldy #$FF
.draw   sty bk
        tay
        and #$0F
        tax
        tya
        lsr
        lsr
        lsr
        lsr
        tay
        lda bk
        cpx #9
        bcc KeyTile
        inx                     ; DEL, GAP and END are two pieces, 10 and 11
        jsr KeyTile
        ldx #11
        ldy bj
        lda bk
; KeyTile: 8 dots by 12 of the keyboard: column X, row Y. A = 0, or $FF for lit.
KeyTile stx bi
        sty bj
        sta bk
        cpx #9
        bcc .letter
        beq .gap
        lda #<SpecPic-20        ; 20 bytes a key, 10 a piece
        sta sptr
        lda #>(SpecPic-20)
        sta sptr+1
.s      lda sptr
        clc
        adc #20
        sta sptr
        bcc .n
        inc sptr+1
.n      dey
        bpl .s
        lda #SL_NAME
        sta dslice
        cpx #11
        bne .copy
        lda sptr
        clc
        adc #10
        sta sptr
        bcc .copy
        inc sptr+1
        bne .copy
.gap    lda #M_BLANK
        bne .med
.letter tya
        asl
        asl
        asl
        adc bj
        adc bi
        adc #M_A
.med    jsr MedAddr
.copy   ldy #9
.c      jsr Peek
        eor bk
        sta kb+1,y
        dey
        bpl .c
        lda bk
        sta kb
        sta kb+11
        lda #<kb
        sta sptr
        lda #0
        sta sptr+1
        lda #11
        sta rows
        ldy bj
        lda KeyLow,y
        sta low
        ldx bi
        jmp NuCol

KeyLow  .byte 79-31, 79-43, 79-55

; Worth: the letter under the stick and its number, either side of IS WORTH.
        SUBROUTINE
Worth   lda nl
        and #$DF
        sta nl
        lda kkind               ; it has moved on to another kind of key
        bne .out
        jsr KeyLetter
        clc
        adc #"A"
        ldy #32
        cmp #"M"                ; M and W are two cells: tools/font.py
        bne .w
        lda #$5B
        ldy #$5C
.w      cmp #"W"
        bne .c
        lda #$5D
        ldy #$5E
.c      sta bi
        sty bj
        lda #6
        jsr .pair
        lda kx
        clc
        adc #"1"
        sta bj
        lda #32
        sta bi
        lda #18
.pair   sta tcol
        lda #56
        sta trow
        lda #<bi
        sta tptr
        lda #0
        sta tptr+1
        lda #2
        sta tlen
        jmp DrawStr
.out    rts

        include "name_keys.inc"
