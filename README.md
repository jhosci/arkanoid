# Arkanoid

Arkanoid game implementation in C++20 with [SFML 3](https://www.sfml-dev.org/) and [Catch2](https://github.com/catchorg/Catch2). Started as an *Informatyka 2* assignment at Gdańsk University of Technology.

![Gameplay](docs/gameplay.gif)

## Features

- **Endless procedural levels.** Every level is generated from its number: denser layouts, tougher bricks (1 to 5 HP) and a faster ball (400 to 700 px/s).
- **Symmetric layouts** built from overlapping random curves, stripes and ramps.
- **Paddle steering:** the ball leaves the paddle at up to 75° depending on where it hits.
- **Dev menu** (F1) to jump between levels and game states, for showcasing.

## Controls

| Key | Action |
|---|---|
| ← / → | Move the paddle |
| Space | Launch the ball |
| Enter | Restart after game over, continue after a cleared level |
| Esc | Quit |
| F1 | Show or hide the dev menu |
| F2 / F3 | Dev menu: next / previous level |
| F4 / F5 / F6 | Dev menu: restart / force game over / clear the level |

The game starts on level 0, a hand-made demo. Clearing it moves on to generated levels from level 1, and a restart after game over also starts at level 1.

## Build and run

SFML 3.1.0 and Catch2 v3.16.0 are downloaded by CMake at configure time, so the first configure needs internet access.

**Requirements:** a C++20 compiler, CMake 3.20 or newer, git.

**Linux (tested on Fedora 44, GCC 16)**
```bash
sudo dnf install gcc-c++ cmake git make freetype-devel libX11-devel libXrandr-devel \
    libXcursor-devel libXi-devel systemd-devel mesa-libGL-devel

git clone https://github.com/jhosci/arkanoid
cd arkanoid
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cd build && ./Arkanoid
```

**Windows (tested on Windows 11, MSYS2 UCRT64, GCC 15.2)**

With the UCRT64 toolchain (GCC, CMake, `mingw32-make`) in `PATH`:
```powershell
git clone https://github.com/jhosci/arkanoid
cd arkanoid
cmake -G "MinGW Makefiles" -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
cd build
.\Arkanoid.exe
```

> Run the game from the `build` folder. The font is loaded from `assets/font.ttf` relative to the working directory, and CMake copies `assets/` next to the executable. Starting it from anywhere else fails with "Failed to load font".

## Tests

```bash
ctest --test-dir build --output-on-failure
```

To see generated levels as ASCII (one digit per brick, the digit is its HP), run the hidden print test:
```bash
./build/tests "[print]"
```

<details>
<summary><b>Architecture</b></summary>

&nbsp;

The code is split into two layers. Dependencies point one way only: the app layer uses GameCore, never the other way round.

- **GameCore** (`src/core`, `src/include`): a static library with all the rules and no graphics. It is what the tests link against.
- **App layer** (`src/app`): `Game` (window and main loop), `Controller` (keyboard to `World` calls), `Renderer` (draws a `World` with SFML).

```mermaid
classDiagram
    class World {
        -GameState state_
        +tick(dt)
        +launchBall()
        +movePaddleLeft(dt)
        +movePaddleRight(dt)
        +restart()
        +startNextLevel()
    }
    class GameState {
        <<enumeration>>
        Serving
        Playing
        GameOver
        Cleared
    }
    class Ball
    class Paddle
    class Arena {
        +checkWallHit(Ball) WallContact
    }
    class Player {
        -int lives_
        -int score_
        -int level_
    }
    class Brick {
        +onHit(HitSide)
        +isDestroyed() bool
    }
    class ArmoredBrick {
        +onHit(HitSide)
    }
    class LevelParameters {
        +float fillRatio
        +int maxHP
        +float ballSpeed
        +forLevel(level) LevelParameters$
    }
    class LevelBuilder {
        +build(Layout) bricks
        +demoLevel() bricks
    }
    class LevelGenerator {
        +generate(level) Layout
    }

    World *-- Ball
    World *-- Paddle
    World *-- Arena
    World *-- Player
    World *-- LevelBuilder
    World *-- LevelGenerator
    World "1" *-- "*" Brick
    World --> GameState
    World ..> LevelParameters : reads ballSpeed
    Brick <|-- ArmoredBrick
    Arena ..> Ball : reads
    LevelGenerator ..> LevelParameters : reads
```

| Class | Responsibility |
|---|---|
| `World` | Owns every game object, runs the game loop (`tick`) and the state machine |
| `Ball` | Position, velocity, radius, bouncing and moving |
| `Paddle` | Movement clamped to the arena |
| `Arena` | Answers which wall the ball touches (`WallContact`), never changes the ball |
| `Brick`, `ArmoredBrick` | HP, score and damage rules; `ArmoredBrick` ignores hits on its armored side |
| `Player` | Lives, score, level |
| `LevelParameters` | Difficulty numbers for a level: fill ratio, max brick HP, ball speed |
| `LevelGenerator` | Level number to `Layout`, a grid of HP values, with no pixels involved |
| `LevelBuilder` | `Layout` to positioned bricks, with no randomness involved |
| `Geometry` | `circleHitRectangle` returns which side of a rectangle a circle hit (`HitSide`) |

### Design decisions

- **`Arena` is query-only.** It returns a `WallContact` and `World` decides what happens, so the arena stays trivially testable.
- **Collisions return a side, not a bool.** `World` bounces the ball only if it is moving into that side, which prevents the ball getting stuck inside a brick or a wall.
- **Physics is sub-stepped.** Each `tick` is split into 4 steps. At the top speed (700 px/s) and the longest frame the game allows (1/30 s) the ball moves about 5.8 px per step, less than its radius, so it cannot skip over the paddle or a brick.
- **Two `World` constructors.** The game one builds its own levels. The other takes explicit bricks so tests can place them exactly.
- **Bricks are `std::unique_ptr<Brick>`** so they can be polymorphic.
- **Generation and building are separate.** The generator knows nothing about pixels and the builder knows nothing about difficulty or randomness.

### Project structure

```
src/
  core/        GameCore implementation (no SFML)
  include/     GameCore headers
  app/         SFML layer: Game, Controller, Renderer, main
testing/       Catch2 tests
assets/        font
licenses/      third-party licenses
```

</details>

<details>
<summary><b>How levels are generated</b></summary>

&nbsp;

```mermaid
flowchart LR
    A["level number"] --> B["LevelParameters<br/>fillRatio, maxHP, ballSpeed"]
    A --> C["seed random engine<br/>with the level number"]
    C --> D["1 to 4 random height maps<br/>z = f(column, row)"]
    D --> E["normalize each to 0..1,<br/>sum, normalize again"]
    E --> F["mirror left half<br/>onto the right"]
    F --> G["keep the strongest cells,<br/>map values to HP"]
    B -->|fillRatio, maxHP| G
    G --> H["Layout (HP per cell)"]
    H --> I["LevelBuilder<br/>positioned bricks"]
```

Each level mixes one more random pattern every three levels, up to four: a **sine ridge** or **line ridge** (bricks follow a curve) and **sine stripes** or a **ramp** (a pattern over the whole 12x8 grid). Where patterns overlap the value is high, so those cells get tougher bricks. The cutoff is chosen so that at least the level's fill ratio of cells holds a brick, and the cells with the highest values get the highest HP.

The random engine is seeded with the level number, so level N always looks the same.

</details>

## Status

**Implemented:** gameplay loop with lives, score and game states; procedural levels with rising difficulty; `ArmoredBrick`; dev menu; unit tests for the rules and edge cases.

**Not implemented yet:** `ArmoredBrick` exists and is tested but is not placed in generated levels, so generated levels contain only ordinary bricks. There are no unbreakable bricks or power-ups.

## License

[MIT](LICENSE). Third-party licenses are in [`licenses/`](licenses/): SFML (zlib-style), Catch2 (Boost Software License 1.0) and the Adwaita Sans font (SIL Open Font License 1.1).
