# NUMERON for the Atari 2600: brief

Written 2026-12-22. `numeron-2600` is a working title for the folder. Michael has agreed to two small cartridges, this one first and ASTRON second. Everything marked *proposed* is open.

## What it is

A numerology toy. Enter a birth date and a name with the joystick, watch the digits collapse one step at a time, and read what the tradition says about the number left. It is a small relative of the [NUMERON app](https://numeron.retroverse.studio/).

The sums are digit sums, so the console does them itself. The meaning belongs to the tradition, not to prediction. The manual and the web page say so.

## What you do

1. **Enter a birth date**, then a name of up to 24 letters. The name can be skipped.
2. **Watch the reveal.** Each step of the sum is shown, with a sound for each. This is the part that has to be fun.
3. **See the nine bands.** One coloured band for each number, 1 to 9. Yours light up, each labelled with what it is.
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

- Nine bands of 8 rows are 72 rows, which leaves 8 for a heading.
- A row can have one colour and no more.
- Master numbers need a place of their own. One way: 11 lights the 2 band, 22 the 4 and 33 the 6, with a different flash.

Format: 3E, as in *Many Worlds*, with no processor in the cartridge.

## The title screen

Michael's idea, 2026-12-22: a carnival fortune teller. Built the same day: the machine itself, a tin fortune teller in a glass booth, with NUMERON on the sign above, a crystal ball with changing numbers in it, and the coin slot below. A row can have one colour, so the ball's rows glow with the moving rainbow and light the arms too. Fire drops the coin and goes to the date.

## The readings

Built 2026-12-22 for the Life Path: eleven numbers (33 cannot come from a date) by three cards by two pages of six lines, 66 pages in the voice of a fairground fortune machine. They are in `tools/fortune.py`. With the 78 pages for two people they pack to about 8K of the 32K.

Michael would like more than one voice. A second and a third, solemn and dry, would be under 4K each for one person's readings, and there is room for both. There is not room for the pairs in three voices as well.

## Controls

- Joystick and fire do everything. Every console switch used has an in-game way to do the same thing.
- Fire goes on. Holding fire goes back.
- Nothing is saved. Turning the console off forgets the name and the date.

## Later, perhaps

- The app's five systems side by side, once there are names. All five do the same sum on a birth date, so there is nothing to choose before then. On names, by the app's tables, only Chaldean can give a different digit; the other four agree, except when one stops at a master number.
- Your number for today. The console has no clock, so today's date would have to be entered.

## Order of work

1. A Python model of the sums, checked against the app's own code. Done 2026-12-22.
2. The date entry and the reveal on the console, with sound. Built 2026-12-22, build 0.1. Michael plays it and judges whether the reveal is fun before anything else is built.
3. The menu and the readings, a page at a time. Built 2026-12-22, build 0.2.
4. Two people compared, from two birth dates. Built 2026-12-22, build 0.4. By the app's rules the two Life Paths are added, and three pairs clash by tradition (1 and 8, 4 and 5, 3 and 7). The chart is the app's resonance scope: a wave for each person and one for both. As in the app there is no score. Each of the 66 pairs has a page of its own (`tools/pairs.py`), and so has each number a pair can make.
5. The name entry, then the five systems side by side, and the nine bands.
6. The other voices.
7. Manual, web page. The title screen was built early, 2026-12-22.

ASTRON would reuse the date entry, the bands and the reading screen: see `ideas/astron-2600.md` in the studio folder.

## Questions for Michael

1. The name on the cartridge: NUMERON, the same as the app, or something of its own?

Answered 2026-12-22: the readings sound like a fairground fortune machine, and the others can join it if there is room.
