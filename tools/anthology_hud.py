#!/usr/bin/env python3
"""Hyper Street Fighter Alpha's S-ISM super gauge (Street Fighter Alpha Anthology, PS2), for the
anthology extension's S-ISMs (src/extensions/anthology_select.c, the S-ISM gauge).

Hyper draws an S-ISM's gauge as the arcade bosses' "Shadaloo" gauge: the Shadaloo emblem on a swoosh,
one long bar, and CHARGE OK and SUPER over it when it is full, in the S-ISM's colours (red for S-ISM A,
blue for B, green for C; D, Champion Edition, has none). This tool takes those pictures from the user's
own Anthology disc and writes them as one PNG atlas: nothing from the disc is in the repo.

    python tools/anthology_hud.py [--iso PATH] [--out assets/us/anthology/hud]

What it reads on the Anthology disc (SLUS-21317; X_DATA.BIN entries by index, docs/HYPER_ALPHA.md):
  546  Hyper's HUD tiles (halfword LZ): 0x5B00 tiles of 16 x 16 at 4 bits, 128 bytes each, left pixel in
       the low nibble, pen 15 transparent (the game's object bank 1).
  544  zero9_usa.bin (halfword LZ; loads at 0x1F0000): the HUD's palettes, 16 colours of 0RGB (4 bits
       each), 32 bytes a row; the S-ISM gauge's (object palette 27) while it fills red 0x690E00, blue
       0x690EE0, green 0x690F40; full (CHARGE OK and SUPER; the row Hyper shows when it is full) red
       0x690E80, blue 0x6914E0, green 0x6915A0.
How Hyper lays the gauge out (player 1's; read from save states of the running game: its object list):
  0x39D0, 5 wide   the swoosh and the Shadaloo emblem, at the gauge's left (x 0, y 0)
  0x3671           the bar's ends: at x 16 (flipped across) and x 176
  0x3660, x 9      the bar, x 32 - 175 (144 pixels: the gauge's 0 - 144); pen 13 its fill
  0x365E, 2 wide   CHARGE OK, at x 0, when full
  0x3659, 5 wide   SUPER, at x 65, y -1, when full

Also alpha_gauge.png, alpha2_gauge.png and alpha2g_gauge.png: the ALPHA versions' gauges (alpha_gauge(), alpha2_gauge(), below).

Output: sism_gauge.png (256 x 256, 8-bit RGBA) and sism_gauge.json. For each of red, green, blue a band
of 72 rows: rows 0 - 23 the gauge empty (swoosh, emblem, the bar's ends, the bar with its fill in the
outline's colour), 24 - 47 the bar's fill alone, 48 - 71 CHARGE OK and SUPER. In each, the gauge's
(0, 0) is at column 0, row 4 of its 24.
"""
import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import anthology as an  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HUD_TILES, ZERO9, ZERO9_LOAD = 546, 544, 0x1F0000
# while it fills, then the five rows Hyper cycles through when it is full (its bar and SUPER pulsing)
PALETTES = {'red': (0x690E00, 0x690E00), 'green': (0x690F40, 0x691540), 'blue': (0x690EE0, 0x6914A0)}
STEPS = 5
TRANSPARENT, FILL, OUTLINE = 15, 13, 4
W, H, BAND, LAYER, TOP, COL2 = 512, 512, 168, 24, 4, 256
EMBLEM, END, BAR, CHARGE, SUPER = 0x39D0, 0x3671, 0x3660, 0x365E, 0x3659
# (layer, tile, width, x, y, flipped)
PIECES = [
    (0, EMBLEM, 5, 0, 0, False), (0, END, 1, 16, 0, True), (0, END, 1, 176, 0, False),
    *[(0, BAR, 1, 32 + 16 * i, 0, False) for i in range(9)],
    *[(1, BAR, 1, 32 + 16 * i, 0, False) for i in range(9)],
    (2, CHARGE, 2, 0, 0, False), (2, SUPER, 5, 65, -1, False),
    *[(3, BAR, 1, 32 + 16 * i, 0, False) for i in range(9)],
]


def png_rgba(path, w, h, rows):
    import zlib
    raw = b''.join(b'\0' + bytes(r) for r in rows)
    chunk = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0))
                + chunk(b'IDAT', zlib.compress(raw, 9)) + chunk(b'IEND', b''))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--iso', help='your Street Fighter Alpha Anthology (US) disc image (.iso or .chd; default: the one in imports/ps2/, the one in A3MX_IMPORTS_DIR first)')
    ap.add_argument('--out', default=os.path.join(ROOT, 'assets', 'us', 'anthology', 'hud'))
    a = ap.parse_args()
    iso = an.Iso(a.iso or an.find_iso(None))
    if 'X_DATA.BIN' not in iso.files:
        sys.exit("not Street Fighter Alpha Anthology (US, SLUS-21317)")
    base, entries = an.afs_entries(iso, 'X_DATA.BIN')
    entry = lambda i: iso.read(base + entries[i][0], entries[i][1])
    zero9 = an.unlz16(entry(ZERO9))
    if an.mwo3_header(zero9)['name'] != 'zero9_usa.bin':
        sys.exit(f"X_DATA[{ZERO9}] is not Hyper Street Fighter Alpha (zero9_usa.bin): a different disc?")
    tiles = an.unlz16(entry(HUD_TILES))
    if len(tiles) != 0x5B00 * 128:
        sys.exit(f"X_DATA[{HUD_TILES}] is not Hyper's HUD tiles: a different disc?")

    def pen(t, x, y):
        b = tiles[t * 128 + y * 8 + x // 2]
        return b & 15 if x % 2 == 0 else b >> 4

    rows = [bytearray(W * 4) for _ in range(H)]

    def put(t, x0, y0, flip, rgb, dark):
        for y in range(16):
            for x in range(16):
                p = pen(t, 15 - x if flip else x, y)
                if p == TRANSPARENT:
                    continue
                if dark and p == FILL:
                    p = OUTLINE
                rows[y0 + y][4 * (x0 + x): 4 * (x0 + x) + 4] = bytes((*rgb[p], 255))

    def palette(at):
        return [((c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17)
                for c in struct.unpack_from('<16H', zero9, at - ZERO9_LOAD)]

    # each colour's band: column 0 layers 0 the gauge empty, 1 its fill, 2 - 6 CHARGE OK and SUPER in
    # the full cycle's rows 0 - 4; column 2 (x 256) layers 0 - 4 the fill in those rows
    for k, (name, (filling, full)) in enumerate(PALETTES.items()):
        y_band = k * BAND + TOP
        for layer, t0, wd, x0, y0, flip in PIECES:
            for c in range(wd):
                t, x = t0 + c, x0 + 16 * c
                if layer in (0, 1):
                    put(t, x, y_band + layer * LAYER + y0, flip, palette(filling), layer == 0 and t == BAR)
                elif layer == 2:
                    for step in range(STEPS):
                        put(t, x, y_band + (2 + step) * LAYER + y0, flip, palette(full + 0x20 * step), False)
                else:
                    for step in range(STEPS):
                        put(t, COL2 + x, y_band + step * LAYER + y0, flip, palette(full + 0x20 * step), False)
    os.makedirs(a.out, exist_ok=True)
    png_rgba(os.path.join(a.out, 'sism_gauge.png'), W, H, rows)
    with open(os.path.join(a.out, 'sism_gauge.json'), 'w') as f:
        json.dump({'source': 'Street Fighter Alpha Anthology (SLUS-21317): X_DATA 546 tiles, zero9 palettes',
                   'bands': list(PALETTES), 'band_rows': BAND, 'layer_rows': LAYER, 'origin_row': TOP,
                   'layers': ['empty', 'fill', 'full 0-4'], 'column2': 'fill 0-4', 'bar_x': 32, 'bar_w': 144}, f, indent=1)
    print(f"wrote {a.out}/sism_gauge.png ({W} x {H})")
    disc_colours(zero9)
    alpha_gauge(a.out, pen)
    alpha2_gauge(a.out, pen)
    alpha2_gauge(a.out, pen, ALPHA2G_SETS, 'alpha2g_gauge.png')
    super_finish_colours(a.out, zero9)


# ---------------------------------------------------------------- the ALPHA versions' gauge
# Hyper's Alpha 1 gauge (its object list in save states of the running game, 2026-11-30): a big level digit,
# the word LEVEL in two halves, a bar of 9 cells (3 for each of the gauge's 48-wide levels) with an end cap,
# and MAX over it when it is full; player 1's at x 0x40 - 0xFF. Its colours (object palette 0x1B, MAX's
# 0x17) change with the level: the sets below were taken from those states (CPS2 0RGB), and their pens
# 7 - 14 are read again from the user's disc (disc_colours), where they turned out to be the same.
ALPHA_TILES = ([0x4504, 0x4505, 0x4506, 0x4507, 0x4508, 0x4509, 0x452A, 0x452B, 0x452C, 0x452D, 0x452E, 0x452F,
                0x4521, 0x4525]
               + list(range(0x4510, 0x4520)) + [0x4520, 0x4522]
               + list(range(0x45F0, 0x4600)) + [0x4600, 0x4523]
               + list(range(0x4610, 0x4620)) + [0x4620, 0x4524]
               + [d + k for d in (0x4668, 0x4688, 0x46A8, 0x46C8, 0x46E8) for k in (0, 1, 4, 5)]
               # player 2's own: LEVEL's halves (not mirrored: their own tiles) and the digits' other columns
               + [0x4500, 0x4501, 0x4502, 0x4503, 0x4526, 0x4527, 0x4528, 0x4529]
               + [d + k for d in (0x4668, 0x4688, 0x46A8, 0x46C8, 0x46E8) for k in (2, 3, 6, 7)])
ALPHA_MAX_LETTERS = list(range(0x4581, 0x458A))
ALPHA_FIXED = [0x0A6, 0xF80, 0xF50, 0x070, 0x004, 0x346]
ALPHA_SETS = {                       # pen 6 (it pulses in Hyper; one of its values), pens 7 - 14
    'level0':      [0x645, 0x359, 0x59F, 0x3B5, 0xFD0, 0x96E, 0x87F, 0x78F, 0x69F],
    'level0_auto': [0x835, 0xA46, 0x59F, 0x59F, 0x59F, 0x96E, 0x87F, 0x78F, 0x69F],
    'level1':      [0xA34, 0x173, 0x4CF, 0x3D5, 0xFD0, 0x48F, 0x4AF, 0x3CF, 0x3EF],
    'level2':      [0xE42, 0xC90, 0x3F5, 0x3F5, 0xFD0, 0x3BC, 0x3DA, 0x5F6, 0xAF7],
    'max':         [0xFC0, 0xFB0, 0xFF3, 0xFF3, 0xFF3, 0xAE2, 0xEE3, 0xFF4, 0xFF9],
}
ALPHA_MAX_PALETTE = [0x404, 0xFFF, 0xFFC, 0xFDB, 0xFA9, 0xF86, 0xF64, 0xF33, 0xFFF, 0xFFC, 0xFF9, 0xFD6, 0xFB4, 0xE91, 0xC84]
# AUTO and its count under the health bar (object palette 0x15): ALPHA's word, ALPHA2's, then 0 - 10, then
# AUTO crossed out
ALPHA_AUTO_TILES = ([0x45A3, 0x45A4, 0x45A1, 0x45A2, 0x197D] + [0x18C5 + 0x10 * n for n in range(1, 10)] + [0x197E]
                    + [0x45A5, 0x45A6])   # then AUTO crossed out, once ALPHA's AUTO is used up
ALPHA_AUTO_PALETTE = [0x511, 0xFFF, 0xFFB, 0xFE7, 0xFC3, 0xFA2, 0xF80, 0xE60, 0xFFF, 0xFFC, 0xFD8, 0xFB6, 0xF86, 0xF64, 0xF33]
ALPHA_ROWS = 4                       # atlas rows of 32 tiles for each palette set


def alpha_gauge(out, pen):
    """alpha_gauge.png: ALPHA's (write_atlas: ALPHA_ROWS rows a set)"""
    write_atlas(out, 'alpha_gauge.png', pen, ALPHA_TILES, ALPHA_SETS, ALPHA_ROWS, ALPHA_MAX_LETTERS, ALPHA_AUTO_TILES)


# Pen 6, the gauge's outline (and the level digit's inside), pulses in Hyper: an 8-step cycle for each
# level from zero9's table (0x08 a step: level 0, level 1, level 2, MAX, MAX again), each step two frames
# (the maintainer's footage, 2026-11-30). The atlases leave pen 6 out of each colour set's tiles and
# keep it as a white mask of each tile instead, drawn over them in the step's colour; the colours
# themselves go in the atlas's last pixel row (x = 8 x cycle + step).
PULSE = 0xB66504
PULSES = 5
pulse_colours = []


def write_atlas(out, name, pen, tiles, sets, set_rows, max_letters, auto_tiles, flash_tiles=()):
    """512 x 512: for each palette set (in the sets' order) set_rows rows of the tiles, 32 to a row, without
    pen 6; then a row of MAX's letters in their own colours; then a row of the AUTO tiles; then set_rows
    rows of the tiles' pen 6 in white (the pulse's mask); then a row of flash_tiles' fill (all but pen 5,
    the outline) in white; the pulse colours in the last pixel row"""
    w, h = 512, 512
    rows = [bytearray(w * 4) for _ in range(h)]
    rgb = lambda c: ((c >> 8 & 15) * 17, (c >> 4 & 15) * 17, (c & 15) * 17)

    def put(t, x0, y0, colours, only=None, skip=None):
        for y in range(16):
            for x in range(16):
                p = pen(t, x, y)
                if p == TRANSPARENT or (only is not None and p != only) or (skip is not None and p == skip):
                    continue
                rows[y0 + y][4 * (x0 + x): 4 * (x0 + x) + 4] = bytes((*rgb(colours[p] if colours else 0xFFF), 255))

    for k, lv in enumerate(sets.values()):
        for i, t in enumerate(tiles):
            put(t, 16 * (i % 32), 16 * (k * set_rows + i // 32), ALPHA_FIXED + lv, skip=6)
    base = len(sets) * set_rows
    for i, t in enumerate(max_letters):
        put(t, 16 * i, 16 * base, ALPHA_MAX_PALETTE)
    for i, t in enumerate(auto_tiles):
        put(t, 16 * i, 16 * (base + 1), ALPHA_AUTO_PALETTE)
    for i, t in enumerate(tiles):
        put(t, 16 * (i % 32), 16 * (base + 2 + i // 32), None, only=6)
    for i, t in enumerate(flash_tiles):
        for y in range(16):
            for x in range(16):
                p = pen(t, x, y)
                if p not in (TRANSPARENT, 5):
                    rows[16 * (base + 2 + set_rows) + y][4 * (16 * i + x): 4 * (16 * i + x) + 4] = bytes((255, 255, 255, 255))
    for k, c in enumerate(pulse_colours):
        rows[h - 1][4 * k: 4 * k + 4] = bytes((*rgb(c), 255))
    png_rgba(os.path.join(out, name), w, h, rows)
    print(f"wrote {out}/{name} ({w} x {h})")

# Hyper's Alpha 2 gauge (ALPHA2, ALPHA2 Gold and the Classical ones): a "flame" bar of 9 cells (3 a level)
# between two caps, the level's digit, LEVEL and MAX; player 1's at x 0x46 - 0xFB. ALPHA2's palette sets are
# Alpha 1's (pens 1 - 2, which differ, are not in these tiles); Gold has its own (alpha2g_gauge.png). Each cell has
# its own tiles: empty (n = 0), n pixels filled from the middle (base + n), full; and a "done" tile once
# its level is full. Hyper alternates two dither phases of the empty tiles (0x45x0 / 0x46x0): one is used.
ALPHA2_TILES = ([0x4561, 0x4562, 0x45EF, 0x45E8] + list(range(0x45E9, 0x45EF)) + [0x454A, 0x454B]
                + list(range(0x454C, 0x4550))
                + [g + n for g in (0x4630, 0x4650, 0x4670, 0x4690, 0x46B0, 0x46D0) for n in range(16)]
                + [0x4540, 0x4560, 0x4580, 0x45A0, 0x45C0, 0x45E0]
                + list(range(0x43A6, 0x43AD)))   # ALPHA2G, the Classical versions' writing in place of a gauge
ALPHA2_SETS = dict(ALPHA_SETS, spare=ALPHA_SETS['max'])
# Gold's own colours by level (the maintainer's ALPHA2 Gold states, 2026-11-30); on AUTO as level 0
ALPHA2G_SETS = {
    'level0':      [0xA34, 0x636, 0xFD0, 0x530, 0x530, 0xF40, 0xF60, 0xF80, 0xF90],
    'level0_auto': [0x835, 0xA46, 0x59F, 0x59F, 0x59F, 0x96E, 0x87F, 0x78F, 0x69F],   # AUTO's, as every version's (Hyper's state of ALPHA2 on AUTO)
    'level1':      [0xA34, 0xA36, 0x0DF, 0xFD0, 0x530, 0xF70, 0xF90, 0xFA0, 0xFC0],
    'level2':      [0x935, 0xC22, 0x0BF, 0x0DF, 0xFD0, 0xFA0, 0xFC0, 0xFD4, 0xFE5],
    'max':         [0xFC0, 0xF20, 0x09F, 0x0BF, 0x0DF, 0xFC0, 0xFD3, 0xFE6, 0xFF9],
    'spare':       [0xFC0, 0xF20, 0x09F, 0x0BF, 0x0DF, 0xFC0, 0xFD3, 0xFE6, 0xFF9],
}
ALPHA2_ROWS = 4
# After a super, Hyper's ALPHA2 bar flashes full, white then cream (0xFFF / 0xFFC), 4 frames each, for 36
# frames, 4 frames after the gauge empties (the maintainer's footage, 2026-11-30): the full cells' fill as a
# white mask, drawn in those colours over the full cells
ALPHA2_FLASH = [0x4540, 0x4560, 0x4580, 0x45A0, 0x45C0, 0x45E0]
ALPHA2_AUTO_TILES = [0x45A1, 0x45A2]
ALPHA2_MAX_LETTERS = list(range(0x4541, 0x454A))
# The gauges' colours for each level are on the disc (zero9, 32 bytes a row, pen 5 first): the sets'
# pens 7 - 14 are read from there (disc_colours). Pen 6, the outline, pulses while Hyper runs and has no
# table: its value in the sets above is one seen in the maintainer's states.
GAUGE_ROWS = {'level0': 0x692200, 'level0_auto': 0x6921A0, 'level1': 0x692220, 'level2': 0x692240, 'max': 0x692260}
GOLD_ROWS = {'level0': 0x692280, 'level0_auto': 0x6921A0,   # (AUTO's one level: the same row for every version)
             'level1': 0x6922A0, 'level2': 0x6922C0, 'max': 0x6922E0,
             'spare': 0x6922E0}


def disc_colours(zero9):
    """the sets' pens 7 - 14 from zero9's tables; a warning where they differ from the values kept here"""
    def row(at): return list(struct.unpack_from('<15H', zero9, at - ZERO9_LOAD))
    for sets, where in ((ALPHA_SETS, GAUGE_ROWS), (ALPHA2G_SETS, GOLD_ROWS)):
        for name, at in where.items():
            pens = [c & 0xFFF for c in row(at)[2:10]]
            if pens != sets[name][1:]:
                print(f"note: {name} at {at:#x} on the disc differs from the kept colours: the disc's are used")
            sets[name][1:] = pens
    ALPHA2_SETS.update({k: list(v) for k, v in ALPHA_SETS.items()}, spare=list(ALPHA_SETS['max']))
    pulse_colours[:] = [c & 0xFFF for c in struct.unpack_from('<%dH' % (8 * PULSES), zero9, PULSE - ZERO9_LOAD)]


def alpha2_gauge(out, pen, sets=ALPHA2_SETS, name='alpha2_gauge.png'):
    """alpha2_gauge.png (and Gold's alpha2g_gauge.png): ALPHA2's (write_atlas: ALPHA2_ROWS rows a set)"""
    write_atlas(out, name, pen, ALPHA2_TILES, sets, ALPHA2_ROWS, ALPHA2_MAX_LETTERS, ALPHA2_AUTO_TILES, ALPHA2_FLASH)


# The super finish's backdrop colours for the ALPHA versions: Hyper adds its own cycles to the stage colours
# table (zero9: records of a u16 number and 15 colours, 0RGB), among them a yellow, white and orange one of
# 28 rows (records 0x11B - 0x136), the one its ALPHA, ALPHA2 and ALPHA2G finishes show (the maintainer's
# footage, 2026-12-01), then a blue one (records 0x137 - 0x152; not seen in the footage: used here for the
# ALPHA2 / ALPHA2G custom combos' finishes, the maintainer's footage). The game cycles a finish's backdrop through 28 rows of its own stage colours, a row
# every 2 frames: the same steps. super_finish.bin: "A3MXSFC1", u16 rows (the yellow cycle's 28, then the
# blue's), then 16 PSP colours (5551) a row.
SUPER_FINISH_FIRST, SUPER_FINISH_ROWS = 0x11B, 56
SUPER_FINISH_AT = 0x695626               # record 0x11B in zero9 (0x137 follows 0x136)


# Our own cycles after Hyper's (the maintainer, 2026-12-01), each a ring of 28 colours that a row shows 15 of,
# one further along each step, as Hyper's are made: an I-ISM sandstorm (gold and yellow to white) and an
# S-ISM D cherry blossom (pink to white).
SAND_RING = [0xFFF, 0xFFF, 0xFFE, 0xFFC, 0xFFA, 0xFF8, 0xFF6, 0xFF4, 0xFE2, 0xFE1, 0xFD1, 0xEC0, 0xEB0, 0xDA0,
             0xEB0, 0xEC0, 0xFD1, 0xFE1, 0xFE2, 0xFF4, 0xFF6, 0xFF8, 0xFFA, 0xFFC, 0xFFE, 0xFFF, 0xFFF, 0xFFF]
# (the sandstorm's yellows from the I-ISM wipe's: #F3E40C down to its gold #DEB006, no browns)
BLOSSOM_RING = [0xFFF, 0xFEF, 0xFDF, 0xFCE, 0xFBD, 0xFAC, 0xF9B, 0xE8A, 0xD79, 0xC68, 0xD79, 0xE8A, 0xF9B, 0xFAC,
                0xFBD, 0xFCE, 0xFDF, 0xFEF, 0xFFF, 0xFFF, 0xFEF, 0xFDF, 0xFCE, 0xFDF, 0xFEF, 0xFFF, 0xFFF, 0xFFF]


def psp_colour(c):
    r, g, b = c >> 8 & 15, c >> 4 & 15, c & 15
    five = lambda v: (v << 1) | (v >> 3)
    return 0x8000 | five(r) | five(g) << 5 | five(b) << 10


def ring_rows(ring):
    return b''.join(struct.pack('<16H', 0, *[psp_colour(ring[(i - k) % 28]) for i in range(15)]) for k in range(28))


def super_finish_colours(out, zero9):
    rows = b''
    for k in range(SUPER_FINISH_ROWS):
        at = SUPER_FINISH_AT + 0x20 * k - ZERO9_LOAD
        rec = struct.unpack_from('<16H', zero9, at)
        if rec[0] != SUPER_FINISH_FIRST + k:
            sys.exit(f"zero9's super finish colours are not where expected (record {rec[0]:#x}): a different disc?")
        rows += struct.pack('<16H', 0, *[psp_colour(c) for c in rec[1:]])
    rows += ring_rows(SAND_RING) + ring_rows(BLOSSOM_RING)
    n = len(rows) // 32
    with open(os.path.join(out, 'super_finish.bin'), 'wb') as f:
        f.write(b'A3MXSFC1' + struct.pack('<H', n) + rows)
    print(f"wrote {out}/super_finish.bin ({n} rows)")


if __name__ == '__main__':
    main()
