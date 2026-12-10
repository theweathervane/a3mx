"""Disc images for the Python tools: a plain .iso, or a .chd (MAME's compressed format), read the same way.

    from disc_image import open_disc, DISC_EXTENSIONS
    f = open_disc(path)          # a file object over the disc's data: f.seek(), f.read(), f.tell(), f.close()

Whichever the file, the bytes are the ISO's (offset 0 is sector 0, the size is the ISO's size), so an
ISO 9660 reader works on either unchanged (tools/extract_assets.py, tools/anthology.py). An .iso is opened
as it is. A .chd is read through a3mx-chd (tools/a3mx_chd.c, libchdr: third_party/libchdr), because Python's
own library has no zstd before 3.14 and no FLAC, codecs chdman uses; a3mx-chd checks every hunk's CRC as it
reads, so a damaged CHD stops the tool instead of giving wrong data. When no build has made a3mx-chd yet,
it is built here (cmake --preset chd: build-chd/, a few seconds) with the same tools as the game.

Which file is which is told by its first bytes, not its name, so a CHD named .iso works too.
Needs Python 3.9+ only. (0.334.0, GitHub issue 28)
"""
import io, json, os, shutil, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DISC_EXTENSIONS = ('.iso', '.chd')          # what the tools look for in imports/psp/ and imports/ps2/
EXE = 'a3mx-chd.exe' if os.name == 'nt' else 'a3mx-chd'
# where a build leaves a3mx-chd: the chd preset first, then the others (every preset builds it)
TOOL_DIRS = ['build-chd', 'build', 'build-player', 'build-launcher', 'build-ci', 'build-debug', 'build-headless', 'build-watch']


def is_disc_name(name):
    return name.lower().endswith(DISC_EXTENSIONS)


def is_chd(path):
    try:
        with open(path, 'rb') as f: return f.read(8) == b'MComprHD'
    except OSError:
        return False


def find_tool():
    """a3mx-chd: A3MX_CHD if set, beside build.cmd (a download's prebuilt programs), or from a build."""
    env = os.environ.get('A3MX_CHD')
    if env and os.path.isfile(env): return env
    for d in [''] + TOOL_DIRS:
        p = os.path.join(ROOT, d, EXE)
        if os.path.isfile(p): return p
    return None


def build_tool(cmake=None, env=None):
    """Build a3mx-chd alone (preset chd). CMake, Ninja and Clang must be on PATH (ENV's), as tools/build.py
    puts them; CMAKE: its cmake, if not the one on PATH."""
    cmake = cmake or shutil.which('cmake', path=(env or os.environ).get('PATH'))
    if not cmake:
        raise SystemExit('a3mx-chd (which reads .chd disc images) is not built yet, and CMake is not on PATH to build it. '
                         'Run python tools/build.py (it builds it when your disc is a .chd), or use an .iso.')
    print('Building a3mx-chd, which reads .chd disc images (cmake --preset chd: build-chd/)'); sys.stdout.flush()
    for cmd in ([cmake, '--preset', 'chd'], [cmake, '--build', os.path.join(ROOT, 'build-chd'), '--target', 'a3mx-chd']):
        r = subprocess.run(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, universal_newlines=True)
        if r.returncode:
            raise SystemExit('Building a3mx-chd failed (%s):\n%s' % (' '.join(cmd[1:]), r.stdout[-3000:]))
    tool = find_tool()
    if not tool: raise SystemExit('a3mx-chd was built but is not in build-chd/')
    return tool


def tool(build=True, cmake=None, env=None):
    """a3mx-chd, built first if no build has made it (with BUILD)."""
    t = find_tool()
    return t if t or not build else build_tool(cmake, env)


class ChdDisc(io.RawIOBase):
    """A .chd's data as a read-only file, from a3mx-chd serve: the ISO's bytes."""

    def __init__(self, path, exe=None):
        super().__init__()
        self.path = path
        self.p = subprocess.Popen([exe or tool(), 'serve', path], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                  stderr=subprocess.PIPE)
        line = self.p.stdout.readline()
        if not line:
            err = self.p.stderr.read().decode('utf-8', 'replace').strip()
            self.p.wait()
            raise SystemExit(err or 'a3mx-chd could not read %s' % path)
        self.info = json.loads(line)
        self.size = self.info['size']
        self.pos = 0

    def readable(self): return True
    def seekable(self): return True
    def tell(self): return self.pos

    def seek(self, offset, whence=0):
        self.pos = offset if whence == 0 else self.pos + offset if whence == 1 else self.size + offset
        return self.pos

    def _get(self, at, n):
        self.p.stdin.write(b'%d %d\n' % (at, n)); self.p.stdin.flush()
        got = struct.unpack('<q', self._exact(8))[0]
        if got < 0:
            raise OSError('%s: %s' % (os.path.basename(self.path), self.p.stdout.readline().decode('utf-8', 'replace').strip()))
        return self._exact(got)

    def _exact(self, n):
        parts, left = [], n
        while left:
            b = self.p.stdout.read(left)
            if not b: raise OSError('a3mx-chd stopped while reading %s' % self.path)
            parts.append(b); left -= len(b)
        return b''.join(parts)

    def read(self, n=-1):
        if n is None or n < 0: n = self.size - self.pos
        n = max(0, min(n, self.size - self.pos))
        out = bytearray()
        while len(out) < n:                     # (a3mx-chd answers at most 64 MB at once)
            chunk = self._get(self.pos + len(out), min(n - len(out), 16 << 20))
            out += chunk
        self.pos += n
        return bytes(out)

    def readinto(self, b):
        data = self.read(len(b)); b[:len(data)] = data
        return len(data)

    def close(self):
        if getattr(self, 'p', None) and self.p.poll() is None:
            try: self.p.stdin.close()
            except OSError: pass
            try: self.p.wait(timeout=10)
            except subprocess.TimeoutExpired: self.p.kill()
            self.p.stdout.close(); self.p.stderr.close()
        super().close()


def open_disc(path):
    """PATH (an .iso or a .chd) as a file object over the disc's data."""
    if is_chd(path): return ChdDisc(path)
    return open(path, 'rb')


def disc_size(path):
    """The disc data's size: the ISO's size, or a CHD's logical size."""
    if not is_chd(path): return os.path.getsize(path)
    with ChdDisc(path) as f: return f.size


def describe(path):
    """'' for an .iso; for a .chd, e.g. 'CHD (DVD), zstd' for messages."""
    if not is_chd(path): return ''
    with ChdDisc(path) as f: return '%s, %s' % (f.info['kind'], f.info['codecs'])


if __name__ == '__main__':
    # python tools/disc_image.py IMAGE [IMAGE...]: the SHA-1 of each image's data (an .iso and a .chd of the
    # same disc give the same one), with a CHD's recorded SHA-1 beside it
    import hashlib
    for path in sys.argv[1:]:
        h = hashlib.sha1()
        with open_disc(path) as f:
            for block in iter(lambda: f.read(4 << 20), b''): h.update(block)
            rec = getattr(f, 'info', {}).get('sha1', '')
        print('%s  %s%s' % (h.hexdigest(), path, ('  (recorded in the CHD: %s, %s)' % (rec, 'the same' if rec == h.hexdigest() else 'DIFFERENT')) if rec else ''))
