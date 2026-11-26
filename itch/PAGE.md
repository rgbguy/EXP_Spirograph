# itch.io page kit: Spirograph Maker

Page: https://rgbguy.itch.io/spirograph-maker

Everything below goes into **Edit project** or **Edit theme** on itch.io. To keep the formatting, open this file on GitHub (rendered), select the description, then copy and paste it into the itch editor. Headings, lists and tables carry over.

## 1. Images

| itch field | File | Size |
|---|---|---|
| Cover image (Edit project, right column) | `itch/cover.png` | 630 × 500 (itch's recommended size) |
| Banner (Edit theme → Images → Banner) | `itch/banner.png` | 960 × 300, transparent: it has no box of its own and melts into the page background |
| Background image (Edit theme → Images → Background, repeat) | `itch/background.png` | 512 × 512 tile, the same one as your profile |
| Screenshots (Edit project, right column), in this order | `screenshots/spirograph.gif`, `screenshots/controls.png`, `screenshots/ribbons.png`, `screenshots/moire.png` | 1920 × 1080 stills; the GIF is 640 × 360, 0.2 MB |

itch recommends 3 to 5 screenshots. A GIF counts as one, and the first screenshot is the one shown in pop-ups on browse pages.
Once you upload the banner, it replaces the page title, so you don't need both.

## 2. Short description or tagline

> Chain up to 10 spinning arms and watch them draw spirograph patterns in real time.

## 3. Description (copy from here down to section 4)

---

## Draw with spinning arms

Spirograph Maker chains up to 10 rotating arms end to end. Each arm has a **length** (radius) and a **speed** (frequency). The tip of the last arm leaves a glowing trail, and that trail becomes the pattern.

Change any slider while it runs and the drawing reacts straight away. Whole-number speeds close into neat, symmetric flowers. A tiny change like 2 → 2.01 makes the pattern drift and weave into dense ribbons.

## Features

- 1 to 10 connected arms, each with its own radius and frequency
- A live trail of up to 200,000 points
- Speed control, from frozen to 5×
- Follow-the-pen camera
- Hide the panel for clean screenshots, plus fullscreen
- Tiny download, nothing to install

## Controls

| Key | Action |
|---|---|
| **F** | Fullscreen on / off |
| **U** | Hide / show the control panel (and the cursor) |
| **C** | Clear the trail |
| **X** | Camera follows the pen tip |
| **Esc** | Quit |

Use the mouse on the **Spirograph Controls** panel. Ctrl + click any slider to type an exact value.

## Try these

| Look | Num Segments | Radius 1, 2, 3 | Freq 1, 2, 3 |
|---|---|---|---|
| 6 loops | 2 | 40, 20 | 1, 7 |
| 12-petal rosette | 2 | 40, 35 | 1, 13 |
| 8 loops with curls | 3 | 40, 25, 12 | 1, 9, 17 |
| Woven ribbons | 3 | 40, 30, 10 | 1, 2.01, 11 |
| Moiré ring | 2 | 40, 30 | 1, 3.03 |

Press **C** after changing values to start a clean drawing. Whole-number patterns finish in a few seconds. The ribbons and the moiré ring keep growing, so leave them running for a few minutes.

## How it works

Arm 1 spins around the centre. Arm 2 is attached to the tip of arm 1 and spins at its own speed, and so on down the chain. The pen sits on the tip of the last arm, so its position is the sum of every arm:

**pen = r₁·(cos f₁t, sin f₁t) + r₂·(cos f₂t, sin f₂t) + …**

That's the same idea as epicycles and Fourier series. Here's a handy rule: with whole-number frequencies and Freq 1 = 1, the number of loops is **Freq 2 − Freq 1**. So 1 and 7 gives 6 loops, and 1 and 13 gives 12 petals.

## System requirements

- Windows 10 or 11 (64-bit)
- Any graphics card with OpenGL. It uses the classic fixed-function pipeline, so even old integrated GPUs work.

## Install

1. Download and unzip into a normal folder (Desktop, Downloads). Not inside Program Files.
2. Run the `.exe`.
3. If Windows shows "Windows protected your PC", click **More info → Run anyway**. The app isn't code-signed.

The app writes a small `Log.txt` next to the exe, which is why the folder must be writable.

## Source code

Open source on GitHub: **https://github.com/rgbguy/EXP_Spirograph**
C++ · Win32 · OpenGL (fixed-function) · Dear ImGui

## Credits

Made by **RGBguy**, more at [rgbguy.in](https://rgbguy.in).
UI by [Dear ImGui](https://github.com/ocornut/imgui) (Omar Cornut, MIT licence).

---

## 4. Metadata (Edit project)

| Field | Value |
|---|---|
| Kind of project | Downloadable |
| Classification | Tools |
| Release status | Released |
| Pricing | Free (or "$0 or donate" if you'd like tips) |
| Upload | Upload `itch/SpirographMaker-Windows.zip` (not in git, made locally), tick **Windows**, and delete the old file. New build: the window title is "rgbguy's Spirograph Maker" and the icon is your gamepad logo |
| Tags (max 10) | `spirograph`, `generative-art`, `procedural-generation`, `math`, `geometry`, `abstract`, `relaxing`, `opengl`, `cpp`, `imgui` |
| Made with | C++, OpenGL, Dear ImGui |
| Inputs | Keyboard, Mouse |
| Languages | English |
| Average session | A few minutes |
| Links | Source code: https://github.com/rgbguy/EXP_Spirograph · Homepage: https://rgbguy.in |
| AI disclosure | Your call, based on how the app was made. The cover, banner and screenshots are renders from the app itself, not AI images. |
| Trailer (optional) | A YouTube link to a short of the app adds a "Watch trailer" button on browse pages |

## 5. Theme (Edit theme)

| Setting | Value |
|---|---|
| BG | `#0B0D16` (your profile's base colour) |
| Background image | `itch/background.png`, repeat |
| BG2 | `#0B0D16`, BG2 alpha about 80% (More options). The tile shows faintly through the column, and the transparent banner sits on it with no edge. |
| Text | `#EEF1F8` |
| Link / Buttons | `#FFB347` (the trail's orange) |
| Header font / Body font | Inter (Google Fonts) |
| Screenshots | Sidebar |
