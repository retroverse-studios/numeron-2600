"""The sums in Python: the NUMERON app's lifePath, and the steps it goes through.

    python3 tools/model.py 1987-07-14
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


if __name__ == "__main__":
    n, chains = life_path(*map(int, sys.argv[1].split("-")))
    print("\n".join(chains), n, sep="\n")
