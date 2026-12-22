# NUMERON for the Atari 2600

A numerology toy for the **Atari 2600**. Enter a birth date and a name, watch the digits collapse one step at a time, and read what the tradition says about the number left. A small relative of the [NUMERON app](https://numeron.retroverse.studio/).

The sums are real. The meaning belongs to the tradition, and nothing here predicts anything.

**Status, 2026-12-22:** a first playable piece, build 0.1. It asks for a birth date, adds the digits up on screen and gives the Life Path number. Names, the nine bands and the readings come later.

## Play it

[`downloads/numeron.bin`](downloads/numeron.bin) is a 32K cartridge of type 3E: `stella -bs 3E downloads/numeron.bin`.

- **The date.** Up and down change the day, the month or the year; hold to go faster. Left and right move between them. Fire goes on.
- **The sums.** They play by themselves. Fire hurries them. Fire held for a second goes back to the date, as RESET and SELECT do.
- **The answer.** Fire goes back to the date.

## Build

Needs dasm and Python 3.11 or later. `make` builds it, `make test` checks it, and `make test-app` compares the rules with the app's (Node, and the app's repository beside this one).

## Read

| File | What |
| --- | --- |
| [`BRIEF.md`](BRIEF.md) | What it is, what is proposed, and the order of work |
| [`src/game.inc`](src/game.inc) | The program |
| [`kit/KIT.md`](kit/KIT.md) | The studio's lab kit, which it is built on |
| [`JOURNAL.md`](JOURNAL.md) | How it came about, step by step |
| [`AI-USE.md`](AI-USE.md) | What generative AI models made, what Michael did, and how the work is checked |

## Who made this, and how

I have followed the Atari 2600 scene for years and I am not an expert on this machine. The program, its pictures and sounds, and the documents here were made by generative AI models under my direction. I brought the idea and I choose what it becomes. [`AI-USE.md`](AI-USE.md) has the details.

## Licence

Code under the MIT licence ([`LICENSE`](LICENSE)). Documents under [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/).
