# Spirograph Maker

Chain up to 10 spinning arms and watch them draw spirograph patterns in real time.
C++ · Win32 · OpenGL fixed-function pipeline · Dear ImGui

![Spirograph Maker drawing a pattern](screenshots/spirograph.gif)

**Download for Windows:** [rgbguy.itch.io/spirograph-maker](https://rgbguy.itch.io/spirograph-maker)

![The app with its control panel](screenshots/controls.png)

## What it does

Each arm has a **length** (radius) and a **speed** (frequency). Arm 2 is attached to the tip of arm 1, arm 3 to the tip of arm 2, and so on. The tip of the last arm leaves a trail, and that trail is the drawing. Change any slider while it runs and the pattern reacts straight away.

| 12-petal rosette | 8 loops with curls | Woven ribbons |
|---|---|---|
| ![Rosette](screenshots/pattern-rosette.png) | ![Loops](screenshots/pattern-loops.png) | ![Ribbons](screenshots/pattern-ribbons.png) |
| 2 arms · radius 40, 35 · freq 1, 13 | 3 arms · radius 40, 25, 12 · freq 1, 9, 17 | 3 arms · radius 40, 30, 10 · freq 1, 2.01, 11 |

## The maths

The pen position is the sum of every arm:

```
pen(t) = Σ  rᵢ · ( cos(fᵢ·t), sin(fᵢ·t) )
```

That's epicycles, the same idea as a Fourier series. With whole-number frequencies and `f₁ = 1`, the pattern has `f₂ − f₁` loops (1 and 7 gives 6 loops, 1 and 13 gives 12 petals). With more arms, the symmetry is the greatest common divisor of the differences (1, 9, 17 → gcd(8, 16) = 8 loops). Non-whole numbers such as 2.01 never close, so the curve slowly rotates and weaves into ribbons.

## Controls

| Key | Action |
|---|---|
| `F` | Fullscreen on / off |
| `U` | Hide / show the control panel and cursor |
| `C` | Clear the trail |
| `X` | Camera follows the pen tip |
| `Esc` | Quit |

The **Spirograph Controls** panel has speed (0 to 5×), trail length (up to 200,000 points), sample interval, the number of arms (1 to 10), and radius and frequency for each arm. Ctrl + click a slider to type an exact value.

## Build from source

You need Windows and Visual Studio 2022 with the **Desktop development with C++** workload (Visual Studio, not VS Code).

1. Open **x64 Native Tools Command Prompt for VS 2022** from the Start menu.
2. `cd` into this folder.
3. Run `run.bat`. It deletes the old build, compiles everything with `cl.exe`, links `Window.exe` and starts it.

A prebuilt `Window.exe` is also in the repo.

## Files

| File | What it is |
|---|---|
| `Window.cpp` | Win32 window, OpenGL setup, the spirograph maths and drawing, the ImGui panel |
| `Window.h`, `Window.rc`, `rgbguy.ico` | Resource IDs, resource script, app icon |
| `imgui*.cpp`, `imgui*.h`, `imstb_*.h` | [Dear ImGui](https://github.com/ocornut/imgui) with the Win32 + OpenGL2 backends |
| `run.bat` | Build-and-run script |
| `itch/` | itch.io page kit: `page.md` (paste-ready text), `CHECKLIST.md`, cover, banner, background |
| `release/` | `README.txt` and `THIRD_PARTY_LICENSES.txt` that go in the download zip |

## Credits

Made by [RGBguy](https://rgbguy.in). UI by [Dear ImGui](https://github.com/ocornut/imgui) (Omar Cornut, MIT licence).
