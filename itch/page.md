# Spirograph Maker: itch.io page

Paste-ready. Placeholders: `{YOUTUBE_URL}` (optional).
Page: https://rgbguy.itch.io/spirograph-maker. The field-by-field order is in `CHECKLIST.md`.

## Fields

| Field | Value |
| --- | --- |
| Title | Spirograph Maker |
| Tagline | Chain up to 10 spinning arms and watch them draw spirograph patterns in real time. |
| Kind / Classification | Downloadable · Tools |
| Release status | Released |
| Pricing | $0 or donate |
| Upload | `SpirographMaker-windows-x64.zip`, tick **Windows** (delete the old file) |
| Genre | leave empty (Tools) |
| Tags | spirograph, generative-art, procedural-generation, math, geometry, abstract, relaxing, sandbox, opengl, imgui |
| AI disclosure | your call: see `CHECKLIST.md` row 12 |
| Inputs | Keyboard, Mouse |
| Average session | A few minutes |
| Languages | English |
| Made with | C++, OpenGL, Dear ImGui |
| Trailer | `{YOUTUBE_URL}` |

## Description (paste into the HTML view)

```html
<h2>Draw with spinning arms.</h2>

<p>Spirograph Maker chains up to 10 rotating arms end to end. Each arm has a length and a speed.
The tip of the last arm leaves a glowing trail, and that trail is the drawing. Move any slider
while it runs and the pattern changes straight away.</p>

<h3>Whole numbers make flowers, decimals make ribbons</h3>
<p>With whole-number speeds the pattern closes into a neat, symmetric flower, and the number of
loops is the difference between the speeds: 1 and 7 give 6 loops, 1 and 13 give 12 petals. Change
a 2 to 2.01 and it never quite closes, so it slowly turns and weaves into dense ribbons.</p>

<h3>Try these</h3>
<ul>
  <li><strong>6 loops</strong>: 2 segments, radius 40 / 20, freq 1 / 7</li>
  <li><strong>12-petal rosette</strong>: 2 segments, radius 40 / 35, freq 1 / 13</li>
  <li><strong>8 loops with curls</strong>: 3 segments, radius 40 / 25 / 12, freq 1 / 9 / 17</li>
  <li><strong>Woven ribbons</strong>: 3 segments, radius 40 / 30 / 10, freq 1 / 2.01 / 11</li>
  <li><strong>Moiré ring</strong>: 2 segments, radius 40 / 30, freq 1 / 3.03</li>
</ul>
<p>Press <strong>C</strong> after changing values to start a clean drawing. The flowers finish in
seconds; leave the ribbons and the moiré ring running for a few minutes.</p>

<h3>Controls</h3>
<ul>
  <li><strong>F</strong>: fullscreen</li>
  <li><strong>U</strong>: hide or show the panel and cursor, for clean screenshots</li>
  <li><strong>C</strong>: clear the trail</li>
  <li><strong>X</strong>: the camera follows the pen</li>
  <li><strong>Esc</strong>: quit</li>
</ul>
<p>Everything else is in the Spirograph Controls panel: speed (0 to 5x), trail length (up to
200,000 points), the number of arms, and each arm's radius and frequency. Ctrl + click a slider to
type an exact value.</p>

<h3>How it works</h3>
<p>The pen is the sum of every arm: pen = r1 (cos f1 t, sin f1 t) + r2 (cos f2 t, sin f2 t) + ...
These are epicycles, the same idea as a Fourier series. The source is on GitHub:
<a href="https://github.com/rgbguy/EXP_Spirograph">github.com/rgbguy/EXP_Spirograph</a>.</p>

<p>One small .exe (2.5 MB), C++ and OpenGL, no engine. Windows 10 or 11 (64-bit) and any graphics
card with OpenGL.</p>

<p><small>UI: Dear ImGui by Omar Cornut (MIT licence). More from rgbguy at
<a href="https://rgbguy.in">rgbguy.in</a>.</small></p>
```

## Download & install instructions

```
No install, no extra libraries.

1. Unzip into a normal folder (Desktop, Downloads) and run SpirographMaker.exe.
2. If Windows says "Windows protected your PC": More info > Run anyway (it's an unsigned indie app).

Needs Windows 10 or 11 (64-bit) and a graphics driver with OpenGL.

It writes Log.txt and imgui.ini (where you left the panel) next to the exe, so don't run it from
Program Files.
Quit: Esc.
Uninstall: delete the folder.
```

## Screenshots, in upload order (captions for alt text)

1. `screenshots/spirograph.gif`: "Three arms drawing an 8-loop pattern."
2. `screenshots/controls.png`: "The control panel: speed, trail, and a radius and frequency for every arm."
3. `screenshots/ribbons.png`: "Freq 1, 2.01 and 11: a speed that is almost whole weaves ribbons."
4. `screenshots/moire.png`: "Freq 1 and 3.03, left running: a moiré ring."
5. Optional: `screenshots/pattern-rosette.png`, `screenshots/pattern-loops.png` (600 x 600 tiles).
