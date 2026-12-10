
# a3mx
![a3mx](docs/images/a3mx_sm.png)

a3mx is a source decompilation of Street Fighter Alpha 3 MAX (PSP): the game rewritten, function by function, as readable C, running natively on PC.

## Vision

The end goal is a responsive, accurate and convenient way to play the game on modern platforms, with some extensions.

## Roadmap

The road map for version 1.0:

- 100% decompilation
- Stable local experience on PC platform

For more, see the roadmap: [docs/ROADMAP.md](docs/ROADMAP.md).

### Decomp

<!-- progress:start -->
```
Overall  [████████████████████████████████████████]  100.00% decompiled

Functions                                [██████████] 100.00%  14,881 / 14,881 functions
Instructions                             [██████████] 100.00%  484,213 / 484,213 instructions

By area (instructions):
  game (modes, menus, fighters, battle)  [██████████] 100.00%  203,929 / 203,929
  wireless (ad-hoc) VS                   [██████████] 100.00%  3,721 / 3,721
  game (to be mapped)                    [██████████] 100.00%  257,012 / 257,012
  system: save data, graphics, music     [██████████] 100.00%  2,574 / 2,574
  system: C library, sound, OS glue      [██████████] 100.00%  16,977 / 16,977

Readable pass (functions):
  plain C (no register or frame code)    [█████████░]  92.90%  12,964 / 13,955
  plain C but for a guest stack buffer   [░░░░░░░░░░]   0.44%  61 / 13,955
  kept as the PSP code has them (waits)  [░░░░░░░░░░]   0.76%  106 / 13,955
  never reached in the original, plain C [██░░░░░░░░]  28.94%  268 / 926
  in named files (not object/batch_*)    [██████████] 100.00%  14,881 / 14,881
```
<!-- progress:end -->

The overall bar is the share of the program's instructions that is now hand-written C. The readable-pass bars track the clean-up that follows: functions in plain C, with no code that copies the PSP's registers or stack frames (no `c->r[...]`, none of `frames.h`'s register steps, no helper that uses them), counted over the code the game runs, with the 926 functions nothing in the original reaches (found only by sweeping the code; none runs in the parity scenarios) on a line of their own; functions that are plain C but for a buffer on the game's stack whose address they hand to the routines they call (`frames.h`'s `stack_buffer`, where the PSP code keeps that data in its frame) are counted on a line of their own too, as are the functions kept as the PSP code has them on purpose (they wait: a task waiting for frames, a thread waiting on the system, or a step entered again later, so their frame and the caller's return address stay; the list and its reason are in `tools/data/kept_waits.txt`); and functions moved out of the numbered `object/batch_*.c` files into files named for what they do. The plain-C work goes one shape at a time, each tested against the original (snaptest.c) and in the parity scenarios. Every decompiled function is verified by the tests before it is merged: see [docs/TESTS.md](docs/TESTS.md).

## Prerequisites

> [!IMPORTANT]
> A3MX requires you to own a legally obtained copy of Street Fighter Alpha 3 MAX (PSP) (ULUS-10062). No game is included: you build it from your own disc. Do not support piracy, support your second-hand retro shops instead!

- Windows 10 (1803 or later) or 11 (x64), Linux (x64) or macOS 11 or later (Apple Silicon)
- Your own Street Fighter Alpha 3 MAX PSP disc image (ISO, or CHD), US release `ULUS-10062`
- On Linux, a few packages from your distribution: the launcher's **Dependencies** tab lists any that are missing, and the line that installs them is in [docs/BUILDING.md](docs/BUILDING.md#tools)
- An internet connection for the first build
- ~2 GB of free disk space to download and use build tools to enable you to build your image

## How to play (Quick guide)

1. Download the latest release for your system from the [Releases](https://github.com/theweathervane/a3mx/releases) page.
2. Unzip it into a folder of your choice.
3. Open `a3mx-launcher.exe` (Windows), `a3mx-launcher` (Linux) or `A3MX Launcher.app` (macOS).
4. Follow the prompts, and download the build tools if asked.
5. Choose your own disc image on the **Paths** tab.
6. Set any options, then press **Run**: the launcher builds the game and starts it.

The first build takes a few minutes; after that, Run starts the game much more quickly. The detailed
guide, including building from a clone: [docs/BUILDING.md](docs/BUILDING.md).

## Where to find the project, and reporting a problem

The project's home is **GitHub**: [github.com/theweathervane/a3mx](https://github.com/theweathervane/a3mx).
It is mirrored to **GitLab** ([gitlab.com/theweathervane-group/a3mx](https://gitlab.com/theweathervane-group/a3mx)) and
**Gitea** ([gitea.com/theweathervane/a3mx](https://gitea.com/theweathervane/a3mx)), kept up to date from GitHub.

You can open an issue on whichever of the three you have an account on: they are all read and handled.
The easiest way is **Report a bug** on the launcher's **About** tab, which lets you choose the site, fills the report in and
gathers your logs into one file to attach. See [docs/REPORTING_ISSUES.md](docs/REPORTING_ISSUES.md).

## Documentation

Please refer to the [docs folder](docs) for more details.

## Acknowledgments

The projects that inspired this one, others working on Street Fighter Alpha 3, and the code and
tools it's built with, for more details see [ACKNOWLEDGMENTS.md](ACKNOWLEDGMENTS.md).

## Licence

The project's own code is licensed under the **GNU General Public License v3.0 or later** ([LICENSE](LICENSE)).
It covers the tools, runtime, decompiled code and documentation only and grants nothing over the game
itself.

## Legal

You must own the game. Disc images, extracted files, assets and generated code are never committed.
Not affiliated with Capcom. *Street Fighter* is a trademark of Capcom Co., Ltd.
