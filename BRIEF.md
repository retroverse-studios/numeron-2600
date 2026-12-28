# NUMERON for the Atari 2600: brief

Written 2026-12-22. `numeron-2600` is a working title for the folder. Michael has agreed to two small cartridges, this one first and ASTRON second. Everything marked *proposed* is open.

## What it is

A numerology toy. Enter a birth date and a name with the joystick, watch the digits collapse one step at a time, and read what the tradition says about the number left. It is a small relative of the [NUMERON app](https://numeron.retroverse.studio/).

The sums are digit sums, so the console does them itself. The meaning belongs to the tradition, not to prediction. The manual and the web page say so.

## What you do

1. **Enter a birth date**, then a name of up to 24 letters. The name can be skipped.
2. **Watch the reveal.** Each step of the sum is shown, with a sound for each. This is the part that has to be fun.
3. **See the nine piles.** One for each number, 1 to 9. Each letter of the name drops on the pile for its number. Built in place of nine coloured bands.
4. **Read a number.** Three cards: LIGHT, TRUTH and SHADOW. Left and right change the card, up and down turn its pages.

## The numbers (proposed for version one)

The Pythagorean system only, by the same rules as the app's `packages/core/src/systems/pythagorean.ts`.

| Number | From |
| --- | --- |
| Life Path | Birth date: day, month and year each reduced to one digit, then added and reduced |
| Birthday | Day of the month |
| Expression | Every letter of the name |
| Soul Urge | The vowels A, E, I, O, U. Y counts as a consonant, as in the app |
| Personality | The consonants |

The final reduction stops at the master numbers 11, 22 and 33. A Life Path adds three digits of 9 or less, so it is never above 27 and can never be 33. A name can be. Letters are worth 9 at most, so 24 of them come to 216 or less, which fits in one byte.

**A worked example.** 14 July 1987: the day gives 1+4 = 5, the month is 7, and the year gives 1+9+8+7 = 25, then 2+5 = 7. Then 5+7+7 = 19, 1+9 = 10, 1+0 = 1. Life Path 1.

## The screen (proposed)

*Many Worlds* already has the display this needs: the lab kit's picture of 96 by 80 dots, 24 letters to a line, with a colour for each zone of rows. Start from that, not from the lab kit's menu of rooms.

- A row can have one colour and no more.

Format: 3E, as in *Many Worlds*, with no processor in the cartridge.

## The title screen

Michael's idea, 2026-12-22: a carnival fortune teller. Built the same day: the machine itself, a tin fortune teller in a glass booth, with NUMERON on the sign above, a crystal ball with changing numbers in it, and the coin slot below. A row can have one colour, so the ball's rows glow with the moving rainbow and light the arms too. Fire drops the coin and goes to the date.

## The readings

Built 2026-12-22 for the Life Path: eleven numbers (33 cannot come from a date) by three cards by two pages of six lines, 66 pages in the voice of a fairground fortune machine. They are in `tools/fortune.py`. With the 78 pages for two people they pack to about 8K of the 32K.

Michael would like more than one voice. The dry one was built 2026-12-22, build 0.8: 66 pages in `tools/dry.py`, for one person's number only. Pairs and names stay in the fairground voice. That leaves about 1K for words, so a solemn voice would not fit in 32K.

## Controls

- Joystick and fire do everything. Every console switch used has an in-game way to do the same thing.
- Fire goes on. Holding fire goes back: from a name or a friend to your menu, and from there to the date.
- Two minutes with nothing touched brings back the title, for the next person.
- Nothing is saved. Turning the console off forgets the name and the date.

## Later, perhaps

- The app's five systems side by side: built in 0.5. All five do the same sum on a birth date, so there is nothing to choose there. On names, by the app's tables, only Chaldean can give a different digit; the other four agree, except when one stops at a master number.
- Your number for today. The console has no clock, so today's date would have to be entered.

## Order of work

1. A Python model of the sums, checked against the app's own code. Done 2026-12-22.
2. The date entry and the reveal on the console, with sound. Built 2026-12-22, build 0.1. Michael plays it and judges whether the reveal is fun before anything else is built.
3. The menu and the readings, a page at a time. Built 2026-12-22, build 0.2.
4. Two people compared, from two birth dates. Built 2026-12-22, build 0.4. By the app's rules the two Life Paths are added, and three pairs clash by tradition (1 and 8, 4 and 5, 3 and 7). The chart is the app's resonance scope: a wave for each person and one for both. As in the app there is no score. Each of the 66 pairs has a page of its own (`tools/pairs.py`), and so has each number a pair can make.
5. The name entry, the nine piles, a page each for the name, its vowels and its consonants (`tools/names.py`), and the five systems side by side. Built 2026-12-22, build 0.5.
6. Finding your way about: back from a friend to yourself, a name that is not lost, and the title for each new person. Built 2026-12-22, build 0.6. The audit's small things followed in build 0.7.
7. A second voice, dry. Built 2026-12-22, build 0.8.
8. Manual, box, labels and web page. Made 2026-12-22. Build 0.8 became version 1.0 the same day, with no change to the program.
9. The code for a phone, and the report page. Built 2026-12-24, version 1.1. The cartridge went from 32K to 64K for it. The dates and the name are scrambled in the link since version 1.2: three symbols from the clock go first, and each one after has the scrambled one before it and the one three before added, going round at 36. It keeps a link from being read at a glance, and is not a lock.
10. A page about how it works, behind down on the title, the same in every Fortune Machine, with a QR code behind it for the manual. Built 2026-12-28, version 1.3.

ASTRON would reuse the date entry, the bands and the reading screen: see `ideas/astron-2600.md` in the studio folder.

## Questions for Michael

1. The name on the cartridge: NUMERON, the same as the app, or something of its own?

Answered 2026-12-22: the readings sound like a fairground fortune machine, and the others can join it if there is room.
