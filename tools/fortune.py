"""The fortune machine's readings: three cards for each number, two pages a card.

Written new for the cartridge. What each number is said to mean, its tarot
card, its planet and its colour are the NUMERON app's
(packages/core/src/interpretations/numbers.ts).

A page is six lines of 24 cells, and an M or a W takes two (tools/font.py).
pages() wraps the text and refuses a page that is too long.
"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from font import cells  # noqa: E402

NUMBERS = (1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 22)       # every Life Path. 33 cannot come from a date
CARDS = ("LIGHT", "TRUTH", "SHADOW")
LINES, WIDTH = 6, 24

FORTUNE = {
    1: [("AH! A ONE. THE WHEELS SPIN FAST FOR YOU. YOU ARE THE SPARK BEFORE THE FIRE, FIRST THROUGH EVERY DOOR.",
         "OTHERS TALK. YOU START. PEOPLE FOLLOW YOU, SO DO LOOK BACK NOW AND THEN TO SEE WHO IS THERE."),
        ("ONE IS WHERE COUNTING BEGINS. THE CARD IS THE MAGICIAN, ALONE AT A TABLE WITH ALL THE TOOLS.",
         "THE SUN BELONGS TO YOU. SO DOES THE COLOUR RED. NO, YOU CANNOT TAKE THEM HOME."),
        ("THE LAMP FLICKERS... I SEE YOU CARRYING A PIANO UPSTAIRS AND SAYING, NO, NO, I AM FINE.",
         "ASK FOR HELP. SHARE THE CREDIT. EVEN A SPARK NEEDS SOMEONE TO BRING THE WOOD.")],
    2: [("A TWO! MY GEARS GO QUIET, FOR YOU LISTEN. YOU HEAR WHAT PEOPLE MEAN, NOT ONLY WHAT THEY SAY.",
         "YOU BUILD BRIDGES. TWO ENEMIES WILL SHARE A CAKE BECAUSE YOU CUT IT FAIRLY."),
        ("TWO IS THE FIRST PAIR: DAY AND NIGHT, YOU AND ME. THE CARD IS THE HIGH PRIESTESS, WHO KNOWS AND WAITS.",
         "THE MOON IS YOURS, AND THE COLOUR ORANGE. TOGETHER THEY LOOK LIKE A VERY GOOD CHEESE."),
        ("I SEE A MENU. I SEE YOU READING IT. I SEE THE WAITER GOING HOME. YOU STILL SAY, I DO NOT MIND.",
         "YOU MAY MIND. SAY WHAT YOU WANT, OUT LOUD, ONCE A DAY. THE SKY WILL STAY UP.")],
    3: [("THREE! THE BELLS RING! YOU ARE THE ONE WHO SINGS IN THE QUEUE, AND SOON THE QUEUE SINGS TOO.",
         "WORDS, PAINT, MUSIC, PIE: YOU MAKE THINGS, AND THE JOY GETS ON EVERYONE NEARBY."),
        ("ONE AND TWO MET, AND MADE THREE. THE CARD IS THE EMPRESS, IN A GARDEN WHERE EVERYTHING GROWS.",
         "JUPITER IS YOURS, THE BIGGEST PLANET THERE IS. OF COURSE IT IS. YOUR COLOUR IS YELLOW."),
        ("I SEE NINE HALF-KNITTED SCARVES. I SEE A TENTH, JUST BEGUN, IN A MUCH BETTER GREEN.",
         "FINISH ONE. THEN SIT IN A QUIET ROOM WITH NOBODY CLAPPING. IT IS NICER THAN IT SOUNDS.")],
    4: [("FOUR. CLUNK! A GOOD SOLID SOUND. YOU BUILD THINGS THAT STAY UP, AND YOU KEEP THE RECEIPT.",
         "WHEN THE STORM COMES, THEY WILL ALL RUN TO YOUR HOUSE. YOU WILL HAVE SOUP READY."),
        ("FOUR WALLS, FOUR SEASONS, FOUR LEGS ON A CHAIR. THE CARD IS THE EMPEROR, WHO SITS UP STRAIGHT.",
         "YOUR PLANET IS URANUS. THIS MACHINE HAS HEARD ALL THE JOKES. YOUR COLOUR IS GREEN."),
        ("I SEE A PLAN. I SEE A PLAN FOR THE PLAN. I SEE THE DISHES STACKED WRONG, AND YOU, WATCHING.",
         "THERE ARE TWO RIGHT WAYS TO DO MOST THINGS. LET THE OTHER ONE HAPPEN. BREATHE.")],
    5: [("FIVE! HOLD ON TO YOUR HAT! YOU TAKE THE ROAD WITH NO SIGN ON IT, AND COME BACK WITH A STORY.",
         "YOU CAN TALK TO ANYONE, EAT ANYTHING, AND PACK IN FOUR MINUTES."),
        ("FIVE SITS IN THE MIDDLE OF THE NINE, WHERE THINGS TIP OVER. THE CARD IS THE HIEROPHANT.",
         "THAT ONE LEARNED EVERY RULE, AND KNOWS WHICH TO BREAK. MERCURY IS YOURS, AND BLUE."),
        ("I SEE A SUITCASE BY THE DOOR. IT IS ALWAYS BY THE DOOR. WHAT ARE YOU RUNNING FROM, TRAVELLER?",
         "STAY FOR THE SECOND CUP OF TEA. THE GOOD PART OFTEN COMES AFTER THE DULL PART.")],
    6: [("SIX. THE MACHINE FEELS WARM. YOU LOOK AFTER PEOPLE, AND FOR YOU LOVE IS A THING YOU DO.",
         "YOUR NUMBER IS THE HONEYCOMB: STRONG, PRETTY, AND FULL OF SOMETHING SWEET."),
        ("SIX IS A PERFECT NUMBER: 1, 2 AND 3 DIVIDE IT, AND 1+2+3 MAKES IT. EVEN I AM IMPRESSED.",
         "THE CARD IS THE LOVERS, WHICH IS ABOUT CHOOSING WELL. VENUS IS YOURS, AND INDIGO."),
        ("I SEE YOU HELPING. I SEE THEM NOT ASKING. I SEE YOU COUNTING THE THANK-YOUS.",
         "PUT DOWN THE CASSEROLE. LET SOMEONE MAKE YOU A CUP OF TEA, EVEN IF THEY MAKE IT BADLY.")],
    7: [("SEVEN... THE CURTAIN MOVES BY ITSELF. YOU LOOK UNDER THINGS TO FIND WHAT IS TRUE.",
         "YOU THINK BEST ALONE. THE QUESTION PLEASES YOU MORE THAN THE ANSWER. ASK ANOTHER."),
        ("SEVEN DAYS. SEVEN NOTES. SEVEN LIGHTS THAT WANDER THE OLD SKY. THE CARD IS THE CHARIOT.",
         "BUT YOU DRIVE IT INWARD, WITH NO MAP AND NO RADIO. NEPTUNE IS YOURS, AND VIOLET."),
        ("I SEE A TALL TOWER. I SEE YOU AT THE TOP, READING A BOOK ABOUT PARTIES.",
         "COME DOWN. SOME THINGS CANNOT BE WORKED OUT. THEY MUST BE DANCED, BADLY, WITH OTHERS.")],
    8: [("EIGHT! THE COIN BOX RATTLES! YOU KNOW WHAT THINGS COST, AND HOW TO GET THEM DONE BY FRIDAY.",
         "TURN YOUR NUMBER ON ITS SIDE AND IT GOES ROUND FOR EVER. SO MAY THE THINGS YOU BUILD."),
        ("TWO BY TWO BY TWO IS EIGHT: A CUBE, A REAL BOX. THE CARD IS STRENGTH, WHICH IS MOSTLY PATIENCE.",
         "SATURN IS YOURS, RINGS AND ALL. YOUR COLOUR IS PINK. THIS MACHINE DID NOT CHOOSE IT."),
        ("I SEE A DESK. I SEE THE MOON. THEY SHOULD NOT BE IN THE SAME PICTURE SO OFTEN.",
         "PEOPLE ARE NOT SUMS. TAKE AN AFTERNOON OFF AND DO NOT MEASURE HOW WELL IT WENT.")],
    9: [("NINE. THE MACHINE TAKES OFF ITS HAT. YOU HAVE ROOM IN YOUR HEART FOR THE WHOLE QUEUE.",
         "YOU GIVE, AND FORGET YOU GAVE. SOMEWHERE A STRANGER STILL HAS YOUR UMBRELLA, AND SMILES."),
        ("NINE HIDES. ADD 9 TO A NUMBER, ADD UP THE DIGITS, AND THE 9 HAS GONE. TRY IT.",
         "THE CARD IS THE HERMIT, ON A HILL WITH A LANTERN. MARS IS YOURS, AND GOLD."),
        ("I SEE YOU SAVING THE WORLD. I SEE YOUR FRIEND, WAITING, WITH TWO CINEMA TICKETS.",
         "THE WORLD WILL KEEP UNTIL MORNING. GO. AND EAT SOMETHING. YOU FORGOT LUNCH.")],
    11: [("ELEVEN! A MASTER NUMBER! THE LAMPS BLAZE! YOU FEEL THE RAIN BEFORE THE CLOUD DOES.",
          "IDEAS ARRIVE UNINVITED AND SIT DOWN. LET THEM STAY. ONE IN TEN IS A MARVEL."),
         ("ELEVEN IS ONE BESIDE ONE: YOU AND A MIRROR. IT IS ALSO A TWO, STRUCK LIKE A BELL.",
          "THE CARD IS JUSTICE, WITH HER SCALES. PLUTO IS YOURS, PLANET OR NOT, AND SILVER."),
         ("I SEE YOU AWAKE AT THREE IN THE MORNING, BEING SPECIAL. IT LOOKS TIRING.",
          "NOT EVERY FEELING IS A MESSAGE. SOME ARE ONLY SUPPER. WRITE IT DOWN AND SLEEP.")],
    22: [("TWENTY-TWO! MY RAREST CARD! YOU DREAM IN BRIDGES, AND THEN YOU GO AND BUILD ONE.",
          "A FOUR BUILDS A HOUSE. YOU BUILD THE TOWN, THE CLOCK TOWER AND THE BANDSTAND."),
         ("TWO AND TWO ARE FOUR, THE BUILDER. BUT A MASTER NUMBER STOPS EARLY, AND KEEPS ITS SIZE.",
          "THE CARD IS THE FOOL, WHO HAS SEEN IT ALL AND STARTS AGAIN. VULCAN IS YOURS, AND WHITE."),
         ("I SEE A GREAT PLAN ON THE WALL. I SEE DUST ON IT. IT WAS NEVER QUITE PERFECT, WAS IT?",
          "DIG ONE HOLE. PUT ONE BRICK IN IT. EVEN A WONDER OF THE WORLD HAD A FIRST TUESDAY.")],
}


def wrap(text):
    """The lines of a page, as the reader sees them."""
    out = [""]
    for word in text.split():
        longer = (out[-1] + " " + word).strip()
        if len(cells(longer)) <= WIDTH:
            out[-1] = longer
        else:
            out.append(word)
    assert len(out) <= LINES and all(len(cells(x)) <= WIDTH for x in out), (len(out), text)
    return out + [""] * (LINES - len(out))


def pages(voice=FORTUNE):
    """Every page in the cartridge's order: by number, then card, then page."""
    return [wrap(p) for n in NUMBERS for card in voice[n] for p in card]


# ---------------------------------------------------------------- packing
# A byte under 96 is a character. From 96 it is a pair of them, from a table
# of the 160 most useful pairs. 0 ends a line.
def pack(lines):
    """(the pairs, each line's bytes) for a list of lines of cells."""
    lines = [[ord(c) for c in x] for x in lines]
    pairs = []
    for code in range(96, 256):
        count = {}
        for x in lines:
            i = 0
            while i < len(x) - 1:
                p = (x[i], x[i + 1])
                if max(p) < 96:
                    count[p] = count.get(p, 0) + 1
                    i += p[0] == p[1]                   # three in a row are one pair
                i += 1
        best = max(count, key=lambda p: (count[p], p))
        pairs.append(best)
        for k, x in enumerate(lines):
            out, i = [], 0
            while i < len(x):
                if tuple(x[i:i + 2]) == best:
                    out.append(code)
                    i += 2
                else:
                    out.append(x[i])
                    i += 1
            lines[k] = out
    return pairs, [x + [0] for x in lines]


if __name__ == "__main__":
    ps = pages()
    pairs, packed = pack([cells(x) for p in ps for x in p])
    print(len(ps), "pages,", sum(len(x) for x in packed), "bytes packed, from",
          sum(len(cells(x)) + 1 for p in ps for x in p), "; longest line", max(map(len, packed)) - 1, "bytes")
    print("\n\n".join("\n".join(p) for p in ps[:4]))
