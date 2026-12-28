"""Make the cartridge's pictures and words: build/gen/data.inc and tables.inc.

    python3 tools/data.py OUTFOLDER [SHEET.png]

data.inc is two slices of 2K. The first holds the giant digits (32 dots by 36
rows) and the opening picture (96 by 36). The second holds the letters of the
middle line (8 by 10) and every line of small words, 24 cells each. A picture
is stored a column of 8 dots at a time, bottom row first, as the kernel counts.
tables.inc has the addresses the game looks up, and the names of the words.
fortune.inc and report_tables.inc are the same for the reading, and
title_pic.inc and title_pieces.inc for the title screen. The name_ files are for
the numbers in a name.
"""
import math, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from font import G as SMALL, cells  # noqa: E402
from ink import ink  # noqa: E402
from dry import DRY  # noqa: E402
from fortune import CARDS, NUMBERS, pack, pages, wrap  # noqa: E402
from names import name_pages  # noqa: E402
from model import CHALDEAN  # noqa: E402
from pairs import PAIRS, TOGETHER, TOGETHER_NUMBERS  # noqa: E402
import qr, title  # noqa: E402, E401

H = 36
S = 4                                   # samples a dot when drawing the giant digits
NIB = 3.2                               # half the width of a stroke, in dots


def arc(cx, cy, rx, ry, a, b, n=60):
    """Points round an ellipse, degrees clockwise from the right."""
    return [(cx + rx * math.cos(math.radians(a + (b - a) * i / n)),
             cy + ry * math.sin(math.radians(a + (b - a) * i / n))) for i in range(n + 1)]


SIX = [arc(15.5, 22.5, 9, 9, 0, 360), arc(24, 21, 17.5, 17, 180, 262)]
STROKES = {
    0: [arc(15.5, 17.5, 9, 13.5, 0, 360)],
    1: [[(9, 10), (16, 4), (16, 31)], [(9, 31), (23, 31)]],
    2: [arc(15.5, 12.5, 9, 8.5, 190, 390) + [(7, 31), (25, 31)]],
    3: [arc(14.5, 11, 8.5, 7, 205, 450), arc(14.5, 23.5, 9.5, 8, 270, 515)],
    4: [[(20, 31), (20, 4), (6, 23), (26, 23)]],
    5: [[(24, 4), (9, 4), (8, 16)] + arc(15, 22, 9.5, 9.5, 225, 510)],
    6: SIX,
    7: [[(6, 4), (25, 4), (13, 31)]],
    8: [arc(15.5, 10.5, 7, 6.5, 0, 360), arc(15.5, 24, 9, 7.5, 0, 360)],
    9: [[(31 - x, 35 - y) for x, y in s] for s in SIX],
}


def giant(d):
    """Digit d as 36 rows of 32, True where lit."""
    segs = [(a, b) for s in STROKES[d] for a, b in zip(s, s[1:])]

    def near(x, y):
        for (x0, y0), (x1, y1) in segs:
            dx, dy = x1 - x0, y1 - y0
            n = dx * dx + dy * dy
            t = 0 if n == 0 else max(0, min(1, ((x - x0) * dx + (y - y0) * dy) / n))
            if (x - x0 - t * dx) ** 2 + (y - y0 - t * dy) ** 2 <= NIB * NIB:
                return True
        return False
    return [[near(x, y) for x in range(32)] for y in range(H)]


# The middle line's letters: 7 dots by 5, each row drawn twice.
MED = {
    "0": ".#####. ##...## ##...## ##...## .#####.", "1": "..###.. .####.. ...##.. ...##.. .######",
    "2": "######. .....## .#####. ##..... #######", "3": "######. .....## ..####. .....## ######.",
    "4": "##...## ##...## ####### .....## .....##", "5": "####### ##..... ######. .....## ######.",
    "6": ".#####. ##..... ######. ##...## .#####.", "7": "####### .....## ....##. ...##.. ...##..",
    "8": ".#####. ##...## .#####. ##...## .#####.", "9": ".#####. ##...## .###### .....## .#####.",
    " ": "....... ....... ....... ....... .......", "+": "....... ...##.. .###### ...##.. .......",
    "=": "....... .###### ....... .###### .......", "A": "..###.. .##.##. ##...## ####### ##...##",
    "B": "######. ##...## ######. ##...## ######.", "C": ".###### ##..... ##..... ##..... .######",
    "D": "######. ##...## ##...## ##...## ######.", "E": "####### ##..... #####.. ##..... #######",
    "F": "####### ##..... #####.. ##..... ##.....", "G": ".###### ##..... ##..### ##...## .######",
    "H": "##...## ##...## ####### ##...## ##...##", "I": ".###### ...##.. ...##.. ...##.. .######",
    "J": ".....## .....## .....## ##...## .#####.", "L": "##..... ##..... ##..... ##..... #######",
    "M": "##...## ###.### ##.#.## ##...## ##...##", "N": "##...## ###..## ##.#.## ##..### ##...##",
    "O": ".#####. ##...## ##...## ##...## .#####.", "P": "######. ##...## ######. ##..... ##.....",
    "R": "######. ##...## ######. ##..##. ##...##", "S": ".###### ##..... .#####. .....## ######.",
    "T": ".###### ...##.. ...##.. ...##.. ...##..", "U": "##...## ##...## ##...## ##...## .#####.",
    "V": "##...## ##...## ##...## .##.##. ..###..", "W": "##...## ##...## ##.#.## ###.### ##...##",
    "Y": "##...## .##.##. ..###.. ...##.. ...##..",
    "K": "##...## ##..##. #####.. ##..##. ##...##", "Q": ".#####. ##...## ##.#.## ##..##. .###.##",
    "X": "##...## .##.##. ..###.. .##.##. ##...##", "Z": "####### ....##. ..###.. .##.... #######",
    "-": "....... ....... .#####. ....... .......", "_": "....... ....... ....... ....... #######",
}
MED_ORDER = "0123456789 +=ABCDEFGHIJKLMNOPQRSTUVWXYZ-_"     # tables of addresses stop at Z
MONTHS = "JAN FEB MAR APR MAY JUN JUL AUG SEP OCT NOV DEC".split()

# The opening picture's name, 5 by 7.
BIG = {
    "N": "#...# ##..# ##..# #.#.# #..## #..## #...#", "U": "#...# #...# #...# #...# #...# #...# .###.",
    "M": "#...# ##.## #.#.# #.#.# #...# #...# #...#", "E": "##### #.... #.... ####. #.... #.... #####",
    "R": "####. #...# #...# ####. #.#.. #..#. #...#", "O": ".###. #...# #...# #...# #...# #...# .###.",
}

# Every line of small words. A label starts at the left; the rest are centred.
WORDS = [
    ("BLANK", "", 0), ("BORN", "WHEN WERE YOU BORN?", 0), ("THEY", "WHEN WERE THEY BORN?", 0),
    ("HDAY", "THE DAY", 0), ("HMONTH", "THE MONTH", 0), ("HYEAR", "THE YEAR", 0), ("HALL", "ALL TOGETHER", 0),
    ("HEND", "BEHOLD!", 0), ("HMASTER", "A MASTER NUMBER", 0), ("HAGAIN", "FIRE: GO ON", 0),
    ("HELP1", "UP, DOWN  CHANGE IT", 0), ("HELP2", "LEFT, RIGHT  MOVE", 0), ("HELP3", "FIRE  GO ON", 0), ("HELP4", "HOLD FIRE  GO BACK", 0),
    ("LDAY", "DAY", 1), ("LMONTH", "MONTH", 1), ("LYEAR", "YEAR", 1), ("LALL", "ADD UP", 1),
]

# The menu's and the reading's, all centred.
RWORDS = [("NONE", ""), ("CHOOSE", "WHAT NEXT?"),
          ("MENU1", "TELL MY FORTUNE"), ("MENU2", "TELL ME STRAIGHT"), ("MENU3", "NUMBERS IN MY NAME"),
          ("MENU4", "MATCH WITH A FRIEND"), ("MENU5", "SEE THE SUMS AGAIN"), ("MENU6", "SOMEONE ELSE'S TURN"), ("MENU7", "SEND TO MY PHONE"),
          ("PAIR", "THE TWO OF YOU"), ("MADD", "YOU AND YOUR FRIEND"),
          ("SAME", "TWO OF A KIND!"), ("CLASH", "THESE NUMBERS CLASH"), ("NEITHER", "NO CLASH HERE"),
          ("MMENU1", "TELL OUR FORTUNE"), ("MMENU2", "ANOTHER FRIEND"), ("MMENU3", "BACK TO ME"),
          ("PAGE1", "PAGE 1 OF 2"), ("PAGE2", "PAGE 2 OF 2"), ("HELP1", "UP, DOWN  TURN PAGE"), ("HELP2", "LEFT, RIGHT  NEXT CARD"),
          ("NAME", "WHAT YOUR NAME SAYS"),
          ("NPAGE1", "PAGE 1 OF 3"), ("NPAGE2", "PAGE 2 OF 3"), ("NPAGE3", "PAGE 3 OF 3"),
          ("NUM", "YOUR NUMBER IS 1")] + [(f"NUM{n}", f"YOUR NUMBER IS {n}") for n in NUMBERS[1:]] + [
          ("MTOP1", "BEHOLD! THE NUMBER FOR"), ("MTOP2", "GOLD YOU, BLUE FRIEND"),
          ("HOW", "UP, DOWN, THEN FIRE"), ("BACK", "FIRE: GO BACK")]          # from HOW on, the top line is yellow


def logo():
    g = [[False] * 96 for _ in range(H)]
    for i, ch in enumerate("NUMERON"):
        for r, row in enumerate(BIG[ch].split()):
            for c, v in enumerate(row):
                if v == "#":
                    for y in range(3):
                        g[r * 3 + y][7 + i * 12 + c * 2] = g[r * 3 + y][8 + i * 12 + c * 2] = True
    for i in range(9):
        for r, row in enumerate(MED[str(i + 1)].split()):
            for c, v in enumerate(row):
                if v == "#":
                    g[25 + r * 2][4 + i * 10 + c] = g[26 + r * 2][4 + i * 10 + c] = True
    return g


def med(ch):
    return [[c == "#" for c in row + "."] for row in MED[ch].split() for _ in range(2)]


def columns(grid):
    """A picture's bytes: each column of 8 dots, bottom row first."""
    out = []
    for x in range(0, len(grid[0]), 8):
        for row in reversed(grid):
            out.append(sum(0x80 >> i for i in range(8) if row[x + i]))
    return out


def line(text, left):
    t = cells(text)
    assert len(t) <= (8 if left else 24), text
    return t.ljust(24) if left else (" " * ((24 - len(t)) // 2) + t).ljust(24)


def bytes_(f, vals):
    for i in range(0, len(vals), 16):
        f.write("        .byte " + ",".join(f"${v:02X}" for v in vals[i:i + 16]) + "\n")


def table_(f, name, exprs):
    """The addresses exprs as two tables, low bytes and high."""
    for half, op in (("Lo", "<"), ("Hi", ">")):
        f.write(f"{name}{half}\n")
        for i in range(0, len(exprs), 12):
            f.write("        .byte " + ",".join(f"{op}({e})" for e in exprs[i:i + 12]) + "\n")


def report(out):
    """fortune.inc, the packed words in their slices, and report_tables.inc."""
    ps = pages()
    pg_pairs = len(ps)
    ps += [wrap(PAIRS[a, b]) for i, b in enumerate(NUMBERS) for a in NUMBERS[:i + 1]]
    pg_together = len(ps)
    ps += [wrap(TOGETHER[n]) for n in TOGETHER_NUMBERS]
    pg_name = len(ps)
    ps += [wrap(x) for x in name_pages()]
    pg_dry = len(ps)
    ps += pages(DRY)
    assert len(ps) <= 256, "a page's number is a byte"
    pairs, packed = pack([cells(x) for p in ps for x in p])
    where, slices = [], [[0] * 3 * len(ps)]             # the first slice starts with where every page is
    for i in range(len(ps)):
        page = sum(packed[i * 6:i * 6 + 6], [])
        if len(slices[-1]) + len(page) > 2048:      # a page stays in one slice
            slices.append([])
        where.append((len(slices) - 1, len(slices[-1])))
        slices[-1] += page
    at = [0xF000 + o for _, o in where]
    assert len(slices) <= 7, f"the fortunes need {len(slices)} slices"
    print("the fortunes:", (7 - len(slices)) * 2048 + 2048 - len(slices[-1]), "bytes free")
    slices += [[]] * (7 - len(slices))

    def slice_(i):                      # five before the name's two slices, and two after
        return f"SL_FORTUNE+{i}" if i < 5 else f"SL_MORE+{i - 5}"
    for i, s in enumerate(slices):
        with open(os.path.join(out, "fortune.inc" if i < 5 else "fortune_more.inc"), "w" if i in (0, 5) else "a") as f:
            if i in (0, 5):
                f.write("; made by tools/data.py from tools/fortune.py, pairs.py, names.py and dry.py. Do not edit.\n")
            f.write(f"        org ({slice_(i)}) * $800\n        rorg $F000\n")
            if i == 0:
                for name, vals in (("PageLo", [a & 255 for a in at]), ("PageHi", [a >> 8 for a in at])):
                    f.write(name + "\n")
                    bytes_(f, vals)
                f.write("PageSl\n")
                for k in range(0, len(ps), 12):
                    f.write("        .byte " + ",".join(slice_(s) for s, _ in where[k:k + 12]) + "\n")
                s = s[3 * len(ps):]
            bytes_(f, s)
            if i > 4:
                f.write("        ds $F800 - *, $FF\n")
    with open(os.path.join(out, "report_tables.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\n")
        for i, (name, _) in enumerate(RWORDS):
            f.write(f"R_{name} = {i}\n")
        f.write(f"PG_PAIRS = {pg_pairs}\nPG_TOGETHER = {pg_together}\nPG_NAME = {pg_name}\nPG_DRY = {pg_dry}\n")
        tiles = " LIFE  PATH " + "".join(c.center(12) for c in CARDS + ("YOU TWO",))
        tiles += "  NAME =     HEART =      FACE =    "
        f.write("Tile\n")
        bytes_(f, [MED_ORDER.index(c) for c in tiles])
        for k, name in enumerate(("PairA", "PairB")):
            f.write(name + "\n")
            bytes_(f, [p[k] for p in pairs])


def match(out):
    """The tables of match.inc: letters, digits, words, and a sine for the waves."""
    with open(os.path.join(out, "match_tables.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\n")
        table_(f, "MWord", [f"RWords+{i * 24}" for i in range(len(RWORDS))])
        table_(f, "MMed", [f"Med+{i * 10}" for i in range(MED_ORDER.index("-"))])
        table_(f, "MG", [f"Giant+{d * 4 * H}" for d in range(10)])
        f.write("YouTwo\n")
        bytes_(f, [MED_ORDER.index(c) for c in " YOU TWO    "])
        for name, top in (("WSmall", 6), ("WHalf", 9)):
            f.write(name + "\n")
            bytes_(f, wave(top))


# The name's screens: NAME, words, and whether to centre them.
NWORDS = [
    ("NONE", "", 1), ("ASK", "WHAT IS YOUR NAME?", 1),
    # what the key under the cursor does: letters, dash, DEL, GAP, END
    ("KEY", "         IS WORTH      ", 0), ("DASH", "A DASH: WORTH NOTHING", 1), ("DEL", "RUB OUT A LETTER", 1),
    ("GAP", "LEAVE A SPACE", 1), ("END", "THAT IS MY NAME", 1),
    ("HELP1", "STICK  FIND A LETTER", 1), ("HELP2", "FIRE  TAKE IT", 1), ("HELP3", "END  ADD IT UP", 1),
    ("FALL", "LETTERS INTO NUMBERS", 1), ("NINE", " 1 2 3 4 5 6 7 8 9      ", 0), ("PILE", "A PILE FOR EACH NUMBER", 1),
    ("ADD", "ADD THEM UP", 1),
    ("FOR", "BEHOLD! THE NUMBER FOR", 1), ("HOW", "UP, DOWN, THEN FIRE", 1),
    ("MENU1", "WHAT DOES IT SAY?", 1), ("MENU2", "FIVE OLD SYSTEMS", 1), ("MENU3", "ANOTHER NAME", 1), ("MENU4", "GO BACK", 1),
    ("SAME", "ONE NAME, ADDED UP BY", 1), ("AGREE", "THEY ALL AGREE", 1), ("DIFFER", "THEY DO NOT ALL AGREE", 1),
    ("SOUND", "CHALDEAN GOES BY SOUND", 1), ("ORDER", "THE REST GO BY ORDER", 1), ("BACK", "FIRE: GO BACK", 1),
]


def name_tables(out):
    """The tables of a name: the fixed slice's, the words, the keyboard's and the systems'."""
    with open(os.path.join(out, "name_fixed.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\n")
        for i, (n, _, _) in enumerate(NWORDS):
            f.write(f"N_{n} = {i}\n")
        far = len(NWORDS) - NFAR            # the last few words have no room beside the rest
        f.write(f"N_FAR = {far}\n")
        table_(f, "NWord", [f"NWords+{i * 24}" if i < far else f"NFarWords+{(i - far) * 24}" for i in range(len(NWORDS))])
        table_(f, "NG", [f"Giant+{d * 4 * H}" for d in range(10)])
    with open(os.path.join(out, "name_systems.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\nNWords\n")
        for x in NWORDS[:far]:
            bytes_(f, nword(*x))
        f.write("NSystem\n")
        for text in ("PYTHAGOREAN", "CHALDEAN...", "KABBALISTIC", "LO SHU.....", "ABJAD......"):
            bytes_(f, [ord(c) for c in text])
        f.write("NMidText\n")
        bytes_(f, [MED_ORDER.index(c) for c in "FIVE SYSTEMS"])
    with open(os.path.join(out, "name_far.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\nNFarWords\n")
        for x in NWORDS[far:]:
            bytes_(f, nword(*x))
    with open(os.path.join(out, "name_keys.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\nChaldean\n")
        bytes_(f, [CHALDEAN[chr(65 + i)] for i in range(26)])
        f.write("SpecPic\n")                     # DEL, GAP and END: 16 dots by 10 each
        for text in SPECIAL:
            bytes_(f, columns(special(text)))


NFAR = 8


def nword(_, text, centre):
    t = line(text, 0) if centre else cells(text)
    assert len(t) == 24, text
    return [ord(c) for c in t]


SPECIAL = ("DEL", "GAP", "END")


def special(text):
    """A key two columns wide: three small letters, each row drawn twice."""
    return [[c == "#" for c in "." + ".".join(SMALL[ch][r][:3] for ch in text) + "...."] for r in range(5) for _ in range(2)]


def wave(top):
    """One cycle in 96 steps, from the middle, between 0 and top."""
    return [int(top / 2 * (1 + math.sin(2 * math.pi * i / 96)) + 0.5) for i in range(96)]


def title_pic(out):
    """The title screen, its moving pieces and its words."""
    with open(os.path.join(out, "title_pic.inc"), "w") as f:
        f.write("; made by tools/data.py from tools/title.py. Do not edit.\n")
        ps = title.pieces(med)
        size = [2 * (r1 - r0 + 1) for _, r0, r1, _ in ps]
        starts = [sum(len(p[3]) * n for p, n in zip(ps[:i], size)) for i in range(len(ps))]
        table_(f, "TiCol", [f"TitlePic+{c * 80}" for c in range(12)])
        table_(f, "Patch", [f"Pieces+{starts[i] + k * size[i]}" for i, p in enumerate(ps) for k in range(len(p[3]))])
        f.write("PatchOff\n")
        bytes_(f, [sum(len(p[3]) for p in ps[:i]) for i in range(len(ps))])
        f.write("PatchRows\n")
        bytes_(f, [r1 - r0 for _, r0, r1, _ in ps])
        f.write("PatchLow\n")
        bytes_(f, [79 - r1 for _, _, r1, _ in ps])
        f.write("TiBooth\n")
        bytes_(f, title.BOOTH)
        table_(f, "Say", [f"Says+{i * 20}" for i in range(len(title.SAY))])
        f.write("TiInk   .byte " + ", ".join(f"${ink(t):02X}" for t in title.SAY) + "\n")
        f.write(f"SAY_FIRE = 0\nSAY_THANKS = {len(title.SAY) - 1}\nSays\n")
        for text in title.SAY:
            t = cells(text)
            assert len(t) <= 20, text
            bytes_(f, [ord(c) for c in (" " * ((20 - len(t)) // 2) + t).ljust(20)])
        f.write("TitlePic\n")
        bytes_(f, title.columns(title.draw(med), 0, 11, 0, 79))
    with open(os.path.join(out, "title_pieces.inc"), "w") as f:
        f.write("; made by tools/data.py from tools/title.py. Do not edit.\nPieces\n")
        for _, r0, r1, pics in ps:
            for g in pics:
                bytes_(f, title.columns(g, 5, 6, r0, r1))


def main(out):
    report(out)
    title_pic(out)
    match(out)
    name_tables(out)
    qr.tables(out)
    with open(os.path.join(out, "pics.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\nGiant\n")
        for d in range(10):
            bytes_(f, columns(giant(d)))
        f.write("Logo\n")
        bytes_(f, columns(logo()))
        f.write("Empty36\n")
        bytes_(f, [0] * H)
    with open(os.path.join(out, "words.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\nMed\n")
        for ch in MED_ORDER:
            bytes_(f, columns(med(ch)))
        f.write("Words\n")
        for _, text, left in WORDS:
            bytes_(f, [ord(c) for c in line(text, left)])
    with open(os.path.join(out, "rwords.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\nRWords\n")
        for _, text in RWORDS:
            bytes_(f, [ord(c) for c in line(text, 0)])
    with open(os.path.join(out, "tables.inc"), "w") as f:
        f.write("; made by tools/data.py. Do not edit.\n")
        for i, (name, _, _) in enumerate(WORDS):
            f.write(f"W_{name} = {i}\n")

        def table(name, exprs):
            table_(f, name, exprs)
        table("Giant", [f"Giant+{d * 4 * H}" for d in range(10)] + ["Empty36"])
        table("Logo", [f"Logo+{c * H}" for c in range(12)])
        table("Med", [f"Med+{i * 10}" for i in range(MED_ORDER.index("-"))])
        table("Word", [f"Words+{i * 24}" for i in range(len(WORDS))])
        f.write("Mon3\n")
        for m in MONTHS:
            bytes_(f, [MED_ORDER.index(c) for c in m])
        f.write("LifePath\n")
        bytes_(f, [MED_ORDER.index(c) for c in " LIFE  PATH "])
        f.write("Friend\n")
        bytes_(f, [MED_ORDER.index(c) for c in "YOUR FRIEND "])


def sheet(path):
    from PIL import Image
    im = Image.new("1", (10 * 34, 80))
    for d in range(10):
        for y, row in enumerate(giant(d)):
            for x, v in enumerate(row):
                im.putpixel((d * 34 + x, y), v)
    for y, row in enumerate(logo()):
        for x, v in enumerate(row):
            im.putpixel((x, 40 + y), v)
    im.resize((im.width * 4, im.height * 4), 0).save(path)


if __name__ == "__main__":
    main(sys.argv[1])
    if len(sys.argv) > 2:
        sheet(sys.argv[2])
