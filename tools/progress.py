#!/usr/bin/env python3
"""How much of the game is decompiled: functions and instructions written by hand in src/core
(SFA_FUNC) against everything in the PSP program.

Usage: python tools/progress.py [--work work] [--build build] [--by-region] [--markdown] [--list] [--update-docs]

--update-docs rewrites the progress block (between the <!-- progress --> markers) in README.md and
docs/ROADMAP.md: run it with every change that decompiles functions. The block starts with the overall
bar: the share of the program's instructions that is hand-written C.

"Verified" means checked against the original by the last test run: called in a parity scenario
(build/parity/*/decomp/decomp_report.txt) or passed the difftest (build/difftest.log).

"Readable" tracks the readable pass that followed the decomp: a function is plain C when its body
no longer works on the PSP's registers or stack frames at all: no `c->r[...]`, none of frames.h's
register steps (REGISTER_STEPS below) and no static helper that uses them (the ARG / RETURN / RESULT
adapters for arguments and the answer, and run_at(), do not count). It is in a named file when it no
longer lives in a numbered `src/core/object/batch_*.c` file. The plain-C bar counts the code the game
runs: the functions the PSP analysis found only by sweeping the code (analysis.json `why` "unreached":
no call, jump or table reaches them, and none runs in the parity scenarios) are counted on a line of
their own, as are the functions that are plain C but for a guest stack buffer (frames.h's stack_buffer: data
handed to callees by address, which the PSP code keeps in its stack frame), and the routines kept as the PSP
code has them on purpose (tools/data/kept_waits.txt: they wait, so their frame and return address stay).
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


# src/core/frames.h's steps that copy the PSP's registers and stack frames (s0 - s8, sp, ra, scratch registers by
# name). A routine that uses any of them, or c->r[] itself, is not plain C. run / run1 / run2 (a call with the
# return address the original sets, the caller's own kept) and the ARG / RETURN / RESULT adapters are plain C.
REGISTER_STEPS = {
    'call', 'call1', 'call2', 'ra20_pick', 'framed_call', 'wrap', 'frame_ra_in', 'frame_alloc', 'frame_free',
    'frame_reset', 'frame_at', 'frame_keep_ra', 'frame_take_ra', 'frame_keep_s', 'frame_take_s', 'return_address',
    'set_return_address', 'frame_ra_in_at', 'frame_out_at', 'frame_in', 'frame_x_in', 'frame_s0_s1_in',
    'frame_s0_s1_keep', 'frame_s0_save', 'frame_s0_s1_save', 'set_s1', 'set_s', 'get_s', 'get_reg', 'set_reg',
    'frame_open', 'frame_close', 'enter', 'frame_out', 'frame_out_ra', 'frame_s0_out', 'tail_s0_s1', 'leave',
    'stack_buffer', 'stack_buffer_free'}
# A guest stack buffer (frames.h's stack_buffer / stack_buffer_free): data the routine hands to its callees by
# address must be in the PSP's memory, where the PSP code keeps it in its stack frame. A routine that is plain C but
# for that is not counted as plain C; it is counted on a line of its own.
STACK_STEPS = {'stack_buffer', 'stack_buffer_free'}
# Routines kept register-level on purpose (Dan, 9 Dec 2026): they wait (a task frame wait, a thread wait, a step
# entered again later) and keep their PSP frame and / or the caller's return address. A fixed list by address,
# with the reason in the file; those on it that are not plain C are counted on a line of their own.
KEPT_LIST = os.path.join(ROOT, 'tools', 'data', 'kept_waits.txt')


def kept_on_purpose():
    """the addresses on tools/data/kept_waits.txt"""
    if not os.path.exists(KEPT_LIST): return set()
    return {int(l.split()[0], 16) for l in open(KEPT_LIST, encoding='utf-8') if l.strip() and not l.startswith('#')}


def readability(core, allow=frozenset()):
    """(readable, in_named_files): the addresses of the decompiled functions that no longer work on
    registers directly, and of those that live outside the numbered object/batch_*.c files. Steps in `allow`
    (STACK_STEPS for the stack-buffer line) count as plain."""
    readable, named = set(), set()
    def register_level(text):
        return bool(re.search(r'c->r\[', text)) or bool(set(re.findall(r'\b(\w+)\s*\(', text)) & (REGISTER_STEPS - allow))
    for path in glob.glob(os.path.join(core, '**', '*.c'), recursive=True):
        text = open(path, encoding='utf-8', errors='replace').read()
        in_batch = os.path.basename(path).startswith('batch_') and os.path.basename(os.path.dirname(path)) == 'object'
        # the file's static helpers that take the Cpu: register-level when they (or a helper they call) are
        helpers = {}
        for h in re.finditer(r'^static [^;{=]*?\b(\w+)\(Cpu \*c\b[^;{]*\{', text, re.M):
            end = re.compile(r'^\}', re.M).search(text, h.end())
            one = text[h.end():text.find('\n', h.end())]
            helpers[h.group(1)] = one if one.rstrip().endswith('}') and one.count('}') > one.count('{') else \
                text[h.end():end.end() if end else len(text)]
        bad = {n for n, b in helpers.items() if register_level(b)}
        grew = True
        while grew:
            grew = False
            for n, b in helpers.items():
                if n not in bad and set(re.findall(r'\b(\w+)\(c\b', b)) & bad: bad.add(n); grew = True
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
            if not register_level(own) and not set(re.findall(r'\b(\w+)\(c\b', own)) & bad:
                readable.add(addr)
            if not in_batch: named.add(addr)
    return readable, named


def unreached(funcs):
    """the functions the analysis found only by sweeping the code: nothing in the original reaches them"""
    return {f['addr'] for f in funcs if f['why'] == ['unreached']}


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
    never = unreached(funcs); run = set(fs) - never
    buffered = readability(os.path.join(ROOT, 'src', 'core'), STACK_STEPS)[0] - readable
    kept = kept_on_purpose() - readable - buffered
    lines += ['', 'Readable pass (functions):',
              row('  plain C (no register or frame code)', len(readable & run), len(run), ''),
              row('  plain C but for a guest stack buffer', len(buffered & run), len(run), ''),
              row('  kept as the PSP code has them (waits)', len(kept & run), len(run), ''),
              row('  never reached in the original, plain C', len(readable & never), len(never), ''),
              row('  in named files (not object/batch_*)', len(named & set(fs)), len(fs), '')]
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
    never = unreached(funcs); run = fs - never
    buffered = readability(os.path.join(ROOT, 'src', 'core'), STACK_STEPS)[0] - readable
    kept = kept_on_purpose() - readable - buffered
    print(('**Readable:** ' if a.markdown else 'readable:   ') + '%d / %d functions in plain C (%.2f%%; %d more but for a guest stack buffer; %d kept as the PSP code has them, waits; %d / %d never reached), %d in named files (%.2f%%)' % (
        len(readable & run), len(run), 100.0 * len(readable & run) / len(run), len(buffered & run), len(kept & run), len(readable & never), len(never),
        len(named & fs), 100.0 * len(named & fs) / len(fs)))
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
