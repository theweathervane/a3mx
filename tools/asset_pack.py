#!/usr/bin/env python3
"""Read the asset pack (work/assets-<region>.pack, made by a3mx-pack: src/platform/asset_pack.h).

The pack is a build output, never edited by hand: assets/ stays the only thing anyone edits. This
reader is for tools and tests.

  python tools/asset_pack.py list work/assets-us.pack            archives, sizes, checks, files listed
  python tools/asset_pack.py extract work/assets-us.pack OUT     each image as OUT/<stem>.pac
  python tools/asset_pack.py compare work/assets-us.pack DISC_DATA_DIR
        each image against the disc's archive: identical unless its folder was edited
"""
import os
import struct
import sys

MAGIC, VERSION, HEADER, REC, DEP = b'A3MXPAK1', 1, 128, 64, 24


def fnv64(b):
    h = 14695981039346656037
    for x in b: h = ((h ^ x) * 1099511628211) & 0xFFFFFFFFFFFFFFFF
    return h


class Pack:
    def __init__(self, path):
        self.f = open(path, 'rb')
        h = self.f.read(HEADER)
        if len(h) != HEADER or h[:8] != MAGIC: raise ValueError('%s: not an asset pack' % path)
        version, count, ndeps, nstr, table, deps, strings, isize, itime = struct.unpack_from('<IIII QQQ qq', h, 8)
        if version != VERSION: raise ValueError('%s: pack format %d (this reads %d)' % (path, version, VERSION))
        self.builder = h[64:96].split(b'\0')[0].decode()
        self.region = h[96:112].split(b'\0')[0].decode()
        self.index_stamp = (isize, itime)
        self.f.seek(strings); s = self.f.read(nstr)
        def st(off): return s[off:s.index(b'\0', off)].decode('utf-8') if off else ''
        self.f.seek(deps); db = self.f.read(ndeps * DEP)
        self.deps = []
        for i in range(ndeps):
            p, flags, size, t = struct.unpack_from('<IIqq', db, i * DEP)
            self.deps.append({'path': st(p), 'exists': bool(flags & 1), 'size': size, 'time': t})
        self.f.seek(table); tb = self.f.read(count * REC)
        self.archives = []
        for i in range(count):
            (stem, folder, off, size, check, hsh, report, notes, first, n, dsize, dtime) = \
                struct.unpack_from('<II Q I i Q II II qq', tb, i * REC)
            self.archives.append({'stem': st(stem), 'folder': st(folder), 'offset': off, 'size': size, 'check': check,
                                  'hash': hsh, 'report': st(report), 'notes': st(notes),
                                  'deps': self.deps[first:first + n], 'disc_size': dsize, 'disc_time': dtime})

    def image(self, a):
        if a['check'] < 0 or not a['offset']: return None
        self.f.seek(a['offset'])
        b = self.f.read(a['size'])
        if fnv64(b) != a['hash']: raise ValueError('%s: its image does not match its hash' % a['stem'])
        return b

    # On Windows an open pack cannot be replaced: close it before a3mx-pack makes it again.
    def close(self):
        self.f.close()

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()


def main():
    a = sys.argv[1:]
    if len(a) == 2 and a[0] == 'list':
        p = Pack(a[1])
        print('%s: made by %s for assets/%s, %d archives, %d files listed' % (a[1], p.builder, p.region, len(p.archives), len(p.deps)))
        for x in p.archives:
            print('  %-10s %9d  check %2d  %3d files  %s%s' % (x['stem'], x['size'], x['check'], len(x['deps']), x['folder'],
                                                             ('  [' + '; '.join(filter(None, (x['report'], x['notes']))) + ']') if x['report'] or x['notes'] else ''))
    elif len(a) == 3 and a[0] == 'extract':
        p = Pack(a[1]); os.makedirs(a[2], exist_ok=True)
        n = 0
        for x in p.archives:
            b = p.image(x)
            if b is None: continue
            open(os.path.join(a[2], x['stem'] + '.pac'), 'wb').write(b); n += 1
        print('%d archives written to %s' % (n, a[2]))
    elif len(a) == 3 and a[0] == 'compare':
        p = Pack(a[1]); same = differ = 0
        for x in p.archives:
            b = p.image(x)
            disc = os.path.join(a[2], x['stem'] + '.pac')
            if b is None or not os.path.exists(disc): continue
            if open(disc, 'rb').read() == b: same += 1
            else: differ += 1; print('  %s differs from the disc (%s)' % (x['stem'], x['notes'] or 'edited'))
        print('%d archives identical to the disc, %d differ' % (same, differ))
        return 1 if differ else 0
    else:
        print(__doc__); return 2
    return 0


if __name__ == '__main__':
    sys.exit(main())
