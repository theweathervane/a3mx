#!/usr/bin/env python3
"""Write src/platform/nid_table.c: the OS functions the game imports, by NID, and the hle_ function that
stands in for each (src/platform/hle_*.c).

The player build (A3MX_PLAYER) finds the import stubs in BOOT.BIN when the game starts
(src/platform/psp_image.c) and matches them to this table by NID, so it needs neither imports.json nor the
generated stub table. The names come from tools/data/nids.json, the same list psp_imports.py names the
imports by. NIDs are the PSP system's function numbers, not game data.

Usage: nid_table.py [--check]      --check: fail if the committed file is not what this would write
"""
import json, os, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
NIDS = os.path.join(ROOT, 'tools', 'data', 'nids.json')
OUT = os.path.join(ROOT, 'src', 'platform', 'nid_table.c')


def text():
    nids = sorted((int(k, 16), v) for k, v in json.load(open(NIDS)).items())
    lines = ['/* The OS functions the game imports, by NID, and the hle_ function for each. Written by',
             '   tools/recomp/nid_table.py from tools/data/nids.json: run it again after adding a NID there. */',
             '#include "nid_table.h"', '']
    lines += ['void hle_%s(Cpu *c);' % n for _, n in nids]
    lines += ['', 'const NidEntry nid_table[] = {']
    lines += ['    {0x%08X, "%s", hle_%s},' % (nid, n, n) for nid, n in nids]
    lines += ['};', 'const unsigned nid_count = %d;' % len(nids), '']
    return '\n'.join(lines)


def main():
    want = text()
    have = open(OUT).read() if os.path.exists(OUT) else None      # a checkout's line endings don't count
    if '--check' in sys.argv:
        if have != want:
            sys.exit('nid_table.py: src/platform/nid_table.c is not up to date with tools/data/nids.json: run python tools/recomp/nid_table.py')
        print('nid_table.c up to date (%d NIDs)' % want.count('    {0x'))
        return
    if have != want:
        open(OUT, 'w', newline='\n').write(want)
    print('nid_table.c: %d NIDs' % want.count('    {0x'))


if __name__ == '__main__':
    main()
