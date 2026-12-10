#!/usr/bin/env python3
"""One command from your disc to the game, on Windows, Linux and macOS.

    build.cmd [options]          Windows (fetches Python first if you have none)
    ./build.sh [options]         Linux, macOS
    python tools/build.py [options]

Steps, stopping at the first that fails:
  1. tools: CMake 3.25+, Ninja and Clang.
       Windows: downloaded once into .tools/ (LLVM-MinGW, CMake, Ninja; each checked against its
                SHA-256), unless already there.
       macOS:   CMake and Ninja downloaded the same way (0.52.0); Clang is Apple's command line
                tools, which it asks macOS to install if they're missing (xcode-select --install).
       Linux:   yours (it says what to install if one is missing), and SDL3's development libraries
                for the window and sound, checked with pkg-config before CMake runs (issue #2).
  2. your disc: python tools/extract_assets.py, the first time (or with --extract): checks the disc
     image (.iso, or .chd: tools/disc_image.py) in imports/psp/ (A3MX_IMPORTS_DIR's psp/ first; or --iso)
     and extracts it into work/ and assets/.
  3. cmake --preset <preset>, then cmake --build --preset <preset> (CMakePresets.json).
  4. with --test, the tests (ctest); with --run, the game.

The launcher (a3mx-launcher, src/launcher/) is a window over these same options: launcher.cmd or
./launcher.sh builds it (--launcher: no disc or Python tools needed for that) and opens it.

Options:
  --preset release|player|debug|watch|headless   which build (default release: build/; watch: build-watch/,
                      with memory watchpoints for --watch / --watch-pc; player: build-player/, the game from
                      src/ alone with no translation step and no parity tools, docs/BUILDING.md)
  --iso PATH          your disc image (.iso or .chd), if it is not in imports/psp/ (extracted again
                      only if it is not the one already in work/)
  --extract           extract the disc again (after changing the analysis tools)
  --no-extensions     build without the extensions carried over from the static recomp: the PSP
                      program alone (its own menus and saves, one pad), into <preset dir>-noext/
                      (a normal build can also run that way: a3mx --no-extensions)
  --test              run the tests after building
  --run               start the game after building
  -- ARGS             with --run, the rest goes to the game, e.g. -- --log-level debug --renderer soft
  --launcher          build the launcher (build-launcher/, preset launcher) and open it
  --clean             start from nothing: delete the build folders, .tools/ and what's in work/
                      first, then carry on as usual. Kept in .tools/: librashader and its source
                      folders (librashader-*), and FILTER's shaders, which are slow to make again
                      (--clean-all deletes those too). Saves and settings are in your a3mx folder and are kept
                      (any still in work/, where versions before 0.44.0 kept them, are moved there).
                      With --launcher (launcher.cmd / .sh): every build* folder, build-launcher/
                      included. Without: every build* folder but
                      that one. Never touched: imports/ (your ISOs), assets/ (your edits), the code.
  --librashader       only build FILTER's library from its pinned source (tools/librashader.py; needs Rust),
                      then stop. With --install-rust: install Rust first if it isn't there (rustup)
  --shaders           only download the FILTER setting's shaders (tools/shaders.py: libretro's
                      slang-shaders at the pinned commit, about 85 MB), then stop
  --tools-only        just step 1
Before CMake runs, any file in the checkout dated in the future (a clock or time zone behind the
machine that made the files) is dated now, or Ninja would never see the build as up to date (issue #2).
Standard library only.
"""
import argparse, hashlib, json, os, platform, shutil, subprocess, sys, time, zipfile
import fetch                     # tools/fetch.py: downloads that work with any Python (issue #52)
import pins                      # tools/pins.py: every pinned download's URL and SHA-256 (tools/data/pins.json)
import disc_image                # tools/disc_image.py: .iso or .chd disc images (0.334.0)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# the build tools' folder: .tools/ here, or wherever A3MX_TOOLS_DIR says (the launcher's Paths tab)
TOOLS = os.environ.get('A3MX_TOOLS_DIR') or os.path.join(ROOT, '.tools')
TOOLS_OURS = os.path.normcase(os.path.abspath(TOOLS)) == os.path.normcase(os.path.join(ROOT, '.tools'))
WINDOWS = os.name == 'nt'

# Windows build tools, pinned in tools/data/pins.json (the same versions CI uses): the file that shows
# each one is unpacked
PROBES = {'llvm-mingw': 'bin/clang.exe', 'cmake': 'bin/cmake.exe', 'ninja': 'ninja.exe', 'dxc': 'bin/x64/dxcompiler.dll',
          'cmake-macos': 'CMake.app/Contents/bin/cmake', 'ninja-macos': 'ninja'}
MACOS = sys.platform == 'darwin'
LINUX = sys.platform.startswith('linux')

INSTALL_HINTS = {
    'Linux': 'Debian / Ubuntu:\n'
             '    sudo apt install cmake ninja-build clang python3 pkg-config libx11-dev libxext-dev libxrandr-dev libxcursor-dev \\\n'
             '         libxi-dev libxss-dev libxkbcommon-dev libwayland-dev wayland-protocols libegl-dev libgl-dev \\\n'
             '         libasound2-dev libpulse-dev libudev-dev libxtst-dev libxfixes-dev\n'
             'Fedora:  sudo dnf install cmake ninja-build clang python3 pkgconf-pkg-config libX11-devel libXext-devel libXrandr-devel \\\n'
             '         libXcursor-devel libXi-devel libXScrnSaver-devel libxkbcommon-devel wayland-devel mesa-libEGL-devel \\\n'
             '         mesa-libGL-devel alsa-lib-devel pulseaudio-libs-devel systemd-devel libXtst-devel libXfixes-devel\n'
             'Arch:    sudo pacman -S cmake ninja clang python pkgconf libx11 libxext libxrandr libxcursor libxi libxss libxkbcommon \\\n'
             '         wayland wayland-protocols mesa alsa-lib libpulse libxtst libxfixes',
    'Darwin': 'macOS:   xcode-select --install          (Apple\'s command line tools: Clang, Python 3)',
}


def say(msg):
    print(msg); sys.stdout.flush()


def step(title):
    say('\n==> ' + title)


def fail(msg):
    say('FAILED: ' + msg)
    sys.exit(1)


def run(cmd, env=None):
    say('> ' + ' '.join(os.path.relpath(c, ROOT) if os.path.isabs(c) and c.startswith(ROOT) else c for c in cmd))
    r = subprocess.run(cmd, cwd=ROOT, env=env)
    if r.returncode != 0: fail('%s (exit code %d)' % (os.path.basename(cmd[0]), r.returncode))


# ---------------------------------------------------------------- tools
def download(name):
    """Windows and macOS: a pinned tool into .tools/<name>/, once (a .zip or a .tar.gz)."""
    (url, sha), probe = pins.download(name), PROBES[name]
    dest = os.path.join(TOOLS, name)
    if os.path.exists(os.path.join(dest, probe)): return dest
    os.makedirs(TOOLS, exist_ok=True)
    url_ = pins.download(name)[0]
    archive = dest + ('.tar.gz' if url_.endswith('.tar.gz') else '.zip')
    say('  downloading %s (%s)' % (name, url))
    try: fetch.fetch_to(url, archive)
    except fetch.FetchError as ex: fail('could not download %s: %s' % (name, ex))
    except OSError as ex: fail('could not download %s (%s); check your connection and try again' % (name, ex))
    h = hashlib.sha256(open(archive, 'rb').read()).hexdigest()
    if h != sha:
        os.remove(archive)
        fail('%s download does not match its SHA-256 (got %s); try again, or report it' % (name, h))
    say('  unpacking %s' % name)
    tmp = dest + '.tmp'
    shutil.rmtree(tmp, ignore_errors=True); shutil.rmtree(dest, ignore_errors=True)
    if archive.endswith('.tar.gz'):
        import tarfile
        with tarfile.open(archive) as t:
            try: t.extractall(tmp, filter='tar')        # keeps the programs' exec bits; refuses paths outside tmp
            except TypeError: t.extractall(tmp)          # (a Python without extraction filters)
    else:
        zipfile.ZipFile(archive).extractall(tmp)
        if not WINDOWS:                                  # zipfile drops the exec bit
            for d, _, fs in os.walk(tmp):
                for f in fs: os.chmod(os.path.join(d, f), 0o755)
    inner = os.listdir(tmp)
    if len(inner) == 1 and os.path.isdir(os.path.join(tmp, inner[0])): shutil.move(os.path.join(tmp, inner[0]), dest); shutil.rmtree(tmp)
    else: os.rename(tmp, dest)
    os.remove(archive)
    return dest


def version_of(exe):
    try:
        out = subprocess.run([exe, '--version'], capture_output=True, text=True).stdout.split()
        for w in out:
            parts = w.split('-')[0].split('.')
            if len(parts) >= 2 and parts[0].isdigit() and parts[1].isdigit(): return tuple(int(p) for p in parts[:2] if p.isdigit())
    except OSError:
        pass
    return None


def tools():
    """The environment for CMake: PATH with the tools first. Returns (env, cmake, ctest)."""
    env = dict(os.environ)
    if WINDOWS:
        if platform.machine().lower() not in ('amd64', 'x86_64'):
            say('  note: the downloaded tools are x86-64 builds (Windows on ARM runs them emulated)')
        dirs = [os.path.join(download('llvm-mingw'), 'bin'), download('ninja'), os.path.join(download('cmake'), 'bin')]
        env['PATH'] = os.pathsep.join(dirs + [env.get('PATH', '')])
        cmake = os.path.join(dirs[2], 'cmake.exe'); ctest = os.path.join(dirs[2], 'ctest.exe')
        say('  LLVM-MinGW, CMake and Ninja: .tools/')
        return env, cmake, ctest
    if MACOS:
        # Clang (and the SDK) can only come from Apple: its command line tools, about 1 GB. Without them
        # even /usr/bin/python3 is a stub, but build.sh got this far, so Python is there.
        if subprocess.run(['xcode-select', '-p'], capture_output=True).returncode != 0 or not shutil.which('clang'):
            subprocess.run(['xcode-select', '--install'], capture_output=True)   # macOS's own install window
            fail("Apple's command line tools (Clang) aren't installed. macOS should now be showing a window to install "
                 "them (or run: xcode-select --install). When that has finished, run this again.")
        cm = download('cmake-macos'); nj = download('ninja-macos')
        dirs = [nj, os.path.join(cm, 'CMake.app', 'Contents', 'bin')]
        env['PATH'] = os.pathsep.join(dirs + [env.get('PATH', '')])
        say('  CMake and Ninja: .tools/; Clang: Apple\'s command line tools')
        return env, os.path.join(dirs[1], 'cmake'), os.path.join(dirs[1], 'ctest')
    missing = []
    cmake = shutil.which('cmake'); v = version_of(cmake) if cmake else None
    if not v or v < (3, 25): missing.append('CMake 3.25 or later' + (' (found %d.%d)' % v if v else ''))
    if not shutil.which('ninja'): missing.append('Ninja')
    if not shutil.which('clang') or not shutil.which('clang++'): missing.append('Clang')
    if missing:
        fail('missing: %s. Install them, then run this again.\n%s' % (', '.join(missing), INSTALL_HINTS.get(platform.system(), '')))
    say('  CMake %d.%d, Ninja, Clang: found' % v)
    return env, cmake, shutil.which('ctest') or 'ctest'


def pkg_config(name):
    return subprocess.run(['pkg-config', '--exists', name], capture_output=True).returncode == 0


def linux_libraries():
    """Linux: SDL3's development libraries for the window and sound. Without them SDL's own configure
    stops with \"SDL could not find X11 or Wayland development libraries\" after CMake, Ninja and
    Clang have all been found, so nothing says what to install (issue #2). Checked here first, the
    same way SDL looks for them (pkg-config)."""
    hint = INSTALL_HINTS['Linux']
    if not shutil.which('pkg-config'):
        fail('missing: pkg-config, which the build uses to find the window and sound libraries. '
             'Install it and the libraries, then run this again.\n' + hint)
    x11 = pkg_config('x11') and pkg_config('xext')
    wayland = all(pkg_config(n) for n in ('wayland-client', 'wayland-egl', 'wayland-cursor', 'xkbcommon'))
    if not x11 and not wayland:
        fail('missing: the window libraries (the X11 or Wayland development packages); without them the '
             'game and the launcher can\'t open a window. Install them, then run this again.\n' + hint)
    sound = [n for n, p in (('ALSA', 'alsa'), ('PulseAudio', 'libpulse'), ('PipeWire', 'libpipewire-0.3')) if pkg_config(p)]
    if not sound:
        fail('missing: the sound libraries (the ALSA or PulseAudio development packages); without them the '
             'game would build with no sound. Install them, then run this again.\n' + hint)
    say('  window: %s; sound: %s' % (' and '.join(n for n, ok in (('X11', x11), ('Wayland', wayland)) if ok),
                                    ', '.join(sound)))


# the tools a CMake build folder remembers by their full path, in CMakeCache.txt
CACHED_TOOLS = ('CMAKE_MAKE_PROGRAM', 'CMAKE_C_COMPILER', 'CMAKE_CXX_COMPILER', 'CMAKE_RC_COMPILER', 'CMAKE_LINKER', 'CMAKE_AR')


def forget_moved_tools(build_dir):
    """A build folder configured before the tools moved (.tools/ to A3MX_TOOLS_DIR, or the folder
    deleted) keeps the old Ninja and compiler paths in its CMakeCache.txt, and CMake keeps using
    them rather than the ones on PATH: the build then stops on a ninja.exe that is not there.
    Then its cache goes (CMakeCache.txt and CMakeFiles/), so the configure starts fresh and finds
    them again; what was built stays, and Ninja rebuilds only what the new compiler path changes."""
    cache = os.path.join(build_dir, 'CMakeCache.txt')
    try:
        with open(cache, encoding='utf-8', errors='replace') as f: lines = f.read().splitlines()
    except OSError:
        return
    gone = []
    for line in lines:
        key, sep, value = line.partition('=')
        if sep and key.split(':')[0] in CACHED_TOOLS and os.path.isabs(value) and not os.path.exists(value):
            gone.append(value)
    if not gone: return
    say('  %s/ was set up with tools that are no longer there (%s): starting its CMake cache fresh'
        % (os.path.relpath(build_dir, ROOT), gone[0] + (' and %d more' % (len(gone) - 1) if len(gone) > 1 else '')))
    os.remove(cache)
    shutil.rmtree(os.path.join(build_dir, 'CMakeFiles'), ignore_errors=True)


def future_dates():
    """Date now any file in the checkout dated in the future. Files unpacked on a PC whose clock or time
    zone is behind the one that made them (a downloaded zip, a copied folder) can be, and Ninja then
    finds the build out of date on every run and can stop with \"still dirty after 100 tries\" (issue
    #2). Not touched: .git, the build folders, .tools/, imports/ (your ISOs: their date is how
    work/'s extraction is recognised), assets/ and saves/ (an edited asset is told by its date)."""
    now = time.time()
    skip = {'.git', '.tools', 'imports', 'assets', 'saves'}
    fixed = []
    for d, dirs, files in os.walk(ROOT):
        if d == ROOT: dirs[:] = [x for x in dirs if x not in skip and not x.startswith('build')]
        for f in files + dirs:
            p = os.path.join(d, f)
            try:
                if os.path.islink(p) or os.path.getmtime(p) <= now + 2: continue    # 2 s: FAT's and zip's steps
                os.utime(p, (now, now))
                fixed.append(p)
            except OSError:
                pass
    if fixed:
        say('  %d file%s dated in the future (this PC\'s clock or time zone is behind the one that made '
            'them): dated now, e.g. %s' % (len(fixed), '' if len(fixed) == 1 else 's', os.path.relpath(fixed[0], ROOT)))


# ---------------------------------------------------------------- the build
def chd_tool(a, env, cmake):
    """A .chd disc image (--iso, --anthology-iso, or one in imports/psp/ or ps2/) is read through a3mx-chd
    (tools/disc_image.py): built here, before the disc is read, if no build has made it yet."""
    images = [p for p in (a.iso, a.anthology_iso) if p]
    for kind in ('psp', 'ps2'):
        for d in disc_image_dirs(kind):
            if os.path.isdir(d): images += [os.path.join(d, n) for n in os.listdir(d) if n.lower().endswith('.chd')]
    if not any(disc_image.is_chd(p) for p in images) or disc_image.find_tool(): return
    step('a3mx-chd, to read your .chd disc image (preset chd: build-chd/)')
    disc_image.build_tool(cmake, env)


def disc_image_dirs(kind):
    """imports/<kind>/ folders, as tools/extract_assets.py looks in them: A3MX_IMPORTS_DIR's first."""
    shared = os.environ.get('A3MX_IMPORTS_DIR')
    return ([os.path.join(shared, kind)] if shared else []) + [os.path.join(ROOT, 'imports', kind)]


def extract_reason(a, work):
    """Why the disc must be extracted (again), or None if work/ already holds what was asked for."""
    if a.extract: return 'asked for (--extract)'
    if not os.path.exists(os.path.join(work, 'analysis.image.bin')): return 'not extracted yet'
    try: disc = json.load(open(os.path.join(work, 'disc.json')))
    except (OSError, ValueError): return 'work/disc.json is missing'
    if a.iso:
        if not os.path.isfile(a.iso): fail('no disc image at %s' % a.iso)
        same = (disc.get('iso_path') == os.path.abspath(a.iso) and disc.get('iso_size') == os.path.getsize(a.iso)
                and disc.get('iso_mtime') == int(os.path.getmtime(a.iso)))
        if not same:
            h = hashlib.sha1()
            with disc_image.open_disc(a.iso) as f:          # a .chd: its data, the ISO's bytes
                for block in iter(lambda: f.read(1 << 20), b''): h.update(block)
            if h.hexdigest() != disc.get('iso_sha1'): return 'a different disc image (%s)' % os.path.basename(a.iso)
            disc.update(iso_path=os.path.abspath(a.iso), iso_size=os.path.getsize(a.iso), iso_mtime=int(os.path.getmtime(a.iso)))
            json.dump(disc, open(os.path.join(work, 'disc.json'), 'w'), indent=1)    # the same disc: no hashing next time
    assets = os.path.join(ROOT, 'assets', disc.get('region', 'us'))
    if os.path.isdir(os.path.join(assets, 'pac')) and not os.path.exists(os.path.join(assets, 'index.json')):
        return 'to move assets/ to the 0.37.0 layout (your edits are carried over; assets/LAYOUT.md)'
    return None


# ---------------------------------------------------------------- --clean
# The player's saves and settings, which the game keeps in the player's own folder since 0.60.0
# (src/platform/userdir.h: %APPDATA%\a3mx and its equivalents), in saves/ from 0.44.0 and in work/ before
# (src/extensions/savestore.c, settings.c, exsetting.c's .bak copies and IMPORT / EXPORT folders; ms0/
# is the memory stick of --no-extensions). The game moves them out of work/ on its first run
# (move_saves_from in src/platform/main.c: the same list); --clean does the same before emptying work/.
SAVE_NAMES = ('a3mx.cfg', 'a3mx.dat', 'a3mx.cfg.bak', 'a3mx.dat.bak', 'sfa3max.cfg', 'sfa3max.dat',
              'ms0', 'import', 'export')
CLEAN_KEEP = ()


def remove(path):
    """Delete a file or folder for --clean; a link is removed, never followed. Read-only files too."""
    if os.path.islink(path) or os.path.isfile(path):
        os.chmod(path, 0o666) if not os.path.islink(path) else None
        os.remove(path)
        return
    def again(fn, p, _exc):              # read-only files (Windows): make them writable and try again
        os.chmod(p, 0o777)
        fn(p)
    if sys.version_info >= (3, 12): shutil.rmtree(path, onexc=again)
    else: shutil.rmtree(path, onerror=again)


def kept_tool(name):
    """What --clean leaves in .tools/: librashader (built with Rust, and maybe by hand), its source folders
    and FILTER's shaders. Everything else there is downloaded again in a minute or two."""
    return name in ('librashader', 'slang-shaders') or name.startswith('librashader-')


def clean(for_launcher, all_too=False):
    step('Clean: starting from nothing (--clean)')
    targets = []
    for name in sorted(os.listdir(ROOT)):
        if not (name == 'build' or name.startswith('build-')) or not os.path.isdir(os.path.join(ROOT, name)): continue
        if not for_launcher and name == 'build-launcher': continue
        targets.append(name)
    here = os.path.dirname(os.path.abspath(sys.executable))
    if not TOOLS_OURS: say('  %s (A3MX_TOOLS_DIR): kept; delete it yourself to download the tools again' % TOOLS)
    elif os.path.isdir(TOOLS):
        if os.path.normcase(here).startswith(os.path.normcase(TOOLS + os.sep)):
            say('  .tools/: kept, this Python runs from it (build.cmd --clean deletes it before starting Python)')
        else:
            kept_tools = []
            for name in sorted(os.listdir(TOOLS)):
                if not all_too and kept_tool(name): kept_tools.append(name); continue
                targets.append(os.path.join('.tools', name))
            if kept_tools: say('  .tools/: kept %s (slow to make again; --clean-all deletes them too)' % ', '.join(kept_tools))
    work, saves = os.path.join(ROOT, 'work'), os.path.join(ROOT, 'saves')
    kept = []
    if os.path.isdir(work):
        for name in sorted(os.listdir(work)):
            if name in SAVE_NAMES:          # saves from before 0.44.0: into saves/, never over one there
                if os.path.lexists(os.path.join(saves, name)):
                    kept.append(os.path.join('work', name))
                    continue
                os.makedirs(saves, exist_ok=True)
                shutil.move(os.path.join(work, name), os.path.join(saves, name))
                say('  moved work/%s to saves/%s' % (name, name))
            elif name in CLEAN_KEEP: pass
            else: targets.append(os.path.join('work', name))
    if not targets: say('  nothing to delete')
    failed = []
    for t in targets:
        say('  deleting %s' % t)
        try: remove(os.path.join(ROOT, t))
        except OSError as ex: failed.append('%s (%s)' % (t, ex.strerror or ex))
    if kept: say('  kept in work/: %s (saves/ has its own; move it there by hand if it is the one you want)' % ', '.join(kept))
    if os.path.isdir(saves): say('  saves/ (saves and settings from before 0.60.0; the game moves them to your a3mx folder): kept')
    say('  your a3mx folder (saves, configs, logs: docs/SAVES.md): not touched')
    if failed:
        fail('could not delete %s. Close the game, the launcher and anything else using those folders '
             '(a terminal or an editor open in one of them), then try again.' % '; '.join(failed))


def launcher(env, cmake):
    """--launcher: open the launcher; the prebuilt one a release download has beside this folder's
    build.cmd, or else build it on its own (preset launcher: no disc needed)."""
    name = 'a3mx-launcher.exe' if WINDOWS else 'a3mx-launcher'
    exe = os.path.join(ROOT, name)
    app = os.path.join(ROOT, 'A3MX Launcher.app')     # macOS downloads (package_launcher.py)
    if sys.platform == 'darwin' and os.path.isdir(app):
        say('\n==> The launcher: the prebuilt %s' % os.path.basename(app))
        subprocess.Popen(['open', app], cwd=ROOT, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        return
    if os.path.isfile(exe):
        say('\n==> The launcher: the prebuilt %s' % name)
    else:
        if LINUX: linux_libraries()
        future_dates()
        step('Configure and build the launcher (preset launcher: build-launcher/)')
        forget_moved_tools(os.path.join(ROOT, 'build-launcher'))
        run([cmake, '--preset', 'launcher'], env)
        run([cmake, '--build', '--preset', 'launcher'], env)
        exe = os.path.join(ROOT, 'build-launcher', name)
        say('\nBuilt: %s' % os.path.relpath(exe, ROOT))
    flags = 0x00000008 | 0x00000200 if WINDOWS else 0          # DETACHED_PROCESS | CREATE_NEW_PROCESS_GROUP
    subprocess.Popen([exe], cwd=ROOT, creationflags=flags, start_new_session=not WINDOWS,
                     stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def anthology_import(iso, env):
    """Extra content from the Street Fighter Alpha Anthology disc, once per disc image, for the game's
    EX. SETTING (tools/anthology_hawk.py: T. Hawk's walk back; tools/anthology_hud.py: the S-ISM gauge;
    tools/anthology_numbers.py: the ALPHA versions' numbers).
    Never fails the build."""
    out = os.path.join(ROOT, 'assets', 'us', 'anthology', 'hawk_walkback')
    hud = os.path.join(ROOT, 'assets', 'us', 'anthology', 'hud')
    versions = os.path.join(ROOT, 'assets', 'us', 'anthology', 'versions')
    stamp = os.path.join(out, 'imported_from.txt')
    if not os.path.isfile(iso):
        say('\n==> Anthology disc: %s not found, nothing imported' % iso)
        return
    st = os.stat(iso)
    ANTHOLOGY_IMPORT = 13   # raised when the import makes something new: an older import is then done again
    want = '%s\n%d %d\nimport %d\n' % (os.path.abspath(iso), st.st_size, int(st.st_mtime), ANTHOLOGY_IMPORT)
    if (os.path.isfile(os.path.join(out, 'walkback.json')) and os.path.isfile(os.path.join(hud, 'alpha2g_gauge.png'))
            and os.path.isfile(os.path.join(versions, 'numbers.bin')) and os.path.isfile(stamp) and open(stamp).read() == want):
        say('\n==> Anthology disc: extra content already imported')
        return
    step('Anthology disc: extra content from Street Fighter Alpha Anthology (tools/anthology_hawk.py)')
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'anthology_hawk.py'), '--iso', iso, '--out', out], cwd=ROOT, env=env)
    r2 = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'anthology_hud.py'), '--iso', iso, '--out', hud], cwd=ROOT, env=env)
    r3 = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'anthology_numbers.py'), '--iso', iso, '--out', versions], cwd=ROOT, env=env)
    if r.returncode == 0 and r2.returncode == 0 and r3.returncode == 0:
        with open(stamp, 'w') as f: f.write(want)
    else:
        say('The import failed (above): the game runs without it, its EX. SETTING options stay greyed.')


def dxc_beside(out):
    """Windows: Microsoft's shader compiler (dxcompiler.dll, dxil.dll: the pinned DirectXShaderCompiler release) beside the
    game, for FILTER with the DirectX 12 renderer (librashader's Direct3D 12 runtime compiles its shaders with it while
    the game runs; 0.176.0). Without them that renderer shows FILTER greyed; OpenGL and Vulkan don't need them."""
    src = os.path.join(download('dxc'), 'bin', 'x64')
    for f in ('dxcompiler.dll', 'dxil.dll'):
        a, b = os.path.join(src, f), os.path.join(out, f)
        if not os.path.isfile(b) or os.path.getsize(a) != os.path.getsize(b): shutil.copyfile(a, b)
    lic = os.path.join(out, 'dxc-licences')
    os.makedirs(lic, exist_ok=True)
    for f in ('LICENSE-MS.txt', 'LICENSE-LLVM.txt', 'LICENCE-MIT.txt'):
        if os.path.isfile(os.path.join(TOOLS, 'dxc', f)): shutil.copyfile(os.path.join(TOOLS, 'dxc', f), os.path.join(lic, f))


def pack_assets(out, work, env):
    """The asset pack (docs/ASSET_LOADING.md, "The pack"), after every build: every archive from assets/ in one
    file, so the game opens one file instead of thousands. Only archives edited since the last pack are built
    again (a few seconds when nothing changed). Not fatal: without a pack the game builds each archive from
    its folder, only slower."""
    exe = os.path.join(out, 'a3mx-pack.exe' if WINDOWS else 'a3mx-pack')
    region = 'us'
    try: region = json.load(open(os.path.join(work, 'disc.json'))).get('region', 'us')
    except (OSError, ValueError): pass
    assets = os.path.join(ROOT, 'assets', region)
    disc = os.path.join(work, 'iso', 'PSP_GAME', 'USRDIR', 'usa', 'data')
    if not (os.path.exists(exe) and os.path.exists(os.path.join(assets, 'index.json')) and os.path.isdir(disc)): return
    step('Asset pack (work/assets-%s.pack)' % region)
    r = subprocess.run([exe, '--assets', assets, '--disc', disc, '--out', os.path.join(work, 'assets-%s.pack' % region)], env=env)
    if r.returncode: say('Note: the asset pack was not made (exit %d): the game builds each archive from its folder instead.' % r.returncode)


def main():
    ap = argparse.ArgumentParser(description='Build A3MX from your disc.')
    ap.add_argument('--preset', default='release', choices=['release', 'player', 'debug', 'watch', 'headless'])
    ap.add_argument('--iso'); ap.add_argument('--extract', action='store_true')
    ap.add_argument('--no-extensions', action='store_true')
    ap.add_argument('--test', action='store_true'); ap.add_argument('--run', action='store_true')
    ap.add_argument('--tools-only', action='store_true')
    ap.add_argument('--art-pack', action='store_true', help='after building: tools/art_pack.py (stage art for artists, from your disc)')
    ap.add_argument('--anthology-iso', help='your Street Fighter Alpha Anthology (PS2) disc: imports its art the game can use '
                                              "(tools/anthology_hawk.py) into assets/us/anthology/, for EX. SETTING")
    ap.add_argument('--launcher', action='store_true')
    ap.add_argument('--shaders', action='store_true')
    ap.add_argument('--clean', action='store_true'); ap.add_argument('--clean-all', action='store_true')
    ap.add_argument('--librashader', action='store_true'); ap.add_argument('--install-rust', action='store_true')
    argv = sys.argv[1:]
    game_args = argv[argv.index('--') + 1:] if '--' in argv else []      # after --: for the game (--run)
    if '--' in argv: argv = argv[:argv.index('--')]
    a = ap.parse_args(argv)
    if sys.version_info < (3, 9): fail('Python 3.9 or later is needed')

    if a.shaders:                                 # nothing else: no build tools are needed for it
        import shaders
        sys.exit(shaders.main())
    if a.librashader:                             # FILTER's library: built from its pinned source with Rust
        import librashader
        sys.exit(librashader.main(install_rust=a.install_rust))
    if a.clean or a.clean_all: clean(a.launcher, a.clean_all)
    step('Build tools')
    env, cmake, ctest = tools()
    if a.tools_only:
        return
    if LINUX and not a.launcher and a.preset != 'headless': linux_libraries()     # headless has no window or sound
    if a.launcher:
        launcher(env, cmake)
        return

    work = os.path.join(ROOT, 'work')
    chd_tool(a, env, cmake)
    reason = extract_reason(a, work)
    if reason:
        step('Your disc: check and extract (tools/extract_assets.py): %s' % reason)
        cmd = [sys.executable, os.path.join(ROOT, 'tools', 'extract_assets.py')]
        if a.iso: cmd += ['--iso', a.iso]
        run(cmd, env)
    else:
        say('\n==> Your disc: already extracted into work/ (--extract to do it again)')
        # the English text for translations (0.245.0): written again when its lists have changed
        table = os.path.join(ROOT, 'assets', 'us', 'strings.txt')
        lists = [os.path.join(ROOT, 'tools', 'data', f) for f in ('strings.txt', 'pictures.txt')] + [os.path.join(ROOT, 'tools', 'strings.py')]
        if os.path.exists(os.path.join(work, 'boot.elf')) and (not os.path.exists(table) or os.path.getmtime(table) < max(map(os.path.getmtime, lists))):
            run([sys.executable, os.path.join(ROOT, 'tools', 'strings.py')], env)

    if a.anthology_iso: anthology_import(a.anthology_iso, env)

    future_dates()
    out = {'release': 'build', 'player': 'build-player', 'debug': 'build-debug', 'watch': 'build-watch', 'headless': 'build-headless'}[a.preset]
    if a.no_extensions:
        out += '-noext'
        step('Configure and build (preset %s, no extensions: %s/)' % (a.preset, out))
        forget_moved_tools(os.path.join(ROOT, out))
        run([cmake, '--preset', a.preset, '-B', os.path.join(ROOT, out), '-DA3MX_EXTENSIONS=OFF'], env)
        run([cmake, '--build', os.path.join(ROOT, out)], env)
    else:
        step('Configure and build (preset %s)' % a.preset)
        forget_moved_tools(os.path.join(ROOT, out))
        run([cmake, '--preset', a.preset, '-DA3MX_EXTENSIONS=ON'], env)
        run([cmake, '--build', '--preset', a.preset], env)

    exe = os.path.join(ROOT, out, 'a3mx.exe' if WINDOWS else 'a3mx')
    if WINDOWS: dxc_beside(os.path.join(ROOT, out))
    pack_assets(os.path.join(ROOT, out), work, env)
    if a.test:
        step('Tests')
        run([ctest, '--test-dir', os.path.join(ROOT, out), '--output-on-failure'], env)
    say('\nBuilt: %s\nPlay:  %s --work work' % (os.path.relpath(exe, ROOT), os.path.relpath(exe, ROOT)))
    import librashader                            # FILTER's library: never made by a build, but say if it is out of date
    old = librashader.stale()
    if old:
        say('Note: FILTER\'s library in %s was built with %s only, so FILTER works on OpenGL only (UNAVAILABLE on the\n'
            '      other renderers). To build it with %s:  %s --librashader  (or the launcher\'s "Get librashader...")'
            % (os.path.relpath(librashader.DEST, ROOT), old, librashader.BUILD_KIND, 'build.cmd' if WINDOWS else './build.sh'))
    if a.art_pack:
        step('Art pack (stage art for painting the Stage Extensions, from your disc)')
        run([sys.executable, os.path.join(ROOT, 'tools', 'art_pack.py'), '--exe', exe, '--work', work], env)
    if a.run:
        step('Run' + (': ' + ' '.join(game_args) if game_args else ''))
        sys.exit(subprocess.run([exe, '--work', work] + game_args, cwd=ROOT).returncode)


if __name__ == '__main__':
    main()
