rgbguy's Spirograph Maker
=========================

Chain up to 10 spinning arms and watch them draw spirograph patterns in real time. Each arm has a
length (radius) and a speed (frequency); the tip of the last arm leaves the trail that becomes the
drawing. Move any slider while it runs and the pattern changes straight away.


Running it
----------
No install, no extra libraries. Unzip into a normal folder (Desktop, Downloads) and run
SpirographMaker.exe. It writes Log.txt and imgui.ini (where you left the panel) next to the exe,
so don't run it from Program Files. To remove it, delete the folder.


Controls
--------
F             fullscreen on / off
U             hide / show the control panel and cursor (for clean screenshots)
C             clear the trail
X             the camera follows the pen
Esc           quit
Mouse         the Spirograph Controls panel: speed, trail, number of arms, radius and frequency
              of each arm. Ctrl + click a slider to type an exact value.


Try these
---------
6 loops             2 segments   radius 40, 20        freq 1, 7
12-petal rosette    2 segments   radius 40, 35        freq 1, 13
8 loops with curls  3 segments   radius 40, 25, 12    freq 1, 9, 17
Woven ribbons       3 segments   radius 40, 30, 10    freq 1, 2.01, 11
Moire ring          2 segments   radius 40, 30        freq 1, 3.03

Press C after changing values to start a clean drawing. With whole-number frequencies the number
of loops is the difference between them (1 and 7 give 6 loops). The ribbons and the moire ring
keep growing: leave them running for a few minutes.


"Windows protected your PC"
---------------------------
Spirograph Maker is a small independent program without a paid code-signing certificate, so
Windows SmartScreen may warn you the first time you start it. Click "More info", then "Run anyway".


Requirements
------------
- Windows 10 or 11, 64-bit.
- A graphics card with OpenGL (it uses the classic fixed-function pipeline, so almost any PC works).


Problems?
---------
If it closes straight away, Log.txt next to the exe says how far it got. The folder must be
writable for the log to be created.


Credits
-------
Made by rgbguy (https://rgbguy.in). Source: https://github.com/rgbguy/EXP_Spirograph
Third-party code (Dear ImGui): see THIRD_PARTY_LICENSES.txt.
