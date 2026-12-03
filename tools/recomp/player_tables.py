#!/usr/bin/env python3
"""The generated files of the player build (A3MX_PLAYER), written from src/ alone: no disc, no translation.

Every function of the program is hand-written now (SFA_FUNC in src/core), so the build no longer needs
psp_recomp.py's translation of BOOT.BIN. What the game still needs from build/generated/ is:
  funcs.h          the names the hand-written code calls (stub_funcs.py)
  dispatch.c       rt_func_table: every function start, for calls through a pointer. The OS import stubs are
                   found in BOOT.BIN when the game starts (src/platform/psp_image.c, nid_table.c).
  decomp_table.c   the hand-written functions by name and file, for the log and --decomp-report
written here in the same form psp_recomp.py writes them.

The normal build checks this table against the one psp_recomp.py makes from the disc (tests/player_tables_test.py),
so a function the disc has and src/core lacks shows up there, not as a crash in a player's game.

Usage: player_tables.py SRC_DIR OUT_DIR [--check-dispatch GENERATED_DISPATCH_C]
"""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from stub_funcs import write_funcs_h, write_if_changed, HOOKS

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DECOMP_RE = re.compile(r'^\s*SFA_FUNC(?:_WRAPPED)?\(\s*([0-9A-Fa-f]{8})\s*,\s*(\w+)\s*[,)]', re.M)   # as psp_recomp.py's


def load_decomp(core_dir):
    found = {}
    for dirpath, _, names in os.walk(core_dir):
        for n in sorted(names):
            if not n.endswith(('.c', '.cpp')): continue
            path = os.path.join(dirpath, n)
            for m in DECOMP_RE.finditer(open(path, encoding='utf-8').read()):
                a = int(m.group(1), 16)
                if a in found: sys.exit('player_tables.py: %08X is decompiled twice (%s and %s)' % (a, found[a][0], path))
                found[a] = (path, m.group(2))
    return found


def hooks():
    out = []
    if os.path.exists(HOOKS):
        for line in open(HOOKS):
            line = line.split('#')[0].strip()
            if line: out.append(line.split()[0])
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    src, out = args[0], args[1]
    decomp = load_decomp(os.path.join(src, 'core'))
    if '--check-dispatch' in sys.argv:
        gen = open(sys.argv[sys.argv.index('--check-dispatch') + 1]).read()
        table = gen[gen.index('rt_func_table'):gen.index('rt_func_count')]
        want = {int(a, 16) for a in re.findall(r'\{0x([0-9A-F]{8}), f_', table)}
        missing, extra = sorted(want - set(decomp)), sorted(set(decomp) - want)
        for a in missing[:20]: print('FAIL %08X: a function of the program, not in src/core (SFA_FUNC)' % a)
        for a in extra[:20]: print('FAIL %08X: SFA_FUNC in %s, not a function start of the program' % (a, decomp[a][0]))
        if missing or extra:
            sys.exit('player_tables.py: the player build would not have the same functions (%d missing, %d extra)' % (len(missing), len(extra)))
        print('ok   %d functions: src/core has every function of the program, and only those' % len(want))
        return
    if hooks():
        sys.exit('player_tables.py: tools/data/hooks.txt hooks %s: a player build needs every hooked function hand-written '
                 '(SFA_FUNC_WRAPPED) and the hook taken out of hooks.txt' % ', '.join(hooks()[:5]))
    write_funcs_h(src, out, what='player build')
    addrs = sorted(decomp)
    disp = ['/* The player build\'s function table, from src/core\'s SFA_FUNC lines (tools/recomp/player_tables.py). */',
            '#include "funcs.h"']
    disp += ['void f_%08X(Cpu *c);' % a for a in addrs]   # SFA_FUNC makes these names with ##: funcs.h may not list them
    disp += ['const FuncEntry rt_func_table[] = {']
    disp += ['    {0x%08X, f_%08X},' % (a, a) for a in addrs]
    disp += ['};', 'const unsigned rt_func_count = %d;' % len(addrs), '']
    write_if_changed(os.path.join(out, 'dispatch.c'), '\n'.join(disp))
    tab = ['/* Functions rewritten by hand in src/core (SFA_FUNC). Written by player_tables.py. */',
           '#include "cpu.h"', 'typedef struct { uint32_t addr; const char *name; const char *file; uint64_t *calls; } DecompEntry;']
    tab += ['extern uint64_t decomp_calls_%08X;' % a for a in addrs]
    tab += ['const DecompEntry decomp_table[] = {']
    tab += ['    {0x%08X, "%s", "%s", &decomp_calls_%08X},' % (a, decomp[a][1], os.path.relpath(decomp[a][0], ROOT).replace(os.sep, '/'), a) for a in addrs]
    tab += ['    {0, 0, 0, 0}', '};', 'const unsigned decomp_count = %d;' % len(addrs), '']
    write_if_changed(os.path.join(out, 'decomp_table.c'), '\n'.join(tab))
    print('player build: %d functions from src/core' % len(addrs))


if __name__ == '__main__':
    main()
