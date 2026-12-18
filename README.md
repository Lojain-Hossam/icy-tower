# Icy Tower Clone

A clone of the classic platformer *Icy Tower*, written in C++ with [SFML 2.6.1](https://www.sfml-dev.org/).

Climb as high as you can by jumping from platform to platform. Platforms disappear 5 seconds after you land on them, so keep moving.

## Features

- Login screen where you enter your name, then a main menu
- Single and double jump
- Animated player sprite (idle, running, jumping, double jumping)
- 1000 randomly placed platforms, with walls on both sides
- Score: +10 for each new platform you land on
- Background music, jump and fall sound effects
- Game over screen with final score and restart

## Controls

| Key | Action |
| --- | --- |
| ← / → | Move left / right |
| Space | Jump (press again in the air to double jump) |
| Enter | Confirm name, start game, restart after game over |

## Building (Windows, Visual Studio 2022)

1. Download **SFML 2.6.1** for Visual C++ 17 (2022), 64-bit, from <https://www.sfml-dev.org/download/sfml/2.6.1/>.
2. Extract it so the folder sits at `ConsoleApplication1/SFML-2.6.1/` (the project expects `SFML-2.6.1\include` and `SFML-2.6.1\lib` there).
3. Open `IcyTower.sln` in Visual Studio.
4. Choose **x64** and build.
   - The **Release** build links SFML statically.
   - The **Debug** build links SFML dynamically, so copy the `-d` DLLs from `SFML-2.6.1/bin` (plus `openal32.dll`) next to the `.exe`.
5. Run it from the `ConsoleApplication1` folder so it can find the images, fonts and the `sounds/` folder.

## Project structure

```
IcyTower.sln
ConsoleApplication1/
├── Main.cpp              # all game code
├── *.png / *.PNG         # sprites, platform texture, background
├── Starbim.ttf, salma.otf
└── sounds/               # music and sound effects (.ogg)
```
