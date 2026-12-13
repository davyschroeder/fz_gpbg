"""The pictures and texts of the game. tools/make_data.py turns them into gpbg_data.h (Flipper) and the data
block in web/gpbg.js (browser), so both versions always show the same thing.

A picture is a list of rows. '.' = nothing, 'X' = dark pixel, 'o' = lit pixel (cut out of what is under it).
Guinea pig pictures also use r, m and h: the coat on the rump, the middle and the head, filled per guinea pig
(see PIGS), and e: the eye, lit on a dark head and dark on a light one.
"""

# ---------------------------------------------------------------- board pieces, 8x8 (L) and 6x6 (S)
L = {
    'boulder': ["..XXXX..", ".XX.XXX.", "XX.XXXXX", "X.XXXXXX", "XXXXXXXX", "XXXXXXXX", ".XXXXXX.", "..XXXX.."],
    'boulder_goal': ["..XXXX..", ".XXXXXX.", "XXX..XXX", "XX.XX.XX", "XX.XX.XX", "XXX..XXX", ".XXXXXX.", "..XXXX.."],
    'goal': ["........", ".XX..XX.", ".X....X.", "........", "........", ".X....X.", ".XX..XX.", "........"],
    'carrot': [".....X.X", "......X.", "...XXX.X", "..XXXXX.", ".XXXXX..", ".XXXX...", "XXXX....", "XX......"],
    'lettuce': ["..XXXX..", ".X.XX.X.", "X.X..X.X", "XX.XX.XX", "X.X..X.X", "X..XX..X", ".X....X.", "..XXXX.."],
    'pepper': ["....X...", "...XX...", ".XXXXXX.", "XX.XX.XX", "XX.XX.XX", "XX.XX.XX", "XXXXXXXX", ".XX..XX."],
    'water': ["....X...", "....X...", "...XXX..", "...X.X..", "..X...X.", "..X.X.X.", "..XX..X.", "...XXX.."],
    'gem': ["........", "..XXXX..", ".X.XX.X.", "XXXXXXXX", ".X.XX.X.", "..X..X..", "...XX...", "........"],
    'cat': ["X......X", "X......X", "X......X", "XX....XX", ".XXXXXX.", "...XX...", "...XX...", ".XXXXXX."],
    'cat_on': ["..XXXX..", ".XX.XXX.", "XX.XXXXX", "XXXXXXXX", "XXXXXXXX", ".XXXXXX.", "...XX...", ".XXXXXX."],
    'button': ["........", ".XXXXXX.", ".X....X.", ".X.XX.X.", ".X.XX.X.", ".X....X.", ".XXXXXX.", "........"],
    'shadow': ["..XX.X..", ".X....X.", "X.......", ".......X", "X.......", ".......X", ".X....X.", "..X.XX.."],
    'pig_a': ["........", ".....XX.", ".XXXXXX.", "XrrmmhhX", "XrrmmheX", "XrrmmhhX", ".XXXXXX.", ".X.X.X.."],
    'pig_b': ["........", ".....XX.", ".XXXXXX.", "XrrmmhhX", "XrrmmheX", "XrrmmhhX", ".XXXXXX.", "..X.X.X."],
    'frog': ["........", ".XX..XX.", "XoXXXXoX", "XXXXXXXX", ".XXXXXX.", "XX.XX.XX", "X.X..X.X", "........"],
    'crab': ["X......X", "XX....XX", ".X.XX.X.", ".XXXXXX.", "XXoXXoXX", ".XXXXXX.", "X.X..X.X", "........"],
    'scarab': ["..X..X..", "...XX...", ".XXXXXX.", "X.XXXX.X", ".XXooXX.", "XXXooXXX", ".XXXXXX.", "X.X..X.X"],
    'icebeetle': [".X....X.", "..XXXX..", "XXXooXXX", ".XoXXoX.", "XXXooXXX", ".XoXXoX.", "..XXXX..", ".X....X."],
    'jewel': ["...XX...", "X.XXXX.X", ".XXooXX.", "XXoXXoXX", ".XXooXX.", "X.XXXX.X", "...XX...", "........"],
}
S = {
    'boulder': [".XXXX.", "XX.XXX", "X.XXXX", "XXXXXX", "XXXXXX", ".XXXX."],
    'boulder_goal': [".XXXX.", "XXXXXX", "XX..XX", "XX..XX", "XXXXXX", ".XXXX."],
    'goal': ["XX..XX", "X....X", "......", "......", "X....X", "XX..XX"],
    'carrot': ["....X.", "...X.X", "..XXX.", ".XXX..", "XXX...", "X....."],
    'lettuce': [".XXXX.", "X.XX.X", "XX..XX", "X.XX.X", "X....X", ".XXXX."],
    'pepper': ["..XX..", ".XXXX.", "X.XX.X", "X.XX.X", "XXXXXX", ".X..X."],
    'water': ["..X...", "..X...", ".XXX..", "X...X.", "X.X.X.", ".XXX.."],
    'gem': ["......", ".XXXX.", "X.XX.X", ".XXXX.", "..XX..", "......"],
    'cat': ["X....X", "X....X", "XX..XX", ".XXXX.", "..XX..", ".XXXX."],
    'cat_on': [".XXXX.", "XX.XXX", "XXXXXX", ".XXXX.", "..XX..", ".XXXX."],
    'button': ["......", ".XXXX.", ".X..X.", ".X..X.", ".XXXX.", "......"],
    'shadow': ["..XX..", ".X..X.", "X.....", ".....X", ".X..X.", "..XX.."],
    'pig_a': ["....X.", ".XXXX.", "XrmhhX", "XrmheX", ".XXXX.", ".X.X.."],
    'pig_b': ["....X.", ".XXXX.", "XrmhhX", "XrmheX", ".XXXX.", "..X.X."],
    'frog': [".X..X.", "XXXXXX", "XoXXoX", ".XXXX.", "XX..XX", "......"],
    'crab': ["X....X", "X.XX.X", ".XXXX.", "XoXXoX", ".XXXX.", "X.XX.X"],
    'scarab': [".X..X.", "..XX..", "XXXXXX", ".XooX.", "XXXXXX", ".X..X."],
    'icebeetle': ["X.XX.X", ".XXXX.", "XXooXX", "XXooXX", ".XXXX.", "X.XX.X"],
    'jewel': ["..XX..", "XXXXXX", ".XooX.", ".XooX.", "XXXXXX", "..XX.."],
}
BOARD_ORDER = ['boulder', 'boulder_goal', 'goal', 'carrot', 'lettuce', 'pepper', 'water', 'gem', 'cat', 'cat_on',
               'button', 'shadow', 'pig_a', 'pig_b', 'frog', 'crab', 'scarab', 'icebeetle', 'jewel']

# ---------------------------------------------------------------- small symbols
MISC = {
    'star': ["...X...", "...X...", "XXXXXXX", ".XXXXX.", "..XXX..", ".XX.XX.", ".X...X."],
    'star0': ["...X...", "...X...", "XXX.XXX", ".X...X.", "..X.X..", ".X.X.X.", ".X...X."],
    'ministar': ["..X..", "XXXXX", ".XXX.", ".X.X.", "....."],
    'ministar0': ["..X..", "XX.XX", ".X.X.", ".X.X.", "....."],
    'lock': [".XXX.", "X...X", "X...X", "XXXXX", "XX.XX", "XX.XX", "XXXXX"],
    'heart': [".X.X.", "XXXXX", "XXXXX", ".XXX.", "..X.."],
    'heart0': [".X.X.", "X.X.X", "X...X", ".X.X.", "..X.."],
    'skull': ["..XXX..", ".XXXXX.", ".X.X.X.", ".XXXXX.", "..X.X..", ".X.X.X.", "......."],
    'arrow_l': ["..X", ".XX", "XXX", ".XX", "..X"],
    'arrow_r': ["X..", "XX.", "XXX", "XX.", "X.."],
    'snow': ["X.X.X", ".XXX.", "XX.XX", ".XXX.", "X.X.X"],
    'cage': ["XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX", "XoXoooXoooXoooXoooXoooXoooXoooXooX"],
    'bigboulder': ["....XXXXXX....", "..XXXX..XXXX..", ".XXX.XXXXXXXX.", ".XX.XXXXXXXXX.", "XX.XXXXXXXXXXX", "XX.XXXXXXXXXXX",
                   "X.XXXXXXXXXXXX", "XXXXXXXXXXXXXX", "XXXXXXXXXXXXXX", "XXXXXXXXXXXX.X", ".XXXXXXXXXX.X.", ".XXXXXXXXXXXX.",
                   "..XXXXXXXXXX..", "....XXXXXX...."],
}

# ---------------------------------------------------------------- the guinea pigs
# The big guinea pig, looking right (30x16).
PIG_BIG = [
    "......................XX......",
    ".....XXXXXXXXXXXXXX..XhhX.....",
    "...XXrrrrrrmmmmmmmhXXXhhX.....",
    "..XrrrrrrrrmmmmmmmhhhhhhXXX...",
    ".XrrrrrrrrrmmmmmmmhhhhhhhhhX..",
    ".XrrrrrrrrrmmmmmmmhhhhhhhhhhX.",
    "XrrrrrrrrrrmmmmmmmhhhhhheehhX.",
    "XrrrrrrrrrrmmmmmmmhhhhhheehhhX",
    "XrrrrrrrrrrmmmmmmmhhhhhhhhhhXX",
    "XrrrrrrrrrrmmmmmmmhhhhhhhhhhhX",
    "XrrrrrrrrrrmmmmmmmhhhhhhhhhXX.",
    ".XrrrrrrrrrmmmmmmmhhhhhhhXX...",
    ".XrrrrrrrrrmmmmmmmhhhhhXX.....",
    "..XXrrrrrrrmmmmmmmhhXXX.......",
    "....XXXXXXXXXXXXXXXXX.........",
    "....XX..XX......XX..XX........",
]
# name, coat (rump, middle, head: 0 light, 1 dark, 2 in between), extra pixels on the big picture (x, y, 'X' or 'o'),
# long hair (the feet row of the small pictures becomes a fringe)
PIGS = [
    {'name': 'YZMA', 'coat': (0, 2, 1), 'long': False,
     'extra': [(19, 0, 'X'), (20, 0, 'X'), (18, 1, 'X'), (26, 4, 'o'), (26, 5, 'o'), (27, 5, 'o'), (26, 6, 'o'), (27, 6, 'o'),
               (27, 7, 'o'), (28, 7, 'o'), (26, 3, 'o')],
     'about': "FEARLESS AND CURIOUS. SNIFFS AT EVERYTHING.",
     'skill': "TRAIL SNIFFER", 'skilltext': "VEGETABLES AND TREASURES SPARKLE.",
     'lines': ["YZMA PICKS UP THE TRAIL...", "YZMA SMELLS SOMETHING TASTY!", "YZMA TILTS HER HEAD, CURIOUS.", "YZMA SCOUTS THE GARDEN."]},
    {'name': 'CHICHA', 'coat': (0, 0, 0), 'long': False,
     'extra': [(22, 1, 'X'), (23, 1, 'X'), (22, 2, 'X'), (23, 2, 'X'), (27, 8, 'X'), (27, 9, 'X'), (28, 9, 'X'), (26, 10, 'X'),
               (26, 9, 'X')],
     'about': "PLAYFUL AND QUICK. POPCORNS WITH JOY.",
     'skill': "POPCORN", 'skilltext': "THE QUICKEST STEPS OF ALL.",
     'lines': ["CHICHA POPCORNS WITH JOY!", "CHICHA HAS THE ZOOMIES!", "CHICHA DOES A HAPPY SPIN.", "CHICHA BOUNCES WITH IMPATIENCE."]},
    {'name': 'KRONK', 'coat': (2, 0, 2), 'long': False,
     'extra': [(21, 4, 'o'), (22, 4, 'o'), (21, 5, 'o'), (22, 5, 'o'), (20, 4, 'o')],
     'about': "SLY, AND WALKS LIKE THE BOSS.",
     'skill': "BOSS PUSH", 'skilltext': "GROWLS WHEN HE SHOVES A BOULDER.",
     'lines': ["KRONK CLAIMS THE GARDEN.", "KRONK STARES AT THE BOULDERS...", "KRONK WALKS IN LIKE THE BOSS.", "KRONK PUFFS HIS CHEST. GRRR."]},
    {'name': 'ZOEF', 'coat': (0, 0, 0), 'long': True,
     'extra': [(22, 1, 'X'), (23, 1, 'X'), (27, 8, 'X'), (28, 9, 'X'), (27, 9, 'X'), (20, 3, 'X'), (21, 4, 'X'), (22, 5, 'X'),
               (18, 3, 'X'), (19, 4, 'X'), (20, 5, 'X'), (6, 4, 'X'), (6, 6, 'X'), (6, 8, 'X'), (6, 10, 'X'), (11, 5, 'X'),
               (11, 7, 'X'), (11, 9, 'X'), (11, 11, 'X'), (16, 6, 'X'), (16, 8, 'X'), (16, 10, 'X'), (16, 12, 'X'),
               (3, 15, 'X'), (6, 15, 'X'), (7, 15, 'X'), (10, 15, 'X'), (12, 15, 'X'), (14, 15, 'X'), (2, 14, 'X'), (3, 14, 'X')],
     'about': "QUIET AND WITHDRAWN. TAKES IT ALL IN.",
     'skill': "CALM EYE", 'skilltext': "MARKS STUCK BOULDERS. 2 MOVES MORE FOR 3 STARS.",
     'lines': ["ZOEF RESTS LIKE A LITTLE LOAF.", "ZOEF BLINKS SLOWLY. NO HURRY.", "ZOEF GIVES A QUIET YAWN.", "ZOEF KEEPS TO HIMSELF."]},
    {'name': 'PEPPER', 'coat': (0, 1, 1), 'long': False,
     'extra': [(19, 0, 'X'), (20, 1, 'X'), (13, 4, 'o'), (14, 5, 'o'), (15, 6, 'o'), (16, 7, 'o'), (12, 7, 'o'), (13, 8, 'o'),
               (14, 9, 'o'), (15, 10, 'o'), (20, 3, 'o'), (21, 4, 'o'), (22, 5, 'o'), (12, 11, 'o'), (13, 12, 'o')],
     'about': "SHY BUT LIGHTNING FAST.",
     'skill': "QUICK SHADOW", 'skilltext': "QUICK STEPS, AND THE CLOCK RUNS SLOWER.",
     'lines': ["PEPPER STARTLES... AND IS READY.", "PEPPER PEEKS AROUND CAREFULLY.", "PEPPER DARTS OFF LIKE A SHADOW.", "PEPPER FREEZES AND SCANS."]},
]

# ---------------------------------------------------------------- the bosses: the left half of each face (14x22), mirrored
BOSS_HALF = {
    'mole': [
        "..............", "..........XXXX", ".......XXXXXXX", ".....XXXXXXXXX", "....XXXXXXXXXX", "...XXXXXXXXXXX",
        "...XXXXXooXXXX", "..XXXXXXooXXXX", "..XXXXXXXXXXXX", "..XXXXXXXXXooo", "..XXXXXXXXoooo", ".XXXXXXXXXooXX",
        ".XXXXXXXXXoooX", "XXXXXXXXXXXooo", "XoXXXXXXXXXXXX", "XoXoXXXXXXXXXo", "XoXoXoXXXXXXXo", "..XoXoXXXXXXXX",
        "....XoXXXXXXXX", "......XXXXXXXX", "..............", "..............",
    ],
    'serpent': [
        ".....X...X...X", "....XX..XX..XX", "X...XX..XX..XX", "XX..XXX.XXX.XX", "XXX.XXXXXXXXXX", ".XXXXXXXXXXXXX",
        ".XXXXXXXXXXXXX", "..XXXXooooXXXX", "..XXXooXXooXXX", "..XXXXooooXXXX", "...XXXXXXXXXXX", "...XXXXXXXXXXX",
        "....XXXXXXXooX", "....XXXXXXXXXX", ".....XXXXXXXXX", ".....XoXoXoXoX", "......XXXXXXXX", ".......XXXXXXX",
        ".........XXXXo", "..........XXXo", "...........XXo", "..........XX..",
    ],
    'tanuki': [
        "..............", "..XXX.........", ".XXXXX....XXXX", ".XXoXXX.XXXXXX", ".XXooXXXXXXXXX", "..XXXXXXXXXXXX",
        "..XXXXXXXXXXXX", ".XXXXoooooXXXX", ".XXXoooXXooXXX", "XXXXooXXXXoXXX", "XXXXXooXXooXXX", "XXXXXXoooooooo",
        ".XXXXXXXooooXX", ".XXXXXXXXoooXX", "..XXXXXXXXoooo", "..XXXXXXXXXooo", "...XXXXXXXXXXo", "....XXXXXXXXXX",
        "......XXXXXXXX", "........XXXXXX", "..............", "..............",
    ],
    'sphinx': [
        "..........XXXX", "......XXXXXXXX", "....XXXXXXXXXX", "...XXXoooooooo", "..XXXooXXXXXXX", "..XXooXXXXXXXX",
        ".XXXoXXXXXXXXX", ".XXooXXooooXXX", ".XXoXXXoXXoXXX", "XXXoXXXXXXXXXX", "XXooXXXXXXXXXo", "XXoXXXXXXXXXXo",
        "XXoXXXXXXXXXoo", "XXoXoXXXXXXXXX", "XXoXooXXXXoooo", "XooXXooXXXXXXX", "XoXXXXooXXXXXX", "XoXXoXXoooXXXX",
        "XoXXooXXXooooo", "XXXXXooXXXXXXX", "..............", "..............",
    ],
    'troll': [
        "X.............", "XX............", "XXX......XXXXX", ".XXX...XXXXXXX", ".XXXX.XXXXXXXX", "..XXXXXXXXXXXX",
        "..XXXXXXXXXXXX", "..XXXoooooXXXX", ".XXXXXXooXXXXX", ".XXXXXXooXXXXo", ".XXXXXXXXXXXoo", "XXXXXXXXXXXXoo",
        "XXXXXXXXXXXooo", "XXXXXXXXXXXooo", ".XXXXXXXXXXXXX", ".XXXoXXXXXXXXX", "..XXooXooooooo", "..XXooXXXXXXXX",
        "...XXoXXXXXXXX", "....XXXXXXXXXX", "......XXXXXXXX", "..............",
    ],
    'tiger': [
        "...........XXX", ".........XXXoo", "..XX....XXXXoo", ".XXXX.XXXXXXXX", ".XXoXXXXXXXXXX", ".XXoXXXXXoXXXX",
        "..XXXXXXooXXoX", "..XXXooooXXXoX", ".XXXXoXXoXXXXX", ".XooXooooXXXXo", "XXXXXXXXXXXXoo", "XoooXXXXXXXooo",
        "XXXXXXXXXXXoXX", ".XoooXXXXXXooX", ".XXXXXXXXooXoo", "..XooXXXXXoooo", "..XXXXXXXXXXXX", "...XXXXXXoXoXo",
        "....XXXXXXXXXX", "......XXXXXXXX", "..............", "..............",
    ],
}
BOSS_ORDER = ['mole', 'serpent', 'tanuki', 'sphinx', 'troll', 'tiger']

# ---------------------------------------------------------------- texts
WORLDS = ["BLOSSOM GARDEN", "JUNGLE TEMPLE", "ZEN GARDEN", "DESERT OASIS", "NORTHERN LIGHTS", "PALACE GARDENS"]
TAGLINES = [
    "BLOSSOMS ON THE BREEZE AND HAY IN THE BURROW. BUT SOMETHING IS DIGGING UNDER THE LAWN...",
    "VINES, WATERFALLS AND OLD STONE STEPS. THE STONE FEATHERED SERPENT GUARDS THE TEMPLE.",
    "RAKED SAND, RED BRIDGES AND QUIET PONDS. WATCH OUT FOR THE GIANT TANUKI!",
    "HOT SAND, COOL PALMS AND PYRAMIDS ON THE HORIZON. THE SPHINX HAS A RIDDLE READY.",
    "SNOWY PINES UNDER A DANCING SKY. SOMEWHERE IN THE COLD, THE ICE TROLL IS WAITING.",
    "FOUNTAINS, MOSAICS AND GOLDEN DOMES. THE TIGER MAHARAJA RULES HERE.",
]
BOSSES = ["GIANT MOLE", "FEATHERED SERPENT", "GIANT TANUKI", "SPHINX", "ICE TROLL", "TIGER MAHARAJA"]
TREASURES = ["GOLDEN ACORN", "SUN MASK", "JADE LOTUS", "GOLDEN SCARAB", "ICE CRYSTAL", "JEWEL CROWN"]
# the critter of each world (picture name) and what is special about it
CRITTERS = ['scarab', 'frog', 'crab', 'scarab', 'icebeetle', 'jewel']
CRITTER_NAMES = ["SCARAB", "FROG", "CRAB", "SCARAB", "ICE BEETLE", "JEWEL BEETLE"]
CRITTER_TIPS = [
    "THE SCARAB NEVER LEAVES ITS ROUTE.",
    "THE FROG SITS STILL, THEN HOPS. DON'T STAND NEXT TO IT FOR LONG.",
    "THE CRAB PINCHES FAST. NEVER WAIT NEXT TO IT!",
    "THE SCARAB NEVER LEAVES ITS ROUTE.",
    "NEXT TO AN ICE BEETLE YOU GO NUMB: YOUR NEXT STEP IS SLOW.",
    "THE JEWEL BEETLE LEAVES NO TRAIL: WATCH WHERE IT WALKS.",
]

# 3x5 font: 15 characters per letter, row by row
FONT = {
    'A': ".X.X.XXXXX.XX.X", 'B': "XX.X.XXX.X.XXX.", 'C': ".XXX..X..X...XX", 'D': "XX.X.XX.XX.XXX.", 'E': "XXXX..XX.X..XXX",
    'F': "XXXX..XX.X..X..", 'G': ".XXX..X.XX.X.XX", 'H': "X.XX.XXXXX.XX.X", 'I': "XXX.X..X..X.XXX", 'J': "..X..X..XX.X.X.",
    'K': "X.XX.XXX.X.XX.X", 'L': "X..X..X..X..XXX", 'M': "X.XXXXXXXX.XX.X", 'N': "XX.X.XX.XX.XX.X", 'O': ".X.X.XX.XX.X.X.",
    'P': "XX.X.XXX.X..X..", 'Q': ".X.X.XX.XX.X.XX", 'R': "XX.X.XXX.X.XX.X", 'S': ".XXX...X...XXX.", 'T': "XXX.X..X..X..X.",
    'U': "X.XX.XX.XX.XXXX", 'V': "X.XX.XX.XX.X.X.", 'W': "X.XX.XXXXXXXX.X", 'X': "X.XX.X.X.X.XX.X", 'Y': "X.XX.X.X..X..X.",
    'Z': "XXX..X.X.X..XXX", '0': "XXXX.XX.XX.XXXX", '1': ".X.XX..X..X.XXX", '2': "XX...X.X.X..XXX", '3': "XX...X.X...XXX.",
    '4': "X.XX.XXXX..X..X", '5': "XXXX..XX...XXX.", '6': ".XXX..XXXX.XXXX", '7': "XXX..X.X..X..X.", '8': "XXXX.XXXXX.XXXX",
    '9': "XXXX.XXXX..XXX.", ':': "....X.....X....", '!': ".X..X..X.....X.", '+': "....X.XXX.X....", '-': "......XXX......",
    '.': ".............X.", '=': "...XXX...XXX...", '?': "XX...X.X.....X.", ' ': "...............", ',': "..........X.X..",
    "'": ".X..X..........", '/': "..X..X.X.X..X..", '(': "..X.X..X..X...X", ')': "X...X..X..X.X..", '&': ".X.X.X.X.X.X.XX",
    '[': "X.XXXXXX.X..XXX",   # the E with two dots (Schroëder)
    '>': "X...X...X.X.X..", '<': "..X.X.X...X...X", '*': "...X.X.X.X.X...", '%': "X.X..X.X.X..X.X",
}
