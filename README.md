# 15 Puzzle for PSP

**English** · [Русский](README.ru.md)

The classic sliding puzzle for the Sony PSP: put the tiles in order from 1 to 15 by moving them into the empty cell.
The game first came out in 2009 on [Google Code](https://code.google.com/archive/p/15puzzle/). Version 1.1 has the same pictures and rules, but builds with today's tools.

![Language list, main menu, a game and the win screen](docs/screenshots.png)

## Install

1. Download `15Puzzle-v1.1.zip` from [Releases](https://github.com/OlegoO/15puzzle-psp/releases).
2. Unpack it.
3. **On a PSP** with custom firmware: copy the folder `15Puzzle` to `PSP/GAME/` on the memory stick, so that you get `PSP/GAME/15Puzzle/EBOOT.PBP`. The game appears in the Game → Memory Stick menu.
   **On a computer**: open `15Puzzle/EBOOT.PBP` in [PPSSPP](https://www.ppsspp.org/).

Version 1.1 has been tested in PPSSPP 2.0.2 only. If you run it on a real PSP, please tell how it went in [Issues](https://github.com/OlegoO/15puzzle-psp/issues).

## How to play

| PSP | PPSSPP keys | In a game | In menus |
| --- | --- | --- | --- |
| D-pad | arrows | move a tile into the empty cell; the arrow shows where the tile goes | up, down |
| ✕, ○, START | `Z`, `X`, `Space` | pause | choose |

The numbers on the right are the time and the moves. The clock starts with your first move and stands in pause. Every board can be solved. After a win, ✕ opens the menu and ○ starts a new game.

## What is new in 1.1

- SDL2 instead of the JGE++ engine, which is no longer developed; CMake instead of Visual Studio 2008 and makefiles with paths of one computer.
- ✕ now leaves the "About" screen; before, only ○ did.
- The last tile finishes its slide before the win screen, and "Continue" is always the first line in pause.
- A spelling mistake in the Russian win message is fixed.
- Tests: the rules of the game on a computer, and a whole game up to a win in PPSSPP.

## Build

### With Docker

Nothing else to install. In the project folder (PowerShell or bash):

```
docker run --rm -v "${PWD}:/src" -w /src ghcr.io/pspdev/pspdev:latest sh -c "psp-cmake -B build && cmake --build build"
```

The result is the folder `build/15Puzzle`, ready to copy.

### With PSPDEV on Linux or WSL

1. Install the [PSPDEV toolchain](https://pspdev.github.io/installation.html), set `PSPDEV` to its folder and add `$PSPDEV/bin` to `PATH`.
2. Install the build tools:

   ```bash
   sudo apt-get install cmake make pkg-config
   ```

3. Build:

   ```bash
   psp-cmake -B build && cmake --build build
   ```

Version 1.1 was built with PSPDEV v20261203: GCC 15.2, SDL2 2.32.10, SDL2_ttf 2.24.0, SDL2_image 2.8.12.
If you change the way of building, delete the `build` folder first.

## Test

The rules of the game, with any C++ compiler:

```bash
cmake -B build-host && cmake --build build-host && ctest --test-dir build-host
```

The whole game in the emulator (Windows, Node.js 22 or newer, `winget install PPSSPPTeam.PPSSPP`; build first):

```
node tests/e2e.mjs
```

The test starts its own copy of PPSSPP, goes through all screens, solves the puzzle with the console buttons and leaves screenshots in `build/e2e`. It takes about half a minute.

## What is where

| Path | What |
| --- | --- |
| `src/GameEngine.cpp` | the board, moves, clock; no PSP code |
| `src/GameApp.cpp` | screens and buttons |
| `src/Screen.cpp` | pictures, text and sound on SDL2 |
| `src/Resources.cpp` | texts in Russian and English |
| `assets/` | files that go to the console |
| `artwork/` | GIMP sources and the icon |
| tag `google-code-r24` | the sources of 2009, unchanged |

## Licence

[GPL-2.0](LICENSE), as in 2009. The first version was built on JGE++ by James Hui (Dr.Watson). The program includes SDL2, SDL2_ttf, SDL2_image, FreeType, HarfBuzz, libpng and libjpeg from PSPDEV.
