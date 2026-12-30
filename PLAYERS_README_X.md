# DOOM32X_SDFX_@CART@ @VERSION@ - players' readme

(Every kit has a copy of this file beside the game.)

## What it is

DOOM on a Sega Genesis / Mega Drive with a 32X, played from the Mega EverDrive @CART@'s SD card. The game is DOOM CD32X
Fusion v3.0, the D32XR team's version, with its own four games unchanged: DOOM, DOOM II, RESURRECTION and TNT MINI. The
levels, the sound effects, the FM music and the intro video are read from the SD card.

## What it is not

- **Not for another cart.** This one is for the @CART@. The Mega EverDrive PRO's version is `DOOM32X_SDFX`.
- **Not without a Sega CD.** The Sega CD makes the sound; without one there are no effects and no music. Its tray can
  be empty.
- **Not new levels.** They are Fusion's, as Fusion has them.

## Setting it up

You need a Genesis / Mega Drive, a 32X, a **Mega EverDrive @CART@** with an SD card, a Sega CD, and a 3- or 6-button pad
(6 is better).

1. Copy this whole folder, `DOOM32X_SDFX_@CART@`, to the root of the SD card. Keep its name and its folders as they are.
2. Start `@ROM@` from the EverDrive's menu.
3. The screen is black for a few seconds while the id logo video is read from the card. Then it plays; Start skips it.
4. Pick a game with Up / Down and A. At the title press Start for the menu: New Game, Load Game.

| In the folder | |
|---|---|
| `@ROM@` | the game |
| `DOOM32X.SAV` | your saves and options |
| `WAD\` | the four games, and the sound effects for the Sega CD |
| `BIN\` | the game list |
| `ROQ\` | the intro video |
| `CREDITS.TXT` | who made what |

## Controls

| Button | Does |
|---|---|
| D-Pad | walk and turn |
| A | hold to run |
| B | fire |
| C | open doors, press switches; hold it and Left / Right steps sideways |
| Start | the options menu; the game pauses |
| X / Y (6-button) | previous / next weapon |
| Z (6-button) | map |
| Start + A / Start + B | previous / next weapon |
| Start + C | map |
| In menus | D-Pad moves and changes, A selects, B goes back, Start closes |

**Straight to a weapon** (6-button pad) - hold Mode and press:

| Start | A | B | C | X | Y | Z |
|---|---|---|---|---|---|---|
| fist / chainsaw | pistol | shotgun / super shotgun | chaingun | rocket launcher | plasma gun | BFG |

**On the map:** D-Pad moves it (with A: faster), hold B and press Up / Down to zoom, hold C to walk with the map open.
It also counts your kills (K), items (I) and secrets (S).

**Options > Controls:** Gamepad puts run, fire and use on other buttons; YABC D-pad swaps the D-Pad with Y, A, B and C;
Always run; LR Strafe gives two of the buttons to stepping sideways. The game's own Help page lists the shortcuts.

**Sega Mouse:** move it to turn, left button fires, right opens, middle is the next weapon, its Start the previous one.
Hold the right button to dodge with the mouse. This is Fusion's own mouse support; it has not been tried in this version.

## Saving

**The game saves at the end of each level, not in the middle of one.** Finish the first level and there is something to
load.

- **By itself:** when you finish a level the game saves the start of the next one. Load Game shows it as "Last
  autosave".
- **By hand:** Start > Game > Save Game keeps it in a slot of its own; Left / Right pick the slot, 1 to 8. It also keeps the
  start of the level you are on, with what you had then.
- **To load,** pick the same game first: a DOOM II save loads from DOOM II.
- The options are saved when you close the menu.
- **Do not delete or rename `DOOM32X.SAV`:** the saves are in that file, and without it nothing is saved. When you
  update, keep your own `DOOM32X.SAV`.

## Options

- **Audio:** Sfx volume, Music and CD volume.
- **Video:** Resolution, Widescreen, Flats (how floors and ceilings are drawn), Low detail, Framerate cap (30 fps at
  most). A smaller picture, simple flats and Low detail make it faster.
- **Quit** goes back to the list of games.

**Music** - Left / Right step through:

| Choice | What plays |
|---|---|
| fm | the Genesis sound chip |
| cda | CD audio, with the DOOM CD32X Fusion IDKFA disc in the Sega CD |
| off | no music |

With that disc DOOM and RESURRECTION play its songs; DOOM II and TNT MINI keep their own FM music.

## Two players

**Split-Screen:** New Game > Split-Screen, one console, a pad in each port. **Multiplayer:** two consoles with a link
cable; one picks New Game > Multiplayer, the other Join Game. Both have Coop and Deathmatch. They are Fusion's own and
have not been tried in this version.

## Cheats

One-player games only. Press Start so the game is paused, then press all four buttons together:

| Buttons | Does |
|---|---|
| Up + A + B + C | all weapons, keys, full ammo and 200% armor |
| Up + X + Y + Z | god mode, on and off (the face's eyes turn gold) |

With the map open the same buttons show the things on it, and every line of it.

## What does what

- **32X, the two SH2 processors:** run DOOM and draw the picture.
- **Genesis 68000:** reads the pads, and the SD card itself.
- **The cart's memory:** keeps what was read from the card, so a level you start again loads from there.
- **Sega CD:** plays the sound effects, and the CD music when the disc is in.
- **Genesis sound chip:** the fm music.

## Good to know

- A WAD dropped into `WAD\` does not show up in the menu.

## Credits

id Software - DOOM and DOOM II. The D32XR team (Victor Luchits, Chilly Willy and others) - the 32X engine and Fusion.
Andrew Hulshult - the IDKFA soundtrack. krikzz - the Mega EverDrive @CART@. Everyone else is in `CREDITS.TXT`. The SD card
version: MicroNut99, with Anthropic's Claude.

Source: https://github.com/MicroNut99/D32XR_FX (branch `sdcard`)
