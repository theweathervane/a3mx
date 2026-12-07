# Display: VSYNC and FRAME TIMING

Two settings in **OPTION MODE > SCREEN SETTING**, below SCREEN SIZE and WALLPAPER, decide how each frame
reaches your screen. Neither changes how the game plays: moves, timings and the CPU behave the same
frame for frame whatever you choose. They only change when you *see* each frame.

| Setting | Values | Default | In `configs/a3mx.cfg` (`[screen setting]`) |
|---|---|---|---|
| SCREEN SIZE | NORMAL, WIDE, WIDE NATIVE ([WIDESCREEN.md](WIDESCREEN.md)) | WIDE NATIVE | `screen_size=WIDE NATIVE` |
| VSYNC | ON, OFF | ON | `vsync=ON` |
| FRAME TIMING | AUTO, SMOOTH, ORIGINAL | AUTO | `frame_timing=AUTO` |
| FILTER | OFF and eleven shaders ([below](#filter)) | OFF | `filter=OFF` |
| HUD MESSAGES | 4:3, EDGES (WIDE NATIVE only, [WIDESCREEN.md](WIDESCREEN.md)) | EDGES | `hud_messages=EDGES` |

Both apply as soon as you change them, and are saved when you leave SCREEN SETTING. On a display whose
driver can't sync to the monitor at all, VSYNC is greyed out (the log says so); your saved setting is
kept. Both work the same with the software renderer as with the GPU one. DEFAULT sets them back to ON
and AUTO along with the game's own settings, and SCREEN SIZE to WIDE NATIVE. For one run only, `--frame-timing auto`, `smooth` or
`original` on the command line overrides FRAME TIMING.

**HUD MESSAGES** (below FILTER) only does something in WIDE NATIVE, and is greyed out at the other
screen sizes. **EDGES** moves the fight's messages (the combo count and its rating, LEVEL n SUPER COMBO
FINISH, FIRST ATTACK, COUNTER HIT, REVERSAL ...), on both players' sides and after the KO too, and
Survival's timer out to the 16:9 screen's edges, each toward its own side and as far in from the edge
as it is on the 4:3 picture; **4:3** leaves them where the game puts them. The health bars, gauges and
portraits stay where they are either way. DEFAULT sets it back to 4:3.

**Which one you're getting** is shown at the right end of the MODE MENU's bar: **ORIGINAL** in a red
box, **SMOOTH** in a blue one. If you chose SMOOTH or ORIGINAL, that is always what it says. With AUTO
it shows what AUTO picked.

**The speed never changes on its own.** SMOOTH is always 60.00 Hz and ORIGINAL always 59.94 Hz, on any
screen. AUTO picks one of the two when the MODE MENU first opens (it is ORIGINAL until then), and looks
again only when you come back to the MODE MENU or leave SCREEN SETTING; if nothing it chose from has
changed (VSYNC, the monitor's rate), it keeps its choice. It never changes while a menu is on screen
or during a fight.

## FPS COUNTER

OPTION MODE > EX. SETTING > EX. DISPLAY > **FPS COUNTER** (0.298.0, OFF by default): **ON** shows a small
white number at the top centre of the screen, above the fight's clock, in the game's own small font: the
frames that reached the monitor in the last second, read twice a second. It counts what the monitor was
given, not what the game ran, so a game that runs every frame but shows them late reads under 60. It is
drawn as game text, on every screen that has text, in NORMAL, WIDE and WIDE NATIVE alike; while a load or
a save holds the picture it keeps its last number. Kept in `a3mx.cfg` (`[ex setting] fps_counter=ON`); the
page's DEFAULT sets it back to OFF. (`src/extensions/fpscounter.c`, `src/platform/perf.c` perf_fps.)

## HEALTH GRADIENT

OPTION MODE > EX. SETTING > EX. DISPLAY > **HEALTH GRADIENT** (not SCREEN SETTING, which is full):
**ON** (the default) draws the health bars as the PSP does, shaded from green (player 1) or cyan
(player 2) at the outer end to yellow at the middle; **OFF** draws each bar's remaining health in one
solid colour, the yellow of the PSP's own bars at the middle, as the arcade game and the series before
Alpha 3 have it. The part just lost (red) and the empty bar look as they always do; if the game makes
the bar flash, the solid fill follows the colour of its middle end. It applies at once, is kept in
`a3mx.cfg` (`[ex setting] health_gradient=OFF`), and the page's DEFAULT sets it back to ON.

**OFF wins** over any other change to the health bars' colours, now or later (a gradient by ISM, for
example): such a change must ask `hud_health_solid()` (`src/extensions/cheats_unlocks.c`, used by
`src/core/object/hud.c`) first and leave the bars solid while it says so.

## FILTER

SCREEN SETTING > FILTER (0.60.0) draws the finished picture through one of RetroArch's shaders. It is
part of the **Shaders** extension (the launcher's Extensions tab), on by default; with it off the row
isn't there.

**The FILTER screen** (0.166.0): Cross on the FILTER row (the Cross symbol after its name says so)
opens a screen of its own, laid out like EX. SETTING's pages. One category at a time (its name between
EX. SETTING's side arrows, its number bottom right): **L / R** (or left / right) change the category,
**up / down** scroll its list, nine rows at a time (held: they repeat; SCORE RANKING's up / down arrows
under the list show when there are more rows above or below), **Cross / START** chooses the filter under
the cursor: it applies at once and you are back on SCREEN SETTING (`>` marks the one in use). **Circle**
goes back without changing anything. Under the list: what the filter is (its description or its
preset's path), HEAVY when it wants a strong GPU, or why it can't be shown. A filter whose preset file
is missing, or that failed when chosen this run (its preset unreadable, its shaders not compiling, or
failing while drawing), is greyed with the reason under the list and can't be chosen. Left / right on the
FILTER row itself still change the filter: through FAVOURITES when the one in use is there (OFF always
is), else within its category.

**Favourites** (0.173.0): **Triangle** stars the filter under the cursor, or unstars it. A starred
filter has the game's own star (GAME OPTION's DIFFICULTY star) after its name, in whatever category it
is shown, and is listed in **FAVOURITES**, the first category: OFF, then every starred filter. The
screen opens on FAVOURITES when the filter in use is there. A filter you unstar while looking at
FAVOURITES stays on the list until you turn away from it, so a slip is easily undone. On a new
`a3mx.cfg` the eleven tuned filters start starred; star or unstar any of them, or any other. Kept in
`a3mx.cfg` (`[screen setting]`, one `favourite=` line each, named as `filter=` names them;
`favourites=NONE` when there are none) when SCREEN SETTING closes, or at once from the pause.

**PREVIEW** (the row under FILTER, Cross): a real fight, HUD and all, to see the filter in use on the
health bars and gauges: two random fighters (random ISM and colours) on a random stage, both played by
the computer, one round, then another such fight and another (0.180.0) until you leave. PRESS (SELECT)
TO JOIN flashes above the gauges while nobody plays (0.183.0). **SELECT** on pad 1 jumps in on the
fighter on GAME OPTION's PLAYER SIDE, SELECT on pad 2 on the other one: all of that pad's buttons but
SELECT go to the fight; SELECT again hands the fighter back to the computer (in the air, it lands first).
You stay in from fight to fight. SELECT itself never reaches the game in the preview (SELECT + START
still goes back to the MODE MENU). **START** (pad 1's or pad 2's, whether playing or not) pauses the fight
with the game's pause menu (0.183.0): CONTINUE, BUTTON CONFIG, FILTER and, in place of MODE MENU,
**SCREEN SETTING**. FILTER chooses another filter as in any fight (in use and kept at once); the game's
QUIT GAME? question then YES on SCREEN SETTING leaves the preview. Circle is a fight button only (before
0.183.0 it left the preview, and START opened the FILTER screen alone). When the round ends (after the
KO or the time) the picture fades to black and the next fight fades in. Back in SCREEN SETTING, it fades
in where you left it, cursor on PREVIEW, with OPTION MODE's music. The same preview, for play testing
buttons, is PLAYER CONFIG's PREVIEW ([PLAYER_CONFIG.md](PLAYER_CONFIG.md)). It is Free Battle underneath
(its menus answered for you), so nothing is saved or recorded: no records, unlocks or saves change.

**The pause menu** (in a fight, whoever paused: 1P, 2P or 3P) has a FILTER row too, between BUTTON
CONFIG and MODE MENU. Cross on it opens the same FILTER screen over the paused fight, which shows
through its panel: Cross chooses (kept at once), Circle cancels, both back to the pause menu. The game
is paused, so a heavy preset taking a moment to build is fine there. On SCREEN SETTING, a filter name
too long for the FILTER row scrolls while the row is highlighted.

**Categories.** **FAVOURITES** first (OFF and the starred filters, above), then **TUNED**: OFF and the
eleven below, tuned for this game (starred on a new `a3mx.cfg`):

| FILTER | What it is |
|---|---|
| OFF | the picture as it is drawn (the default) |
| CRT CURVED | crt-geom: a curved tube with scanlines and a shadow mask |
| CRT LOTTES | crt-lottes: bloom, a shadow mask, a slight curve |
| CRT ROYALE | crt-royale: the most detailed tube; heavy, wants a real GPU |
| CRT GUEST | crt-guest-advanced: a sharp arcade-monitor look |
| CRT LIGHT | zfast-crt: a light CRT for integrated GPUs and handhelds |
| SCAN LIGHT, SCAN STRONG, SCAN DARK | scanlines only, at three strengths |
| SCAN OSSC | scanlines as the OSSC line doubler draws them |
| XBRZ | xBRZ: smooth pixel edges |
| SCALEFX | ScaleFX: smooth pixel edges, truer to the pixel art |

Then every other preset of libretro's slang-shaders that the game could load and build, by the folder
it is in: CRT, SCANLINES, HANDHELD, NTSC, PAL, VHS, EDGE SMOOTHING, PIXEL ART, INTERPOLATION,
ANTI-ALIASING, PRESETS, BORDER, BLUR, ... (858 presets in 28 categories at the pinned commit), each
named after its file. They come from the **catalogue**, `tools/data/shader_catalogue.tsv` in the
repository (0.171.0): made once, on 2026-11-26, for the pinned slang-shaders commit (the game loaded,
built and drew each preset, and any that failed was left out), and shipped as it is. Nothing is tested
on your machine: downloading the shaders only downloads them (before 0.171.0 it then tested every
preset in a small window for several minutes). A catalogue an older download left beside the shaders
(`.tools/slang-shaders/a3mx_catalogue.tsv`) is read instead while it is there. A new pinned commit
needs the repository's catalogue made again.
Never offered: `bezel/` (Mega Bezel needs its own layout and textures), `hdr/` (an HDR display),
`subframe-bfi/` (subframes, not drawn yet), `test/`, `spec/`, `include/`, `stereoscopic-3d/` and
`downsample/`; the download doesn't even unpack most of those. Without the shaders downloaded FILTER
offers the favourites only (nothing else could be drawn).

**CUSTOM**, last: your own presets. Put `*.slangp` files (with the shaders they use) in a `shaders`
folder beside `a3mx.cfg`, that is in your configs folder (`%APPDATA%\a3mx\configs\shaders\` on
Windows; the launcher's Paths tab says where configs are); subfolders are read too. Each is named after
its file. A preset can use the downloaded ones by a relative path (`../../...`) or have its own copies. The
`shaders` folder isn't made for you: create it. It is read when the game starts, so a preset added
while it runs shows after a restart. Your presets are listed as they are, untested: one that fails
when chosen is shown plain, greyed on the FILTER screen with the reason, and the game's log says more.

**ReShade** is not part of this: it is a different shader system (`.fx` files) that hooks the graphics
API from outside the game. If you want it, install ReShade for `a3mx.exe` (OpenGL) as for any game; it
works over the window whatever FILTER is set to.

FILTER applies as you change it and is kept in `a3mx.cfg`: one of the eleven by its name (`[screen setting]
filter=CRT GUEST`), any other by its preset's path (`filter=crt/crt-geom-deluxe.slangp`, yours as
`filter=custom:NAME.slangp`); one that isn't offered this run (its catalogue or file gone) is kept as it
was and FILTER is OFF meanwhile. DEFAULT sets it back to OFF. `--filter crt-guest` (or a path, or a
name) chooses one for a single run without saving it.

**It needs two things that are not part of this project**, and without either the picture is simply
shown plain (the log and `last_run.txt`'s `filter=` line say which is missing and where it looked):

1. **The shaders:** libretro's slang-shaders. The launcher's **Dependencies** tab has a **Download the
   FILTER shaders** button (or `python tools/shaders.py`): the commit pinned in `tools/data/pins.json`,
   about 55 MB unpacked, into `.tools/slang-shaders/`, kept only if the presets match their SHA-256.
   FILTER then offers what the repository's catalogue lists (above); nothing is tested.
2. **The library:** [librashader](https://github.com/SnowflakePowered/librashader) (MPL-2.0),
   `librashader.dll` on Windows, `librashader.dylib` on macOS, `librashader.so` on Linux, in
   `.tools/librashader/` (also found in `.tools/` itself, in the checkout, beside `a3mx.exe` in
   `build/`, or beside the launcher). Built with the OpenGL runtime and, since 0.176.0, the one the
   Vulkan / DirectX 12 / Metal renderer needs on the system (Vulkan and Direct3D 12 on Windows, Vulkan
   on Linux, Metal on macOS); never Direct3D 9 / 11 (no D3DX9_43 or Visual C++ runtime needed). One
   built before 0.176.0 (OpenGL only) is used until you make it again: FILTER then works on OpenGL
   and is UNAVAILABLE on the others; the launcher's Dependencies tab offers **Get librashader...**
   again and a build ends with a note saying so (`build.sh --librashader` / `build.cmd --librashader`
   makes it again; 0.177.1). With DirectX 12, FILTER also needs
   Microsoft's shader compiler beside the game (`dxcompiler.dll`, `dxil.dll`: `build.cmd` puts them
   in `build/` from the pinned DirectXShaderCompiler release). **A release's download has it already**, and a release can't go out without it. From a
   clone, the launcher's **Dependencies > Get librashader...** (or `build.cmd --librashader`, or
   `python tools/librashader.py`) downloads the one the project's pipeline built from librashader's
   source at the commit pinned in `pins.json` (its `prebuilt` URL, checked against its SHA-256),
   where one is published for your system. Where there is none it is built here instead, once: that
   needs [Rust](https://rustup.rs) 1.88 or later (the launcher links to rustup.rs, or installs Rust
   into `.tools/rust/` for you: nothing in your home folder or PATH) and, on Windows, Microsoft's
   C++ build tools ("Build Tools for Visual Studio", "Desktop development with C++"), which it
   checks for and links to but doesn't install. A source folder you unpacked into `.tools/`
   (`librashader-*`) is used if it is the pinned one. Building takes ten minutes or more; `--clean`
   keeps the result. You can also put a library you have there yourself.

FILTER works with every GPU renderer: OpenGL (and the software renderer shown through OpenGL), and since
0.176.0 Vulkan, DirectX 12 and Metal (`src/platform/shader_sdlgpu.c`, Metal in `shader_sdlgpu_mtl.m`:
librashader's runtime for that API, drawing into the SDL3 GPU renderer's own work through the project's
patch to SDL, `cmake/patches/sdl-gpu-native-handles.patch`). The eleven tuned filters draw the same on
Vulkan and DirectX 12 as on OpenGL (checked frame against frame). Where it can't be had on that renderer
(an SDL built without the patch, a librashader without the API's runtime, DirectX 12 without
`dxcompiler.dll` / `dxil.dll` beside the game), SCREEN SETTING greys FILTER, its value
reads UNAVAILABLE (PREVIEW still runs; 0.180.0), and the log says which; the chosen filter is kept. Metal is built from the same code
but not yet tried on a Mac.
The shader sees the picture at the game's own 480 x 272, so the scanlines are the game's rows
whatever Resolution is set to. Implementation: `src/platform/shader_gl.c`, the list in `shader.h` and
`shader_list.c`, the screen in `src/extensions/filterscreen.c`, the preview in `preview.c`, the
pause menu's row in `pausefilter.c`. `--dump-filtered` makes `--dump` save the picture as the filter
drew it (screenshots).
Tried by the maintainer on Windows with a library built locally (2026-11); not yet on Linux or macOS.

## VSYNC

- **ON** (recommended): each frame is handed to the monitor between refreshes, so the picture never
  tears.
- **OFF**: frames go out the moment they're ready. Input reaches the screen a few milliseconds
  sooner, but you'll see tearing: a line across the picture where the top and bottom come from different
  frames. On most screens it's very noticeable in a fighting game.

### Laptops with two GPUs (Vulkan, DirectX 12)

Many gaming laptops show everything through the processor's own GPU (the built-in screen, and often the
USB-C / USB4 / Thunderbolt ports and docks), while games run on the NVIDIA or AMD one. A frame drawn on one
GPU and shown by the other is copied across, and Windows can show such a frame torn in a window even with
VSYNC ON (Microsoft's KB 3158621).

The Vulkan and DirectX 12 renderers draw on the high-performance GPU, as OpenGL does (the log says which:
`SDL GPU: rendering on ...`, and whether the window's monitor is plugged into the other one). The choice
doesn't depend on FILTER, so every downloaded filter can be switched to in the game, the heavy CRT ones at
4K included, which a processor's own GPU can't keep up with. If a window tears, draw on the GPU that shows
it: pick that card on the launcher's GPU row, or `--gpu saving` (or `A3MX_GPU=saving`). A card picked on
the GPU row is always the one used.

(0.297.1 and 0.297.2 drew on the monitor's GPU by themselves; 0.297.3 went back to the high-performance
one.)

## FRAME TIMING

The PSP runs the game at **59.94** frames a second. Most PC monitors refresh at **60** Hz (or 120, 144,
...). The two don't divide evenly, and FRAME TIMING decides what to do about it.

### SMOOTH

The game runs at **60.00** frames a second. On a 60 Hz screen that's one frame per refresh, so no
frame is ever shown twice. On 120 Hz each frame is shown for exactly two refreshes, on 180 Hz three,
on 240 Hz four, and so on for any multiple of 60 up to 480 Hz.

- That's **0.1 % faster** than the PSP: one extra frame every 16.7 seconds, about 11 seconds over a
  three-hour session. You won't feel it, and the game's own timings (frames of startup, recovery, hit
  stun) don't change, because they're counted in frames, not seconds.
- The sound is played 0.1 % faster to match (1.7 cents: far below what anyone can hear), so it never
  drifts out of step or skips.
- With VSYNC ON and a screen at a multiple of 60 Hz, the monitor sets the pace: at 60 Hz each frame
  waits for the refresh; at 120 Hz and up the game times each frame to exactly two (three, four ...)
  of the monitor's refreshes (0.50.1). Anywhere else (VSYNC off, VRR, 75 / 144 / 165 Hz) a 60.00 Hz
  timer does, so you still get SMOOTH's speed, but the monitor may show some frames a refresh longer
  than others.

### ORIGINAL

Exactly **59.94** frames a second, as on the PSP.

- On a 60 Hz monitor, 0.06 refreshes a second are left over, so **one frame is shown twice about every
  16.7 seconds**: a small hitch. That isn't a fault, it's the arithmetic of 59.94 on 60.
- To get ORIGINAL timing without hitches, change the display instead:
  - **VRR** (G-Sync, FreeSync, "Adaptive Sync"): the monitor refreshes whenever a frame arrives, so
    59.94 is shown perfectly. Turn it on in your graphics driver and monitor; keep VSYNC ON in the game
    and play full screen.
  - A **59.94 Hz display mode**, if your monitor or TV offers one (Windows: Display settings > Advanced
    display > Choose a refresh rate, where it may be listed as 59.94 or 59 Hz). There the monitor sets
    the pace.

### AUTO (default)

Picks for your screen when the MODE MENU opens and when you leave SCREEN SETTING:

| Your screen | AUTO gives |
|---|---|
| 60, 120, 180, 240 Hz ... (a multiple of 60), VSYNC ON | **SMOOTH**, paced by the monitor |
| A 59.94 Hz mode (or 119.88 ...) | **ORIGINAL**, paced by the monitor |
| VRR at 60 Hz, or a swap that doesn't wait for the monitor | **ORIGINAL** (59.94 Hz timer: perfect with VRR) |
| VRR at 120 Hz and up | **SMOOTH** (since 0.50.1: smooth with VRR too; choose ORIGINAL for the PSP's speed) |
| 75, 144, 165 Hz ..., VSYNC OFF | **ORIGINAL** (59.94 Hz timer) |

If AUTO picked SMOOTH and the swap then turns out not to wait for the monitor, the game stays SMOOTH
on a 60.00 Hz timer until the next time AUTO looks, and AUTO is ORIGINAL from then on for that run.

Choose SMOOTH or ORIGINAL yourself to have that speed everywhere.

Settings saved by 0.48 and earlier said SMOOTH when nobody had chosen it (it was the default, and it
already fell back to ORIGINAL's timing where it couldn't keep in step). They're read as AUTO, which
does the same. A SMOOTH you choose from 0.49.0 on stays SMOOTH.

## Checking what you get

Play for a minute (a fight is best), quit, and open `logs/last_run.txt` in your a3mx folder ([SAVES.md](SAVES.md)):

| Line | Meaning |
|---|---|
| `frame_timing=` | the setting: AUTO, SMOOTH or ORIGINAL |
| `frame_timing_given=` | what you got, as the MODE MENU shows it: SMOOTH or ORIGINAL |
| `pacing=` | what was used: `the monitor, 60.00 Hz`; at 120 Hz and up `the monitor's rate, 120.00 Hz, each frame shown twice, timed by the clock`; or `timer, 59.94 Hz (...)` / `timer, 60.00 Hz (...)` with the reason |
| `vsync=`, `refresh_hz=` | VSYNC, and your monitor's rate as Windows (or macOS, Linux) reports it |
| `hitches=` | frames shown longer than they should be. SMOOTH at 60 or 120 Hz: none apart from loads (the boot, the screen before a fight, round starts). ORIGINAL at 60 Hz: about one per 17 s |
| `started=` | when the run started, by the PC's clock: add a hitch's seconds to it to find it in Windows' Event Viewer (a USB-C dock or a driver failing at that moment) |
| `hitch_N=` | the 64 longest hitches, in time order: `seconds,frame,ms_on_screen,screen,fight_screen,held,disc_kb,busy_ms,swap_ms,idle_ms`. `screen` / `fight_screen` are the game's (GAME + 0 / + 2; in a fight `screen` is 2), `held` 1 when the display was being held through a load, `disc_kb` what was read from the disc since the frame before. `busy_ms` is the game's own work on that frame (running and drawing it), `swap_ms` the wait for Windows (or the driver, the monitor) to take the frame, `idle_ms` the frame timing's sleep. A hitch with `disc_kb` above 0 or `held` 1 is a load; one with a long `swap_ms` and a short `busy_ms` is the PC's display path stalling, not the game; one in a fight with a long `busy_ms` is the one to report. A hitch of a second or more is also written to the log as it happens |
| `shown_p99_ms=` | how long 99 % of frames stayed on screen: about 16.7 (17.0) at 60 and 120 Hz |
| `audio_ratio=` | how much faster sound is played (SMOOTH: about 1.0010 at 60 Hz; ORIGINAL: 1.0000) |

The launcher's bug report copies these into the issue for you
([REPORTING_ISSUES.md](REPORTING_ISSUES.md)).

## How it works

- The game's own clock never changes. The kernel (`src/platform/kernel.c`) still steps it by one PSP
  vblank, 1/59.94 s, per frame, so the per-frame hashes and every parity test are the same either way.
  The tests run with `--fast`, which doesn't wait for the wall clock at all.
- **ORIGINAL:** the kernel waits until 1/59.94 s after the previous frame. On Windows that wait uses a
  high-resolution timer and spins the last ~0.7 ms (0.35.3), so frames start on time.
- **SMOOTH's timer** (where the monitor can't set the pace): each frame is anchored to a 60.00 Hz grid
  (`rt_pace_anchor`, which takes a signed offset now) and the frame's timeline is scaled by 1000/1001.
- **AUTO** chooses SMOOTH or ORIGINAL at a decision point (`pacing_decide`: `padicons.c` when the MODE
  MENU opens, `screensetting.c` when SCREEN SETTING closes) and is then exactly that setting. SMOOTH is
  paced by the monitor only at a multiple of 60.00, ORIGINAL only at a multiple of 59.94; anywhere else
  each runs on its own timer. `pacing_given()` (the setting, or AUTO's choice; never the measured rate)
  feeds the MODE MENU's badge and `frame_timing_given=`. Before 0.60.0 the badge followed the measured
  rate, so SMOOTH on a 60 Hz monitor measuring about 59.97 Hz showed SMOOTH and ORIGINAL in turn.
  `ctest -R pacing_rules` (`tests/pacing_test.c`) checks these rules against simulated monitors.
- **Paced by the monitor** (`src/platform/pacing.c`):
  - The kernel squeezes each frame's timeline (every wait in it, not only the vblank) so that it ends
    about 4 ms before the monitor's next refresh is due (`pacing_time_scale`).
  - The swap then waits for the refresh, and the time it came back starts the next frame's clock
    (`rt_pace_anchor`).
  - Sound is sped up by the measured frame rate over 59.94 (`host_audio_ratio`,
    `SDL_SetAudioStreamFrequencyRatio`), checked every 120 frames.
  - The monitor's rate is checked every 60 frames. This is how it runs at **one refresh a frame**
    (60 Hz, 59.94 Hz), swap interval 1.
  - **At two or more refreshes a frame** (120, 180, 240 Hz ..., up to 8) it is "clocked" instead (0.50.1):
    a timer at exactly n of the monitor's reported refreshes (16.667 ms at 120.00 Hz, kept to the
    fraction of a microsecond so it doesn't drift), swap interval 1, so each frame goes out at the next
    refresh. Nothing is measured from the swap and nothing below this applies; `pacing=` says "the
    monitor's rate, 120.00 Hz, each frame shown twice, timed by the clock". 0.35.3 - 0.50.0 used a swap
    interval of n instead, which in full screen on a 120 Hz NVIDIA laptop made frames miss their refresh
    from the QSound logo until the fallbacks below gave up, up to 13 s.
  - The frame is ready at most 0.45 of a frame before its refresh (kept under a refresh with the
    desktop compositor's wait, which waits for the next refresh only).
  - A swap that doesn't wait (frames shown faster than the monitor refreshes, as when a driver forces
    vsync off) turns SMOOTH off until the window changes, with a warning in the log.
  - Frames that keep missing their refresh (more than 6 of 120, two checks in a row) turn SMOOTH off
    until the window changes (0.48.2).
- Held frames (loads and saves kept off screen) are always timed as ORIGINAL, since nothing is
  presented. So are the frames shown while the window settles (the first 120, and after each change
  between full screen and a window), since none of them is anchored to a refresh.
- Frame times and hitches: `src/platform/perf.c` ([BUILDING.md](BUILDING.md), `--perf-log`).
- Trying it without a real monitor: `A3MX_TEST_VBLANK_HZ=60` makes every swap wait for a simulated
  60 Hz vblank, and makes the monitor's rate read 60 Hz. With `xvfb-run -a` and `SDL_AUDIODRIVER=dummy`
  that runs anywhere. `A3MX_TEST_VBLANK_HZ=0` reports 60 Hz but doesn't wait, which tries the fallback.
  The simulated swap honours the swap interval; `A3MX_TEST_SWAP_INTERVAL_MAX=1` makes it ignore
  anything above 1, as some drivers do, and `A3MX_TEST_SWAP_FROM_CALL=1` counts the interval from the
  swap instead of from the last frame shown (as that laptop's driver did in full screen). Since 0.50.1 a
  swap interval above 1 is never asked for, so neither changes anything at 120 Hz: 1 hitch in 1500
  frames either way (0.50.0, from the call: 6, and every frame missed its refresh for 6 s). Run it `--windowed --renderer none`: the software renderer
  takes ~17 ms a frame on a small cloud machine, which hides the pacing.
  Compare `hitches` and `audio_ratio` in `logs/last_run.txt`, or the `shown_interval_us` column of
  `--perf-log`.
