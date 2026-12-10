#!/usr/bin/env python3
"""Hyper Street Fighter Alpha's numbers for its older character versions (Street Fighter Alpha Anthology,
PS2), for the anthology extension's ALPHA versions (src/extensions/anthology_rules.c).

Hyper keeps every version's attack records in Alpha 3's layout: a record's number means the same attack
in each version (a character's standing jab is record 1 in Alpha 3, in Alpha and in Alpha 2), and the
records are Alpha 3's 32 bytes plus 8 of Hyper's own. So a version's numbers can be laid over this
game's Alpha 3 records, record by record. This tool writes, for each version, the records whose numbers
differ from the character's Alpha 3 ones in Hyper; nothing from the disc is in the repo.

    python tools/anthology_numbers.py [--iso PATH] [--out assets/us/anthology/versions]

What it reads on the Anthology disc (SLUS-21317; docs/HYPER_ALPHA.md):
  544  zero9_usa.bin (halfword LZ; loads at 0x1F0000): the table at 0x6A6BD4, a word for each version
       (+0x102: Alpha 3 0x00 - 0x2F, Alpha 0x30 +, Alpha 2 0x40 +, Alpha 2 Gold 0x60 +), each a pointer
       to the version's block of lists; the block's first word points at five s16 offsets, the fifth
       (+8) the attack records: 40 bytes each.

What is taken, for now, the two numbers whose meaning is certain: the damage level (+8: the game turns
it into damage through its table at 0x08A1C0C8) and the stun (+12: what a hit adds to the dizzy gauge,
fighter_fill_gauge_700 0x08872080). Records
that don't exist in the version or past this game's own (entry 10 of the character's 06_data in
assets/us), and the records' other fields (hit stop, reaction, boxes), are left as Alpha 3's.

Output: numbers.bin:
  "A3MXNUM1", u16 versions, then for each: u8 Hyper's version number, u8 the character (Alpha 3's
  numbering), u16 n, then n x (u8 record, u8 field offset, u8 value).
"""
import argparse
import glob
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import anthology as an  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ZERO9, ZERO9_LOAD = 544, 0x1F0000
RECORDS_TABLE = 0x6A6BD4
RECORD = 40
FIELDS = (8, 12)              # the damage level, the stun (fighter_fill_gauge_700 0x08872080: the dizzy gauge +700)
MAX_RECORDS = 255

# Hyper's version numbers and their characters (Alpha 3's numbering)
ALPHA = range(0x00, 0x0D)                                   # Alpha: 0x30 +
ALPHA2 = range(0x00, 0x12)                                  # Alpha 2: 0x40 +, Gold: 0x60 +
CLASSICAL = {0x75: 0x10, 0x76: 0x0F, 0x78: 0x0A, 0x79: 0x0B, 0x7A: 0x01, 0x7B: 0x00, 0x7C: 0x04,   # Gold's
             0x55: 0x10, 0x56: 0x0F}                                                               # Alpha 2's
SHIN_AKUMA = {0x54: 0x24, 0x74: 0x24}   # Alpha 2's and Gold's Shin Akuma (Hyper: Akuma with START held; their
                                        # blocks sit with Akuma's, between Alpha's 0x32 and Alpha 2's 0x42)


def versions():
    for ch in ALPHA: yield 0x30 + ch, ch
    for ch in ALPHA2: yield 0x40 + ch, ch
    for ch in ALPHA2: yield 0x60 + ch, ch
    for v, ch in CLASSICAL.items(): yield v, ch
    for v, ch in SHIN_AKUMA.items(): yield v, ch


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--iso', help='your Street Fighter Alpha Anthology (US) disc image (.iso or .chd; default: the one in imports/ps2/, the one in A3MX_IMPORTS_DIR first)')
    ap.add_argument('--out', default=os.path.join(ROOT, 'assets', 'us', 'anthology', 'versions'))
    ap.add_argument('--assets', default=os.path.join(ROOT, 'assets', 'us'), help="this game's assets (for how many records each character has)")
    a = ap.parse_args()
    iso = an.Iso(a.iso or an.find_iso(None))
    if 'X_DATA.BIN' not in iso.files:
        sys.exit('no X_DATA.BIN: not the Anthology disc?')
    base, entries = an.afs_entries(iso, 'X_DATA.BIN')
    z = an.unlz16(iso.read(base + entries[ZERO9][0], entries[ZERO9][1]))
    if an.mwo3_header(z)['name'] != 'zero9_usa.bin':
        sys.exit('X[544] is not zero9_usa.bin: a different disc?')

    def u32(at): return struct.unpack_from('<I', z, at - ZERO9_LOAD)[0]
    def s16(at): return struct.unpack_from('<h', z, at - ZERO9_LOAD)[0]

    def records(v):
        """the version's attack records, as far as its list goes (up to the next list or MAX_RECORDS)"""
        sub = u32(u32(RECORDS_TABLE + 4 * v))
        at = sub + s16(sub + 8)
        out = []
        for i in range(MAX_RECORDS):
            r = z[at - ZERO9_LOAD + RECORD * i: at - ZERO9_LOAD + RECORD * (i + 1)]
            if len(r) < RECORD: break
            out.append(r)
        return out

    def psp_records(ch):
        """how many attack records this game's own data has for the character (06_data entry 10)"""
        hits = glob.glob(os.path.join(a.assets, 'characters', f'{ch:02x}_*', 'fighter', 'data', '06_data_*.bin'))
        if not hits: return 0
        r = open(hits[0], 'rb').read()
        offs = struct.unpack_from('<64i', r, 8)
        data_len = struct.unpack_from('<I', r, 4)[0]
        ends = sorted({o for o in offs if o} | {data_len})
        o10 = offs[10]
        return (ends[ends.index(o10) + 1] - o10) // 32 if o10 in ends else 0

    blob, count, changed = bytearray(), 0, 0
    for v, ch in versions():
        mine, a3 = records(v), records(ch)
        patches = []
        for i in range(1, min(len(mine), len(a3), psp_records(ch))):
            for f in FIELDS:
                if mine[i][f] != a3[i][f] and 0 < mine[i][f] < 0x40:
                    patches.append((i, f, mine[i][f]))
        blob += struct.pack('<BBH', v, ch, len(patches))
        for p in patches: blob += struct.pack('<BBB', *p)
        count += 1
        changed += len(patches)
    os.makedirs(a.out, exist_ok=True)
    with open(os.path.join(a.out, 'numbers.bin'), 'wb') as f:
        f.write(b'A3MXNUM1' + struct.pack('<H', count) + blob)
    print(f"wrote {a.out}/numbers.bin ({count} versions, {changed} numbers)")


if __name__ == '__main__':
    main()
