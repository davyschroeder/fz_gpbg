# Guinea Pig Boulder Garden for the Flipper Zero

The Flipper Zero version of [Guinea Pig Boulder Garden](https://davyschroeder.nl/boulder-garden.html), the 3D puzzle game by Invict Game Studio, on a 1-bit screen of 128 by 64 pixels. It has the same 72 levels in six worlds as the PC game: eat all the vegetables first, then the goals appear and you push every boulder onto a goal. Critters patrol the garden from world 2, and the last level of every world is a boss fight.

![The title screen, a level in the Blossom Garden, a level with crabs in the Zen Garden, and the fight with the Sphinx](screenshots/boulder-garden.png)

**Play it in your browser:** [davyschroeder.nl/boulder-garden-flipper.html](https://davyschroeder.nl/boulder-garden-flipper.html)

## How to play

- **Vegetables first.** Eat every carrot, lettuce and pepper; a drink from the water bottle counts too. Only then do the goals appear.
- **Then the boulders.** Push every boulder onto a goal. You can push one boulder at a time, and there is no undo: a boulder in a corner is stuck. Back pauses the game, and there you can restart the level.
- **Stars.** Few moves and a quick run give three stars. The clock starts at your first step. A level opens when the one before it is cleared.
- **Treasures.** Every third level hides a treasure, 24 in all. It is not needed to finish the level.
- **Critters.** From world 2 critters walk a dotted route. Touch one and the level starts again. A boulder can't be pushed onto a critter, and a boulder on its route makes it turn round. Every kind has a trait of its own: the frog hops, the crab pinches fast, the scarab never leaves its route, the ice beetle makes your next step slow, and the jewel beetle's route is not marked.
- **Bosses.** Level 12 of every world is a boss. It drops boulders into the arena: push one onto every catapult and step on the button, three rounds long. Meanwhile it slams the ground: the tiles that blink are hit a moment later. Get hit and the fight starts again. The button is always a safe spot.
- **Guinea pigs.** You start with Yzma, Chicha and Kronk. Two friends sit locked in a cage at a boss, and join you when you beat it. Every guinea pig has a small skill that never changes the puzzles.

| | Flipper | Browser |
|---|---|---|
| Walk and push | the arrows (hold to keep walking) | arrow keys or W A S D |
| Choose | OK | Enter or Space |
| Pause, back | Back | Esc or Backspace |
| Quit | Back on the title screen, or hold Back | |

![The level select, a guinea pig, a world card and a boss card](screenshots/screens.png)

## On your real Flipper

### Download (easiest)

1. Download [`boulder_garden.fap`](https://github.com/davyschroeder/fz_gpbg/releases/latest/download/boulder_garden.fap). It is built automatically from the newest code on `main` for the official firmware.
2. Open [qFlipper](https://flipper.net/downloads) and connect your Flipper with USB.
3. In the file manager, drag the file to `SD Card/apps/Games`.
4. Start it on your Flipper with **Apps → Games**.

Does the Flipper say the API doesn't match? Update the firmware in qFlipper first.

### Build it yourself

1. Download this repository (Code → Download ZIP) or clone it. The app needs `application.fam`, `gpbg.c`, `gpbg_data.h` and `gpbg.png` together in one folder.
2. Install [ufbt](https://github.com/flipperdevices/flipperzero-ufbt) and connect your Flipper with USB.
3. Build and start the game in that folder:

```
pip install --upgrade ufbt
cd fz_gpbg
ufbt launch
```

After that the game is also listed under Apps → Games. Your progress is kept on the SD card (`apps_data/boulder_garden/save.bin`).

## What is the same as the PC game, and what is not

The same: all 72 maps with their par (the fewest moves), the vegetables-first rule, no undo, the critter routes and their pace, the boss fights (the same arenas, the same sets of places where the boulders fall, the same strike patterns and the same pace per world and per lost life), the stars by moves and time, the 24 treasures, the five guinea pigs and when you free Zoef and Pepper, and debug mode.

Different on the small screen:

- The board is seen from straight above, in tiles of 6, 7 or 8 pixels, so the largest map (13 by 11) fits. The outer wall is one pixel thick.
- The skills are fitted to the Flipper: Yzma's vegetables and treasures sparkle, Chicha has the quickest steps, Kronk growls on the buzzer when he pushes, Zoef marks boulders that are stuck in a corner and gets two more moves for three stars, and Pepper has quick steps and a clock that runs slower. There is no score.
- The clock for the stars starts at your first step, not when the level opens.
- A treasure counts whenever you finish the level with it, not only the first time.
- There are no mini-games, no Versus and no relaxed or daily mode.

**Debug mode:** on the title screen press Up, Up, Down, Down, Left, Right, Left, Right. Every level and guinea pig is open, `DEBUG` shows in the corner, and nothing is saved until you switch it off with the same keys.

## Status

- **Built for the Flipper:** every push to `main` is built with ufbt against the official firmware by GitHub Actions (see the Actions tab); the result is the download above.
- **Not yet played on a real Flipper.** If something is wrong on yours, please open an issue.
- **Tested on a PC:** `python3 test/run.py` (needs gcc and Node.js) builds `gpbg.c` against a small stand-in for the Flipper API, with the warning flags of the Flipper app build and with address and undefined-behaviour checks on. It then
  - walks a stored solution of all 66 puzzles in the Flipper version and in the browser version: every step and every push must be possible and the level must be complete at the end;
  - plays all six boss fights to the end in both versions (the test itself puts the boulders on the catapults);
  - plays the menus and 24 runs of about 1,500 frames of random keys, in puzzles and boss fights, in both versions and compares them: the state of the game and a checksum of the picture must be the same line for line;
  - runs the app's own main loop for 30,000 frames of random keys.
- How fast the Flipper draws the game is not known yet. The game counts its 30 frames a second by the clock, so it keeps its pace if the Flipper draws fewer.

## Changing the game

The levels, pictures and texts are in one place and are turned into both versions by a script:

```
python3 tools/make_data.py            # writes gpbg_data.h and the data block in web/gpbg.js
python3 tools/make_data.py --sheet    # also screenshots/sprites.png: every picture enlarged (needs Pillow)
python3 tools/screenshots.py          # the pictures in screenshots/ (needs Node.js and Pillow)
```

- `tools/levels.json`: the levels of the PC game (maps, par, critter routes, boss rounds, and a solution of each puzzle for the tests).
- `tools/art.py`: every picture as rows of characters, the font and the texts.
- The rules are code in `gpbg.c` and in `web/gpbg.js`, written function for function the same. Change both, then run `python3 test/run.py`: it tells you where they differ.

## Files

| File | What it is |
|---|---|
| `gpbg.c` | The game for the Flipper |
| `gpbg_data.h` | Levels, pictures and texts (made by `tools/make_data.py`) |
| `application.fam` | App manifest for ufbt |
| `gpbg.png` | Icon in the app menu (10x10) |
| `tools/` | The levels and pictures, and the scripts that turn them into both versions |
| `test/` | The stand-in for the Flipper API, the script players of both versions and the tests |
| `web/gpbg.js` | The browser version: the game, and below it the part for the page |
| `web/index.html` | The browser version as one file that also works from disk |
| `.github/workflows/build.yml` | Runs the tests, builds the `.fap` and puts it on the release |

The browser version is made from the game's page on [davyschroeder.nl](https://davyschroeder.nl/boulder-garden-flipper.html).

Invict Game Studio · [davyschroeder.nl](https://davyschroeder.nl)
