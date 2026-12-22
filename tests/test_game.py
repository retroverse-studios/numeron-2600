"""Check the cartridge against tools/model.py.

    python3 tests/test_game.py        (after make)

Drives the ROM with the joystick in the kit's cycle-exact 6507. Dates are
entered as a player would, some of them at the ends of months and years, and
the sums watched to the answer, some at full length and some hurried with
fire. What is read off the screen is compared with the model: the date, the
steps of all four sums, and the giant number dot for dot. Then the menu, and
every page of every number's reading, against tools/fortune.py. Then every way
back to the date, the title screen and its moving pieces, and the checks every kit cartridge owes: every frame 262 lines,
no stray read or write, the stack clear of the variables.
"""
import calendar, os, random, sys
from concurrent.futures import ProcessPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
sys.path.insert(0, os.path.join(ROOT, "tools"))
from labtest import Lab, report                 # noqa: E402
from data import MED, MONTHS, giant, logo, med  # noqa: E402
from font import G, uncells                     # noqa: E402
from model import life_path                     # noqa: E402
import title                                   # noqa: E402
from fortune import CARDS, FORTUNE, wrap        # noqa: E402

GLYPH = {tuple(rows): ch for ch, rows in G.items()}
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

    def grid(self):
        lit = self.picture()
        return [[(x, y) in lit for x in range(96)] for y in range(80)]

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


def menu_and_reading(g, n, y, m, d):
    """From the answer: the menu, all six pages, the sums again, then another date."""
    wrong = []

    def expect(what, ok):
        if not ok:
            wrong.append(what)

    def at_menu(what):
        got = [g.small(r) for r in (0, 56, 62, 68, 74)]
        expect(f"{what} reads {got}", got == ["WHAT NEXT?", "TELL MY FORTUNE", "SEE THE SUMS AGAIN", "ANOTHER DATE", "UP, DOWN, THEN FIRE"]
               and g.big() == blank_big(n) and g.middle() == " LIFE  PATH ")

    def at_page(card, page):
        lines = [g.small(r) for r in range(20, 56, 6)]
        expect(f"{CARDS[card]} {page + 1} reads {lines}", lines == wrap(FORTUNE[n][card][page])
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
    g.press("D")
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
    g.press(fire=True)
    g.settle()
    return not wrong, f"{n}: the menu and six pages" + "".join("; WRONG: " + w for w in wrong)


def play(job):
    """Enter some dates and check each. Returns (ok, text) lists."""
    dates, hurry = job
    g = Game(ROM, SYM)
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
        if g.z("state") != 0 or g.middle() != want:
            out.append((False, "ANOTHER DATE does not come back to the date"))
    fin = []
    g.finish(fin)
    return out, fin, longest


def title_screen():
    """The picture dot for dot, every moving piece, and each way past it."""
    out = []
    words = 68
    for how in ("fire", "reset", "select"):
        g = Game(ROM, SYM)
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
    g = Game(ROM, SYM)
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
    jobs = [([x], False) for x in full] + [([x], True) for x in fast]
    results, frames, longest = [], [], 0
    with ProcessPoolExecutor(max_workers=max(1, (os.cpu_count() or 2) - 2)) as ex:
        last = ex.submit(controls)
        first = ex.submit(title_screen)
        for out, fin, n in ex.map(play, jobs):
            results += out
            frames += fin
            longest = max(longest, n)
        results += last.result() + first.result()
    results += [(all(ok for ok, _ in frames), f"{len(jobs)} games: 262 lines a frame, reads and writes in bounds, stack clear"
                 + "".join("; " + t for ok, t in frames if not ok))]
    results.append((longest < 60 * 30, f"the longest reveal took {longest / 60:.0f} seconds"))
    report(results)
