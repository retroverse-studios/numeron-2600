# Journal

What was asked, what came back, what was turned down and why, in the order it happened. Newest at the bottom. In quotations only spelling and slips are changed. "The model" is the generative AI model in the session. This is the raw material for a `MAKING-OF.md` later. The full record of each session is kept on Michael's machine in `journal-raw/`, which is not in git.

## 2026-12-22, session 1: two apps, two cartridges

**The question.** Michael asked: "Look at projects ASTRON and NUMERON. Do you think we could offer simple astrology and numerology programs for the Atari 2600? Perhaps based on the Atari lab kit, or perhaps ignore that and do something like Many Worlds, where we get rows of colour. Thoughts, two new cart projects?"

**Came back.** Yes to two cartridges with a shared engine. *Many Worlds* is itself built on the lab kit, so its display is the place to start. NUMERON first, because its sums are easy and it would prove the date entry, the bands and the reading screens that ASTRON needs too.

The model proposed nine coloured bands for NUMERON and twelve for ASTRON, one for each sign, in place of a round chart wheel. It warned that both are more toys than games, so the reveal has to carry the fun, and that rewriting the readings for 24 letters a line is probably the biggest job.

**Decided.** Michael said yes to this folder with a brief and a journal, and to a short ASTRON note in the studio's `ideas/` folder.

**Open.** The name on the cartridge, and the tone of the readings.

**Build 0.1, the same day.** Michael said yes to building the first piece: the date, and the digits collapsing, with sound. The model started from the display of *Many Worlds*, in scanlines, which do not flicker.

- The day, the month and the year are added up in turn, each in its own colour, counting up a note at a time under giant digits. When a total has two digits the picture shuts to a line, like an old television switching off, and opens on the next sum.
- The month is a word, so nobody has to guess whether the day or the month comes first.
- The first version ran 192 bytes over its 2K slice. The sounds moved to the kit's fixed slice.
- The first version also drew a lone small digit off-centre above the giant one, for a day or month of one digit. It went.
- The first test run failed most of its dates. The fault was in the test: 0 and O are the same shape in the big letters.

**Waiting for Michael.** Is the reveal fun, and is it the right length? The longest in the tests takes 25 seconds if fire is not pressed.
