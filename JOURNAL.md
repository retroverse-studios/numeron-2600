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

**His answer.** Michael: "This looks pretty good. Is it possible to select the system? Hold fire for options or something (I think NUMERON had five systems). And is it possible to have a personality report option, where we can scroll a page at a time? Or is this coming, and perhaps a compatibility chart or something?"

**Came back.** Yes to all, but the systems must wait for names. The app does the same sum on a birth date in all five, so a setting would change nothing yet. The model also found that on names four of the app's five agree but for master numbers, and suggested showing all five side by side in place of a setting. Holding fire was already the way back to the date, so the options became a menu after the answer.

**Decided.** "Let's go with fortune machine (I would like all, but I assume that becomes a cart size)." It does not: a voice packs to under 4K, and three fit. He asked for left and right, or up and down, to read a page at a time.

**Build 0.2, the same day.** The menu, and 66 pages of fortunes.

- The report is a second part of the program in its own slice, because the first was full.
- Down runs on through all six pages; left and right jump between LIGHT, TRUTH and SHADOW.
- The words are packed by giving the 160 commonest pairs of letters a byte each: 5.9K became 3.6K.
- The tests found a real fault. For half a frame after the answer the new part drew before it had set itself up, and smudged the picture for most dates.

**Waiting for Michael.** Is the fortune machine funny, and are the pages the right length?

**The title screen.** Michael: "I think the carnival fortune teller will make for a great title screen image, by the way." The model proposed drawing the machine itself: a tin fortune teller in a glass booth, hands over a glowing crystal ball. He said "sure, why not", and while it was being drawn added: "Press fire to deposit coin or something."

**Build 0.3, the same day.** The title screen, with FIRE: DROP A COIN.

- The eyes look about and blink, and the number in the ball changes each second. Fire turns the coin on its edge and drops it in, and the ball flashes.
- The tests compared the screen dot for dot and found a stray dot: looking left, an eye slid out of the strip that is redrawn.
- The name on the sign was too cramped to read at first. The letters were spread out and the ornaments beside them removed.

**His answer.** Michael: "Looks good, not too scary, friendly. Start on comparing two people."

**Build 0.4, the same day.** MATCH WITH A FRIEND.

- The friend's date gets the same reveal. Then the two numbers are added, counting up a note at a time, until one number is left.
- For the chart the model used the app's own resonance scope: each number is a wave with that many cycles across the screen. Rows of colour suit it: yours is gold, your friend's is blue, and the two together are green, red if the pair clashes, or a rainbow if they are the same. Each wave hums a note while it draws. The app gives no score, on purpose, and neither does the cartridge.
- Every pair has a page of its own, 66 of them, so two friends rarely read the same words twice.
- The tests cover every pair. They became slow, so the pair tests jump over the drawing of the picture, which always takes the same time, and check that the jump lands in the right place.

**Waiting for Michael.** The sound of the two notes, and whether the pairs are funny.

**Names.** Michael: "Let's do names."

**Build 0.5, the same day.** NUMBERS IN MY NAME.

- The letters are worth 1 to 9 and then start again, so the keyboard has nine to a row. Every letter stands over its own number, and the letters fall on nine piles under those columns. The piles took the place of the nine coloured bands in the brief.
- Each number has a note, the same ones as in the match, so every name plays its own tune.
- The name has a page, and so have its vowels and its consonants, called the HEART and the FACE. The app calls them Expression, Soul Urge and Personality. A name with no vowels gets a page that says so.
- The five systems are a screen, not a setting. For names in our letters the app has three different tables among the five, and Chaldean is the one that goes by sound.
- The first menu now has five choices and shows four at a time.
- It ran 1.3K over its slice and was split in two. The part both halves need is assembled in each, at the same addresses.
- The tests found a crash: ANOTHER NAME jumped to code that is only in the other half.
- There is now room for one more voice, not two.

**Waiting for Michael.** Is typing a name with the stick quick enough, and do the names make good tunes?

**The audit, the same day.** Michael asked for an audit of the game, and suggestions. The model found no crashes and no wrong sums. The faults were in finding your way about. He said yes to four changes.

**Build 0.6, the same day.** Finding your way about.

- After a match, the menu's last choice is BACK TO ME, with your own number, fortune and date. Before, the friend's date had replaced yours.
- Holding fire goes back to your menu from anywhere in a match, and the friend's date says so on screen. Before, only RESET and SELECT got out of that screen.
- Holding fire on the keyboard goes back to the menu and keeps the name.
- ANOTHER DATE became SOMEONE ELSE'S TURN, which goes back to the fortune teller for another coin. So do two minutes with nothing touched. The next person's date starts from 1 JAN 1980.
- The tests found two faults in the new code. Holding fire on the keyboard first typed one more letter, and holding it at the name's answer lost the name. Now each key press notes how long the name was before it.
- The kit's fixed slice has 2 bytes left.

**Waiting for Michael.** Is two minutes the right wait?

**Build 0.7, the same day.** The small things from the audit. Michael said yes to doing them before another voice.

- An arrow beside the menu shows that there is a fifth choice.
- The friend's answer says YOUR FRIEND, where it used to look the same as yours.
- A name's answer shows the name itself, in place of YOUR NAME. A name of more than 12 letters moves along the line. On the keyboard a long name still shows only its end.
- Two numbers that clash glow red about once a second. The flicker was over seven times a second.
- An apostrophe, in EACH OTHER'S SENTENCES.

**Build 0.8, the same day.** A second voice. There was room for one more, and the model suggested dry over solemn, as the bigger contrast with the fairground machine. Michael said yes.

- It is a choice on the menu, TELL ME STRAIGHT, under TELL MY FORTUNE. A setting would have been easy to miss.
- The same 66 pages, cards, planets and colours, told by someone who has read a great many of these. For a five: YOU GET BORED EASILY, SO THIS WILL BE SHORT.
- The menu now has six choices, and an arrow at each end when there is more that way.
- About 1K is left for words. The pairs and the names stay in the fairground voice.

**Waiting for Michael.** Is the dry voice funny, and which pages are not?

**The manual, the box and the page, the same day.** Michael asked for a manual with some background on numerology, box art and a cartridge label, and what to call it. The model suggested keeping NUMERON, to match the app and to pair with ASTRON. "Okay, let's keep the name, so how do we push to GitHub?" Then: "What about the landing page?"

- The painting took two tries: see [`art/README.md`](art/README.md).
- The history is less old than it is often said to be. The model found no good evidence for a Babylonian origin of the "Chaldean" system, which our app states as fact, so the manual says that.
- The app already has `numeron.retroverse.studio`, so the cartridge lives at `numeron-2600.retroverse.studio`.

**Version 1.0, the same day.** The page went live and the cartridge got a card on the studio's 2600 page. The model offered to call it 1.0 when Michael was happy with how it plays. "Happy with it." Version 1.0 is build 0.8 unchanged, byte for byte.

## 2026-12-23, the trailer

Made with Trailerwright from the cartridge itself. It tells the fortune of 14 July 1987, spells ADA, and matches with a friend. The paintings, music and voice were made with generative AI models. It sits above the box painting on the page.

## 2026-12-24, a code for a phone

While ASTRON was being made, Michael asked whether a report could be got out of a cartridge. A QR code was one answer: "QR code is perfect solution, let's add that to both." It opens the Atari cartridge's own site, where the page does the cartridge's sums again and keeps a shelf of saved reports. ASTRON had it first; [its journal](https://astron-2600.retroverse.studio/journal.html) has how it began.

**Version 1.1.** SEND TO MY PHONE is the seventh choice in the menu.

- The code here is one size larger than ASTRON's, 33 squares across, because it carries a name of up to 24 letters as well as two dates.
- It would not fit. The cartridge had about 1K left for words and two bytes free in the part that is always in view. It is 64K now, and version 1.0 stays as a 32K download.
- Every square was right on the first run. The timing took longer: one frame in some hundreds was a line too long. The tests now time each piece of the work, and the slowest was cut in two. ASTRON had the same slip and was corrected the same day.
- One test expected only your own date after backing out of a match. The match had already been made by then, so the friend belonged in the code. The test was wrong.
- To be tried with a phone: a television, and a console.

## 2026-12-24: a song

*Drop a Coin*, a fairground waltz, is on the page, with a **Listen to the song** button near the top. Generative AI models wrote the words from this project's own documents and made the music and singing, and Michael picked it by ear from three takes. It belongs to [Third Voice](https://third-voice.retroverse.studio/). It is not on the cartridge.

## 2026-12-25: links between the two

Michael tried the QR code and it worked. He asked for a quiet link from the report page to the NUMERON app, which does much more, and one from the app's page back to this cartridge. Both are at the bottom of their pages.

**On to the big one (2026-12-26).** Michael wanted people to be able to stay with the Atari reading or take the same one to the full version. The reading page has a button for it now, See the full reading, and nothing has to be typed twice. The app opens the whole profile if there is a name, and asks for one if there is not.

**Privacy first (2026-12-27).** Michael asked for this to be said clearly: private, and share it if you want to. The reading page, the front page and the manual now say that no server gets the reading, and why. The reading page has a button to copy the link.

**Version 1.2 (2026-12-27): the link is scrambled.** Michael asked if the link could be made harder for others to read: "Just some attempt at privacy, 6507 no super powerful but still." 

- The console takes three symbols from its clock, puts them first, and mixes each digit and letter with the ones before it. The same birthday makes a different link each time. The page undoes it, so whoever has the link can still open it, and the site says so.
- A PIN would have been a real lock of a sort, but a short one can be guessed in moments. It was left out.
- A switch to turn the code off was thought about too. The code is only drawn when somebody asks for it, so there is nothing to turn off.
- Nobody had the cartridge yet, so links from version 1.1 are not read any more.
- The page takes the reading out of the address bar, and the lettering comes from this site now, not from Google.

**Version 1.3 (2026-12-28): how it works.** Michael asked for a short page on how it works in every Fortune Machine, all alike, with a colour for each part. ESPERON had it first. Down on the title opens it: what you do in yellow, what it does in blue, what it is for in green.

- The cartridge only ever said which button to press. It never said what the machine was doing, or what to do with the answer.
- The first try brought the fortune teller back in pieces, eyes and a coin slot in the dark, because the title has to be entered through the program's first room. The test had not looked at the title afterwards. It does now.
- The words on the counter have room for 20 letters, and an M or a W counts as two. DOWN: HOW IT WORKS was one too many, so it has no space after the colon.
- **The manual, on your phone.** Michael asked if the page could have a code for the manual, for somebody at an emulator with a phone beside them. Down again draws it. The address never changes, so the finished squares are in the cartridge and the console works nothing out.

**White tells, yellow does, 2026-12-28.** Michael asked if the two lines of words could follow a standard: white for information, yellow for the stick and fire. There was none. So all five Fortune Machines have one rule now, in `tools/ink.py`, and one test for it.

- The help was grey, and the fortune was the yellow of a button. Now the help is yellow, LIGHT is a darker gold, and the names and answers in large letters are white. The first slice had no bytes left. Shorter code for the blinking lines and the four sums paid for it.
- The new test found an older fault. If the top line changed over while a line of the menu was half drawn, the left half of the old heading stayed there for two seconds: UP, DOWN,NEXT? A line that is asked for now starts again from its left half.

**2026-12-30, for fun.** Michael wanted to be sure that people know these are for fun. The manual and the web pages said so, and the cartridge did not. He asked for it to be done the same way in all seven. Under WHAT IT IS FOR, the page behind DOWN said "A NUMBER IS A CHARACTER. IS THIS ONE LIKE YOU?" It starts with FUN. IT IS NOT SCIENCE. now. The web page has a part called "What this is", in the same words as the others, where it had one line at the foot.

**A link to the book, 2026-12-31.** Michael asked whether the books for beginners were with the cartridges, the bigger web versions, or both. This one was only with the bigger NUMERON, so the cartridge's page links to it now.
