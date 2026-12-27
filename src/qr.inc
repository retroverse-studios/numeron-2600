; qr.inc: the report as a QR code, for a phone to take to the web page. The
; kit's room 6. Slice 15, with the squares' places in slice 16.
;
; tools/qr.py is the same thing in Python, and says how a code is made. It
; holds your date; a friend's, if you have been matched; and your name, if it
; has been added up. The code of an empty message is copied to a bank of the
; cartridge's RAM. Then the message goes in, a byte at a time: each 1 in it
; turns one square over, and the block's correction bytes, in qec, take the
; byte in as well. So the code can be seen to settle.
;
; The squares are playfield, 4 dots wide and QR_LINES high, solid and dark on
; light, because a phone has to read them. The kernel runs from the RAM, beside
; the squares it reads: with them in the window no slice can be. It is taller
; than the kit's picture, so this room ends its picture-off work early.
;
; Comes from report.inc's menu with qhere $FF. What the menu left in the zero
; page is put away on the way in and back on the way out, and its picture is
; still in the RAM, so fire goes back to it as it was.

RAM_QR   = 2                    ; the RAM bank
QR_LINES = 5                    ; a square's height
QR_QUIET = 12                   ; light lines above and below
QR_EARLY = 18                   ; the picture starts this many turns of the timer early,
QR_OS    = 36                   ; and this is what is left for the work under it
QR_LIGHT = $0E
QR_DARK  = $80
; In the second bank of RAM, after what name_shared.inc keeps there:
K_SAVE   = 64                   ; the menu's zero page,
K_LEN    = endt-state+1
K_MSG    = 128                  ; the message's bytes,
K_SYM    = 192                  ; and what they say after the #, a symbol to a byte: 0-35

qec     = zc                    ; the correction bytes; before that, the dates' digits
qstep   = state                 ; what to do next
qi      = state+1               ; how far it has got
qready  = state+2               ; 1: there is a code to show
qk      = state+3               ; the byte of the message, or of the code
qb      = state+4               ; and its bits, as they go
qd      = state+5               ; the byte of the message to code next
qn      = state+6               ; how many digits, and then how many symbols
qhere   = step                  ; $FF just arrived
qsub    = step+1                ; routines that must run while the RAM is in the window
QSUB_LEN = 32
        IF qn >= step || qsub+QSUB_LEN > endt+1
            ECHO "the QR code's variables are too many"
            ERR
        ENDIF
qput    = qsub+QrSubPut-QrSub   ; A to byte X of the RAM
qpage   = qsub+QrSubPage-QrSub  ; its page
qturn   = qsub+QrSubTurn-QrSub  ; the dots qmask of byte X turned over
qmask   = qsub+QrSubMask-QrSub
qshow   = qsub+QrSubShow-QrSub
qmargin = low                   ; turns of the timer to leave

QR_CHUNK = 32
QS_BASE  = 0                    ; copy the empty code,
QS_KERN  = 1                    ; and the kernel
QS_DIGIT = 2                    ; the dates' digits,
QS_SCR   = 3                    ; scrambled, with the name,
QS_BITS  = 4                    ; as bits,
QS_END   = 5                    ; and the end of the message
QS_CODE  = 6                    ; the bytes, one at a time
QS_DONE  = 7
        org SL_QR * $800
        rorg $F000

        SUBROUTINE
QrWork  tax
        beq .first
        lda qhere
        bmi .out
        ldx #0
        lda qstep               ; the code is there from half way through a frame, never sooner
        cmp #QS_CODE
        bcc .m
        lda #1
        sta qready
        bne .m
.first  lda qhere
        bpl .here
        jsr QrArrive
.here   lda joy                 ; is Sound about to go to the title? It does not come back
        ora btn
        ora frame
        bne .sound
        lda idle
        cmp #IDLE_TURNS-1
        bcc .sound
        jsr QrBack
.sound  jsr Sound
        jsr QrInput
        lda room
        cmp #6
        bne .out
        ldx qready
        beq .m
        ldx #QR_EARLY+4
.m      stx qmargin
.units  ldy qstep
        cpy #QS_DONE
        bcs .end
        lda INTIM
        bmi .end
        sec
        sbc qmargin
        bcc .end
        cmp QrNeed,y
        bcc .end
        jsr .do
        jmp .units
.end    lda qmargin             ; the first part, with a code on show: wait for the
        beq .out                ; same moment every frame, and stop the clock early
.w      lda INTIM
        cmp #QR_EARLY+2
        bne .w
        lda #1
        sta TIM64T
.out    rts
QrNeed  .byte 34, 34, 17, 14, 24, 30, 24        ; turns of the timer, for each qstep
.do     lda .hi,y
        pha
        lda .lo,y
        pha
        rts
.lo     .byte <(QrCopy-1), <(QrCopy-1), <(QrDigits-1), <(QrScramble-1), <(QrBits-1), <(QrEnd-1), <(QrByte-1)
.hi     .byte >(QrCopy-1), >(QrCopy-1), >(QrDigits-1), >(QrScramble-1), >(QrBits-1), >(QrEnd-1), >(QrByte-1)

        SUBROUTINE
QrArrive
        ldy #K_SAVE+K_LEN-1
.s      lda.wy state-K_SAVE,y
        jsr NamePoke
        dey
        cpy #K_SAVE
        bcs .s
        ldx #QrSubEnd-QrSub-1
.c      lda QrSub,x
        sta qsub,x
        dex
        bpl .c
        lda #0
        sta qhere
        sta qstep
        sta qi
        sta qready
        rts

; QrBack: the menu's variables again, and one dark frame.
QrBack  ldy #K_SAVE+K_LEN-1
.g      jsr NamePeek
        sta.wy state-K_SAVE,y
        dey
        cpy #K_SAVE
        bcs .g
        lda #0
        sta step                ; the menu's rmode
        ldx #Z_LINE+3
.z      sta zc,x
        dex
        bpl .z
        rts

; Fire: back to the menu, as it was. RESET, SELECT: another date.
        SUBROUTINE
QrInput lda btnNew
        beq .out
        and #$03
        pha
        jsr QrBack
        ldx #1
        pla
        beq .go
        lda #ST_BACK
        sta state
        ldx #5                  ; dl to dg: nothing of room 0's is waiting to draw
        lda #0
.d      sta dl,x
        dex
        bpl .d
        inx
.go     stx room
.out    rts

; ---------------------------------------------------------------- the pieces
        SUBROUTINE
QrCopy  ldx qi
.c      lda qstep
        bne .k
        lda QrBase,x
        bcc .p
        bcs .p
.k      lda QrKern,x
.p      jsr qput
        inx
        ldy qstep
        txa
        cmp .len,y
        beq .next
        and #QR_CHUNK-1
        bne .c
        stx qi
        rts
.next   lda #0
        sta qi
        inc qstep
        lda #$F5                ; the kernel goes a page on
        sta qpage
        rts
.len    .byte QR_N*6, QrKernEnd-QrKern

; 0 for your date alone or 1 for a friend's as well, and then the digits, year first.
        SUBROUTINE
QrDigits
        inc qstep
        ldx #1
        ldy #K_SAVE+day-state
        jsr .date
        ldy #NA_PAL
        jsr .get
        beq .out
        ldy #NA_THEIRS
        jsr .date
        lda #1
.out    sta qec
        stx qn                  ; how many: 9 or 17
        rts
.get    stx bk                  ; NamePeek changes X
        jsr NamePeek
        ldx bk
        cmp #0
        rts
.date   iny                     ; day, month, year, and the day no later than the month's last
        jsr .get
        sta bi
        iny
        jsr .get
        sta bj
        iny
        jsr .get
        pha
        lda bj                  ; 19 or 20, and the rest of the year
        ldy #19
        cmp #100
        bcc .y
        sbc #100
        iny
.y      pha
        tya
        jsr .two
        pla
        jsr .two
        lda bi
        jsr .two
        pla
.two    ldy #0
.t      cmp #10
        bcc .u
        sbc #10
        iny
        bne .t
.u      sty qec,x
        inx
        sta qec,x
        inx
        rts

; Three symbols from the clock at the moment the code was asked for, and then
; the digits and the letters, scrambled, so the link does not show a name or a
; birthday to anybody who only sees it. Each is 0 to 35, and has the scrambled
; one before it and the one three before added, less 36 as often as it goes. The
; page does the same backwards. One symbol a turn: qi is which.
        SUBROUTINE
QrScramble
        lda qi
        sec
        sbc #3
        bcc .key
        tay
        cpy qn
        bcs .name
        lda.wy qec,y
        bcc .add
.name   sbc qn                  ; a letter: is there a name, has it been added up,
        sta bi                  ; and does it go on this far?
        ldy #NA_KEEP
        jsr NamePeek
        cmp #0
        beq .end
        ldy #NA_DONE
        jsr NamePeek
        cmp bi
        beq .end
        bcc .end
        ldy bi                  ; NA_NAME is 0
        jsr NamePeek            ; 0-25, 26 a dash, 27 a space
.add    sta bj
        lda qi
        clc
        adc #K_SYM-1
        tay
        jsr NamePeek
        clc
        adc bj
        sta bj
        dey
        dey
        jsr NamePeek
        clc
        adc bj
        iny
        iny
.put    iny
.m      cmp #36
        bcc .in
        sbc #36
        bcs .m
.in     inc qi
        jmp NamePoke
.key    lda qi                  ; what the last code left there, the one before, and the clock
        clc
        adc #K_SYM-1
        tay
        jsr NamePeek
        sta bj
        iny
        jsr NamePeek
        dey
        clc
        adc bj
        adc frame
        jmp .put
.end    lda qi
        sta qn                  ; how many there are
        lda #0
        sta qi
        inc qstep
        rts

; The bits: a mark and how many symbols, and then two symbols at a time.
        SUBROUTINE
QrBits  ldx qi
        bne .two
        lda #K_MSG+QR_VAR
        sta qk
        lda #1                  ; it comes out of the top when eight have gone in
        sta qb
        lda qn                  ; 0010, and the count in nine bits
        asl
        asl
        asl
        sta bi
        lda #$20
        adc #0
        sta bj
        ldy #13
        inc qi
        bne QrAdd
.two    dex
        cpx qn
        bcs .none
        txa
        tay
        jsr .symbol
        sta bi
        lda #0
        sta bj
        inc qi
        inc qi
        ldy qi                  ; 1, the symbol after and one more: is there a second?
        dey
        dey
        cpy qn
        bcs .one
        jsr .symbol
        ldx bi                  ; 45 times the first, and the second
        sta bi
        beq .shift
.m      dex
        bmi .shift
        lda bi
        clc
        adc #45
        sta bi
        bcc .m
        inc bj
        bcs .m
.shift  ldy #11
        ldx #5
.s      asl bi
        rol bj
        dex
        bne .s
        beq QrAdd
.one    lda bi                  ; or six bits for one
        asl
        asl
        sta bj
        lda #0
        sta bi
        ldy #6
        bne QrAdd
.none   inc qstep
        rts
.symbol tya
        clc
        adc #K_SYM
        tay
        jmp NamePeek
; QrAdd: Y bits, from the top of bj and bi, to the message.
QrAdd   asl bi
        rol bj
        rol qb
        bcc .same
        jsr QrKeep
        lda #1
        sta qb
.same   dey
        bne QrAdd
        rts

QrKeep  sty bk                  ; a byte of the message is full
        ldy qk
        lda qb
        jsr NamePoke
        ldy bk
        inc qk
        rts

; The end of the message: four noughts, on to a whole byte, and then filler.
        SUBROUTINE
QrEnd   lda #0
        sta bi
        sta bj
        ldy #4
        jsr QrAdd
        lda qb
        cmp #1
        beq .even
.y      asl
        bcc .y
        sta qb
        jsr QrKeep
.even   ldx #$EC
.f      ldy qk
        cpy #K_MSG+QR_BLOCK*2
        bcs .out
        txa
        pha
        jsr NamePoke
        pla
        eor #$EC^$11
        tax
        inc qk
        bne .f
.out    lda #0
        sta qk
        sta qi
        sta qd
        sta qn
        inc qstep
        rts

; Half of the work on one byte, of the message or of its correction: qn is 1
; when the correction has it, and its squares are still to turn. There are two blocks: qi is
; how far into one, qk into both, and qd into the message.
        SUBROUTINE
QrByte  dec qn
        beq .turn
        lda #1
        sta qn
        ldx qi
        bne .on
        ldx #QR_EC-1
        lda #0
.c      sta qec,x
        dex
        bpl .c
        ldx #0
.on     cpx #QR_BLOCK
        bcc .data
        lda qec-QR_BLOCK,x
        sta qb
        rts
.data   ldx qd
        inc qd
        lda QrData,x
        cpx #QR_VAR
        bcc .got
        txa
        clc
        adc #K_MSG
        tay
        jsr NamePeek
.got    pha
        eor qec                 ; into the correction bytes: down one, and add the
        tax                     ; generator times what fell off
        lda QrLog,x
        sta bi
        stx bj
        ldx #0
.r      lda #0
        ldy bj
        beq .none
        lda QrGen,x
        clc
        adc bi
        adc #0                  ; less 255, if it is over
        tay
        lda QrExp,y
.none   cpx #QR_EC-1
        beq .top
        eor qec+1,x
        sta qec,x
        inx
        bne .r
.top    sta qec,x
        pla
        sta qb
        rts
.turn
        lda #SL_QRPATH
        sta dslice
        lda qk                  ; eight places a byte
        sta sptr
        lda #0
        asl sptr
        rol
        asl sptr
        rol
        asl sptr
        rol
        ora #>QrWhere
        sta sptr+1
        sta bj
        ldy #0
.b      asl qb
        bcc .no
        lda bj
        sta sptr+1
        jsr Peek
        sta bi
        lda sptr
        pha
        clc
        adc #<QrBit
        sta sptr
        lda bj
        adc #>(QrBit-QrWhere)
        sta sptr+1
        jsr Peek
        sta qmask
        pla
        sta sptr
        ldx bi
        sty bi
        jsr qturn
        ldy bi
.no     iny
        cpy #8
        bne .b
        inc qi
        lda qi
        cmp #QR_BLOCK+QR_EC
        bne .same
        lda #0
        sta qi
.same   inc qk
        lda qk
        cmp #QR_BYTES
        bcc .out
        inc qstep
        lda #SFX_DING
        jmp Play1
.out    and #3
        bne .q
        lda #SFX_TICK
        jmp Play1
.q      rts

; ---------------------------------------------------------------- run from the zero page
QrSub
QrSubPut  = *
        ldy #RAM_QR
        sty $3E
QrSubPage = *+2
        sta $F400,x
        jmp NuBack
QrSubTurn = *
        lda #RAM_QR
        sta $3E
        lda $F000,x
QrSubMask = *+1
        eor #0
        sta $F400,x
        jmp NuBack
QrSubShow = *
        lda #RAM_QR
        sta $3E
        jmp $F100               ; QrKern's copy
QrSubEnd
        IF QrSubEnd - QrSub != QSUB_LEN
            ECHO "QSUB_LEN should be", [QrSubEnd - QrSub]d
            ERR
        ENDIF

; ---------------------------------------------------------------- the picture
        SUBROUTINE
QrKernel
        lda qhere
        bpl .here
        jmp NuKernel            ; not set up yet: the menu, for one frame more
.here   lda qready
        bne .q
        ldx #160                ; nothing yet: dark
.d      sta WSYNC
        dex
        bne .d
        jmp HiEnd
.q      jmp qshow

; Copied to $F100 of the RAM and run there: nothing in it names a place of its own.
QrKern  lda #QR_DARK
        sta COLUPF
        ldx #QR_QUIET
        lda #QR_LIGHT
        sta WSYNC
        sta COLUBK
.above  sta WSYNC
        dex
        bne .above
        ldy #QR_N-1
.row    ldx #QR_LINES
.line   sta WSYNC
        lda $F000,y             ; 4
        sta PF0                 ; 7
        lda $F000+QR_N,y        ; 11
        sta PF1                 ; 14
        lda $F000+QR_N*2,y      ; 18
        sta PF2                 ; 21
        lda $F000+QR_N*3,y      ; 25
        nop
        nop                     ; 29
        sta PF0                 ; 32: after the left side's has gone by
        lda $F000+QR_N*4,y      ; 36
        bit bi                  ; 39
        sta PF1                 ; 42
        lda $F000+QR_N*5,y      ; 46
        nop
        nop                     ; 50
        sta PF2                 ; 53
        dex                     ; 55
        bne .line               ; 58
        dey
        bpl .row                ; 62
        sta WSYNC
        lda #0
        sta PF0
        sta PF1
        sta PF2
        ldx #QR_QUIET-1
.below  sta WSYNC
        dex
        bne .below
        sta WSYNC
        stx COLUBK
        lda #2
        sta VBLANK
        lda #QR_OS
        sta TIM64T
        jmp Overscan+9          ; the kit's work, with this timer in place of its own
QrKernEnd

        include "qr_base.inc"
        ALIGN 256
        include "qr_logs.inc"
