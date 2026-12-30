# DOOM32X_SDFX_@CART@ @VERSION@ - player's readme

DOOM for the Sega 32X, played from the Mega EverDrive @CART@'s SD card.

## What you need

A Sega Genesis / Mega Drive, a 32X, a **Mega EverDrive @CART@** and a Sega CD. The Sega CD plays the sound effects and the
music; its tray can be empty.

## Setup

1. Copy this folder, `DOOM32X_SDFX_@CART@`, to the root of the SD card. Keep its folders as they are.
2. Start `@ROM@` from the EverDrive's menu.

After the start the screen is black for a few seconds: the intro video is being read from the card.

## What is in the folder

| | |
|---|---|
| `@ROM@` | the game |
| `DOOM32X.SAV` | your saves and options |
| `WAD\` | the games, and the sound effects for the Sega CD |
| `BIN\` | the game list |
| `ROQ\` | the intro video |
| `CREDITS.TXT` | who made what |

## What you get

- **Four games**: DOOM, DOOM II, RESURRECTION, TNT MINI (DOOM CD32X Fusion's WADs, unchanged).
- **Music**: Options > Audio > Music. `fm` is the Genesis sound chip. `cda` is CD audio, with the DOOM CD32X Fusion IDKFA
  disc in the Sega CD: DOOM and RESURRECTION play its songs, DOOM II and TNT MINI play their own FM music.
- **The id logo video** at the start. Start skips it.

## Saving

Save in the game's menu, nothing else to do: the game writes `DOOM32X.SAV` on the SD card itself. Do not delete or rename
that file: without it nothing is saved. To keep your saves when you update, keep your own `DOOM32X.SAV`.

Source: https://github.com/MicroNut99/D32XR_FX (branch `sdcard`)
