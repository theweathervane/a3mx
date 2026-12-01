#!/usr/bin/env python3
"""The game's English text, from your own disc, as the table translations are keyed by.

Usage:  python tools/strings.py [--region us] [--work DIR]
        python tools/strings.py --survey LOG...      (maintainers: what a text log saw outside the ranges)

Reads the program (work/boot.elf, written by tools/extract_assets.py, which also runs this) and
writes assets/<region>/strings.txt: every string in the ranges tools/data/strings.txt lists, as
    [section]
    name = "TEXT"
the id being section.name, the name made from the English ("PRESS START BUTTON": press_start_button;
a second string with the same name in a section gets _2, _3 ...). Translations
(assets/translations/<language>.txt) use the same ids. The file is your disc's text, so it is never
committed. The format and how the game uses it: docs/TRANSLATIONS.md.

--survey reads A3MX_TEXT_LOG files (build/a3mx with A3MX_TEXT_LOG=FILE writes one: each string a
translations hook saw, its address and caller) and prints the program's strings that no range covers,
to add to tools/data/strings.txt.

US only for now: the Japanese disc's program is another build, with its own addresses.
Needs Python 3.9+ only.
"""
import argparse, os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA = os.path.join(ROOT, 'tools', 'data', 'strings.txt')
PICTURES = os.path.join(ROOT, 'tools', 'data', 'pictures.txt')   # text that is a picture: transcribed
LOAD_BASE = 0x08804000          # where the PSP loads the program (docs/PSP_PROGRAM_MAP.md)
REGIONS = ('us',)               # the regions tools/data/strings.txt is written for


def read_ranges(path=DATA):
    """[(section, [(lo, hi), ...]), ...] in the file's order"""
    sections = []
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        line = line.split('#', 1)[0].strip()
        if not line: continue
        if line.startswith('['):
            sections.append((line.strip('[]').strip(), []))
            continue
        if line.startswith('source ') and sections:
            sections[-1][1].append(line[7:].strip())
            continue
        m = re.fullmatch(r'([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})', line)
        if not m or not sections: raise SystemExit('%s:%d: expected [section], LO-HI or source FILE' % (path, n))
        sections[-1][1].append((int(m.group(1), 16), int(m.group(2), 16)))
    return sections


SKIP_LINES = re.compile(r'rt_log|rt_warn|rt_debug|printf|fopen|getenv|strcmp|strncmp|#include|asset_index|_key|keys\[')


def strings_in_source(path):
    """the project's own text in one of our C files: every string literal with two capitals in a row and
    no lower case, '%', '\\' or '_', outside comments and the log, file and setting-name lines (those
    are a3mx.cfg's keys and the like, never drawn). As bytes, in the file's order."""
    src = open(os.path.join(ROOT, path), encoding='utf-8', errors='replace').read()
    src = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group().count('\n'), src, flags=re.S)
    for line in src.split('\n'):
        line = re.sub(r'//.*', '', line)
        if SKIP_LINES.search(line): continue
        for m in re.finditer(r'"((?:[^"\\\n]|\\.)*)"', line):
            t = m.group(1).replace('\\"', '"').replace("\\'", "'").replace('\\\\', '\\').encode('latin-1', 'replace')
            if re.search(rb'[A-Z]{2}', t) and not re.search(rb'[a-z%\\_]', t) and len(t) < 200 \
                    and not re.fullmatch(rb'[ A-H]+', t): yield t        # (not a picture drawn in letters)


class Program:
    """The program's bytes by running address (the ELF's first loadable segment, at LOAD_BASE)."""
    def __init__(self, elf):
        self.d = open(elf, 'rb').read()
        if self.d[:4] != b'\x7fELF': raise SystemExit('%s is not an ELF file' % elf)
        phoff, = struct.unpack_from('<I', self.d, 0x1C)
        n, = struct.unpack_from('<H', self.d, 0x2C)
        for i in range(n):
            p_type, p_offset, p_vaddr, _, p_filesz = struct.unpack_from('<5I', self.d, phoff + 32 * i)
            if p_type == 1:
                self.offset, self.vaddr, self.size = p_offset, p_vaddr + LOAD_BASE, p_filesz
                return
        raise SystemExit('%s: no loadable segment' % elf)

    def byte(self, a): return self.d[self.offset + a - self.vaddr]

    def string(self, a):
        o = self.offset + a - self.vaddr
        return self.d[o:self.d.index(b'\0', o)]


def is_text(t):
    return bool(re.search(rb'[A-Za-z]{2}', t)) and not re.search(rb'[a-z%/\\_]', t) and len(t) < 200


def strings_in(prog, lo, hi):
    """(address, bytes) of each zero-terminated text string starting in [lo, hi)"""
    a = lo
    while a < hi:
        if prog.byte(a) == 0 or (a > lo and prog.byte(a - 1) != 0): a += 1; continue
        t = prog.string(a)
        if is_text(t): yield a, t
        a += len(t) + 1


def escape(t):
    out = []
    for c in t:
        if c in (0x22, 0x5C): out.append('\\' + chr(c))
        elif 0x20 <= c < 0x7F: out.append(chr(c))
        else: out.append('\\x%02X' % c)
    return ''.join(out)


def slug(t):
    s = re.sub(r'[^a-z0-9]+', '_', t.decode('latin-1').lower()).strip('_')
    return s or 'text'


def table(prog):
    """[(section, [(name, text bytes, address), ...]), ...]"""
    out = []
    for section, ranges in read_ranges():
        names, rows, seen = {}, [], set()
        for r in ranges:
            found = [(None, t) for t in strings_in_source(r)] if isinstance(r, str) else strings_in(prog, *r)
            for a, t in found:
                if a is None:                         # our own text: once a section
                    if t in seen: continue
                    seen.add(t)
                base = slug(t)
                names[base] = names.get(base, 0) + 1
                rows.append((base if names[base] == 1 else '%s_%d' % (base, names[base]), t, a))
        out.append((section, rows))
    return out


def write(region='us', work=None):
    """assets/<region>/strings.txt from work/boot.elf; returns its path, or None for a region not covered"""
    if region not in REGIONS:
        print('  strings: no table for the %s disc yet (tools/data/strings.txt is the US program\'s)' % region)
        return None
    work = work or os.path.join(ROOT, 'work' if region == 'us' else 'work-' + region)
    prog = Program(os.path.join(work, 'boot.elf'))
    path = os.path.join(ROOT, 'assets', region, 'strings.txt')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    n = 0
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# The game\'s English text, from your disc (tools/strings.py; never committed).\n'
                '# Translations use these ids: copy a line into assets/translations/<language>.txt and change\n'
                '# the text in quotes. docs/TRANSLATIONS.md.\n')
        for section, rows in table(prog):
            f.write('\n[%s]\n' % section)
            for name, t, a in rows:
                f.write('%-28s = "%s"\n' % (name, escape(t)))
                n += 1
        # the text that is a picture, as tools/data/pictures.txt transcribes it (its comments left out)
        f.write('\n# Text the game draws as pictures (tools/data/pictures.txt): a translation of these lines\n'
                '# is drawn as text in the picture\'s place.\n')
        for line in open(PICTURES, encoding='utf-8'):
            if not line.strip() or line.lstrip().startswith('#'): continue
            f.write(('\n' if line.startswith('[') else '') + line)
            n += 0 if line.startswith('[') else 1
    print('  strings: %d in %s' % (n, os.path.relpath(path, ROOT)))
    return path


def survey(logs, work=None):
    prog = Program(os.path.join(work or os.path.join(ROOT, 'work'), 'boot.elf'))
    covered = set()
    for _, ranges in read_ranges():
        for r in ranges:
            if not isinstance(r, str): covered.update(a for a, _ in strings_in(prog, *r))
    seen = {}
    for log in logs:
        for line in open(log, encoding='utf-8', errors='replace'):
            parts = line.rstrip('\n').split('\t')
            if len(parts) < 4: continue
            a = int(parts[1], 16)
            if prog.vaddr <= a < prog.vaddr + prog.size and a not in covered and is_text(prog.string(a)):
                seen.setdefault(a, set()).add(parts[2])
    for a in sorted(seen):
        print('%08X  %-40s callers %s' % (a, escape(prog.string(a)), ' '.join(sorted(seen[a]))))
    print('%d string(s) outside tools/data/strings.txt' % len(seen))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--region', default='us')
    ap.add_argument('--work')
    ap.add_argument('--survey', nargs='+', metavar='LOG')
    a = ap.parse_args()
    if a.survey: survey(a.survey, a.work)
    else: write(a.region, a.work)


if __name__ == '__main__':
    main()
