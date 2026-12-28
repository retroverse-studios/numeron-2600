# NUMERON for the Atari 2600

A numerology toy for the **Atari 2600**. Enter a birth date and a name, watch the digits collapse one step at a time, and read what the tradition says about the number left. A small relative of the [NUMERON app](https://numeron.retroverse.studio/).

**Play it in your browser at [numeron-2600.retroverse.studio](https://numeron-2600.retroverse.studio/).** The [manual](MANUAL.md) has the controls, the sums on paper and a short history of numerology.

The sums are real. The meaning belongs to the tradition, and there is no scientific evidence that numerology works. It is for fun, and nothing here predicts anything.

**Status, 2026-12-28:** version 1.3. A tin fortune teller takes your coin. The cartridge asks for a birth date, adds the digits up on screen, gives the Life Path number, and tells your fortune: three cards of two pages for each number, in two voices. It can match you with a friend. It can also add up your name, letter by letter, tell a fortune from that, and compare five old systems. Then it can send the whole report to a phone with a QR code.

## Play it

[`downloads/numeron.bin`](downloads/numeron.bin) is a 64K cartridge of type 3E: `stella -bs 3E downloads/numeron.bin`. [`downloads/numeron-1.0-32k.bin`](downloads/numeron-1.0-32k.bin) is version 1.0, which is 32K and has everything but the code for a phone.

- **The title.** Fire drops a coin in the slot. Down shows how it works, on one page, and down again draws a QR code that opens the manual on a phone. Leave the cartridge alone for two minutes and the fortune teller comes back for the next person.
- **The date.** Up and down change the day, the month or the year; hold to go faster. Left and right move between them. Fire goes on.
- **The sums.** They play by themselves. Fire hurries them. Fire held for a second goes back to the date, as RESET and SELECT do.
- **The answer.** Fire opens a menu: up and down choose, fire takes the choice. Tell my fortune, tell me straight, numbers in my name, match with a friend, see the sums again, someone else's turn, which goes back to the title and a new coin, or send to my phone. Four show at a time, and arrows show where there are more.
- **A name.** The stick moves over the letters, held to go faster, and fire takes one. DEL rubs out, GAP leaves a space and END adds the name up. Up to 24 letters. Each letter drops on the pile for its number and plays that number's note. The answer shows the name, and a long one moves along the line. Then a menu: what the name, its vowels and its consonants say, five old systems side by side, another name, or go back. Fire held for a second goes back to your menu, and keeps the name.
- **A friend.** Enter their date. The two Life Paths are added up, and each becomes a wave, with a third for the two together. It is not a score. Then a fortune for the pair, another friend, or back to you: your own number and date are kept. Fire held for a second goes back to your menu from anywhere in the match.
- **The fortune.** TELL MY FORTUNE is the fairground machine's; TELL ME STRAIGHT is the same number from someone drier. Down and up turn the pages and run on from card to card. Left and right change the card: LIGHT, TRUTH or SHADOW. Fire goes back to the menu, and fire held for a second goes back to the date.
- **Send to my phone.** The console draws a QR code. It opens [the report page](https://numeron-2600.retroverse.studio/report.html), which works out the same report from the date, the friend's date and the name in the link. They are scrambled there, so nobody reads them at a glance; whoever has the link can open it. Reports can be named, saved, printed, deleted and archived there, and are kept only in that browser.

## Build

Needs dasm and Python 3.11 or later. `make` builds it, `make test` checks it and the report page (Node as well; `python3 tests/test_game.py names`, `dates`, `pairs` or `phone` checks one part), and `make test-app` compares the rules with the app's (Node, and the app's repository beside this one). `make site` refreshes the box, the labels, the ROM and the document pages in `site/`, with [landing-kit](https://github.com/retroverse-studios/landing-kit) beside this folder.

## Read

| File | What |
| --- | --- |
| [`BRIEF.md`](BRIEF.md) | What it is, what is proposed, and the order of work |
| [`src/game.inc`](src/game.inc) | The date, the sums and the answer |
| [`src/title.inc`](src/title.inc), [`tools/title.py`](tools/title.py) | The title screen, and its picture |
| [`src/report.inc`](src/report.inc) | The menu and the fortune |
| [`src/match.inc`](src/match.inc) | Two people compared |
| [`src/name.inc`](src/name.inc), [`src/name_sum.inc`](src/name_sum.inc) | The keyboard and the letters; their sum and the five systems |
| [`src/qr.inc`](src/qr.inc), [`tools/qr.py`](tools/qr.py) | The QR code on the console, and the same in Python, with how it is made |
| [`site/report/`](site/report/) | The report page: the cartridge's sums in the browser, and the shelf of saved reports |
| [`tools/fortune.py`](tools/fortune.py), [`tools/dry.py`](tools/dry.py), [`tools/pairs.py`](tools/pairs.py), [`tools/names.py`](tools/names.py) | The words of every fortune |
| [`kit/KIT.md`](kit/KIT.md) | The studio's lab kit, which it is built on |
| [`art/README.md`](art/README.md), [`tools/compose_print.py`](tools/compose_print.py) | The box painting, and the script that sets the box and labels |
| [`JOURNAL.md`](JOURNAL.md) | How it came about, step by step |
| [`AI-USE.md`](AI-USE.md) | What generative AI models made, what Michael did, and how the work is checked |

## Who made this, and how

I have followed the Atari 2600 scene for years and I am not an expert on this machine. The program, its pictures and sounds, and the documents here were made by generative AI models under my direction. I brought the idea and I choose what it becomes. [`AI-USE.md`](AI-USE.md) has the details.

## Licence

Code under the MIT licence ([`LICENSE`](LICENSE)). Documents under [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/).
