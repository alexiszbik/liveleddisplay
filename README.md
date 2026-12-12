# liveleddisplay
LED Matrix animated for my live setup

## Build with PlatformIO (VS Code)

1. Install the [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) extension in VS Code (or Cursor).
2. Open this folder as the project root.
3. Use the PlatformIO sidebar: **Build** (`pio run`), **Upload** (`pio run -t upload`), **Serial Monitor** (9600 baud).

CLI (uses the PlatformIO Core in `~/.platformio/penv` if installed with the extension):

```bash
pio run -e zero
pio run -e zero -t upload
pio device monitor -b 9600
```

Board: **Arduino Zero** (SAMD21), programming/debug port (EDBG). All PlatformIO settings live in `platformio.ini`.

### Source layout

```
src/
  main.cpp              # entry point (setup / loop), MIDI
  Scene.h, Palette.h, … # shared core (display, timing, palettes)
  scene/                # visuals + MessageScene base + SceneLoader
```

Scene memory (stress test / heap): [docs/SceneArena.md](docs/SceneArena.md).

PlatformIO builds `main.cpp` directly (no `.ino`).

Libraries are pulled from the PlatformIO registry via `platformio.ini` (notably **Adafruit Protomatter** for the LED matrix).

# Program Change Descriptions

Below is a table describing the different program numbers and their corresponding scenes.

| **Program Number** | **Description** |
|--------------------|-----------------|
| 3                  | **Brighter Beat** (BigVu, vertical, default palette) |
| 5                  | **Spiral** |
| 6                  | **Say: Brighter** (FlashingSign, custom palette) |
| 7                  | **End Brighter / Expect the Unexpected** (SquareDrops, blue) |
| 8                  | **Plasma** |
| 9                  | **Lasers** |
| 10                 | **Gfx** (Smiley, orange palette) |
| 11                 | **Expect the Unexpected + Drums** (RandomYMNK, rainbow palette) |
| 16                 | **Pers Intro** (Sticks, red palette) |
| 17                 | **Pers Kick** (BigVu, horizontal, red palette) |
| 18                 | **Pers Drop** (RectangleGroup, blue palette) |
| 19                 | **Pers End** (Kaomojis, rainbow palette) |
| 20                 | **PixNoise** |
| 21                 | **SquareDrops** (yellow and red palette) |
| 23                 | **Hopes Intro** (RainDrops, blue palette) |
| 24                 | **Hopes Toms** (BigVu, vertical, blue palette) |
| 25                 | **Water** (Osc, cyan palette) |
| 26                 | **Turnstile** |
| 27                 | **Osc** (blue and cyan palette) |
| 28                 | **Animaux Intro** (SquareDrops, red, trail) |
| 29                 | **Animaux Kick** (Arrows) |
| 30                 | **Animaux End** (BigYMNK, rainbow palette) |
| 31                 | **Fantasy** (MovingSign, blue palette) |
| 32                 | **Fantasy** (MovingSign, rainbow palette) |
| 33                 | **Fantasy** (MovingSign, rainbow palette, reversed mode) |
| 36                 | **BiBimBap** (BigVu, horizontal, green palette) |
| 37                 | **Vortex** |
| 41                 | **Raindrops Rainbow** (RainDrops, rainbow palette) |
| 43                 | **Tir3d of Technology** (StarTour) |
| 44                 | **Friendship & Bravery** (AutoVu, blue palette) |
| 45                 | **Circles** (blue palette) |
| 46                 | **Friendship & Bravery** (AutoVu, custom palette) |
| 47                 | **FlashingSign** (gray palette, friendship mode) |
| 48                 | **FlashingSign** (rainbow palette, friendship mode) |
| 51                 | **Test Hearth** (Gfx, heart, red palette) |
| 52                 | **Test Hearth** (Gfx, heart, rainbow palette, contour mode) |
| 53                 | **Intro** |
| 54                 | **Fill Outside** (BigYMNK, rainbow palette, reversed mode) |
| 55                 | **FlashingSign** (gray palette, version) |
| 60                 | **Explode** |
| 65                 | **BigVu, Vertical** (default palette) |
| 66                 | **Sticks** (rainbow palette) |
| 68                 | **L'Amour** (SquareDrops, rainbow palette, wash) |
| 69                 | **Gfx** (rainbow palette, star, normal mode) |
| **Default**        | **SquareDrops** (rainbow palette, randomOnce mode) |
