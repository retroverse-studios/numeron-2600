; name_shared.inc: the numbers in a name. What its two halves share.
;
; The keyboard has nine letters to a row, so every letter stands above the
; number it is worth: A, J and S over 1, B, K and T over 2. Then the letters
; are taken one at a time. Each drops on the pile for its number, and plays
; that number's note, so a name has a tune. The total is added up until one
; digit or a master number is left. Then a menu: the fortune, which is three
; pages in report.inc, and the app's five systems side by side.
;
; Comes from report.inc with nmode $FF, from its menu or back from the
; reading (state ST_READ). The rules are the NUMERON app's (packages/core,
; expression, soulUrge and personality): tools/model.py has them in Python.
;
; It is two slices. name.inc, the kit's room 4, has the keyboard and the
; letters; name_sum.inc, its room 5, the sum, the answer and the systems. This
; file is assembled at the start of both, at the same addresses, so either can
; carry on where the other stopped, and nothing is reset between them.
;
; The name is kept in the cartridge's second bank of RAM, with what it comes to:
NA_NAME = 0                     ; 24 letters, 0-25. 26 a dash, 27 a space
NA_NUMS = 24                    ; the numbers of the name, the heart and the face, then
                                ; the name's in the Chaldean system and in the Kabbalistic
NA_PILE = 32                    ; how high each pile is, nine of them
NA_KEEP = 41                    ; how many letters there were before the last key was pressed, to come back to
; Not a name's:
NA_PAL  = 42                    ; 1: you have been matched with a friend. It must follow NA_KEEP: EnterDate clears both
NA_MINE = 43                    ; your day, month, year and eday, while a friend's are in use
NA_THEIRS = 47                  ; and the friend's, for qr.inc
; And one more of the name's:
NA_DONE = 51                    ; how many letters, once it has been added up. 0 while the keyboard is up

nmode   = step                  ; $FF just arrived, 0 the keyboard, 1 the letters, 2 the sum, 3 the answer, 4 the systems
nst     = w                     ; what happens next, once all is still: NStage. $FF: nothing
kx      = field                 ; the key: 0-9
ky      = rep                   ; and its row, 0-2
kshown  = part                  ; the key shown lit, row * 16 + kx. $FF: none
nl      = nt                    ; bit n: small line n is to draw. Bit 5: a letter and its worth
nlh     = term                  ; and its right half is next
nm      = term+1                ; columns of the middle line still to draw
nbody   = term+2                ; keys, or half lines of the systems, still to draw
nsel    = term+3                ; the menu's choice, 0-3
nwait   = ti                    ; frames to wait
kkind   = rsrc                  ; what line 1 says: 0 a letter's worth, 1 dash, 2 DEL, 3 GAP, 4 END
krep    = rsrc+1                ; frames the stick has been held. On the answer, until a long name moves along
ni      = rslice                ; the letter to add next. On the answer, the letter that is first on show
nlen    = both                  ; how many letters
nmid    = buf                   ; the middle line
kb      = buf+12                ; 12 rows of a key
sall    = buf+12                ; the letters' sums: all,
svow    = buf+13                ; the vowels,
schal   = buf+14                ; Chaldean,
skab    = buf+15                ; and Kabbalistic, three bytes in decimal, lowest first

KEY_TICKS = 16
NAME_MAX = 24
M_A     = M_EQ+1
M_HERE  = M_A+27

        SUBROUTINE
NmWork  cmp #0
        bne .units
        jsr Sound
        lda nmode
        bpl .here
        jsr NmArrive
.here   jsr NmInput
        lda room                ; gone back?
        cmp #4
        bcc .out
        jsr NmRun
        lda room
        cmp #4
        bcc .out
        jsr NmColours
.units  lda nmode               ; $FF: here for half a frame, and nothing is set yet
        bmi .out
        jmp NmUnits
.out    rts

; ---------------------------------------------------------------- the controls
        SUBROUTINE
NmInput lda btnNew
        and #$03
        bne .date
        bit btn                 ; fire held for a second: back to the menu
        bmi .held
        lda #0
        sta hold
        beq .go
.held   inc hold
        lda hold
        cmp #60
        bne .go
        lda #ST_MENU            ; the name is there to come back to: NA_KEEP
        ldx #1
        bne .leave
.date   lda #ST_BACK
        ldx #0
.leave  sta state
        stx room
        lda #$FF
        sta nmode
        lda #0
        sta AUDV0
        sta AUDV1
        ldx #5                  ; dl to dg: nothing of room 0's is waiting to draw
.z      sta dl,x
        dex
        bpl .z
.none   rts
.go     ldx nmode
        beq .keys
        cpx #3
        bcs .menu
        bit btnNew              ; the letters and the sum: fire hurries them
        bpl .none
        lda #1
        sta fast
        lda #0
        sta nwait
        rts
.keys   ldy nst                 ; not up yet, or leaving?
        bpl .none
        lda iris
        cmp #OPEN
        bne .none
        jmp Keys
.menu   ldy nst                 ; leaving? This may be the keyboard's half, which has no Menu
        bpl .none
        jmp Menu

; Blank: an empty middle line.
        SUBROUTINE
Blank   ldx #11
        lda #M_BLANK
.b      sta nmid,x
        dex
        bpl .b
        bmi Mid

Mid     lda #12
        sta nm
        rts

; ---------------------------------------------------------------- what is due
; NmRun: the next stage, when the picture is still, all is drawn, and the wait is over.
        SUBROUTINE
NmRun   ldx nst
        bmi .out
        lda iris
        cmp irisT
        bne .out
        jsr Busy
        bne .out
        lda nwait
        beq .ready
        dec nwait
.out    rts
.ready  cpx #3                  ; the first three stages are in name.inc, the kit's room 4,
        lda #4                  ; and the rest in name_sum.inc, its room 5
        adc #0
        cmp room
        bne .move
        lda NStageHi,x
        pha
        lda NStageLo,x
        pha
        rts
.move   sta room
        rts

Busy    lda nl
        ora nm
        ora dg
        ora nbody
        rts

NStageLo .byte <(NKeys-1), <(NPiles-1), <(NLetter-1), <(NShut-1), <(NSum-1), <(NFall-1), <(NDark-1), <(NWin-1), <(NAnswer-1), <(NSys-1), <(NRead-1), <(NBack-1)
NStageHi .byte >(NKeys-1), >(NPiles-1), >(NLetter-1), >(NShut-1), >(NSum-1), >(NFall-1), >(NDark-1), >(NWin-1), >(NAnswer-1), >(NSys-1), >(NRead-1), >(NBack-1)

; NNext: stage X, after A frames, or at once if fire was pressed.
        SUBROUTINE
NNext   stx nst
        ldx fast
        beq .w
        lda #0
.w      sta nwait
        rts

; Scene: a new screen, mode X, with top line A. The picture opens when it is drawn.
Scene   stx nmode
        sta head
        lda #$1F
        ora nl
        sta nl
        lda #OPEN
        sta irisT
        rts

; SetN: the giant number is A. $FF: none.
SetN    sta gnum
        lda #12
        sta dg
        rts

; Reduce: A down to one digit or a master number, in A. Once: just one step.
        SUBROUTINE
.again  jsr Once
Reduce  jsr IsDone
        bne .again
        rts
Once    jsr Digits
        lda bi
        clc
        adc bj
        adc bk
        rts

; IsDone: Z set if A is one digit, 11, 22 or 33. A is kept, X is not.
        SUBROUTINE
IsDone  cmp #10
        bcs .m
        ldx #0
        rts
.m      cmp #11
        beq .out
        cmp #22
        beq .out
        cmp #33
.out    rts

; ---------------------------------------------------------------- colour
        SUBROUTINE
NmColours
        lda iris
        cmp irisT
        beq .still
        bcs .shut
        jsr Busy                ; it opens once it is all drawn
        bne .still
        lda iris
        clc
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
.nf     ldx #17
.z      lda NDist,x
        cmp iris
        bcs .dark
        lda flash
        bne .white
        lda nmode               ; 0, 2 and 4: each half's own
        lsr
        bcs .rain
        jsr OwnCol
        jmp .put
.rain   stx bi                  ; the piles and the answer: a rainbow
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
.dark   lda #0
.put    sta zc+Z_BIG,x
        dex
        bpl .z
        lda #0
        sta zc+Z_UND
        lda #$0E                ; white, but yellow for what the stick does
        sta zc+Z_MID
        ldx head
        cpx #N_HOW
        bne .w
        lda #$1C
.w      sta zc+Z_HEAD
        ldx nmode
        ldy NLines,x
        ldx #3
.l      lda NInk,y
        sta zc+Z_LINE,x
        dey
        dex
        bpl .l
        lda nmode
        cmp #3
        bne .out
        ldx nsel
        lda frame
        and #$10
        lsr
        lsr
        ora #$1A                ; or $1E
        sta zc+Z_LINE,x
.out    rts

NLines  .byte 5, 3, 3, 9, 3     ; where each screen's four lines end in these:
NInk    .byte $0E, $0E, $0E, $1C, $1C, $1C, $08, $08, $08, $08

; ---------------------------------------------------------------- drawing, a piece at a time
        SUBROUTINE
NmUnits lda nm
        beq .big
        TIME_LEFT MID_TICKS+2
        bcc .out
        jsr NmMid
        jmp NmUnits
.big    lda dg
        beq .body
        TIME_LEFT MBIG_TICKS+2
        bcc .out
        jsr NmBig
        jmp NmUnits
.body   jsr OwnDraw             ; each half's own. Carry: nothing to draw. Minus: no time
        bmi .out
        bcc NmUnits
.lines  lda nl
        beq .out
        TIME_LEFT LINE_TICKS
        bcc .out
        jsr NmLine
        jmp NmUnits
.out    rts

; NmMid: the next column of the middle line.
        SUBROUTINE
NmMid   dec nm
        ldx nm
        lda nmid,x
        jsr MedAddr
        lda #9
        sta rows
        lda #79-17
        sta low
        ldx nm
        jmp NuCol

; MedAddr: sptr to letter A of the middle line's, ten bytes each from Med.
        SUBROUTINE
MedAddr sta sptr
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
        rts
        IF <Med
            ECHO "MedAddr needs Med at the start of a page"
            ERR
        ENDIF

; NmBig: the next column of the giant number, of up to three digits.
        SUBROUTINE
NmBig   dec dg
        lda #35
        sta rows
        lda gnum
        cmp #$FF
        beq .none
        jsr Digits
        lda dg
        sec
        sbc BigAt,y
        bcc .none
        sta low
        lsr
        lsr
        sty t0
        clc
        adc t0
        cmp #3
        bcs .none
        tax
        lda bi,x
        tax
        lda low
        and #3
        tay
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
        lda #SL_PICS
        sta dslice
        lda #79-55
        sta low
        ldx dg
        jmp NuCol

; NmLine: half of the lowest small line that nl asks for.
        SUBROUTINE
NmLine  ldx #0
        lda nl
.f      lsr
        bcs .got
        inx
        bne .f
.got    cpx #5
        bne .line
        jmp Worth
.line
        lda NmRow,x
        sta trow
        lda head
        cpx #0
        beq .words
        ldy nmode               ; four lines a screen
        txa
        clc
        adc NmBase,y
        tay
        lda NmStr-1,y
        bpl .words
        jsr OwnLine             ; $FF: each half has a line that changes
.words  ldy #SL_NAME2           ; the last few words are in the title's slice
        cmp #N_FAR
        bcc .near
        ldy #SL_TITLE
.near   sty dslice
        tay
        lda NWordLo,y
        sta tptr
        lda NWordHi,y
        sta tptr+1
        lda #12
        sta tlen
        lda nlh
        sta tcol
        beq .left
        clc
        adc tptr
        sta tptr
        bcc .nc
        inc tptr+1
.nc     lda nl
        and NmClr,x
        sta nl
        lda #0
        beq .h
.left   lda #12
.h      sta nlh
        jmp NuStr

NmRow   .byte 0, 56, 62, 68, 74
NmClr   .byte $FE, $FD, $FB, $F7, $EF
NmBase  .byte 0, 4, 8, 12, 16
NmStr   .byte $FF, N_HELP1, N_HELP2, N_HELP3
        .byte N_NINE, N_PILE, N_NONE, N_NONE
        .byte N_NONE, N_NONE, N_NONE, N_NONE
        .byte N_MENU1, N_MENU2, N_MENU3, N_MENU4
        .byte $FF, N_SOUND, N_ORDER, N_BACK

; Here each half has its own OwnCol, OwnDraw and OwnLine, at the same three addresses.
