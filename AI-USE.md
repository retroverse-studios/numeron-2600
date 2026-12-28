# How AI was used to make NUMERON for the Atari 2600

Some people in the Atari 2600 scene would rather not play or support work made with AI. This page is here so they can decide with the facts in front of them. It will be updated as the cartridge is built.

## Where the project is

Version 1.3, made on 2026-12-28: the title screen, a page about how it works, the date, the sums, the Life Path number, a menu, the fortunes in two voices, two people compared, the numbers in a name, and a QR code that opens the report on a phone. There is a manual, a box, cartridge labels and a web page.

## What generative AI models did

- **Design.** Wrote the brief, the journal and the README. Proposed the nine coloured bands, the digits collapsing on screen, the three readings on the joystick, and building this cartridge before ASTRON.

- **Code.** Wrote the program in assembly, and the Python that makes its pictures and words. The display and copying routines come from our *Many Worlds* and the studio's lab kit, which were also written with generative AI models.
- **The code for a phone.** Suggested it, wrote the routine that makes a QR code on the console, and wrote the web page that shows, saves and archives the reports.
- **Words.** Wrote the 66 pages of fortunes for one person, the same number again in a drier voice, 78 more for two, and 38 for names. What each number is said to mean, with its tarot card, planet and colour, comes from our NUMERON app, whose text was also written with generative AI models.
- **Art and sound.** Drew the title screen, the giant digits and the lettering as shapes in a script, and chose the colours and sounds.
- **Manual.** Wrote it, and looked up the history in it. Its sources are listed at the end.
- **Box and labels.** An image model painted the picture; [`art/README.md`](art/README.md) has the words it was given. A script, also written by a model, sets the lettering and the screen pictures.
- **Site.** Built the web page. Its browser player is the studio's wrapper round 6502.ts, an emulator by Christian Speckner (MIT), which AI did not make.
- **Trailer.** Made with [Trailerwright](https://github.com/retroverse-studios/trailerwright): models wrote the words and the shot list, painted the pictures between the recorded scenes, made the music and spoke the narration.
- **Tests.** Wrote the checks described below.

More than one model may be used as the work goes on.

## What I did

I brought the idea of numerology and astrology cartridges, from our apps NUMERON and ASTRON. I suggested the rows of colour, as in our *Many Worlds*, and two cartridges. I agreed to the plan in the brief. I asked for the readings a page at a time, a choice of systems and a comparison of two people, and I chose the voice of a fairground fortune machine. The title screen, with a carnival fortune teller and a coin to drop, was my idea. I asked for a manual with some background on numerology, a box and labels, and chose to keep the name. I asked whether a report could be got out of the cartridge, and said what the page should do with one: save it, list the others, delete them, and make an archive. I asked for a page about how it works in every Fortune Machine, the same in each, with a colour for each part, and for a code there that opens the manual on a phone. I asked for white words that tell you something and yellow ones for the stick and fire, the same on all five machines.

I am a long-time watcher of the 2600 scene who makes things with AI. I am not an expert on this machine.

## The song

*Drop a Coin*, the song on the game's page, is not in the cartridge. Generative AI models wrote its words, from the cartridge's manual and README, and made its music and singing. Michael Borck picked it by ear from three takes. [How the song was made](https://third-voice.retroverse.studio/making-of.html) is told in the Third Voice project, which keeps a song for each game.

## What AI did not make

Numerology itself, which is an old tradition with many authors. The picture's method comes from the 2600's programmers over many years: the kit's documents say where. The [Stella](https://stella-emu.github.io/) emulator and the [dasm](https://dasm-assembler.github.io/) assembler, which the build uses. The 6502.ts emulator on the web page, [pandoc](https://pandoc.org/), which reads the documents for the site, and the image model and the program that runs it.

## How the work is checked

- I will play it in Stella, in the browser, and from a Harmony cartridge on a real Atari 2600, early in the build and again when it is finished. I also have an UnoCart and a Wi-Fi cartridge and plan to test on those.
- I check the work by playing it. I do not review the code line by line; the automated checks below do that job.
- `make test` drives the cartridge with the joystick in a model of the console's processor. It enters 21 dates, watches the sums to the end, and compares the steps and the giant number on screen with a Python copy of the rules. It reads every page of every fortune off the screen, and compares the title screen dot for dot. It types 20 names with the joystick, which between them read all 38 pages for names, and checks the keyboard, the piles, the sums and the five systems. It matches all 66 pairs of numbers and checks the sum, the waves and both pages of each. It also checks every way back to your own menu and date, that the title returns after two minutes, that pressing buttons at random breaks nothing, and that every frame is 262 lines.
- `make test` also makes the code for a phone for over 130 dates, friends and names, and checks every square of it. It compares the web page's report with the Python on 2,000 made-up people: the sums, the words, the pairs and the names. It checks saving, deleting and archives too. It checks that the console, the Python and the page scramble a link in the same way. The codes are compared with those of a separate QR library, and pictures of the screen were read by two programs that read such codes.
- `make test-app` compares that Python copy with the NUMERON app's own code for every day from 1900 to 2099, and for about 20,000 made-up names in all five systems.
- `tests/test_ink.py` presses buttons at random, reads the small words off the screen, and checks the colour of each line against one rule. The same test is on all five machines.
- `tests/test_how.py` goes to the page about how it works and back 18 times, and compares it with its words, dot by dot and colour by colour. It compares the code for the manual square by square, and a program that reads QR codes reads it.

Mistakes may remain. If you find one, please [open an issue](https://github.com/retroverse-studios/numeron-2600/issues) or send a pull request.

## The project history

Commits made with a model's help carry a co-author line. Treat the whole project as made with AI help.

More of this kind of work is at [2600.retroverse.studio](https://2600.retroverse.studio/) and [worlds.retroverse.studio](https://worlds.retroverse.studio/), and the way of working is the subject of the book [*Design the Game, Direct the AI*](https://michael-borck.github.io/design-the-game-direct-ai/).
