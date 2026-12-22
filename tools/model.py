"""The sums in Python: the NUMERON app's lifePath, and the steps it goes through;
and the number of a name in each of the app's five systems.

    python3 tools/model.py 1987-07-14
    python3 tools/model.py "ADA LOVELACE"
"""
import sys


def digits(n):
    return [int(c) for c in str(n)]


def reduce(n, stop=()):
    """Every total from n down to one digit, or to a number in stop."""
    out = [n]
    while n > 9 and n not in stop:
        n = sum(digits(n))
        out.append(n)
    return out


def life_path(y, m, d):
    """(number, the four chains as the cartridge writes them)."""
    day, month = reduce(d), reduce(m)
    year = [y] + reduce(sum(digits(y)))
    three = [day[-1], month[-1], year[-1]]
    last = reduce(sum(three), (11, 22, 33))
    return last[-1], [">".join(map(str, c)) for c in (day, month, year)] + ["+".join(map(str, three)) + ">" + ">".join(map(str, last))]


MASTERS = (11, 22, 33)
CHALDEAN = dict(zip("ABCDEFGHIJKLMNOPQRSTUVWXYZ", map(int, "12345835112345781234666517")))
SYSTEMS = ("PYTHAGOREAN", "CHALDEAN", "KABBALISTIC", "LO SHU", "ABJAD")


def letters(name):
    return [c for c in name if "A" <= c <= "Z"]


def value(c):
    """A letter in the Pythagorean system: 1 to 9, and round again."""
    return (ord(c) - 65) % 9 + 1


def hebrew(c):
    """A letter in the Kabbalistic and Abjad systems: 1 to 9, 10 to 90, 100 to 800."""
    return value(c) * 10 ** ((ord(c) - 65) // 9)


def name_numbers(name):
    """(the name's, the heart's and the face's numbers, the five systems' numbers for the name).
    0: there are no such letters."""
    def total(which, worth=value):
        return reduce(sum(map(worth, which)), MASTERS)[-1]
    every = letters(name)
    vowels = [c for c in every if c in "AEIOU"]
    three = [total(every), total(vowels), total([c for c in every if c not in "AEIOU"])]
    other = total(every, hebrew)
    return three, [three[0], total(every, CHALDEAN.get), other, three[0], other]


if __name__ == "__main__":
    if not sys.argv[1][0].isdigit():
        print(*name_numbers(sys.argv[1].upper()))
        sys.exit()
    n, chains = life_path(*map(int, sys.argv[1].split("-")))
    print("\n".join(chains), n, sep="\n")
