# DOOM32X_SDFX @VERSION@ - player's readme

DOOM for the Sega 32X, played from the Mega EverDrive PRO's SD card. No disc, no Sega CD.

## What you need

A Sega Genesis / Mega Drive, a 32X and a **Mega EverDrive PRO**. Only that cart: the game uses its SD card commands
and its FPGA.

## Setup

1. Copy this folder, `DOOM32X_SDFX`, to the root of the SD card. Keep its folders as they are.
2. Start `@ROM@` from the EverDrive's menu.

Keep `mega-pro.rbf` beside the `.32x`. Put no `.cue` file beside it.

## What is in the folder

| | |
|---|---|
| `@ROM@` | the game |
| `mega-pro.rbf` | the sound core for the cart's FPGA |
| `WAD\` | the games |
| `BIN\` | the game list and the sound effects |
| `MUS\` | the music, high quality |
| `MUM\` | the music, medium quality |
| `MUL\` | the music, low quality |
| `ROQ\` | the intro video |
| `CREDITS.TXT` | who made what |

Each folder has its own `README.TXT`.

## What you get

- **Four games**: DOOM, DOOM II, RESURRECTION, TNT MINI (DOOM CD32X Fusion's WADs, unchanged).
- **Sound effects** from the cart's FPGA: stereo, with room echo. Three sound packs: Options > Audio > Sfx.
- **Music**: Options > Audio > Music; left and right step through the choices.

  | Choice | What plays |
  |---|---|
  | high | the soundtrack from the SD card, `MUS\`: stereo, 44,100 Hz, 8-bit ADPCM, streamed while you play |
  | medium | the same tracks, `MUM\`: stereo, 22,050 Hz, 8-bit ADPCM - half the data |
  | low | the same tracks, `MUL\`: stereo, 22,050 Hz, 4-bit ADPCM - a quarter of the data |
  | fm | the Genesis sound chip |
  | off | no music |

  A set whose folder is not on the card is not offered. You can leave `MUM\` and `MUL\` off the card.
- **The id logo video** at the start. Start skips it.
- **Game saves** work as in the original.

## Good to know

- DOOM II and TNT MINI play FM music: the soundtrack on the card is DOOM's.
- A PC cannot play the `.BIN` music files. To make your own from WAV files:
  https://github.com/MicroNut99/SDCard-DeepStorage/blob/main/rbf/MUSIC.md

Source: https://github.com/MicroNut99/D32XR_FX (branch `sdcard`)
