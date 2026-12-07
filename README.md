<p align="center">
  <img src="assets/banner.svg" width="100%" alt="Subway Surfers 2D: Endless runner with trains, obstacles, power-ups and a file-based leaderboard.">
</p>

# 🛹Subway Surfers 2D

A 2D endless-runner clone built in C++ with SFML, inspired by Subway Surfers. Dodge trains, barriers, cones, and fences across three lanes while collecting coins and power-ups.

<!-- Screenshot: save one as assets/screenshot.png (suggested: a short GIF of a run with coins and power-ups),
     then replace this comment with: <p align="center"><img src="assets/screenshot.png" width="85%" alt="Subway Surfers 2D screenshot"></p> -->

## Gameplay

- Run endlessly across 3 lanes, dodging obstacles that get faster as your score climbs
- Collect coins for score, power-ups for temporary abilities
- Compete against own high score and a local top-3 leaderboard

## 🎮Controls

| Action       | Key(s)          |
|--------------|-----------------|
| Move Left    | `A` / `←`       |
| Move Right   | `D` / `→`       |
| Jump         | `W` / `↑`       |
| Slide        | `S` / `↓`       |
| Pause/Resume | `P` / `Esc`     |
| Leaderboard  | `L`             |
| Exit         | `Esc` (from menu) |

## ⚡Power-Ups

| Power-Up      | Effect                                  | Duration |
|---------------|------------------------------------------|----------|
| Magnet        | Pulls nearby coins toward you            | 20s |
| Jetpack       | Fly above obstacles, auto-collect coins  | 8s |
| Shield        | Absorbs one collision                    | 15s |
| Double Coin   | Coins collected count double             | 12s |
| Score Booster | 2x score multiplier                      | 10s |

## Obstacles

- **Train** — full-lane block, cannot be jumped or slid past
- **Barrier** — jump or slide to clear
- **Cone** — jump only
- **Fence** — jump or slide to clear

## Tech Stack

- C++17
- [SFML 2.6](https://www.sfml-dev.org/) (graphics, window, audio, system)
- CMake build system

## 🛠️Building from Source

### Prerequisites
- CMake ≥ 3.10
- SFML 2.6
- A C++17 compiler (MinGW/GCC or MSVC)

### Windows (MinGW via MSYS2)
```bash
cmake --preset mingw-debug
cmake --build out/build/mingw-debug
```

### Linux
```bash
sudo apt install libsfml-dev
mkdir build && cd build
cmake ..
make
```

Run the executable from the build output directory. Game assets are copied there automatically by CMake.

## Project Structure

```
├── GameEngine.h/.cpp     # Core game loop, state machine, rendering
├── Player.h/.cpp         # Player movement, jump/slide physics
├── Obstacle.h/.cpp       # Obstacle hierarchy (Train, Barrier, Cone, Fence)
├── PowerUp.h/.cpp        # Power-up hierarchy and effects
├── Coin.h/.cpp           # Coin behavior, magnet attraction
├── TrackManager.h/.cpp   # Spawning, scrolling, object lifecycle
├── ScoreManager.h/.cpp   # Score tracking, high score + leaderboard persistence
├── UIUtils.h/.cpp        # Reusable UI drawing helpers
├── Button.h/.cpp         # Clickable UI button
├── GameList.h            # Custom generic container for game objects
├── Theme.h               # Centralized color/layout/gameplay constants
└── CMakeLists.txt
```

## License

MIT

---

<p align="center"><sub>Part of the work at <a href="https://github.com/tahreem7926">github.com/tahreem7926</a></sub></p>
