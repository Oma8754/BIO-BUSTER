# BIO-BUSTER (C++ Platformer Shooter)

A Mega Man-inspired 2D side-scrolling platformer shooter built in **C++17** using zero external dependencies (pure Win32 API + custom 32-bit pixel-art software renderer + procedural retro `waveOut` audio).

## Features
- **Humanoid Robot Player (`UNIT-01`)**:
  - **Run**: Smooth horizontal movement with animated 3-frame run cycle (`A`/`D` or `Left`/`Right`)
  - **Jump**: Responsive jump with coyote time, jump buffering, and variable jump height (`W`/`Up`/`Space`/`Z`)
  - **Crouch & Crouch-Shoot**: Duck under high enemy projectiles, crawl through low 1-tile vents, and fire lower buster shots (`S`/`Down` + Shoot)
  - **Plasma Buster & Charge Shot**: Rapid-fire energy bolts (`J`/`X`/`F`/`Ctrl`), or hold briefly to unleash a piercing Charged Mega-Bolt
- **Flesh-Robot Enemies**:
  - **Bio-Walker**: Bipedal steel frame grafted with exposed muscle and stitched skull; patrols and fires duckable bolts
  - **Sinew-Hopper**: Low-profile biomechanical crawler with pulsating brain-sac that leaps toward the player (great target for crouch-shooting!)
  - **Marrow-Turret**: Armored organic-flesh pillar that alternates high (crouch under) and low (jump over) shots
- **One Complete Level + Boss Fight (`CARNAGE-UNIT OMEGA`)**:
  - Side-scrolling Bio-Foundry stage with parallax bio-vats, hazard spikes, one-way grate platforms, a crouch-shoot vent bulkhead, and a mid-level checkpoint
  - Ends in a sealed **Boss Arena** against **Carnage-Unit Omega**, a towering flesh-and-steel mech with High/Low Plasma Barrages, Telegraphed Leap Slams with floor shockwaves, and an Enraged Phase 2 spread volley

## Controls
| Action | Keys |
| --- | --- |
| Run Left / Right | `A` / `D` or `Left` / `Right` |
| Jump | `W`, `Up`, `Space`, or `Z` |
| Crouch / Crawl | `S` or `Down` |
| Shoot / Charge | `J`, `X`, `F`, or `Ctrl` |
| Pause | `P` or `Esc` |
| Mute Audio | `M` |
| Restart Stage | `R` |

## How to Build & Run (Windows)
Run `build.bat` (auto-detects Visual Studio 2022 / Build Tools `vcvars64.bat` or `g++`), or use CMake:
```bat
build.bat
BioBuster.exe
```

## Code Architecture
- `src/Types.h` — Shared math types (`Vec2`, `Rect`), color palette, and input state
- `src/Renderer.h/.cpp` — 480x270 32-bit ARGB framebuffer, sprite blitting with flip/hit-flash, built-in 5x7 bitmap pixel font
- `src/Sprites.h/.cpp` — Pixel-art sprite matrices for the humanoid robot, flesh-robot enemies, boss, tiles, and projectiles
- `src/Audio.h/.cpp` — Multi-voice procedural retro sound synthesizer using Win32 `waveOut`
- `src/Level.h/.cpp` — Stage 1 tilemap, AABB solid/one-way/hazard collision, parallax background, boss gate
- `src/Entities.h/.cpp` — `Player`, `Enemy`, `Boss` AI, projectiles, pickups, and explosion particles
- `src/Game.h/.cpp` — Game state machine (`Title`, `Playing`, `BossIntro`, `BossFight`, `StageClear`, `GameOver`) and HUD
- `src/main.cpp` — Win32 window, fixed 60 Hz timestep loop, and `StretchDIBits` rendering
