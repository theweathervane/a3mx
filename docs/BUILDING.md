# Building (developers)

Players: the [README](../README.md#how-to-play-quick-guide) is all you need. This page is for working on the decomp:
the tools, every option, and the day-to-day loop.

## Tools

CMake 3.25+, Ninja and Clang, and Python 3.9+, on every system. No Visual Studio and no PowerShell.

- **Windows:** nothing to install. `build.cmd` downloads Python (if you have none), LLVM-MinGW,
  CMake and Ninja into `.tools\` the first time, each pinned to a release (and checked against its
  SHA-256). It uses your own Python only if it is 3.9+ and can verify HTTPS certificates; a Python
  that another program put on the PATH without a certificate store (Inkscape's, for one) is passed
  over for the one in `.tools\python`. If a download still can't verify a certificate, the tools
  fall back to Windows' own `curl.exe` (`tools/fetch.py`).
- **Linux:** your distribution's packages, with SDL3's development libraries for the window and sound:
  ```
  sudo apt install cmake ninja-build clang python3 pkg-config libx11-dev libxext-dev libxrandr-dev libxcursor-dev \
       libxi-dev libxss-dev libxkbcommon-dev libwayland-dev wayland-protocols libegl-dev libgl-dev \
       libasound2-dev libpulse-dev libudev-dev libxtst-dev libxfixes-dev
  ```
  `tools/build.py` checks for these with pkg-config before CMake runs (the window needs X11 or Wayland,
  the sound ALSA, PulseAudio or PipeWire) and stops with this line and the Fedora and Arch equivalents
  when something is missing, as the launcher's **Dependencies** tab lists them. For tests only, the
  `headless` preset needs none of SDL's libraries.
- **macOS:** `xcode-select --install` (Apple's command line tools: Clang, the SDK, Python 3). CMake and Ninja are
  downloaded into `.tools/` the first time, pinned and checked like Windows' (0.52.0).
- **VS Code** (optional): open the folder and accept the recommended extensions (CMake Tools, clangd).
  The build tasks (`Ctrl+Shift+B`) run `build.cmd` / `build.sh`; CMake Tools uses the presets.

## First build

```
git clone https://github.com/theweathervane/a3mx.git   # or a mirror: gitlab.com/theweathervane-group/a3mx, gitea.com/theweathervane/a3mx
cd a3mx
# copy your ISO(s) into imports/psp/ (any name: discs are recognised by checksum; .iso or .chd)
./build.sh --run                          # build.cmd --run on Windows
```

### Your disc image: .iso or .chd

Your disc can be a plain `.iso` or a `.chd` (MAME's compressed format, as PPSSPP and PCSX2 read it; GitHub
issue 28), wherever an ISO is asked for: `imports/psp/` and `imports/ps2/` (and `A3MX_IMPORTS_DIR`'s),
`--iso` / `--anthology-iso`, and the launcher's **PSP ISO** and **PS2 ISO** fields and **Browse...**.
A `.chd` gives exactly the bytes of the `.iso` it was made from, so everything after (`work/`, `assets/`,
the asset pack, the game, the tests) is the same either way.

- Made with `chdman createdvd` (any codecs: zstd, lzma, zlib, huff, flac), or `chdman createcd` from the ISO.
  A CHD that needs a parent CHD (a diff image) is not read.
- The tools read it through **a3mx-chd** (`tools/a3mx_chd.c`, `tools/disc_image.py`), which every preset
  builds; the first time a `.chd` is read before any build, `tools/build.py` builds it on its own
  (`cmake --preset chd`: `build-chd/`, a few seconds). The launcher reads it itself. Both use
  [libchdr](../third_party/libchdr/VENDORED.md) (BSD-3-Clause), which checks every block's CRC as it reads:
  a damaged `.chd` stops with a message, it never gives wrong data.
- To check a `.chd` against your `.iso`: `python tools/disc_image.py your.iso your.chd` prints the SHA-1 of
  each one's data (the same for the same disc). `a3mx-chd extract your.chd out.iso` writes the ISO back.
- Only the disc reading changes: the game itself reads the files extracted into `work/iso/`, never the image.

Or open **the launcher** (below) and press Run.

`build.cmd` / `build.sh` run `tools/build.py`: tools, then `tools/extract_assets.py` (the first time),
then `cmake --preset release` and `cmake --build --preset release`. Just before CMake, any file in the
folder dated in the future (unpacked on a PC whose clock or time zone is behind) is dated now, or Ninja
would never find the build up to date; your ISOs, `assets/` and `saves/` are left alone. By hand, with the tools on your
PATH:

```
python tools/extract_assets.py            # US, into work/
cmake --preset release                    # configure: build/ (downloads SDL3 once)
cmake --build --preset release
ctest --preset release
build/a3mx --work work
```

### Several checkouts: shared discs and tools

Working in several checkouts at once, you don't have to copy your discs and `.tools/` into each one.
Two environment variables name folders they all share; with neither set, each checkout uses its own
`imports/` and `.tools/` as above.

| Variable | The folder | Read by |
|---|---|---|
| `A3MX_IMPORTS_DIR` | holds `psp/` (your PSP ISOs or CHDs) and `ps2/` (the Anthology disc), as `imports/` does. Looked in first, then the checkout's own `imports/` | `tools/extract_assets.py` (and so `build.cmd` / `build.sh`), `tools/anthology*.py`, the launcher's ISO field and **Browse...** |
| `A3MX_TOOLS_DIR` | the tools folder, in place of `.tools/`: LLVM-MinGW, CMake, Ninja, SDL3, librashader and FILTER's `slang-shaders/` | `tools/build.py` and the other tools scripts, CMake (SDL3), the launcher (its **Build tools** folder when that is empty) and the game (librashader and the shaders, before `.tools/` beside the work folder) |

On Windows, set them once for your account (new terminals and the launcher pick them up; a terminal
already open does not):

```
setx A3MX_IMPORTS_DIR C:\_Repos\_imports
setx A3MX_TOOLS_DIR C:\_Repos\_tools
```

Linux and macOS: `export A3MX_IMPORTS_DIR=~/a3mx-imports A3MX_TOOLS_DIR=~/a3mx-tools` in your shell's
profile. To fill the shared folders, move or copy `imports/psp`, `imports/ps2` and the contents of `.tools/`
from a checkout that has them. A tools folder named by `A3MX_TOOLS_DIR` is never deleted by `--clean`.
Each checkout still has its own `work/` and `assets/`: they are extracted from the disc on its first build.

## The launcher

One window over the same build, for when you'd rather click than type. A release's download for your
system has it prebuilt: open `a3mx-launcher` in the unzipped folder ([below](#ci-and-releases)). In a
clone, `launcher.cmd` / `./launcher.sh` builds it into `build-launcher/` (it needs neither the disc nor
Python's analysis tools), then opens it; after that, `build-launcher/a3mx-launcher` opens it directly
(a normal build also puts one in `build/`, beside the game).

It is the only launcher (since 0.60.0 it also does what `create-launcher` did), and it makes no
shortcut unless you ask. Nothing compiled is committed to the repository.

![The launcher, dark](images/launcher-dark.png)

| Part | What it does |
|---|---|
| top | the project's picture (hover over it for the version), then the tabs across, each a small pixel picture over its name. The colours follow the system's light or dark setting. |
| **Paths** | **Your ISO**, typed or picked with **Browse...** (empty: the US one in `imports/psp/`, `A3MX_IMPORTS_DIR`'s first), with the disc's flag from its program's checksum; only the US disc builds. The folders for **Saves**, **Configs**, **Logs** and the **Build tools**: each can be typed or browsed for, **Open** shows it, and **Defaults** puts every path back. They're kept in `launcher.ini`; changing a folder doesn't move what was in the old one. **Create a Desktop shortcut** / **Start menu shortcut** make one only when pressed. ![Paths](images/launcher-paths.png) |
| **Dependencies** | **Check build dependencies** lists what the build needs on this system (from `tools/data/pins.json`) with a green tick for each one that is here (on Linux, also pkg-config and the window and sound
libraries, which come from your package manager). Anything missing is listed with its address, its SHA-256 and the folder it goes into, and nothing is downloaded until you agree, with the button at the top (asked again only if the pinned list changes). **Consent**, at the bottom, says what has been agreed and holds the FILTER setting's shaders and library, each its own agreement, only if you want them. Run or Build with something missing sends you here first. ![Dependencies](images/launcher-dependencies.png) |
| **Inputs** | Bring your own device: **Current** (the MODE MENU's bubbles now), then under **Configuration** for each of four players the pad icon, a **Control Type** (Keyboard, Controller, Keyboard/Controller, None, Automatic; player 1 Keyboard and the rest None to start), and **Configure**: a window, resizable, with **Test input** (**Test** shows the pad icon beside each button pressed and colours what pressed it) and **Configuration** (the keys and controller buttons, with **Default All** and **Unset All** under each column) ([INPUTS.md](INPUTS.md)). ![Inputs](images/launcher-inputs.png) ![Configure](images/launcher-inputs-configure.png) |
| **Extensions** | PSP original (no extension at all) and Local multiplayer (`--features`, [below](#without-the-extensions)). Enhanced saves and Extra menus are always on since 0.258.0 (`--features -saves` / `-menus` still turn them off, for tests). Every other extension is switched in the game: OPTION MODE > EX. SETTING's EX. GAME, EX. MODES and EX. DISPLAY pages, and SCREEN SETTING's SCREEN SIZE (WIDE NATIVE) and FILTER. ![Extensions](images/launcher-extensions.png) |
| **Build / Run** | the preset: **Player** by default ([the player build](#the-player-build), `build-player/`), or with **Show advanced settings** Debug, Record Output, Play Output and **Release (parity tests)** (`build/`, the build the parity tests need), Extract the disc again (`--extract`), Run the tests (`--test`), Run after building; Full screen, Logging (`--log-level`), Renderer, Resolution (`--scale`), GPU, Language, extra options. **Language** (English with the US flag, Italiano (beta) with the Italian one; each file in `assets/translations/launcher/`) switches the launcher's own text at once and is passed to the game as `--language`, the same setting as EX. SETTING > EX. DISPLAY > LANGUAGE (kept in `a3mx.cfg`; one chosen in the game shows here after it closes): [TRANSLATIONS.md](TRANSLATIONS.md#the-launcher). **Run** builds what changed and starts the game (F5); unchecked **Run after building**, it says **Build**. **Stop** ends a build or a download. |
| **About** | the version (`VERSION`, the one EX. SETTING shows), **Report a bug** (a new issue on GitHub, GitLab or Gitea, filled in: [below](#reporting-a-problem-from-the-launcher)), **Request a feature**, the project's pages and mirrors, and the licences. ![About](images/launcher-about.png) |
| **Console** | in its own frame at the bottom on every tab: `build.py`'s and the game's output as it comes, whichever tab started it. Drag the orange bar above it to resize. Everything is also written to `logs/launcher.log` (the previous session's is `launcher.log.1`). **Log folder**, **Copy** and **Clear** are in the bottom right corner. |

**Renderer:** OpenGL (the default), Software, and since 0.174.0 **Vulkan** and **DirectX 12** (Windows)
or **Metal** (macOS; tried on an M1 Pro in 0.177.1, FILTER included): the same GPU renderer through SDL3's GPU API
(`src/platform/ge_sdlgpu.c`, beside OpenGL's behind the renderer's backend interface
`src/platform/ge_backend.h`, [ARCHITECTURE.md](ARCHITECTURE.md#3-platform-srcplatform)). They draw
what OpenGL draws, and since 0.176.0 FILTER too ([DISPLAY.md](DISPLAY.md#filter); with DirectX 12 it
needs Microsoft's shader compiler, `dxcompiler.dll` and `dxil.dll`, which `build.cmd` copies into `build/`
from the pinned DirectXShaderCompiler release, about 32 MB, downloaded into `.tools/dxc/` once). If the API
can't be had on the PC, the game uses OpenGL and its log says why.

The buttons run `build.cmd` / `build.sh` with those options (the console shows the exact command), so
the launcher and the command line always build the same way. The choices are kept in
**`launcher/launcher.ini`** in your a3mx folder ([SAVES.md](SAVES.md)); one from before 0.60.0
(`saves/launcher.ini` in the checkout) is read once. Closing the launcher while something runs asks
first, then stops it.

### Reporting a problem from the launcher

**Report a bug**, on the **About** tab, opens the **Report** window: choose **GitHub** (the
project's home), **GitLab** or **Gitea** (its mirrors; issues on all three are handled, and the choice
is kept as `report_host` in `launcher.ini`), then **Open the form**. That opens a new issue on the
site with the version, your system, the disc's serial, the launcher's settings, the last run's
renderer and frame times and the end of its console filled in (on GitHub, the fields of
`.github/ISSUE_TEMPLATE/bug_report.yml` by id), makes `a3mx-report.zip` in the logs folder (the logs,
`launcher.ini` and `inputs.cfg`, with the home folder's path written as `~`) and opens the
folder, so the zip can be dragged into the form: no site takes a file from an address. Set
**Logging** to INFO or DEBUG first, or the log stays empty (the window warns, and has a button for
it). `--show report` opens the window for a screenshot. The addresses and the zip are in
`src/launcher/report.cpp`. What to include: [REPORTING_ISSUES.md](REPORTING_ISSUES.md).

### Testing the launcher

`a3mx-launcher --settings FILE` uses another settings file, `--user-dir DIR` another a3mx folder,
`--theme light|dark` overrides the system's setting, `--tab paths|dependencies|inputs|extensions|run`
opens on that tab, `--show options|about` opens that window, `--autostart` presses the button once, and
`--screenshot OUT.bmp --frames N` saves the window after N frames and quits (stopping what it
started). The screenshots here were made that way (without a screen on Linux: `SDL_VIDEODRIVER=offscreen`).

### Screenshots

Every screenshot in the documentation is listed in [tools/data/screenshots.json](../tools/data/screenshots.json),
with what it shows and the source files it depends on, and is taken by the launcher itself
(`--screenshot`), so it can be taken again exactly: [launcher-dark.png](images/launcher-dark.png) and
[launcher-light.png](images/launcher-light.png) (Build / Run, default settings), and one of each other
tab ([paths](images/launcher-paths.png), [dependencies](images/launcher-dependencies.png),
[inputs](images/launcher-inputs.png), [extensions](images/launcher-extensions.png)).

- `python tools/screenshots.py` takes every one, or `python tools/screenshots.py ID` one of them; it
  turns the launcher's BMPs into PNGs and records a hash of their sources.
- `python tools/screenshots.py --check` fails if any is out of date (its sources changed since it
  was taken: the launcher's source, or the downloads in `pins.json`), is missing, or isn't linked
  from any document, and if `docs/images/` holds an image not in the list.
- **The rule:** a change to what a screenshot shows takes it again in the same change, and `--check`
  passes before every release (CONTRIBUTING.md). A new screenshot goes in `screenshots.json` with
  the command that takes it.

The launcher holds no game code (SDL3 and Dear ImGui only: [acknowledgments](../ACKNOWLEDGMENTS.md)). Copied
next to a game with no source checkout around it, it offers only Run, which starts `a3mx` beside it
with `--work work` and the Game options: a start for the download-and-run releases of
[phase 8](ROADMAP.md#phase-8-build-and-release-process).

## Presets (CMakePresets.json)

| Preset | Folder | |
|---|---|---|
| `release` | `build/` | the game, with the translated originals the parity tests compare against |
| `player` | `build-player/` | the game from `src/` alone (`A3MX_PLAYER`): no disc needed to build it, no translation step, no parity tools ([below](#the-player-build)) |
| `debug` | `build-debug/` | with debug info, unoptimised |
| `watch` | `build-watch/` | with memory watchpoints (`A3MX_WATCH`) for `--watch` / `--watch-pc`; slower, no tests. The launcher's Record Output and Play Output build it |
| `headless` | `build-headless/` | no window or sound (`A3MX_SDL=OFF`): tests, and machines without SDL's libraries |
| `launcher` | `build-launcher/` | only the launcher (`A3MX_LAUNCHER_ONLY`): no disc or Python needed |
| `ci` | `build-ci/` | no disc: the player build (`A3MX_PLAYER`), so the whole game is compiled and linked, and the tests that need no game data; what CI runs |

### The player build

Every function of the program is hand-written C now (`SFA_FUNC` in `src/core`), so the game no longer needs
anything translated from the disc. The `release` build still translates the whole program into
`build/generated/` (about 23 MB of C), only to keep the originals for the parity tests (`--reference`,
`--difftest`, `--snaptest`). The `player` preset leaves that out:

- `tools/recomp/player_tables.py` writes the function table (`dispatch.c`) and the list of hand-written
  functions from `src/core`'s `SFA_FUNC` lines. Building it needs no disc and no `work/` folder.
- When the game starts, it makes the program image from your disc's BOOT.BIN (`work/boot.elf`) the way the
  PSP's loader does, and finds the OS functions it imports there (`src/platform/psp_image.c`, matched by NID
  through `src/platform/nid_table.c`). `analysis.json`, `imports.json` and `analysis.image.bin` aren't used.
- It still plays only from your disc: `work/` as `tools/extract_assets.py` writes it.
- `--reference`, `--reference-only`, `--difftest` and `--snaptest` say they need the release build.

Three tests in the release build keep the two the same without running the game (label `player`):
`player_image` (the image and imports made from BOOT.BIN are `analysis.image.bin` and `imports.json`, byte for
byte), `player_functions` (`src/core` has every function the translation finds, and only those) and `nid_table`
(`nid_table.c` is up to date with `tools/data/nids.json`). To play scenarios through both builds and compare them
frame by frame:

```
python tests/parity.py --exe build/a3mx --player build-player/a3mx --work work --scenario tests/scenarios/arcade_fight.txt --out build/player_parity
```

## `build.cmd` / `build.sh` (tools/build.py)

| Option | What it does |
|---|---|
| `--run` | start the game after building |
| `--preset release\|player\|debug\|watch\|headless` | which build (default `release`; `player`: [the player build](#the-player-build)) |
| `--iso PATH` | your ISO (or CHD: [above](#your-disc-image-iso-or-chd)), if it is not in `imports/psp/` (or `A3MX_IMPORTS_DIR`'s `psp/`, [above](#several-checkouts-shared-discs-and-tools)); extracted again only if it is not the disc already in `work/` |
| `--extract` | extract the disc again (after changing the analysis tools) |
| `--no-extensions` | build without the extensions (the PSP program alone) into `<preset folder>-noext/`, e.g. `build-noext/` ([below](#without-the-extensions)) |
| `--test` | run the tests after building |
| `-- ARGS` | with `--run`, everything after `--` goes to the game, e.g. `./build.sh --run -- --log-level debug` |
| `--launcher` | build the launcher (preset `launcher`) and open it; what `launcher.cmd` / `launcher.sh` do |
| `--clean` | start from nothing, then carry on as usual. It deletes every `build` / `build-*` folder, what's in `.tools/` and what's in `work/` first. **Kept in `.tools/`**: `librashader/`, any `librashader-*` source folder and `slang-shaders/` (FILTER's library and shaders: slow to make again, and the library may be one you built yourself). Never touched: your a3mx folder and `saves/` ([SAVES.md](SAVES.md)), `imports/` (your ISOs), `assets/`, the code. With `--launcher` (`launcher.cmd` / `.sh`) it deletes `build-launcher/` too; without, it stays. Close the game and the launcher first. |
| `--clean-all` | as `--clean`, and deletes those kept folders too: all of `.tools/` |
| `--librashader` | only get FILTER's library, then stop (`tools/librashader.py`): downloaded as the pipeline published it (checked against its SHA-256), or built from its pinned source with Rust where none is published. `--install-rust` installs Rust first if it has to build (rustup, into `.tools/rust/`). The launcher's **Dependencies > Get librashader...** does the same |
| `--tools-only` | only fetch / check the tools |

## CI and releases

The pipeline is GitHub's (`.github/workflows/ci.yml`, with `build.yml` for one system's build); the GitLab
mirror runs the same jobs from `.gitlab-ci.yml` (below). It has no disc, so it builds the `ci` preset, the
[player build](#the-player-build) (the whole game compiled and linked from `src/`, the tests that need no game data
run; the game itself is never uploaded), and the launcher, on
Windows, Linux and macOS. The parity tests need the disc, so they stay on developers' machines: run
them (`ctest`, or `build.sh --test`) before committing.

It runs when started by hand (**Actions > CI > Run workflow**) and for a tag `v<VERSION>`, which makes
the GitHub release from that commit's builds. Not on every push to `main`, and not for pull requests.
Releases are made by hand, by pushing the tag to GitHub; there is also a nightly (below). The actions
the workflow uses are pinned by commit.

| Stage | Jobs | What |
|---|---|---|
| check | `pins` (GitHub: Pinned dependencies) | `tools/pins.py --check` (every pin agrees, DEPENDENCIES.md current), `release_notes.py --check`, the Python tools compile |
| build | `build` for Windows x64 and Linux x64, `build-macos` (GitLab: `build:linux-x64`, `build:windows-x64`, `build:macos-arm64`) | the `ci` preset and `ctest`, the build without the extensions, then the downloads below |
| release | `release`, `release-macos` (tags only) | makes the GitHub release with the downloads and notes from CHANGELOG.md (GitLab's `release` uploads them to its package registry and makes the GitLab release) |

macOS doesn't hold a release back: if its build passes, its download is added to the release.

### The GitLab mirror

GitHub is the project's home; `main` and the tags are mirrored from it to GitLab. `.gitlab-ci.yml`
runs the same jobs there: by hand (**Build > Pipelines > New pipeline**) and when a tag `v<VERSION>`
arrives, which makes the GitLab release from that commit's builds, with the same notes and downloads.
It never runs for a push to `main` and never makes a tag itself: pushing the tag to GitHub is the one
way to release. A change to a job in the GitHub workflow belongs in `.gitlab-ci.yml` too.

The Windows and macOS jobs need GitLab's hosted runners for those systems (`saas-windows-medium-amd64`,
`saas-macos-medium-m1`), or your own with those tags. macOS is `allow_failure`, so a release doesn't
wait for it. **This pipeline was written without a GitLab runner to try it on: run it by hand once and
read each job's log before trusting it with a release.** The prebuilt librashader that
`tools/data/pins.json` points every build at, GitLab's included, comes from GitHub (below), not from
GitLab's package registry.

### The Gitea mirror

GitHub and both mirrors take issues (the forms are in `.github/ISSUE_TEMPLATE/`, `.gitlab/issue_templates/`
and `.gitea/ISSUE_TEMPLATE/`); the launcher's Report window can open one on any of the
three.

GitHub is also mirrored to Gitea (both the cloud instance at `gitea.com/theweathervane/a3mx` and a
local one). `.gitea/workflows/ci.yml` runs just the `pins` check and the Linux x64 build and test
(no Windows or macOS job, no release job): by hand (**Actions > CI > Run workflow**) and when a tag
`v<VERSION>` arrives. It needs an `act_runner` registered against whichever Gitea instance receives
the push, with the default `ubuntu-latest` label; none is registered yet (2026-11-14), so the
workflow sits idle until one is. Gitea Actions also needs outbound access to github.com (or a local
mirror of the actions) to resolve the pinned `uses:` steps. A change to a shared job belongs in
the GitHub workflow and `.gitlab-ci.yml` too.

### Built once and kept

Three things take time and rarely change, so each build job keeps them in its cache under `.tools/`,
keyed on `tools/data/pins.json` and the script that makes them:

| What | Made by | Kept in |
|---|---|---|
| SDL3, compiled as a static library | `python tools/sdl3.py` | `.tools/sdl3/` |
| librashader (FILTER's library, OpenGL only), downloaded as published or compiled with Rust | `python tools/librashader.py` | `.tools/librashader/` |
| FILTER's shaders, downloaded and checked | `python tools/shaders.py` | `.tools/slang-shaders/` |

Each script does nothing when its folder is already right, so a run only makes again what a changed
pin or script asks for. `cmake/SDL3.cmake` uses `.tools/sdl3/` when it is there and otherwise compiles
SDL3 inside the build folder, so nothing changes for a build that never ran `sdl3.py`. librashader
(OpenGL only) is downloaded as GitHub's `librashader` workflow built and published it, or built
with Rust where none is published; it goes into every download (`package_launcher.py --librashader`). A release (a tag)
fails without it (`--require-librashader`); any other pipeline carries on and that download goes
out without it. The same three commands work on your own PC.

**Publishing librashader.** Run it by hand: on GitHub, **Actions > librashader > Run workflow**, on
`main`, with the release name it offers (`0.12.1-full`, the one `pins.json` names). It builds the
library for Windows x64, Linux x64 (in Debian 12, for an older glibc) and macOS arm64 from the pinned
source, and once all three have built puts them on the pre-release `librashader-<name>`
(`.../releases/download/librashader-<name>/librashader-<system>.dll` / `.so` / `.dylib`). It is never
marked latest and its tag matches no pipeline rule. The run's summary prints each file's URL and
SHA-256: put the SHA-256s in `pins.json` (`librashader`, `prebuilt`) and from then on every build,
the launcher's **Get librashader...** and the pipelines download that file instead of compiling it.
A published file is never replaced (the upload fails): for a new build, give a new name and change the
URLs in `pins.json` to match.

### The downloads

Each build job makes two files, named by version and system:

- `a3mx-<version>-<system>.zip`: the source tree (`git archive`) with the **prebuilt launcher** at its
  top and an empty `imports/psp/` for the ISO. This is what a player unzips and opens: the launcher
  finds `tools/build.py` beside it, so they pick their ISO and press Run. On macOS, Gatekeeper runs an
  app from a downloaded folder from a temporary copy elsewhere (App Translocation); the launcher asks
  macOS where the original is, so it still finds the folder.
- `a3mx-launcher-<version>-<system>` (`.exe` on Windows, a `.zip` holding the `.app` on macOS): the
  launcher alone. Kept as a build artifact (macOS's job checks the `.app` in it) but not added to a
  release since 0.65.2: on its own it has no folder to build in.

`<system>` is `windows-x64`, `linux-x64` or `macos-arm64`. Shipping the launcher is allowed because it
holds no game code; the game itself is always built on the player's machine from their disc. To make
a zip by hand: `python tools/package_launcher.py --system linux-x64 --launcher build-launcher/a3mx-launcher --out dist`.
`launcher.cmd` / `launcher.sh` open the prebuilt launcher when it is there, and build one otherwise.

### Releasing

1. Raise `VERSION` (MAJOR.MINOR.PATCH) and add its section at the top of `CHANGELOG.md`: one bullet
   per change, a bold lead then what a player will notice (`python tools/release_notes.py --check VERSION`).
   Committing that does **not** release anything.
2. `python tools/screenshots.py --check` passes, so the documentation's screenshots show what is
   being released.
3. The maintainer tags that commit on `main` as `v<VERSION>` and pushes the tag to GitHub (the mirrors
   receive it from there). The pipeline checks
   that the tag is `VERSION`, builds and tests all three systems, and once Windows and Linux pass,
   the `release` job publishes the release with their downloads and notes covering every changelog
   section since the previous release.

Tags are made only by the maintainer, only on `main`. To preview a release's notes:
`python tools/release_notes.py 0.55.0 --since 0.52.0`.

### Nightly (GitHub)

GitHub makes a nightly; GitLab's is switched off. Every night at 01:17 UTC (01:17 London time in
winter, 02:17 in summer; GitHub can start a scheduled run hours late when it is busy), if `main` has
changed since the last nightly, GitHub Actions builds it exactly as for a release, with `VERSION`
stamped `<VERSION>-nightly.<YYYYMMDD>+<commit>` (for example `0.64.0-nightly.20261113+0ebcb8b1`), and
publishes it as the pre-release **nightly**, replacing the previous one. It is never marked latest, so
players are still sent to the supported release. To make one by hand: **Actions > CI > Run workflow**,
on `main`, with **nightly** ticked. The stamp means the launcher's corner, the game's boot screen and
log, and the bug report all say it is a nightly. EX. SETTING shows `V0.64.0-NIGHTLY.20261113`: its font
has no `+` or lower case, so the commit is left off. File names use `.` for the `+`.

The `nightly` tag is made on GitHub and reaches the mirrors with the other tags; GitLab's pipeline
builds only `v<VERSION>` tags, so it makes nothing of it.

GitLab can make one too: put the `schedule` rule back in `.gitlab-ci.yml`'s `workflow:` (the comment
there shows it) and add a schedule under **Build > Pipeline schedules**. A GitLab nightly makes no
release: its downloads are the build jobs' artifacts, kept for two weeks.

## The loop

After the first build, decompiling or editing code is:

```
cmake --build --preset release    # re-translates if src/core or tools changed; compiles what changed
ctest --preset release            # parity: every scenario, originals against decompiled code
```

Re-run `tools/extract_assets.py` only for a different disc or after changing the analysis tools.
`python tools/pac.py list|unpack|pack` works on single archives ([PAC_FORMAT.md](PAC_FORMAT.md)).
`python tools/pair_palettes.py census` then `pair` remakes `tools/data/palette_pairs.json`, which says
where each indexed texture's colours are (an hour of headless runs; only after a change that could
move them).
`python tools/progress.py --by-region` shows how far the decomp is; `--list` which functions the
last test run verified. `python tools/show_func.py ADDR` shows a function's translation.

How to decompile a function, and what to do when parity fails: [DECOMPILING.md](DECOMPILING.md).

## `tools/extract_assets.py`

| Option | |
|---|---|
| `--region us` / `--region jp` | which disc (default `us`). JP goes to `work-jp/` and is not buildable yet. |
| `--iso PATH` | the ISO or CHD, instead of searching `A3MX_IMPORTS_DIR`'s `psp/` and `imports/psp/` (also `A3MX_ISO`) |
| `--work DIR` | output folder |
| `--verify-only` | check the disc and stop |
| `--no-pac` | do not unpack the `.pac` archives into `assets/` |

## CMake options

| Option | Default | |
|---|---|---|
| `A3MX_WORK_DIR` | `work` | the folder `extract_assets.py` wrote |
| `A3MX_ASSETS_DIR` | `assets/us` | the unpacked assets the `asset_pac` and `assets_in_game` tests use |
| `A3MX_SDL` | ON | window, input and sound through SDL3 (downloaded once). OFF: headless only |
| `A3MX_EGL` | OFF | headless OpenGL through EGL: adds the GPU renderer's tests `gl_renderer_normal` / `gl_renderer_wide` (Linux; [TESTS.md](TESTS.md#the-gpu-renderer--da3mx_eglon-builds-linux)) |
| `A3MX_VK_TESTS` | OFF | adds the Vulkan renderer's tests `vk_renderer_normal` / `vk_renderer_wide`: `--headless --renderer vulkan` against the software renderer (Linux, Mesa lavapipe; [TESTS.md](TESTS.md#the-vulkan-renderer--da3mx_vk_testson-builds-linux)) |
| `A3MX_WATCH` | OFF | memory watchpoints (`--watch LO-HI`); slower. The `watch` preset (`build-watch/`) turns it on |
| `A3MX_TESTS` | ON | parity tests in `ctest` |
| `A3MX_EXTENSIONS` | ON | the extensions from the static recomp (`src/extensions/`). OFF: the PSP program alone ([below](#without-the-extensions)) |
| `A3MX_LAUNCHER` | ON | the launcher (`a3mx-launcher`) beside the game, when `A3MX_SDL` is ON |
| `A3MX_LAUNCHER_ONLY` | OFF | only the launcher: no disc, no Python (the `launcher` preset) |
| `A3MX_PLAYER` | OFF | [the player build](#the-player-build): the game from `src/` alone, nothing translated, no parity tools (the `player` and `ci` presets) |
| `A3MX_DISC_FREE` | OFF | no disc: compile the hand-written code without linking it, and run the disc-free tests (the `ci` preset before 0.290.0) |

## Command line (the game)

| Option | |
|---|---|
| `--work DIR` | the work folder made by `extract_assets.py` |
| `--no-extensions` | run without the extensions: the PSP program alone ([below](#without-the-extensions)) |
| `--features LIST` | which extensions are on, comma separated. The launcher's: `local_multiplayer`; EX. GAME: `boot_to_menu` (off by default), `quit_key` (Mode Menu Shortcut), `i_ism_select` (Shared Entry Pool); EX. DISPLAY: `pad_icons` (PAD ICONS; `mode_menu_icons` before 0.335.0), `i_ism_display` (off by default), `scaled_endings`, `stage_extensions` (off by default); built in: `saves` (Enhanced saves), `menus` (Extra menus), `widescreen`, `shaders`, `cheats_unlocks`. Or `all`, `none`, `default`; `-NAME` turns one off (`default,-pad_icons`); `settings`: the EX. GAME / EX. DISPLAY ones as `a3mx.cfg` has them (a name in the list wins for this run). None given is `default,settings`; the launcher passes `local_multiplayer` (when ticked) and `settings` |
| `--custom-assets` | before 0.60.0: the `stage_extensions` feature (the project's own art in `assets/extensions/`) |
| `--assets DIR`, `--no-assets` | load each archive that `DIR/index.json` gives a folder from it (default: `assets/<region>` beside the work folder); or everything from the disc ([ASSET_LOADING.md](ASSET_LOADING.md)) |
| `--disc-archives` | with `--assets`: every archive from the disc, the folder's own files (`strings.txt`, the extensions' pictures) still used (the assets test's disc run) |
| `--renderer gl\|soft\|none\|lazy` | GPU renderer (default), software reference, nothing, or only dumped frames |
| `--renderer vulkan\|d3d12\|metal` | the GPU renderer through SDL3's GPU API with that API (0.174.0); OpenGL if it can't be had (the log says why), and always when `--headless`. FILTER too since 0.176.0 (UNAVAILABLE where it can't be had, the log says why) |
| `--gpu auto\|fast\|saving` | Vulkan / DirectX 12 on a laptop with two GPUs: auto (the default) and fast draw on the high-performance one (0.297.1's auto drew on the GPU the window's monitor is plugged into; 0.297.3 went back), saving on the power-saving one, which stops a window tearing where that GPU shows it; `A3MX_GPU` in the environment does the same ([DISPLAY.md](DISPLAY.md)) |
| `--scale N` | GPU internal resolution, N × 480×272 (1–8). Default: enough to cover the monitor's height, at most 4 (1088 rows), and 1 on a software OpenGL (llvmpipe). The GPU's work grows with N²; the game's doesn't change |
| `--filter NAME` | overrides SCREEN SETTING > FILTER for this run (`off`, `crt-curved`, `scan-light`, `xbrz`, ...; [DISPLAY.md](DISPLAY.md)). `--librashader FILE` / `--shaders DIR` use that library / shader folder |
| `--frame-timing auto\|smooth\|original` | overrides SCREEN SETTING > FRAME TIMING for this run ([DISPLAY.md](DISPLAY.md)) |
| `--perf-log FILE` | one CSV row per frame: its time split into game, render (and textures), present, idle, the GPU's own time (OpenGL's timer queries; on Vulkan, Direct3D 12 and Metal the API's own timestamps from 0.313.0) and the wait for vsync (swap), how long since the last frame reached the screen, and (GPU renderer) the game's draws and the OpenGL draw calls they were batched into. Every run also logs a summary every 600 frames (INFO) and at the end, and writes it to `logs/last_run.txt` for the launcher's bug report |
| `--p2` / `--p3 human\|cpu\|auto` | who controls fighters 2 and 3 (auto: a human if gamepad 2 / 3 is connected) |
| `--pads 124` | treat those gamepads as plugged in (the pad icons; tests) |
| `--fullscreen` / `--windowed` | open full screen (the default: the desktop's own resolution, no mode change) or in a window; F11 or Alt+Enter switch while playing |
| `--headless`, `--frames N`, `--fast` | no window or sound; quit after N frames; do not wait for the clock |
| `--input "200=up;206=;220=cross;226="` | scripted buttons by frame (`p2:` / `p3:` for the other pads) |
| `--dump DIR`, `--dump-every N`, `--dump-from F` | save the screen as PNG |
| `--hash-log FILE` | per frame: hash of the program's memory and of the frame buffer |
| `--user-dir DIR` | your a3mx folder: `saves/`, `configs/`, `logs/` and `launcher/` in DIR (default: the system's per-user folder, e.g. `%APPDATA%\a3mx`; [SAVES.md](SAVES.md)) |
| `--dir-saves` / `--dir-configs` / `--dir-logs DIR` | one of those folders somewhere else (the launcher's **Paths**) |
| `--language NAME` | the game's text in NAME (`ITALIANO`: `assets/translations/italiano.txt`; `ENGLISH`: the game's own), as EX. DISPLAY's LANGUAGE sets it, and kept in `a3mx.cfg`. The launcher's **Language** passes it |
| `--save-dir DIR` | saves and settings together in DIR, the log in `work/` (the tests). `--save-fails` makes every save fail, `--save-questions` keeps the game's own save questions (tests) |
| `--reference` | every decompiled function runs as its translated original |
| `--reference-only A,B` | only these (hex addresses) run as the original |
| `--decomp-report FILE` | how many times each decompiled function ran |
| `--difftest [N]` | test decompiled functions against their originals on N random inputs each, then quit |
| `--stick "F=LX,LY;..."` | scripted analogue stick by frame |
| `--io-faults busy=N,error=N,poll=N,read=N` | a misbehaving disc: every Nth async read busy (two in a row) or failing, poll not finished, plain read failing |
| `--date SECONDS` | the date the game is given at frame 0 (seconds since 1970), then its own time since, as a replay does: runs started at different times play alike (the watch tool passes 1767225600) |
| `--snap FRAME:FILE`, `--poke FRAME[-END]:ADDR=VALUE[/SIZE]` | save memory at a frame / set it every frame from FRAME (to END); `ADDR<=VALUE` only lowers it to VALUE (signed) while it is above: `092E43A8<=1/2` keeps fighter 2's health at most 1, so one hit is a KO, without reviving a fighter already KO'd |
| `--record FILE`, `--replay FILE` | record the session (each frame's buttons for every pad, the pads plugged in, F2; copies of `a3mx.cfg` and `a3mx.dat` as they started; the features, `--p2` / `--p3`, frame timing and date; a memory checkpoint every 60 frames), or play one back. A replay uses the recording's copies of the settings and save (written to `<recording>-replay/`, yours are left alone), stops at its last frame, and logs the first checkpoint where it no longer matches. Any build; the launcher's **Record Output** / **Play Output** presets (advanced settings) |
| `--watch LO-HI`, `--watch-pc PC`, `--watch-from N`, `--watch-log FILE` | log loads and stores to those addresses (hex; repeat `--watch` for up to 16 ranges), only by the instructions given (up to 16), from frame N; each access's first time with its frame, and a summary at the end, go to `watch.log` in the logs folder (or FILE) and to the log. Only in a build with `A3MX_WATCH` (`cmake --preset watch`; the launcher's Record Output and Play Output use it); other builds say they ignore them |
| `--palette-census FILE` | record each indexed texture drawn and the colours it is drawn with (`tools/pair_palettes.py`) |
| `--log-level off\|error\|warn\|info\|debug\|verbose` | how much goes to the console and the log (default `info`, as before). Warnings, errors and debug lines start with `WARN: `, `ERROR: `, `DEBUG: `; `verbose` adds every OS call (as `--trace`); `off` writes only a fatal error |
| `--record-audio DIR`, `--trace`, `--log FILE` | audio channels as WAV; log every OS call; log elsewhere |
| `--net-hub PORT` / `--net-join PORT N` | link separate instances over TCP (tests) |

## Without the extensions

The extensions carried over from the static recomp (`src/extensions/`) can be left out, to play or test
the game as the PSP program alone, the decompiled code only:

- **At run time:** `build/a3mx --work work --no-extensions`, with any build.
- **At build time:** `./build.sh --no-extensions` (`build.cmd --no-extensions` on Windows) builds into
  `build-noext/`; by hand, `cmake --preset release -B build-noext -DA3MX_EXTENSIONS=OFF` then
  `cmake --build build-noext`. `src/extensions/` is not compiled
  (a wrapped function is built as the function alone) and the program always runs as `--no-extensions`.

Either way:

| | With the extensions | Without |
|---|---|---|
| Wrapped functions (`SFA_FUNC_WRAPPED`) | the function with its extension around it | the function alone |
| Saves | `a3mx.dat` / `a3mx.cfg`, auto-save on, save messages silent; everything unlocked while playing (`cheats_unlocks`, EX. SETTING > EX. UNLOCKS; never written into the save) | the game's own, on the emulated memory stick (`<save dir>/ms0/PSP/SAVEDATA/`), with its own messages and questions; nothing unlocked |
| OPTION MODE | EX. SETTING (EX. GAME, EX. MODES and EX. DISPLAY: the extensions switched in the game, PRIORITY / VIRTUAL PSPS, EXTRA MODES and 2X's HEALTH BARS; with `cheats_unlocks` also EX. UNLOCKS, EX. FIGHTERS, EX. WORLD TOUR and EX. EDIT MODE), PLAYER CONFIG P4, L2 / R2, IMPORT / EXPORT, WIDE NATIVE, VSYNC | the game's five buttons, two screen sizes, no VSYNC row (vsync ON) |
| Pads | up to four; join-in, JOIN / WAIT, pad icons | player 1's pad only, as on a PSP; no L2 / R2 |
| Network modes | played on one PC with virtual players (EX. SETTING > VIRTUAL PSPS; OFF: NETWORK greyed out on the MODE MENU) | as a PSP's ad-hoc wireless: only other instances linked with `--net-hub` / `--net-join` answer |
| F2, or SELECT + START on player 1's pad (any pad's with MODE MENU SHORTCUT ALL PLAYERS, 0.335.0) | `quit_key` (Mode Menu Shortcut, EX. GAME: OFF / P1 ONLY / ALL PLAYERS): back to the MODE MENU | nothing |
| Boot | `boot_to_menu` (EX. GAME, off by default, from the next start): straight to the MODE MENU, the boot screens and the load run off screen | the title, PRESS START and the attract mode |
| I-ISM on screen | `i_ism_display` (ISM PRESENTATION, EX. DISPLAY, off by default): entry characters get their own wipe into the fight (a yellow I, a gold logo) whatever ISM they play, the attract mode an I-ISM score ranking, and with S-ISM SELECT the S-ISMs' wipes and colours | each gets its ISM's wipe; no I-ISM ranking |
| Shared Entry Pool | `i_ism_select` (EX. GAME): an entry can be picked for the other side too (a second player, or the computer's box) | only for the side whose player is present |
| Endings in WIDE NATIVE | `scaled_endings`: the scenes fill the 16:9 screen (their own art past the sides, or drawn 1.25 times larger), profile pictures at the edges | black sides, the 4:3 picture |

The settings file `a3mx.cfg` is neither read nor written without the extensions, so a faithful run
leaves a normal one's settings and saves alone. The parity tests run both ways (`parity_*`, and the
`no_extensions` scenario).

## What is where

| Folder | What | Safe to delete? |
|---|---|---|
| `imports/psp/` | your ISOs (or in `A3MX_IMPORTS_DIR`) | yours |
| `.tools/` | downloaded build tools and Python (Windows), unless `A3MX_TOOLS_DIR` names a shared folder | yes: downloaded again |
| `saves/`, `configs/`, `logs/`, `launcher/` | only if your a3mx folder can't be written: **your saves and settings** are normally in `%APPDATA%\a3mx` and its equivalents ([SAVES.md](SAVES.md)) | no: kept by `--clean` |
| `work/`, `work-jp/` | the disc's files and the analysis (saves were here before 0.44.0, and are moved to your a3mx folder once) | yes: extracted again |
| `assets/<region>/` | extracted assets; **your edits**, which the game loads | yes, if you have not edited anything: extracted again |
| `build*/` | the CMake builds (one per preset), `generated/` (the translated originals the tests compare against) and `parity/` (test runs) | yes |

All of these are git-ignored and must never be committed.
