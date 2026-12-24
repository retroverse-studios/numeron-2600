"""What the web page needs to give the cartridge's own report: site/report/data.js.

    python3 tools/web_data.py site/report/data.js
    python3 tools/web_data.py --cases 300           people and what is right for them, for tests/test_report.mjs

The words and the giant digits are the cartridge's, from the same files it is
built from. site/report/numbers.js does the sums. The cartridge has only
capitals; the page has small letters too, so the words are given both.
"""
import calendar, json, random, re, sys

import data, model, names, pairs
from dry import DRY
from fortune import CARDS, FORTUNE, NUMBERS

PROPER = set("I SUN MOON MARS VENUS MERCURY JUPITER SATURN URANUS NEPTUNE PLUTO VULCAN MONDAY TUESDAY WEDNESDAY THURSDAY FRIDAY SATURDAY SUNDAY".split())
TAROT = r"\bthe card is (the )?(high priestess|\w+)"


def small(text):
    """A capital at the start of each sentence, and for the names."""
    t = re.sub(r"[A-Z]+", lambda m: m.group(0).capitalize() if m.group(0) in PROPER else m.group(0).lower(), text)
    t = re.sub(TAROT, lambda m: "the card is " + (m.group(1) or "") + m.group(2).title(), t)
    t = t.replace("no a, e, I, o or u", "no A, E, I, O or U")
    return re.sub(r"(^|[.?!] )([a-z])", lambda m: m.group(1) + m.group(2).upper(), t)


def web():
    n = len(NUMBERS)
    return {
        "numbers": NUMBERS, "every": names.NAME_NUMBERS, "cards": [small(c) for c in CARDS],
        "words": [[[small(" ".join(pages)) for pages in voice[k]] for k in NUMBERS] for voice in (FORTUNE, DRY)],
        "pairs": [[small(pairs.PAIRS[NUMBERS[i], NUMBERS[j]]) for i in range(j + 1)] for j in range(n)],
        "together": [small(pairs.TOGETHER[k]) for k in pairs.TOGETHER_NUMBERS], "clash": pairs.CLASH,
        "nameWords": [[small(names.NAMES[c][k]) for k in names.NAME_NUMBERS] for c in names.NAME_CARDS],
        "noVowels": small(names.NO_VOWELS), "noConsonants": small(names.NO_CONSONANTS),
        "chaldean": "".join(str(model.CHALDEAN[chr(65 + i)]) for i in range(26)),
        "systems": ["Pythagorean", "Chaldean", "Kabbalistic", "Lo Shu", "Abjad"],
        "giant": [["".join(f"{sum(8 >> i for i in range(4) if row[x + i]):x}" for x in range(0, 32, 4)) for row in data.giant(d)] for d in range(10)],
    }


def cases(n):
    rnd, out = random.Random(2600), []
    some = [(1900, 1, 1), (1900, 2, 28), (2099, 12, 31), (2000, 2, 29), (1987, 7, 14)]
    while len(some) < n:
        y, m = rnd.randrange(1900, 2100), rnd.randrange(1, 13)
        some.append((y, m, rnd.randrange(1, calendar.monthrange(y, m)[1] + 1)))
    for i, d in enumerate(some):
        me, chains = model.life_path(*d)
        them = model.life_path(*some[i - 1])[0]
        sums = pairs.together(me, them)
        name = "".join(rnd.choice("AEIOU" if i % 9 == 1 else "BCDFGH" if i % 9 == 2 else "ABCDEFGHIJKLMNOPQRSTUVWXYZ- ") for _ in range(rnd.randrange(1, 24))) + "AXE"[i % 3]
        three, five = model.name_numbers(name)
        out.append({"date": "%d%02d%02d" % d, "with": "%d%02d%02d" % some[i - 1], "number": me, "chains": chains,
                    "words": [[" ".join(p) for p in voice[me]] for voice in (FORTUNE, DRY)],
                    "sums": sums, "verdict": pairs.verdict(me, them),
                    "pair": [pairs.PAIRS[tuple(sorted((me, them)))], pairs.TOGETHER[sums[-1][2]]],
                    "name": name, "three": three, "five": five, "nameWords": [names.name_page(c, k) for c, k in enumerate(three)]})
    return out


if __name__ == "__main__":
    if sys.argv[1] == "--cases":
        print(json.dumps(cases(int(sys.argv[2]))))
    else:
        with open(sys.argv[1], "w") as f:
            f.write("// Made by tools/web_data.py from the cartridge's own words and pictures. Do not edit.\nexport default {\n")
            f.write(",\n".join(f"{json.dumps(k)}: {json.dumps(v, separators=(',', ':'))}" for k, v in web().items()) + "\n};\n")
