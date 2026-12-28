"""The title screen: a tin fortune teller in a glass booth, 96 dots by 80 rows.

    python3 tools/title.py OUT.png [SCALE]      a look at it, in its colours

Drawn as shapes. The colours belong to the kernel's zones (ZoneOf in
src/cart_fixed.inc), so the picture is laid out to suit them: rows 0-5 the
lamps, 6-17 the sign, 18-19 a rail, 20-55 the booth, a colour every two rows,
and 56-79 the counter and the front, a colour every six. Three pieces move: the
eyes, the number in the crystal ball, and the coin. All are in columns 5 and 6.
"""
import math, sys

W, H = 96, 80
CX = 47.5
EYES = ("ahead", "left", "right", "shut")
EYE_ROWS = (31, 34)                     # first and last row of the eyes
BALL_ROWS = (43, 52)                    # and of the ball's number
COIN_ROWS = (61, 67)                    # and of the coin slot
COINS = ("slot", "flat", "turned", "edge")
SAY = ("FIRE: DROP A COIN", "COME CLOSER, FRIEND", "DOWN:HOW IT WORKS", "FIRE: DROP A COIN", "I KNOW YOUR NUMBER", "THANK YOU")
NAME = "NUMERON"
# The colour of each two rows of the booth, 20-41, and then the ball's rainbow.
BOOTH = [0x84, 0x86, 0x88, 0x88, 0x0E, 0x0C, 0x0C, 0x0E, 0x0C, 0x0A]

DIGIT = {                               # 6 by 10, thick enough to show dark on the ball
    1: "..##.. .###.. ####.. ..##.. ..##.. ..##.. ..##.. ..##.. ###### ######",
    2: ".####. ###### ##..## ....## ...### ..###. .###.. ###... ###### ######",
    3: "#####. ###### ....## ....## .####. .####. ....## ....## ###### #####.",
    4: "...##. ..###. .####. ##.##. ##.##. ###### ###### ...##. ...##. ...##.",
    5: "###### ###### ##.... #####. ###### ....## ....## ##..## ###### .####.",
    6: ".####. #####. ##.... ##.... #####. ###### ##..## ##..## ###### .####.",
    7: "###### ###### ....## ...##. ...##. ..##.. ..##.. .##... .##... .##...",
    8: ".####. ###### ##..## ##..## .####. .####. ##..## ##..## ###### .####.",
    9: ".####. ###### ##..## ##..## ###### .##### ....## ....## .##### .####.",
}


def draw(med, eyes="ahead", digit=1, coin="slot"):
    g = [[False] * W for _ in range(H)]

    def put(x, y, v=True):
        if 0 <= x < W and 0 <= y < H:
            g[y][x] = v

    def box(x0, y0, x1, y1, v=True):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                put(x, y, v)

    def both(x0, y0, x1, y1, v=True):   # and its mirror image
        box(x0, y0, x1, y1, v)
        box(95 - x1, y0, 95 - x0, y1, v)

    def ellipse(cx, cy, rx, ry, v=True):
        for y in range(H):
            for x in range(W):
                if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1:
                    put(x, y, v)

    # The lamps, the sign, the rail and the booth's posts.
    for x in range(9, 88, 8):
        box(x, 1, x + 5, 3)
        box(x + 1, 0, x + 4, 4)
    both(4, 7, 9, 19)
    for i, ch in enumerate(NAME):
        for r, row in enumerate(med(ch)):
            for c, v in enumerate(row):
                if v:
                    put(14 + i * 10 + c, 7 + r)
    box(4, 18, 91, 19)
    both(8, 20, 10, 55)
    # Curtains, drawn back to the posts.
    for y in range(20, 50):
        edge = 25 - (y - 20) * (y - 20) // 75
        for x in range(12, max(edge, 13)):
            if (x + y // 12) % 4 != 3:
                put(x, y)
                put(95 - x, y)
    # The hat, with a star.
    box(37, 20, 58, 25)
    for x0, x1, y in ((47, 48, 20), (46, 49, 21), (43, 52, 22), (45, 50, 23), (44, 46, 24), (49, 51, 24)):
        box(x0, y, x1, y, False)
    box(30, 26, 65, 27)
    # The face: a tin box with bolts, eyes, a moustache and a grin.
    box(37, 29, 58, 39)
    both(37, 29, 37, 29, False)
    both(33, 32, 35, 36)
    both(40, 30, 46, 35, False)
    lo, hi = EYE_ROWS
    if eyes == "shut":
        both(41, 33, 45, 33)
    else:
        dx = {"ahead": 0, "left": -2, "right": 2}[eyes]
        for x in (42 + dx, 51 + dx):
            box(x, lo, x + 2, hi)
    box(41, 37, 54, 37, False)
    both(40, 36, 41, 36, False)
    for x in range(43, 54, 3):
        put(x, 37)
    # Shoulders and arms, and the ball over them with the dark round it.
    for y in range(41, 56):
        out = min(30, 14 + (y - 41) * 3)
        both(int(CX - out), y, 47, y)
    ellipse(CX, 48, 16, 9.6, False)
    ellipse(CX, 48, 10.4, 7.6)
    # Hands: three fingers each side, reaching in.
    for y, x in ((46, 35), (49, 34), (52, 35)):
        both(28, y, x, y + 1)
    lo, _ = BALL_ROWS
    for r, row in enumerate(DIGIT[digit].split()):
        for c, v in enumerate(row):
            if v == "#":
                put(45 + c, lo + r, False)
    # The counter, the coin slot, a clear line for words, and the foot.
    box(4, 56, 91, 59)
    for x in range(8, 88, 6):
        box(x, 57, x + 2, 58, False)
    both(8, 61, 10, 66)
    if coin == "slot":
        box(41, 61, 54, 67)
        box(47, 62, 48, 66, False)
    else:
        rx = {"flat": 5.2, "turned": 3.2, "edge": 1.2}[coin]
        ellipse(CX, 64, rx, 3.6)
        if coin == "flat":
            box(47, 63, 48, 65, False)
    for x in (17, 25, 33):
        both(x, 64, x + 4, 64)
        both(x + 1, 63, x + 3, 65)
        both(x + 2, 62, x + 2, 66)
    box(4, 75, 91, 79)
    for x in range(8, 88, 6):
        box(x, 77, x + 2, 77, False)
    return g


def columns(g, c0, c1, r0, r1):
    """Columns c0 to c1 of 8 dots, each from row r1 up to r0: the kernel's order."""
    return [sum(0x80 >> i for i in range(8) if g[y][c * 8 + i]) for c in range(c0, c1 + 1) for y in range(r1, r0 - 1, -1)]


def pieces(med):
    """Every moving piece: (name, first row, last row, [its pictures])."""
    return [("eyes", *EYE_ROWS, [draw(med, eyes=e) for e in EYES]),
            ("number", *BALL_ROWS, [draw(med, digit=d) for d in range(1, 10)]),
            ("coin", *COIN_ROWS, [draw(med, coin=c) for c in COINS])]


def look(path, scale=5):
    from PIL import Image
    from data import med
    from font import G, cells
    g = draw(med)
    for i, ch in enumerate(cells(SAY[0]).center(20)):
        for r in range(5):
            for c in range(4):
                g[68 + r][8 + i * 4 + c] = G[ch][r][c] == "#"
    hue = [(150, 150, 150), (232, 200, 70), (220, 140, 60), (230, 100, 70), (220, 80, 80), (210, 90, 190), (180, 100, 230),
           (130, 110, 240), (90, 130, 240), (80, 160, 230), (70, 190, 190), (80, 200, 120), (110, 200, 80), (160, 190, 60), (190, 160, 60), (220, 150, 70)]
    im = Image.new("RGB", (W, H))
    for y in range(H):
        z = (y - 20) // 2
        col = (0x1E if y < 6 else 0x4A if y < 18 else 0x18 if y < 20 else BOOTH[z] if y < 40 else ((y - 40) // 2 + 6) * 16 + 10
               if y < 56 else (0x18, 0x18, 0x0E, 0x46)[(y - 56) // 6])
        k = (col & 15) / 11 + .1
        rgb = tuple(min(255, int(v * k)) for v in hue[col >> 4])
        for x in range(W):
            if g[y][x]:
                im.putpixel((x, y), rgb)
    im.resize((int(W * scale * .86), H * scale), 0).save(path)


if __name__ == "__main__":
    look(sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 8)
