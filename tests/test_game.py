"""Check the cartridge against tools/model.py.

    python3 tests/test_game.py        (after make)
    python3 tests/test_game.py names  (or dates, pairs or phone: one part, two workers, or JOBS=n)

Drives the ROM with the joystick in the kit's cycle-exact 6507. Dates are
entered as a player would, some of them at the ends of months and years, and
the sums watched to the answer, some at full length and some hurried with
fire. What is read off the screen is compared with the model: the date, the
steps of all four sums, and the giant number dot for dot. Then the menu, and
every page of every number's reading, against tools/fortune.py. Then all 66
pairs of numbers: the sum, the chart dot for dot, the verdict and both pages,
against tools/pairs.py. Then names typed with the stick, which between them read
every page of tools/names.py: the piles dot for dot, the sums, the five systems. Then every way
back, two minutes left alone, buttons at random, the title screen and its moving pieces, and the checks every kit cartridge owes: every frame 262 lines,
no stray read or write, the stack clear of the variables.
"""
import calendar, math, os, random, sys
from concurrent.futures import ProcessPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import vcs                                     # noqa: E402
from labtest import Lab, report                 # noqa: E402
from data import MED, MONTHS, SPECIAL, giant, logo, med, special  # noqa: E402
from font import G, uncells                     # noqa: E402
from model import MASTERS, SYSTEMS, letters, life_path, name_numbers, value                     # noqa: E402
import qr, title                               # noqa: E402, E401
from dry import DRY                             # noqa: E402
from fortune import CARDS, FORTUNE, NUMBERS, wrap  # noqa: E402
from names import NAME_CARDS, NAME_NUMBERS, name_page  # noqa: E402
from pairs import PAIRS, TOGETHER, together, verdict  # noqa: E402

GLYPH = {tuple(rows): ch for ch, rows in G.items()}
# The menu's arrows, down and up, each two cells: read as dn and up.
GLYPH.update({("....", ".###", "..##", "...#", "...."): "d", ("....", "##..", "#...", "....", "...."): "n",
              ("....", "...#", "..##", ".###", "...."): "u", ("....", "....", "#...", "##..", "...."): "p"})
MEDIUM = {tuple(map(tuple, med(ch))): ch for ch in reversed(MED)}     # reversed: 0 and O are one shape, read as 0
ROM, SYM = (os.path.join(ROOT, "build", "numeron." + e) for e in ("bin", "sym"))
LABELS = ("DAY", "MONTH", "YEAR", "ADD UP")


class Game(Lab):
    def start(self):
        """Past the title screen to the date."""
        self.frames(40)
        self.press(fire=True)
        for _ in range(200):
            if self.z("room") == 0:
                break
            self.frame()
        self.settle()
        self.frames(20)

    seen = (-1, None)

    def frame(self, *a, **k):
        assert self.n < 20000, "a test has lost its way"
        super().frame(*a, **k)

    def grid(self):
        if self.seen[0] != self.n:              # once a frame is enough
            lit = self.picture()
            self.seen = (self.n, [[(x, y) in lit for x in range(96)] for y in range(80)])
        return self.seen[1]

    def small(self, top):
        g = self.grid()
        cell = [tuple("".join("#" if v else "." for v in g[top + r][c * 4:c * 4 + 4]) for r in range(5)) for c in range(24)]
        return uncells("".join(GLYPH.get(c, "?") for c in cell)).strip()

    def middle(self):
        g = self.grid()
        return "".join(MEDIUM.get(tuple(tuple(g[8 + r][c * 8:c * 8 + 8]) for r in range(10)), "?") for c in range(12))

    def big(self):
        return [row for row in self.grid()[20:56]]

    def settle(self):
        for _ in range(60):
            self.frame()
            if not any(self.z(v) for v in ("dl", "dch", "dm", "du", "dg")):
                return

    def enter(self, y, m, d):
        """Set the date with the stick, the shorter way round, then stop on the year."""
        order = [("day", d, 1, 31), ("mon", m, 1, 12), ("yr", y - 1900, 0, 199)]
        # The month first, so that the day has its whole range; then the year; then the day.
        for f in (1, 2, 0, 2):
            while self.z("field") != f:
                self.press("R" if self.z("field") < f else "L")
            if f == 2 and self.z("yr") == y - 1900:
                continue
            name, want, lo, hi = order[f]
            if f == 0:
                hi, name = calendar.monthrange(y, m)[1], "eday"
            for _ in range(400):
                have = self.z(name)
                if have == want:
                    break
                n = hi - lo + 1
                up, down = (want - have) % n, (have - want) % n
                stick = "U" if up <= down else "D"
                if min(up, down) > 12:                  # hold it, and let go in time
                    while min((want - self.z(name)) % n, (self.z(name) - want) % n) > 2:
                        self.frame(stick)
                    self.frame()
                    self.frame()
                else:
                    self.press(stick)
            assert self.z(name) == want, (name, want)


class Quick(Game):
    """A game that jumps over the picture: 80 rows of 152 cycles, whatever is
    drawn, which a Game runs in full. One frame in 25 is run in full here
    too, to see that the jump lands where the kernel does. The kit's waits for
    the timer are cut short by whole turns of their loop."""

    def __init__(self, *a):
        super().__init__(*a)
        self.jump()

    def jump(self):
        m, step, top, end = self.m, self.m.step, self.sym["NuS"] & 0xFFFF, self.sym["HiOff"] & 0xFFFF
        due = [None]
        fixed = m.rom[-2048:]
        waits = {0xF800 + i for i in range(2040) if fixed[i:i + 4] == b"\xAD\x84\x02\x30" and fixed[i + 5:i + 7] == b"\xD0\xF9"}
        assert len(waits) == 2, "the kit's two waits for the timer"

        def quick():
            if m.pc == top and due[0] is None:
                due[0] = m.clk + 80 * 152 + 2
                if self.n % 25:
                    m.clk, m.pc, m.a, m.y = due[0], end, 0, 0xFF
                    due[0] = None
            elif m.pc == end:
                assert m.clk == due[0] or due[0] is None, "the picture did not take 80 rows of 152 cycles"
                due[0] = None
            elif m.pc in waits:                 # lda INTIM, bmi, bne: 9 cycles a turn, and nothing else happens
                left = m._timer_expires_at() - m.clk
                if m.t_armed and left > 300:
                    m.clk += (left - 200) // 9 * 9
            step()
        m.step = quick


def blank_big(n):
    out = [[False] * 96 for _ in range(36)]
    parts = [(n, 32)] if n < 10 else [(n // 10, 16), (n % 10, 48)]
    for d, x0 in parts:
        for y, row in enumerate(giant(d)):
            out[y][x0:x0 + 32] = row
    return out


def turned(g):
    """Wait for the picture to shut and open again. Returns the frames it took."""
    for n in range(120):
        g.frame()
        if g.z("iris") == 9 == g.z("irisT") and not g.z("rl"):
            return n
    return 999


MENU = ["TELL MY FORTUNE", "TELL ME STRAIGHT", "NUMBERS IN MY NAME", "MATCH WITH A FRIEND", "SEE THE SUMS AGAIN", "SOMEONE ELSE'S TURN", "SEND TO MY PHONE"]


def four(top=0):
    """The four choices on show, with an arrow where there is another."""
    out = MENU[top:top + 4]
    up = {1: "TELL ME STRAIGHT  up", 2: "NUMBERS IN MY NAMEup", 3: "MATCH WITH A FRIENDup"}
    dn = {0: "MATCH WITH A FRIENDdn", 1: "SEE THE SUMS AGAIN dn", 2: "SOMEONE ELSE'S TURNdn"}
    return [up.get(top, out[0])] + out[1:3] + [dn.get(top, out[3])]


def menu_and_reading(g, n, y, m, d):
    """From the answer: the menu, all six pages, the sums again, then the title for whoever is next."""
    wrong = []

    def expect(what, ok):
        if not ok:
            wrong.append(what)

    def at_menu(what, top=0):
        got = [g.small(r) for r in (0, 56, 62, 68, 74)]
        expect(f"{what} reads {got}", got == ["WHAT NEXT?"] + four(top)
               and g.big() == blank_big(n) and g.middle() == " LIFE  PATH ")

    def at_page(card, page, voice=FORTUNE):
        lines = [g.small(r) for r in range(20, 56, 6)]
        expect(f"{CARDS[card]} {page + 1} reads {lines}", lines == wrap(voice[n][card][page])
               and g.middle().strip() == CARDS[card].replace("O", "0") and g.small(62) == f"PAGE {page + 1} OF 2"
               and g.small(56) == "" and g.small(68) == "UP, DOWN  TURN PAGE" and g.small(74) == "LEFT, RIGHT  NEXT CARD")

    g.press(fire=True)
    g.frames(20)
    expect("fire does not reach the menu", g.z("room") == 1)
    at_menu("the menu")
    g.press(fire=True)
    slow = turned(g)
    expect("the number's line", g.small(0) == f"YOUR NUMBER IS {n}")
    order = [(c, p) for c in range(3) for p in range(2)]
    at_page(0, 0)
    for stick, way in (("D", order[1:] + order[-1:]), ("U", order[-2::-1] + order[:1])):       # and past each end
        for c, p in way:
            g.press(stick)
            slow = max(slow, turned(g))
            at_page(c, p)
    for stick, c in (("R", 1), ("R", 2), ("R", 0), ("L", 2), ("L", 1)):
        g.press(stick)
        slow = max(slow, turned(g))
        at_page(c, 0)
    for stick in "DDU":                          # faster than it can draw
        g.frame(stick)
        g.frame()
    turned(g)
    at_page(1, 1)
    expect(f"a page took {slow} frames to turn", slow < 45)
    g.press(fire=True)
    turned(g)
    at_menu("the menu after the reading")
    g.press("D")                                # the other voice
    g.press(fire=True)
    for c, p in order:
        turned(g)
        at_page(c, p, DRY)
        g.press("D")
    turned(g)
    g.press(fire=True)
    turned(g)
    at_menu("the menu after the dry reading")
    for _ in range(3):
        g.press("D")
    g.frames(6)
    at_menu("the menu's middle", 1)
    g.press(fire=True)
    for _ in range(12):
        g.press(fire=True)
    for _ in range(2500):
        if g.z("room") == 0 and g.z("state") == 2:
            break
        g.frame()
    g.settle()
    _, chains = life_path(y, m, d)
    expect("the sums again", [g.small(r)[-len(c):] for r, c in zip((56, 62, 68, 74), chains)] == chains and g.big() == blank_big(n))
    g.press(fire=True)
    g.frames(20)
    at_menu("the menu after the sums again")
    g.press("U")
    g.frames(6)
    at_menu("the menu's end", 3)
    g.press(fire=True)
    expect(*is_code(g, [(y, m, d)]))
    at_menu("the menu after the code", 3)
    g.press("U")
    g.frames(6)
    at_menu("the menu before its end", 2)
    g.press(fire=True)
    g.frames(60)
    expect("the last choice does not go to the title", g.z("room") == 2 and g.z("iris") == 9 and g.small(68) in title.SAY)
    g.start()
    return not wrong, f"{n}: the menu and six pages" + "".join("; WRONG: " + w for w in wrong)


SAID = []                                       # what each code said after the #


def is_code(g, dates, name="", back=True):
    """The code for a phone, once it is there: every square of it. Then fire, to the menu."""
    n = qr.SIZES[qr.VERSION][0]
    for _ in range(90):
        if g.z("room") == 6 and g.z("step") == 0 and g.z("state") == g.sym["QS_DONE"]:
            break
        g.frame()
    g.frames(3)
    plain, drawn = "".join(f"{y}{m:02d}{d:02d}" for y, m, d in dates), bytes(g.m.e3ram[g.sym["RAM_QR"]][:6 * n])
    ok = g.z("room") == 6
    try:
        text = qr.read(drawn)                   # what it says, and then the dates and the name out of that
        ok = ok and qr.unpack(text) == (plain, name) and drawn == bytes(qr.picture(qr.VERSION, qr.numeron(text)))
        ok = ok and plain[:8] not in text and not (len(name) > 2 and name in text)
        SAID.append(text)
    except (AssertionError, IndexError, ValueError):
        ok = False
    if back:
        g.press(fire=True)
        g.frames(6)
        ok = ok and g.z("room") == 1
    return f"the code for {dates} {name}", ok


def timed(g, names):
    """The longest each of these routines takes, in cycles, from now on."""
    m, step, at, took, now = g.m, g.m.step, {g.sym[n] & 0xFFFF: n for n in names}, dict.fromkeys(names, 0), []

    def timing():
        if not now and m.pc in at and g.z("room") == 6:
            now.extend((at[m.pc], m.clk, m.sp))
        step()
        if now and m.sp > now[2]:
            took[now[0]] = max(took[now[0]], m.clk - now[1])
            now.clear()
    m.step = timing
    return took


def codes(seed):
    """Dates and names put in the cartridge's hands, and every way out of the code."""
    g, wrong, rnd = Quick(ROM, SYM), [], random.Random(seed)
    SAID.clear()
    g.start()
    to_answer(g, (1987, 7, 14))
    g.press(fire=True)
    g.frames(20)
    g.press("U")
    g.frames(6)
    took = timed(g, ("QrCopy", "QrDigits", "QrScramble", "QrBits", "QrEnd", "QrByte"))
    keep, alphabet = g.m.e3ram[1], "ABCDEFGHIJKLMNOPQRSTUVWXYZ- "
    names_ = ["", "A", "Z-", "ADA LOVELACE", "W" * 24, "Z " * 11 + "ZZ", "-Z" * 12] if not seed else []

    def poke(name, *vals):
        for i, v in enumerate(vals):
            g.m.ram[(g.sym[name] & 0x7F) + i] = v

    def day():
        y, m = rnd.randrange(1900, 2100), rnd.randrange(1, 13)
        return y, m, rnd.randrange(1, calendar.monthrange(y, m)[1] + 1)
    for i in range(45):
        g.n = 100
        me, them, name = day(), day() if i % 3 == 1 else None, "".join(rnd.choice(alphabet) for _ in range(rnd.randrange(25)))
        if names_:
            name = names_.pop()
        poke("day", 31, me[1], me[0] - 1900, me[2])
        keep[g.sym["NA_PAL"]] = bool(them)
        if them:
            keep[g.sym["NA_THEIRS"]:g.sym["NA_THEIRS"] + 4] = bytes((31, them[1], them[0] - 1900, them[2]))
        keep[:len(name)] = bytes(alphabet.index(c) for c in name)
        keep[g.sym["NA_KEEP"]], keep[g.sym["NA_DONE"]] = (len(name), len(name)) if i % 7 else ((0, 5) if i % 2 else (3, 0))
        was = [g.z("state", k) for k in range(g.sym["idle"] - g.sym["state"])]
        g.press(fire=True)
        if i % 5 == 4:                          # out again before it is finished
            g.frames(rnd.randrange(30))
            g.press(fire=True)
            g.frames(5)
            if g.z("room") != 1:
                wrong.append("the menu, in a hurry")
            g.press(fire=True)
        what, ok = is_code(g, [me] + ([them] if them else []), name if i % 7 else "")
        if not ok:
            wrong.append(what)
        if [g.small(r) for r in (0, 56, 62, 68, 74)][1:] != four(3) or g.big() != blank_big(g.z("total")) or g.z("iris") != 9:
            wrong.append(f"the menu after it {[g.small(r) for r in (0, 56, 62, 68, 74)]}")
        moved = [k for k, v in enumerate(was) if g.z("state", k) != v and g.sym["state"] + k not in
                 [g.sym[s] + j for s, n in (("sfx", 2), ("sfxt", 2), ("endt", 1), ("head", 1), ("nt", 1), ("term", 1), ("both", 1)) for j in range(n)]]
        if moved:
            wrong.append(f"variables changed: {moved}")
    how = ("select", "reset", "idle")[seed % 3]
    g.press(fire=True)
    is_code(g, [me], back=False)
    if how == "idle":
        poke("idle", g.sym["IDLE_TURNS"] - 1)
        g.frames(330)
        ok = g.z("room") == 2 and g.z("iris") == 9 and g.small(68) in title.SAY
    else:
        g.press(**{how: True})
        g.settle()
        ok = g.z("room") == 0 and g.z("state") == 0 and g.big() == logo() and g.small(0) == "WHEN WERE YOU BORN?" \
            and not keep[g.sym["NA_PAL"]] and not keep[g.sym["NA_KEEP"]]
    keys = len({t[:3] for t in SAID})
    out = [(not wrong, f"the code for a phone, 45 times {wrong[:3]}"), (keys * 10 >= len(SAID) * 8, f"{len(SAID)} codes were scrambled {keys} ways"), (ok, f"and out of it by {how}")]
    needs = [g.rom[g.sym["SL_QR"] * 2048 + (g.sym["QrNeed"] & 0x7FF) + i] for i in range(1, 7)]
    out += [(took[k] <= (n - 1) * 64, f"{k} takes {took[k]} cycles at most, and asks for {n * 64}") for k, n in zip(took, needs)]
    g.finish(out)
    return out


def codes_played():
    """What goes in the code, as a player makes it: a friend, a name, both, half a name, and the next person."""
    g, out = Quick(ROM, SYM), []
    g.start()
    me, them = (1987, 7, 14), (1962, 2, 4)

    def check(what, dates, name=""):
        while g.z("rsel") != 6:
            g.press("D")
        g.press(fire=True)
        out.append((is_code(g, dates, name)[1], f"the code after {what}"))

    def choose(n):
        while g.z("rsel") != n:
            g.press("D")
        g.press(fire=True)

    def hold():
        for _ in range(66):
            g.frame(fire=True)
        g.frames(40)
        assert g.z("room") == 1
    to_answer(g, me)
    g.press(fire=True)
    g.frames(20)
    check("a date", [me])
    check("the same date again", [me])
    out.append((SAID[-1] != SAID[-2], f"and it is scrambled another way, {SAID[-2]} and {SAID[-1]}"))
    choose(3)
    g.settle()
    g.enter(*them)
    hold()
    check("a friend's date, but no match", [me])
    choose(3)
    g.settle()
    to_answer(g, them)
    g.press(fire=True)
    g.frames(60)
    while g.z("step") != 1:
        g.press(fire=True)
    g.frames(300)
    hold()
    check("a match", [me, them])
    choose(2)
    still(g)
    typed(g, "ADA L")
    hold()
    check("half a name", [me, them])
    choose(2)
    still(g)
    typed(g, "!")
    still(g, 3)
    hold()
    check("a match and a name", [me, them], "ADA L")
    g.press(reset=True)
    g.settle()
    to_answer(g, them)
    g.press(fire=True)
    g.frames(20)
    check("another date", [them])
    g.finish(out)
    return out


def standard():
    """tools/qr.py against another maker of QR codes, if this computer has it."""
    try:
        import qrcode
        from qrcode.util import MODE_8BIT_BYTE, MODE_ALPHA_NUM, QRData
    except ImportError:
        return [(True, "the codes were not compared with the qrcode library's: it is not here")]
    ok, rnd = True, random.Random(1)
    for i in range(60):
        dates = "".join(f"{rnd.randrange(1900, 2100)}{rnd.randrange(1, 13):02d}{rnd.randrange(1, 29):02d}" for _ in range(1 + i % 2))
        name = "".join(rnd.choice("ABCDEFGHIJKLMNOPQRSTUVWXYZ- ") for _ in range(i % 25))
        text = qr.message(dates, name, [rnd.randrange(256) for _ in range(3)])
        q = qrcode.QRCode(qr.VERSION, qrcode.constants.ERROR_CORRECT_M, border=0, mask_pattern=qr.MASK)
        for part, mode in ((qr.SITE, MODE_ALPHA_NUM), ("#", MODE_8BIT_BYTE), (text, MODE_ALPHA_NUM)):
            q.add_data(QRData(part.encode(), mode))
        q.make(fit=False)
        ok &= [[bool(v) for v in r] for r in q.get_matrix()] == qr.numeron(text) and qr.unpack(text) == (dates, name)
    return [(ok, "60 codes from tools/qr.py are the qrcode library's, square for square")]


def to_answer(g, date):
    """Enter a date and hurry to its number."""
    g.enter(*date)
    g.press(fire=True)
    for _ in range(400):
        if g.z("state") == 2:
            break
        g.press(fire=True)
    g.settle()


def play(job):
    """Enter some dates and check each. Returns (ok, text) lists."""
    dates, hurry, every = job
    g = (Game if every else Quick)(ROM, SYM)
    g.start()
    out, longest = [], 0
    if g.big() != logo():
        out.append((False, "the opening picture is not the one drawn"))
    for y, m, d in dates:
        g.enter(y, m, d)
        g.settle()
        want = f"{d:2} {MONTHS[m - 1]} {y} ".replace("O", "0")
        got = g.middle()
        ok = got == want
        note = "" if ok else f" date {got!r}"
        start = g.n
        g.press(fire=True)
        if hurry:
            g.frames(10)
            g.press(fire=True)
        while g.z("state") != 2 and g.n < start + 2500:
            g.frame()
        g.settle()
        longest = max(longest, g.n - start)
        n, chains = life_path(y, m, d)
        lines = [g.small(r) for r in (56, 62, 68, 74)]
        for label, chain, line in zip(LABELS, chains, lines):
            if line[:len(label)] != label or line[len(label):].strip() != chain:
                ok, note = False, note + f" line {line!r}, not {chain!r}"
        if g.big() != blank_big(n) or g.middle() != " LIFE  PATH ":
            ok, note = False, note + f" the answer {n} is not drawn"
        out.append((ok, f"{y}-{m:02}-{d:02} is {n}{note}"))
        out.append(menu_and_reading(g, n, y, m, d))
        if g.z("state") != 0 or g.middle() != " 1 JAN 1980 " or g.big() != logo():
            out.append((False, "the next person's date does not start afresh"))
    fin = []
    g.finish(fin)
    return out, fin, longest


def chart(a, b):
    """The three waves as 36 rows of 96, from the app's rule: as many cycles as the number, 11 as 2 and 22 as 4."""
    fa, fb = ((n - 1) % 9 + 1 for n in (a, b))
    out = [[False] * 96 for _ in range(36)]

    def level(top, k):
        return int(top / 2 * (1 + math.sin(2 * math.pi * (k % 96) / 96)) + 0.5)
    for bottom, at in ((6, lambda x: level(6, fa * x)), (14, lambda x: level(6, fb * x)),
                       (35, lambda x: level(9, fa * x) + level(9, fb * x))):
        was = at(0)
        for x in range(96):
            now = at(x)
            for h in range(min(was, now), max(was, now) + 1):
                out[bottom - h][x] = True
            was = now
    return out


def couples(job):
    """One person, and a friend of each number in turn. Dates are poked in, to save time."""
    first, friends, dates = job
    g = Quick(ROM, SYM)
    g.start()
    out = []

    def answer(n):
        y, m, d = dates[n]
        for name, v in (("day", d), ("eday", d), ("mon", m), ("yr", y - 1900)):
            g.m.ram[g.sym[name] & 0x7F] = v
        g.press("U")                            # so that the date is drawn again,
        g.press("D")
        while g.z("field") < 2:
            g.press("R")
        g.press(fire=True)
        for _ in range(400):
            if g.z("state") == 2:
                break
            g.press(fire=True)
        g.settle()
        g.frames(3)
        return g.z("total") == n

    ok = answer(first)
    g.press(fire=True)
    g.frames(20)
    g.press("D")
    g.press("D")
    g.press("D")
    g.press(fire=True)
    g.settle()
    for k, n in enumerate(friends):
        wrong = [] if ok else ["the first number"]
        if g.small(0) != "WHEN WERE THEY BORN?" or g.z("first") != first:
            wrong.append("the friend's date is not asked for")
        if not answer(n):
            wrong.append("the friend's number")
        if g.middle() != "Y0UR FRIEND ":
            wrong.append(f"the friend's answer reads {g.middle()!r}")
        g.press(fire=True)
        steps, sums = together(first, n), []
        for f in range(1500):
            g.frame(fire=k % 3 > 0 and f % 8 in (4, 5))     # hurry two in three
            if g.z("step") == 1:
                break
            if g.z("w") == 4 and not g.z("term", 1) and not g.z("dg"):
                a, b, c = g.z("target"), g.z("target", 1), g.z("target", 2)
                if (a, b, c) not in sums:
                    sums.append((a, b, c))
                    if g.middle().strip() != f"{a}+{b}={c}":
                        wrong.append(f"the sum reads {g.middle()!r}")
                    if c < 100 and g.big() != blank_big(c):
                        wrong.append(f"the giant {c}")
        if sums != steps:
            wrong.append(f"the sums {sums}, not {steps}")
        end = steps[-1][2]
        for _ in range(500):
            if k % 3:                           # and for those, no waiting for the sounds
                for v in ("sfx", "sfxt"):
                    g.m.ram[g.sym[v] & 0x7F] = g.m.ram[(g.sym[v] & 0x7F) + 1] = 0
            g.frame()
            if g.z("target", 23) == 12 and not g.z("nt"):
                break

        def menu(what):
            if g.big() != chart(first, n):
                wrong.append(what + ": the chart")
            if g.middle().split() != ["Y0U", "TW0", str(end)]:
                wrong.append(what + f": {g.middle()!r}")
            if [g.small(r) for r in (56, 62, 68, 74)] != [verdict(first, n), "TELL OUR FORTUNE", "ANOTHER FRIEND", "BACK TO ME"]:
                wrong.append(what + ": the lines")
        menu("the chart's screen")
        if verdict(first, n) == "THESE NUMBERS CLASH":
            seen = []
            for _ in range(128):
                g.frame()
                seen.append(g.z("zc", 12))
            turns = sum(a != b for a, b in zip(seen, seen[1:]))
            if not (4 <= turns <= 8 and {c >> 4 for c in seen} == {4}):
                wrong.append(f"the red changes {turns} times in two seconds")
        g.press(fire=True)
        turned(g)
        pages = [wrap(PAIRS[min(first, n), max(first, n)]), wrap(TOGETHER[end])]
        for stick, p in (("", 0), ("D", 1), ("D", 1), ("L", 0), ("R", 1), ("U", 0)):
            if stick:
                g.press(stick)
                turned(g)
            got = [g.small(r) for r in range(20, 56, 6)]
            if got != pages[p] or g.small(62) != f"PAGE {p + 1} OF 2" or g.middle().split() != ["Y0U", "TW0"] or g.small(74):
                wrong.append(f"page {p + 1} reads {got}")
        if k == 0:                              # back to the chart once: it is drawn again
            g.press(fire=True)
            g.frames(30)
            for _ in range(500):
                g.frame()
                if g.z("room") == 3 and g.z("step") == 1 and g.z("target", 23) == 12:
                    break
            menu("back from the reading")
        else:
            g.press(fire=True)
            g.frames(40)
        out.append((not wrong, f"{first} and {n}: {end}" + "".join("; WRONG: " + w for w in wrong)))
        g.press("D")                            # another friend, and at the end back to the first person
        if n == friends[-1]:
            g.press("D")
        g.press(fire=True)
        g.settle()
    turned(g)
    out.append((mine(g, first, dates[first]), f"BACK TO ME has {first}'s own menu and date"))
    fin = []
    g.finish(fin)
    return out, fin


def mine(g, n, date):
    """Is this the first person's own menu, with their number, and their date kept for later?"""
    y, m, d = date
    return g.z("room") == 1 and not g.z("first") and g.z("total") == n and [g.small(r) for r in (56, 62, 68, 74)] == four() \
        and g.big() == blank_big(n) and g.middle() == " LIFE  PATH " and (g.z("yr") + 1900, g.z("mon"), g.z("day"), g.z("eday")) == (y, m, d, d)


def friend_ways(how):
    """Every way back from a friend to yourself: from their date, their sums, their answer, the adding up, the chart and the reading."""
    out = []
    g = Quick(ROM, SYM)
    g.start()
    me, n = (1987, 7, 25), life_path(1987, 7, 25)[0]
    for where in ("date", "sums", "answer", "adding up", "chart", "reading"):
        g.enter(*me)
        g.press(fire=True)
        while g.z("state") != 2:
            g.press(fire=True)
        g.settle()
        g.press(fire=True)
        g.frames(20)
        g.press("D")
        g.press("D")
        g.press("D")
        g.press(fire=True)
        g.settle()
        hint = g.small(0) == "WHEN WERE THEY BORN?" and g.small(74) == "HOLD FIRE  GO BACK"
        g.enter(1990, 2, 9)
        g.settle()
        if where != "date":
            g.press(fire=True)
            g.frames(100)
        if where not in ("date", "sums"):
            while g.z("state") != 2:
                g.press(fire=True)
            g.settle()
        if where in ("adding up", "chart", "reading"):
            g.press(fire=True)
            g.frames(60)
        if where in ("chart", "reading"):
            while g.z("step") != 1:
                g.press(fire=True)
            g.frames(400)
        if where == "reading":
            g.press(fire=True)
            turned(g)
        if how == "hold":
            for _ in range(200):                # longer than it takes: once is all it goes back
                g.frame(fire=True)
            g.frames(20)
            ok = mine(g, n, me)
            g.press(**{"reset": True})
            g.settle()
        else:
            g.press(**{how: True})
            g.settle()
            ok = True
        ok = ok and hint and g.z("room") == 0 and g.z("state") == 0 and not g.z("first") and g.middle() == "25 JUL 1987 " and g.big() == logo() \
            and g.small(0) == "WHEN WERE YOU BORN?" and g.small(74) == ""
        out.append((ok, f"{how} in a friend's {where} gives you back your own " + ("menu" if how == "hold" else "date")))
    g.finish(out)
    return out


def left_alone(where):
    """Two minutes with nothing touched brings the title back, and the next person starts afresh."""
    g = Quick(ROM, SYM)
    g.start()
    out = []
    if where == "keyboard":
        to_names(g)
        typed(g, "ZED")
    elif where != "date":
        g.enter(1987, 7, 25)
        g.press(fire=True)
        while g.z("state") != 2:
            g.press(fire=True)
        g.settle()
        g.press(fire=True)
        g.frames(20)
        if where == "friend":
            g.press("D")
            g.press("D")
            g.press("D")
            g.press(fire=True)
            g.settle()
    start = g.n
    if where != "date":                         # the date waits it all out; the rest start near the end
        g.frames(300)
        skip = 24 - g.z("idle")
        g.m.ram[g.sym["idle"] & 0x7F] = 24
        start -= skip * 256
    while g.z("room") != 2 and g.n < start + 9000:
        g.frame()
    took = g.n - start
    g.frames(60)
    shown = g.z("iris") == 9 and g.small(68) in title.SAY
    g.start()
    out.append((6600 < took < 7300 and shown and g.middle() == " 1 JAN 1980 " and g.big() == logo() and g.small(0) == "WHEN WERE YOU BORN?" and not g.z("first"),
                f"left alone at the {where}, the title is back after {took / 60:.0f} seconds"))
    to_names(g)
    out.append((g.middle() == "_".ljust(12), "and no name is left on the keyboard"))
    g.finish(out)
    return out


def mash(seed):
    """Buttons pressed at random, from memory filled at random: nothing may crash, stick or run long."""
    rnd = random.Random(seed)
    g = Quick(ROM, SYM)
    g.run = vcs.Run(g.rom, g.sym, ram_fill="random", seed=seed)
    g.m = g.run.m
    for bank in g.m.e3ram[:2]:
        bank[:] = bytes(rnd.randrange(256) for _ in range(len(bank)))
    g.jump()
    rooms, dark, most = set(), 0, 0
    while g.n < 4000:
        p, k = rnd.random(), {}
        if p < .5:
            k["fire"] = True
        if p > .42:
            k["stick"] = rnd.choice(["U", "D", "L", "R", "UR", "DL", "D", "D"])
        if rnd.random() < .006:
            k[rnd.choice(["reset", "select"])] = True
        for on, n in ((k, rnd.choice([1, 1, 2, 3, 5, 30, 70])), ({}, rnd.choice([1, 2, 4, 10, 40, 150]))):
            for _ in range(n):
                g.frame(**on)
                dark = 0 if g.z("iris") or g.z("room") == 7 else dark + 1      # how it works has a picture of its own
                most = max(most, dark)
        rooms.add(g.z("room"))
    out = [(most < 200 and rooms <= set(range(8)), f"random buttons {seed}: {g.n} frames, in rooms {sorted(rooms)}, never dark for more than {most}")]
    g.finish(out)
    return out


def to_names(g):
    """From the date to the keyboard, quickly."""
    while g.z("field") < 2:
        g.press("R")
    g.press(fire=True)
    for _ in range(400):
        if g.z("state") == 2:
            break
        g.press(fire=True)
    g.settle()
    g.press(fire=True)
    g.frames(20)
    g.press("D")
    g.press("D")
    g.press(fire=True)
    still(g)


def still(g, mode=0):
    """Until a name's screen is up, drawn and waiting. Returns the frames it took."""
    for n in range(6000):
        if g.z("room") >= 4 and g.z("step") == mode and g.z("w") == 255 and g.z("iris") == 9 == g.z("irisT") \
                and not (g.z("nt") or g.z("term", 1) or g.z("term", 2) or g.z("dg")):
            g.frames(2)
            return n
        g.frame()
    raise AssertionError(f"mode {mode} never came")


def key(g, c):
    """Move to the key for c and stop on it. < is DEL, a space GAP, ! END."""
    x, y = {"<": (9, 0), " ": (9, 1), "!": (9, 2), "-": (8, 2)}.get(c) or ((ord(c) - 65) % 9, (ord(c) - 65) // 9)
    while g.z("field") != x:
        g.press("R" if (x - g.z("field")) % 10 <= 5 else "L")
    while g.z("rep") != y:
        g.press("D" if (y - g.z("rep")) % 3 == 1 else "U")
    g.frames(3)


def typed(g, text):
    for c in text:
        key(g, c)
        g.press(fire=True)
    g.frames(4)


def seen_as(text):
    return text.replace("O", "0")


def along(name, at):
    """What the answer shows of a name: all of it in the middle, or 12 letters of a longer one."""
    if len(name) <= 12:
        return seen_as((" " * ((12 - len(name)) // 2) + name).ljust(12))
    return seen_as(((name + "   ") * 2)[at:at + 12])


def keyboard(lit):
    """The 36 rows of keys, with key lit in reverse."""
    out = [[False] * 96 for _ in range(36)]
    for r, row in enumerate(("ABCDEFGHI", "JKLMNOPQR", "STUVWXYZ-")):
        for c, ch in enumerate(row):
            for y, bits in enumerate(med(ch)):
                out[r * 12 + 1 + y][c * 8:c * 8 + 8] = bits
        for y, bits in enumerate(special(SPECIAL[r])):
            out[r * 12 + 1 + y][80:96] = bits
    x, y = lit
    for r in range(y * 12, y * 12 + 12):
        for c in range(80 if x == 9 else x * 8, 96 if x == 9 else x * 8 + 8):
            out[r][c] = not out[r][c]
    return out


def piles(name):
    out = [[False] * 96 for _ in range(36)]
    high = [0] * 10
    for c in letters(name):
        v = value(c)
        if high[v] < 9:
            for y in range(3):
                for x in range(6):
                    out[32 - high[v] * 4 + y][(v - 1) * 8 + 2 + x] = True
            high[v] += 1
    return out


def names(job):
    """Type each name, watch it to its number, and read everything about it."""
    out = []
    g = Quick(ROM, SYM)
    g.start()
    to_names(g)
    pages, longest = set(), 0
    for k, name in enumerate(job):
        wrong = []

        def expect(what, ok):
            if not ok:
                wrong.append(what)
        three, five = name_numbers(name)
        expect("the empty keyboard", g.small(0) == "WHAT IS YOUR NAME?" and g.middle() == "_".ljust(12) and g.big() == keyboard((0, 0))
               and [g.small(r) for r in (56, 62, 68, 74)] == ["A  IS WORTH 1", "STICK  FIND A LETTER", "FIRE  TAKE IT", "END  ADD IT UP"])
        typed(g, name)
        last = name[-1]
        expect(f"the name reads {g.middle()!r}", g.middle() == (seen_as(name)[-11:] + "_").ljust(12))
        if "A" <= last <= "Z":
            expect(f"the key's line {g.small(56)!r}", g.small(56).split() == [last, "IS", "WORTH", str(value(last))])
            expect("the keys", g.big() == keyboard(((ord(last) - 65) % 9, (ord(last) - 65) // 9)))
        typed(g, "!")
        start, sums, heard, done = g.n, [], [], False
        for f in range(3000):
            g.frame(fire=k % 2 > 0 and f % 40 == 30)            # hurry every other one
            if g.z("step") == 1 and g.z("rslice") > len(heard) and not g.z("term", 1) and g.z("iris") == 9:
                heard.append((g.z("rslice"), g.middle().split()))
            if g.z("step") == 1 and g.z("w") == 3 and not done:
                done = True
                expect("the piles", g.big() == piles(name) and g.small(0) == "LETTERS INTO NUMBERS" and g.small(62) == "A PILE FOR EACH NUMBER"
                       and g.small(56).split() == list("123456789"))
            if g.z("step") == 2 and g.z("iris") == 9 and (not sums or sums[-1] != g.z("gnum")):
                sums.append(g.z("gnum"))
                n, nxt = sums[-1], sum(map(int, str(sums[-1])))
                expect(f"the sum of {n} reads {g.middle()!r}", g.middle().strip() == ("" if n < 10 or n in MASTERS else "+".join(str(n)) + f"={nxt}")
                       and g.big() == (blank_big(n) if n < 100 else hundreds(n)))
            if g.z("step") == 3:
                break
        still(g, 3)
        longest = max(longest, g.n - start)
        run, steps = 0, []
        for i, c in enumerate(name):
            if "A" <= c <= "Z":
                run += value(c)
                steps.append((i + 1, [seen_as(c), "=", str(value(c)), str(run)]))
        expect(f"the letters {heard}", heard and all(h in steps or name[h[0] - 1] in " -" for h in heard) and (k % 2 or len(heard) == len(name)))
        chain = [run]
        while chain[-1] > 9 and chain[-1] not in MASTERS:
            chain.append(sum(map(int, str(chain[-1]))))
        expect(f"the sums {sums}, not {chain}", sums == chain)

        def answer(what):
            got = [g.small(r) for r in (56, 62, 68, 74)]
            expect(f"{what}: {got}", got == ["WHAT DOES IT SAY?", "FIVE OLD SYSTEMS", "ANOTHER NAME", "GO BACK"]
                   and g.big() == blank_big(three[0]) and g.middle() == along(name, 0))
        answer("the answer")
        if len(name) > 12:                      # and it moves along, to its end and round again
            seen = [along(name, 0)]
            for _ in range(90 + 16 * (len(name) + 3)):
                g.frame()
                if not g.z("term", 1) and g.middle() != seen[-1]:
                    seen.append(g.middle())
            want = [along(name, i) for i in range(len(name) + 3)] + [along(name, 0)]
            want = [w for i, w in enumerate(want) if not i or w != want[i - 1]]
            expect(f"the name moves along: {seen}", seen == want)
        g.press("D")
        g.press(fire=True)
        still(g, 4)
        got = [g.small(r) for r in range(20, 56, 6)]
        table = [n.ljust(11, "." if n not in ("PYTHAGOREAN", "KABBALISTIC") else " ") + "." * 10 + f" {v:2}" for n, v in zip(SYSTEMS, five)]
        expect(f"the systems {got}", got == table + [""] and g.middle() == "FIVE SYSTEMS"
               and g.small(56) == ("THEY ALL AGREE" if len(set(five)) == 1 else "THEY DO NOT ALL AGREE"))
        g.press(fire=True)
        still(g, 3)
        answer("back from the systems")
        g.press(fire=True)
        turned(g)
        g.frames(6)
        for stick, c in (("", 0), ("D", 1), ("R", 2), ("D", 2), ("U", 1), ("L", 0), ("U", 0)):
            if stick:
                g.press(stick)
                turned(g)
            got = [g.small(r) for r in range(20, 56, 6)]
            pages.add((c, three[c]))
            expect(f"{NAME_CARDS[c]} reads {got} under {g.middle()!r}", got == wrap(name_page(c, three[c]))
                   and g.middle().split() == [NAME_CARDS[c], "=", str(three[c])] and g.small(62) == f"PAGE {c + 1} OF 3" and g.small(0) == "WHAT YOUR NAME SAYS")
        g.press(fire=True)
        still(g, 3)
        answer("back from the reading")
        if name == job[-1]:                     # out to the first menu, and in again
            g.press("U")
            g.press(fire=True)
            turned(g)
            g.frames(10)
            expect("GO BACK", g.z("room") == 1 and [g.small(r) for r in (56, 62, 68, 74)] == four() and g.big() == blank_big(g.z("total")) and g.middle() == " LIFE  PATH ")
        else:
            g.press("D")
            g.press("D")
            g.press(fire=True)
            g.frames(8)
            still(g)
        out.append((not wrong, f"{name} is {three}, {five}" + "".join("; WRONG: " + w for w in wrong)))
    fin = []
    g.finish(fin)
    return out, fin, pages, longest


def hundreds(n):
    out = [[False] * 96 for _ in range(36)]
    for i, d in enumerate(str(n)):
        for y, row in enumerate(giant(int(d))):
            out[y][i * 32:i * 32 + 32] = row
    return out


def pick_names():
    """Names that between them read every page, and some awkward ones."""
    rnd, need = random.Random(33), {(c, n) for c in range(3) for n in NAME_NUMBERS} | {(1, 0), (2, 0)}
    out = ["JA", "KB", "LC", "O", "ZZZZZZZZZZZZZZZZZZZZZZZZ", "AAAAAAAAAAAA", "MARY-ANN O NEIL", "WILHELMINA WAMBOLDT-FOXX", "IIIIIIIIIIIIIIIIIIIIIIII"]
    for n in out:
        need -= {(c, v) for c, v in enumerate(name_numbers(n)[0])}
    while need:
        tries = ["".join(rnd.choice("AEIOUAEIOUBCDFGHJKLMNPQRSTVWXYZ") for _ in range(rnd.randint(2, 8))) for _ in range(400)]
        best = max(tries, key=lambda n: len(need & set(enumerate(name_numbers(n)[0]))) - len(n) / 100)
        need -= set(enumerate(name_numbers(best)[0]))
        out.append(best)
    return out


def name_controls(part):
    """What the keyboard refuses, rubbing out, the held stick, and every way back to the date."""
    out = []
    g = Quick(ROM, SYM)
    g.start()
    to_names(g)
    if part:
        ways_back(g, out, ("keyboard", "letters", "sum") if part == 1 else ("answer", "systems", "reading"))
        g.finish(out)
        return out
    typed(g, "< - !")
    out.append((g.z("step") == 0 and g.middle() == " - _".ljust(12) and g.big() == keyboard((9, 2)) and g.small(56) == "THAT IS MY NAME",
                f"END does nothing until there is a letter: {g.middle()!r}"))
    for c, says in (("<", "RUB OUT A LETTER"), (" ", "LEAVE A SPACE"), ("-", "A DASH: WORTH NOTHING"), ("M", "M IS WORTH 4")):
        key(g, c)
        out.append((g.small(56) == says, f"the key's line: {g.small(56)}"))
    typed(g, "<<<<ABC<")
    out.append((g.middle() == "AB_".ljust(12), f"DEL rubs out: {g.middle()!r}"))
    typed(g, "Q" * 24)
    out.append((g.z("both") == 24 and g.middle() == "Q" * 11 + "_", "24 letters and no more"))
    key(g, "A")
    at = []
    for _ in range(40):
        g.frame("R")
        at.append(g.z("field"))
    g.frames(3)
    x = g.z("field")
    out.append((at[0] == 1 and at[15] == 1 and x == 1 + 5 and g.big() == keyboard((x, 0)), f"the held stick runs on to {x}"))
    g.finish(out)
    return out


def ways_back(g, out, places):
    ways = [(where, how) for where in places for how in ("reset", "select", "hold")]
    for i, (where, how) in enumerate(ways):
        if i:
            to_names(g)
            clean = g.middle() == "_".ljust(12)
        else:
            clean = True
        typed(g, "ZED")
        if where != "keyboard":
            typed(g, "!")
            for _ in range(2000):
                if where == "letters" and g.z("rslice") == 2 and g.z("step") == 1 or where == "sum" and g.z("step") == 2 and g.z("iris") == 9 or g.z("step") == 3:
                    break
                g.frame()
        if where in ("answer", "systems", "reading"):
            still(g, 3)
        if where == "systems":
            g.press("D")
        if where in ("systems", "reading"):
            g.press(fire=True)
            g.frames(5 if i % 3 else 60)
        if how == "hold":
            for _ in range(65):
                g.frame(fire=True)
            g.frames(30)
            clean = clean and g.z("room") == 1 and [g.small(r) for r in (56, 62, 68, 74)] == four() and g.middle() == " LIFE  PATH "
            g.press("D")
            g.press("D")                        # the name is still there, and can be added to
            g.press(fire=True)
            still(g)
            clean = clean and g.middle() == "ZED_".ljust(12)
            typed(g, "A")
            clean = clean and g.middle() == "ZEDA_".ljust(12)
            g.press(reset=True)
        else:
            g.press(**{how: True})
        g.settle()
        out.append((clean and g.z("room") == 0 and g.z("state") == 0 and not g.z("first") and g.big() == logo() and g.middle() == " 1 JAN 1980 "
                    and not any(any(g.grid()[r]) for r in (5, 6, 7, 19)), (f"hold goes back to the menu from a name's {where}, and the name is kept" if how == "hold" else f"{how} goes back to the date from a name's {where}")))


def title_screen(how):
    """The picture dot for dot, every moving piece, and each way past it."""
    out = []
    words = 68
    for how in (how,):
        g = (Quick if how == "fire" else Game)(ROM, SYM)        # fire's is the long one
        g.frames(40)
        seen, wrong = set(), 0
        still = {k: title.draw(med, eyes=e, digit=d) for k, e, d in ((e + str(d), e, d) for e in title.EYES for d in range(1, 10))}

        def check(coin="slot"):
            eyes, digit = title.EYES[g.z("teyes")], g.z("tnum") + 1
            want = still[eyes + str(digit)] if coin == "slot" else title.draw(med, eyes, digit, coin)
            got = g.grid()
            say = g.small(words)
            seen.update({eyes, digit, say, coin})
            return [r for r in range(80) if not words <= r < words + 6 and got[r] != want[r]] == [] and say in title.SAY

        for n in range(700 if how == "fire" else 40):
            g.frame()
            if n % 7 == 0 and not g.z("tpatch"):
                wrong += not check()
        if how == "fire":
            g.press(fire=True)
        else:
            g.press(**{how: True})
        frames = 0
        while g.z("room") == 2 and frames < 200:
            g.frame()
            frames += 1
            if g.z("room") == 2 and not g.z("tpatch") and not g.z("tdone") and g.z("iris") == 9:
                wrong += not check(title.COINS[g.z("tcoin")])
        want = set(title.COINS) | {"THANK YOU"} | (set(title.EYES) | set(range(1, 10)) | set(title.SAY) if how == "fire" else set())
        g.settle()
        g.frames(5)
        clean = g.middle() == " 1 JAN 1980 " and g.big() == logo() and g.small(0) == "WHEN WERE YOU BORN?" \
            and not any(any(g.grid()[r]) for r in (5, 6, 7, 19))
        missing = want - seen
        out.append((not wrong and clean and not missing, f"title: {how} drops the coin and asks for the date, {frames} frames"
                    + (f"; WRONG {wrong} times, date screen clean {clean}, never seen {missing}" if wrong or missing or not clean else "")))
        g.finish(out)
    return out


def controls():
    g = Quick(ROM, SYM)
    g.start()
    out = []
    g.enter(2024, 1, 31)
    seen = []
    g.press("L")
    for _ in range(3):
        g.press("U")
        g.settle()
        seen.append(g.middle())
    out.append((seen == ["29 FEB 2024 ", "31 MAR 2024 ", "30 APR 2024 "], f"day 31 through short months: {seen}"))
    for how in ("reset", "select", "hold"):
        while g.z("field") < 2:
            g.press("R")
        g.press(fire=True)
        g.frames(200)
        was = g.z("state")
        if how == "hold":
            for _ in range(65):
                g.frame(fire=True)
            g.frames(3)
        else:
            g.press(**{how: True})
        g.settle()
        out.append((was == 1 and g.z("state") == 0 and g.big() == logo() and g.middle() == "30 APR 2024 ",
                    f"{how} goes back to the date from the middle of the sums"))
    for how in ("reset", "select", "hold"):         # and from the middle of a page
        while g.z("field") < 2:
            g.press("R")
        g.press(fire=True)
        for _ in range(400):
            if g.z("room"):
                break
            g.press(fire=True)
        g.frames(20)
        g.press(fire=True)
        turned(g)
        g.press("D")
        g.frames(3)
        was = g.z("room")
        if how == "hold":
            for _ in range(65):
                g.frame(fire=True)
            g.frames(3)
        else:
            g.press(**{how: True})
        g.settle()
        out.append((was == 1 and g.z("room") == 0 and g.z("state") == 0 and g.big() == logo() and g.middle() == "30 APR 2024 ",
                    f"{how} goes back to the date from a reading"))
    g.finish(out)
    return out


if __name__ == "__main__":
    rnd = random.Random(2600)
    full = [(1987, 7, 14), (1980, 1, 1), (1999, 9, 9), (2000, 2, 29), (1975, 11, 29)]
    pick = {}                                   # one date for every answer, then more at random
    while len(pick) < 11:
        y, m = rnd.randint(1900, 2099), rnd.randint(1, 12)
        d = rnd.randint(1, calendar.monthrange(y, m)[1])
        pick.setdefault(life_path(y, m, d)[0], (y, m, d))
    fast = list(pick.values()) + [(1900, 2, 28), (1900, 1, 1), (2099, 12, 31), (2009, 10, 10), (2004, 2, 29)]
    jobs = [([x], False, x == full[0]) for x in full] + [([x], True, False) for x in fast]     # the first runs every frame in full
    parts = sys.argv[1:] or ["dates", "pairs", "names", "phone"]
    assert set(parts) <= {"dates", "pairs", "names", "phone"}, parts
    results, frames, longest = [], [], 0
    if "dates" not in parts:
        jobs = []
    with ProcessPoolExecutor(max_workers=int(os.environ.get("JOBS", 2)) if sys.argv[1:] else max(1, (os.cpu_count() or 2) - 2)) as ex:
        others = [ex.submit(controls)] if "dates" in parts else []
        if "phone" in parts:
            others += [ex.submit(standard), ex.submit(codes_played)] + [ex.submit(codes, s) for s in range(3)]
        if "pairs" in parts:
            others += [ex.submit(friend_ways, how) for how in ("hold", "reset", "select")]
        if "dates" in parts:
            others += [ex.submit(title_screen, how) for how in ("fire", "reset", "select")]
        if "names" in parts:
            others += [ex.submit(left_alone, where) for where in ("date", "menu", "friend", "keyboard")] + [ex.submit(mash, seed) for seed in range(6)]
            others += [ex.submit(name_controls, i) for i in range(3)]
        # Each pair once, and either of the two first by turns.
        twos = [(a, b) if (i + j) % 2 else (b, a) for i, a in enumerate(NUMBERS) for j, b in enumerate(NUMBERS) if i <= j]
        pair_jobs = []
        for a in NUMBERS if "pairs" in parts else ():
            friends = [b for x, b in twos if x == a]
            pair_jobs += [(a, friends[i:i + 3], pick) for i in range(0, len(friends), 3)]
        pairs_done = [ex.submit(couples, j) for j in pair_jobs]
        people = pick_names()
        people.sort(key=len, reverse=True)
        groups = [people[i::8] for i in range(8)] if "names" in parts else []
        named = [ex.submit(names, j) for j in groups]
        for out, fin, n in ex.map(play, jobs):
            results += out
            frames += fin
            longest = max(longest, n)
        for f in pairs_done:
            out, fin = f.result()
            results += out
            frames += fin
        read, slowest = set(), 0
        for f in named:
            out, fin, pages, n = f.result()
            results += out
            frames += fin
            read |= pages
            slowest = max(slowest, n)
        if groups:
            results.append((len(read) == 38, f"{len(people)} names read {len(read)} of 38 pages; the longest took {slowest / 60:.0f} seconds to its number"))
        results += [r for f in others for r in f.result()]
    results += [(all(ok for ok, _ in frames), f"{len(jobs) + len(pair_jobs) + len(groups)} games: 262 lines a frame, reads and writes in bounds, stack clear"
                 + "".join("; " + t for ok, t in frames if not ok))]
    results.append((longest < 60 * 30, f"the longest reveal took {longest / 60:.0f} seconds"))
    report(results)
