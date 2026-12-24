# Hybrid Heaven for 3DS

> **Early test build, version 0.1.** Hybrid Heaven (N64, USA) running natively on New 3DS / New 2DS XL. Not an emulator: the PC recompilation *Hybrid Heaven: Recompiled* rebuilt for the 3DS with the rt64-3ds renderer.

![cover](images/cover.png)

## Support

Donations are very much appreciated, but never required: ☕ [ko-fi.com/mercuryuwu](https://ko-fi.com/mercuryuwu)

## Download

- [Download 0.1 from Releases](../../releases/latest) (`.cia` for FBI and `.3dsx` for the Homebrew Launcher), or [directly from this repo](downloads/HybridHeaven-3DS-v0.1.zip).

**No game is included.** You need your own Hybrid Heaven (USA) ROM, dumped from your own cartridge. Please don't ask for ROMs or post them in issues.

## Install
Your 3DS needs custom firmware (Luma3DS).
1. Copy the `3ds` folder to the root of your SD card.
2. Put your Hybrid Heaven (USA) ROM (.z64/.v64/.n64, any name) in `/3ds/HybridHeaven/` (or `/roms/n64/`). Only the USA version works.
   Optional: to run with the Expansion Pak, put `HH_EXPANSION_PAK=1` in `/3ds/HybridHeaven/env.txt`.
3. Install `HybridHeaven.cia` with FBI, or start the .3dsx from the Homebrew Launcher.

## New in 0.1
- First release: boots straight into the game.
- Controller Pak saves in `/3ds/HybridHeaven/saves/`.
- Save states on the bottom screen (Game page: State slot, Save state, Load state). They last until the console is powered off, so use the in-game save for anything important.

## Fixed
- First release, nothing fixed yet.

## Controls

| 3DS | N64 |
|---|---|
| Circle Pad | Analog stick |
| D-Pad | D-Pad |
| A / B | A / B |
| L / R | Z / R |
| START | Start |
| X / Y / ZL / ZR | C-Up / C-Left / C-Down / C-Right |
| SELECT / touch screen | Settings on the bottom screen (Game page first: State slot, Save state, Load state) |

## Source code

The 3DS-specific code, patches and build notes are in [`source/`](source/) (see `BUILD.txt` there). No game code or data is included: the build recompiles your own ROM.

## Report a bug

Open a [bug report](../../issues/new?template=bug_report.yml) with your 3DS model, the app version and the log file `/3ds/HybridHeaven/log.txt` or a photo of the screen.

## More 3DS ports

- [Beetle Adventure Racing! (N64)](https://github.com/MercuryUwU/beetle-adventure-racing-3ds)
- [Ogre Battle 64: Person of Lordly Caliber (N64)](https://github.com/MercuryUwU/ogre-battle-64-3ds)
- [Quest 64 (N64)](https://github.com/MercuryUwU/quest-64-3ds)
- [Blast Corps (N64)](https://github.com/MercuryUwU/blast-corps-3ds)
- **Hybrid Heaven (N64)** ⬅ this repo
- [Chase H.Q. II (Genesis)](https://github.com/MercuryUwU/chase-hq-2-3ds)
- [007 The World Is Not Enough (N64)](https://github.com/MercuryUwU/007-the-world-is-not-enough-3ds)
- [1080 Snowboarding (N64)](https://github.com/MercuryUwU/1080-snowboarding-3ds)
- [Super Robot Taisen 64 (N64)](https://github.com/MercuryUwU/super-robot-taisen-64-3ds)
- [Final Fantasy (NES)](https://github.com/MercuryUwU/final-fantasy-3ds)
- [Sonic The Hedgehog (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-3ds)
- [Sonic The Hedgehog 2 (Genesis)](https://github.com/MercuryUwU/sonic-the-hedgehog-2-3ds)
- [Digimon Rumble Arena (PS1)](https://github.com/MercuryUwU/digimon-rumble-arena-3ds)

## Credits and licenses

- 3DS port and testing: [MercuryUwU](https://github.com/MercuryUwU)
- [hybrid-heaven-recomp](https://github.com/danielgomesvieira2000/hybrid-heaven-recomp) by danielgomesvieira2000 and contributors (MIT)
- [N64Recomp](https://github.com/N64Recomp/N64Recomp) and N64ModernRuntime by Wiseguy and contributors
- [rt64-3ds](https://github.com/oneup03/rt64-3ds) by oneup03, based on [RT64](https://github.com/rt64/rt64)
- [devkitPro](https://github.com/devkitPro), libctru and citro3d
- Icon: original artwork made for this project (no game art used)

This project is GPL-3.0 (see LICENSE); third-party parts keep their own licenses.

Hybrid Heaven is a trademark of its owners. This is a free fan project, not made, approved or supported by Nintendo, Sega or the game's publishers. **No ROMs or game files are included or shared here.**
