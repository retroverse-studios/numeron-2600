; The program's variables, from the kit's ROOMZP. Eight more sit in the kit's
; multiply pointers, which nothing uses in a cartridge with KIT_NO_MULTIPLY.
sptr    = pSL                   ; two bytes: what the fixed slice's copies read
dslice  = pSH                   ; and the slice they read it from
rows    = pSH+1                 ; how many rows a column copy has, less 1
bi      = pDL                   ; scratch
bj      = pDL+1
bk      = pDH
low     = pDH+1                 ; the kernel's index of a column copy's bottom row

; The colour of every row of the screen, by zone. The kernel reads it.
zc      ds 25
Z_BIG   = 0                     ; 0-17: the giant number, two rows each, top first
Z_HEAD  = 18                    ; the small line at the top
Z_MID   = 19                    ; the middle line
Z_UND   = 20                    ; the mark under it
Z_LINE  = 21                    ; 21-24: the four small lines at the bottom

state   ds 1                    ; 0 entering a date, 1 the sums, 2 the answer
field   ds 1                    ; the part of the date being changed: 0 day, 1 month, 2 year
day     ds 1                    ; the day asked for, 1-31
mon     ds 1                    ; 1-12
yr      ds 1                    ; 0-199: years since 1900
eday    ds 1                    ; the day, no later than its month's last
rep     ds 1                    ; frames the stick has been held up or down
hold    ds 1                    ; frames fire has been held
; The sums.
part    ds 1                    ; 0 day, 1 month, 2 year, 3 the three together
step    ds 1                    ; what happens next: StepLo
w       ds 1                    ; frames to wait before it does
fast    ds 1                    ; 1: fire was pressed, hurry
nt      ds 1                    ; how many digits are being added
term    ds 4                    ; the digits
ti      ds 1                    ; how many are on show
total   ds 1                    ; what they come to so far
target  ds 1                    ; and will when the counting stops
val     ds 3                    ; the day, month and year, each down to one digit
chain   ds 14                   ; the sum's steps so far, as characters
cn      ds 1                    ; and how many
; Drawing is done a piece at a time, when a frame has time for a piece.
dl      ds 1                    ; bit n: small line n is to draw. 0 the top, 1-4 the bottom
lhalf   ds 1                    ; 0: its left half is next
dch     ds 1                    ; the chain is to draw
dm      ds 1                    ; columns of the middle line still to draw
du      ds 1                    ; the mark is to draw
dg      ds 1                    ; columns of the giant number still to draw
gnum    ds 1                    ; the giant number. $FF: nothing. $FE: the opening picture
head    ds 1                    ; the top line's words
; The picture opens and closes from its middle, by colour alone.
iris    ds 1                    ; 0 shut to 9 open
irisT   ds 1                    ; where it is going
flash   ds 1                    ; frames of white left
endt    ds 1                    ; frames since the answer
; Two sounds at once: a step in SfxTab each, and frames left of it.
sfx     ds 2
sfxt    ds 2
; The reading, in report.inc: the packed words' place.
rsrc    ds 2
rslice  ds 1
; Two people compared, in match.inc.
first   ds 1                    ; the first person's Life Path. 0: there is only one
both    ds 1                    ; what the two add up to, reduced
idle    ds 1                    ; how long nothing has been touched, in turns of `frame`: Sound
