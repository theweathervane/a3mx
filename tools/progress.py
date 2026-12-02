#!/usr/bin/env python3
"""How much of the game is decompiled: functions and instructions written by hand in src/core
(SFA_FUNC) against everything in the PSP program.

Usage: python tools/progress.py [--work work] [--build build] [--by-region] [--markdown] [--list] [--update-docs]

--update-docs rewrites the progress block (between the <!-- progress --> markers) in README.md and
docs/ROADMAP.md: run it with every change that decompiles functions. The block starts with the overall
bar: the share of the program's instructions that is hand-written C.

"Verified" means checked against the original by the last test run: called in a parity scenario
(build/parity/*/decomp/decomp_report.txt) or passed the difftest (build/difftest.log).

"Readable" tracks the readable pass that followed the decomp: a function is readable when its body
no longer works on the PSP's registers directly (at most two `c->r[...]` uses; the ARG / RETURN
adapters do not count), and it is in a named file when it no longer lives in a numbered
`src/core/object/batch_*.c` file.
"""
import argparse, glob, json, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'recomp'))
from psp_recomp import load_decomp   # noqa: E402

# Rough areas of the program (docs/PSP_PROGRAM_MAP.md), refined as they are understood.
REGIONS = [
    (0x08804000, 0x088DE4A0, 'game (modes, menus, fighters, battle)'),
    (0x088DE4A0, 0x088E1EC4, 'wireless (ad-hoc) VS'),
    (0x088E1EC4, 0x089E347C, 'game (to be mapped)'),
    (0x089E347C, 0x089E6000, 'system: save data, graphics, music'),
    (0x089E6000, 0x089FC354, 'system: C library, sound, OS glue'),
]


DOCS = ['README.md', os.path.join('docs', 'ROADMAP.md')]
START, END = '<!-- progress:start -->', '<!-- progress:end -->'


OVERALL_WIDTH = 40   # blocks in the overall bar: 2.5% each


def bar(done, total, width=10):
    """[███████░░░] for 75%: a block for each full tenth (or full 1 / width), so the bar is full only
    when everything is."""
    full = done * width // total if total else 0
    return '[' + '\u2588' * full + '\u2591' * (width - full) + ']'


def readability(core):
    """(readable, in_named_files): the addresses of the decompiled functions that no longer work on
    registers directly, and of those that live outside the numbered object/batch_*.c files."""
    readable, named = set(), set()
    for path in glob.glob(os.path.join(core, '**', '*.c'), recursive=True):
        text = open(path, encoding='utf-8', errors='replace').read()
        in_batch = os.path.basename(path).startswith('batch_') and os.path.basename(os.path.dirname(path)) == 'object'
        heads = list(re.finditer(r'^SFA_FUNC(?:_WRAPPED)?\(([0-9A-Fa-f]{8}),', text, re.M))
        for i, m in enumerate(heads):
            body = text[m.end(): heads[i + 1].start() if i + 1 < len(heads) else len(text)]
            line = text[m.start():text.find('\n', m.start())]
            if line.rstrip().endswith('}') and line.count('{') == line.count('}'):
                own = line   # a one-line function: what follows it is not its body
            else:
                end = re.search(r'^\}', body, re.M)
                own = body[:end.end()] if end else body
            addr = int(m.group(1), 16)
            if len(re.findall(r'c->r\[', own)) <= 2: readable.add(addr)
            if not in_batch: named.add(addr)
    return readable, named


def progress_block(funcs, done, size):
    """The text between the markers: functions and instructions overall, then by area."""
    def row(label, d, t, unit):
        return '%-40s %s %6.2f%%  %s / %s %s' % (label, bar(d, t), 100.0 * d / t if t else 0, f'{d:,}', f'{t:,}', unit)
    fs = [f['addr'] for f in funcs]
    total_i = sum(size.values()); done_i = sum(size.get(x, 0) for x in done)
    # The overall figure is the share of the program's instructions: a long function counts for more
    # than a short one, as it does in the work. Its bar is wider (2.5% a block) so progress shows sooner.
    overall = 'Overall  %s  %.2f%% decompiled' % (bar(done_i, total_i, OVERALL_WIDTH), 100.0 * done_i / total_i if total_i else 0)
    lines = [overall, '',
             row('Functions', len(done), len(fs), 'functions'),
             row('Instructions', done_i, total_i, 'instructions'), '', 'By area (instructions):']
    for lo, hi, name in REGIONS:
        a = [x for x in fs if lo <= x < hi]
        lines.append(row('  ' + name, sum(size[x] for x in a if x in done), sum(size[x] for x in a), ''))
    readable, named = readability(os.path.join(ROOT, 'src', 'core'))
    lines += ['', 'Readable pass (functions):',
              row('  readable C (no register code)', len(readable & set(fs)), len(fs), ''),
              row('  in named files (not object/batch_*)', len(named & set(fs)), len(fs), '')]
    # The third pass: the routines still register-level after the second pass (0.275.0), frozen in
    # tools/data/third_pass.txt; a routine counts once it reads without register code.
    third = os.path.join(ROOT, 'tools', 'data', 'third_pass.txt')
    if os.path.exists(third):
        entries = [l.split() for l in open(third, encoding='utf-8') if l.strip() and not l.startswith('#')]
        # a routine marked `keep` stays register-level by nature (soft-float steps, the library's frame ends): it
        # leaves the count of what is left to rewrite
        keep = {int(e[0], 16) for e in entries if len(e) > 3 and e[3] == 'keep'}
        todo = {int(e[0], 16) for e in entries} - keep
        lines += ['', 'Third pass (functions):',
                  row('  register-level routines rewritten', len(todo & readable), len(todo), ''),
                  '  (%d more stay register-level by nature)' % len(keep)]
    return '```\n' + '\n'.join(l.rstrip() for l in lines) + '\n```'


def update_docs(block):
    for rel in DOCS:
        path = os.path.join(ROOT, rel)
        text = open(path, encoding='utf-8').read()
        i, j = text.find(START), text.find(END)
        if i < 0 or j < i:
            sys.exit('progress.py: %s has no %s ... %s block' % (rel, START, END))
        new = text[:i + len(START)] + '\n' + block + '\n' + text[j:]
        if new != text:
            open(path, 'w', encoding='utf-8', newline='\n').write(new)
        print('%s: %s' % (rel, 'updated' if new != text else 'already up to date'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--work', default=os.path.join(ROOT, 'work'))
    ap.add_argument('--by-region', action='store_true')
    ap.add_argument('--markdown', action='store_true')
    ap.add_argument('--build', default=os.path.join(ROOT, 'build'))
    ap.add_argument('--list', action='store_true', help='list every decompiled function and how it was verified')
    ap.add_argument('--update-docs', action='store_true', help='rewrite the progress bars in README.md and docs/ROADMAP.md')
    a = ap.parse_args()
    A = json.load(open(os.path.join(a.work, 'analysis.json')))
    funcs = A['functions']
    done = load_decomp(os.path.join(ROOT, 'src', 'core'))
    # instructions per function: up to the next function's start (the analysis' ranges overlap
    # where code is shared by fall-through)
    starts = sorted(f['addr'] for f in funcs); his = {f['addr']: f['hi'] for f in funcs}
    size = {x: (min(his[x], starts[i + 1]) if i + 1 < len(starts) else his[x]) // 4 - x // 4 for i, x in enumerate(starts)}
    total_i = sum(size.values()); done_i = sum(size.get(x, 0) for x in done)
    line = '%d / %d functions (%.2f%%), %d / %d instructions (%.2f%%)' % (
        len(done), len(funcs), 100.0 * len(done) / len(funcs), done_i, total_i, 100.0 * done_i / total_i)
    print(('**Decompiled:** ' if a.markdown else 'decompiled: ') + line)
    print(('**Overall:** ' if a.markdown else 'overall:    ') + bar(done_i, total_i, OVERALL_WIDTH) + ' %.2f%%' % (100.0 * done_i / total_i))
    print(('**Progress:** ' if a.markdown else 'progress:   ') + bar(len(done), len(funcs)) + ' functions, ' + bar(done_i, total_i) + ' instructions')
    readable, named = readability(os.path.join(ROOT, 'src', 'core'))
    fs = set(f['addr'] for f in funcs)
    print(('**Readable:** ' if a.markdown else 'readable:   ') + '%d / %d functions without register code (%.2f%%), %d in named files (%.2f%%)' % (
        len(readable & fs), len(fs), 100.0 * len(readable & fs) / len(fs), len(named & fs), 100.0 * len(named & fs) / len(fs)))
    if a.update_docs:
        update_docs(progress_block(funcs, done, size))
    ran, diffed = set(), set()
    for rep in glob.glob(os.path.join(a.build, 'parity', '*', 'decomp', 'decomp_report.txt')):
        for l in open(rep):
            f = l.split()
            if len(f) >= 2 and int(f[1]) > 0: ran.add(int(f[0], 16))
    log = os.path.join(a.build, 'difftest.log')
    if os.path.exists(log):
        diffed = {int(m, 16) for m in re.findall(r'difftest ok\s+([0-9A-F]{8})', open(log).read())}
    verified = (ran | diffed) & set(done)
    print(('**Verified:** ' if a.markdown else 'verified:   ') + '%d of %d decompiled functions (%d run by parity scenarios, %d by the difftest)'
          % (len(verified), len(done), len(ran & set(done)), len(diffed & set(done))))
    if a.list:
        for x in sorted(done):
            how = ', '.join(w for w, ok in (('scenario', x in ran), ('difftest', x in diffed)) if ok) or 'NOT VERIFIED'
            print('  %08X %-28s %-20s %s' % (x, done[x][1], how, os.path.relpath(done[x][0], ROOT)))
    if a.by_region:
        if a.markdown: print('\n| Area | Functions | Instructions |\n|---|---|---|')
        for lo, hi, name in REGIONS:
            fs = [f['addr'] for f in funcs if lo <= f['addr'] < hi]
            d = [x for x in fs if x in done]
            ti = sum(size[x] for x in fs); di = sum(size[x] for x in d)
            row = (name, len(d), len(fs), di, ti, 100.0 * di / ti if ti else 0)
            print(('| %s | %d / %d | %d / %d (%.2f%%) |' if a.markdown else '  %-40s %5d / %5d functions  %7d / %7d instructions (%.2f%%)') % row)


if __name__ == '__main__':
    main()
