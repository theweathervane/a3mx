#!/usr/bin/env python3
"""The game's English text, from your own disc, as the table translations are keyed by.

Usage:  python tools/strings.py [--region us] [--work DIR]
        python tools/strings.py --survey LOG...      (maintainers: what a text log saw outside the ranges)
        python tools/strings.py --check ITALIANO     (a translation's lines that won't fit: tools/data/limits.txt)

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
import argparse, glob, os, re, struct, sys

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
        if line.startswith('source_lower ') and sections:       # sentences written in lower case, drawn in capitals
            sections[-1][1].append('lower:' + line[13:].strip())
            continue
        m = re.fullmatch(r'([0-9A-Fa-f]{8})-([0-9A-Fa-f]{8})', line)
        if not m or not sections: raise SystemExit('%s:%d: expected [section], LO-HI or source FILE' % (path, n))
        sections[-1][1].append((int(m.group(1), 16), int(m.group(2), 16)))
    return sections


SKIP_LINES = re.compile(r'rt_log|rt_warn|rt_debug|fprintf|fopen|getenv|strcmp|strncmp|#include|asset_index|_key|keys\[')


def strings_in_source(path):
    """the project's own text in one of our C files: every string literal with two capitals in a row and
    no lower case, '%', '\\' or '_', outside comments and the log, file and setting-name lines (those
    are a3mx.cfg's keys and the like, never drawn). As bytes, in the file's order."""
    lower = path.startswith('lower:')
    if lower: path = path[6:]
    src = open(os.path.join(ROOT, path), encoding='utf-8', errors='replace').read()
    src = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group().count('\n'), src, flags=re.S)
    for line in src.split('\n'):
        line = re.sub(r'//.*', '', line)
        if SKIP_LINES.search(line): continue
        for m in re.finditer(r'"((?:[^"\\\n]|\\.)*)"', line):
            t = m.group(1).replace('\\"', '"').replace("\\'", "'").replace('\\\\', '\\').encode('latin-1', 'replace')
            if lower:                                         # (a sentence in lower case: no path, setting or format)
                if re.search(rb'[a-z]{2}', t) and b' ' in t and not re.search(rb'[/=%\\_]', t) and len(t) < 200: yield t.upper()
                continue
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
        elif c == 0x0A: out.append('\\n')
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
        # the archives' text: the story (win quotes, dialogue, endings, intros, the network's messages)
        # and the profiles, from the folders tools/extract_assets.py unpacked from your disc
        f.write('\n# The archives\' text (assets/%s/.../text/): records of up to two lines, the lines joined by \\n;\n'
                '# the profiles\' lines keep their spaces (each is drawn 17 wide).\n' % region)
        for section, rows in archive_text(os.path.join(ROOT, 'assets', region)):
            f.write('\n[%s]\n' % section)
            for name, t in rows:
                f.write('%-6s = "%s"\n' % (name, escape(t)))
                n += 1
    print('  strings: %d in %s' % (n, os.path.relpath(path, ROOT)))
    return path


PROFILE_TYPE = 0x00010004     # an archive's text entry of 18-byte lines (drawn through game_text)
RECORD = 128                  # every other text entry: 128-byte records


def text_records(data):
    """the records of a text entry (128 bytes: the letters' count, then each line's x and its letters up
    to a zero; at most two lines): [(record number from 1, [line bytes, ...]), ...], empty ones left out"""
    out = []
    for i in range(0, len(data) - RECORD + 1, RECORD):
        r = data[i:i + RECORD]
        if not r[0]: continue
        lines, got, p = [], 0, 1
        while got < r[0] and p < RECORD:
            p += 1                                    # the line's x
            e = r.index(0, p) if 0 in r[p:] else RECORD
            lines.append(r[p:e]); got += e - p; p = e + 1
        out.append((i // RECORD + 1, lines))
    return out


def archive_text(root):
    """[(section, [(name, text bytes), ...]), ...] for every text entry under root, in path order: story.
    <folder path>.<entry> with the record's lines joined by a new line, or profile.<folder path> with
    each 18-byte line"""
    out = []
    for f in sorted(glob.glob(os.path.join(root, '**', 'text', '*_text_*.bin'), recursive=True)):
        rel = os.path.relpath(os.path.dirname(os.path.dirname(f)), root).replace(os.sep, '.')
        m = re.match(r'(\d+)_text_([0-9A-Fa-f]{8})\.bin$', os.path.basename(f))
        if not m: continue
        data, kind = open(f, 'rb').read(), int(m.group(2), 16)
        if kind == PROFILE_TYPE:
            rows = [(str(k // 18 + 1), data[k:k + 18].split(b'\0')[0]) for k in range(0, len(data) - 17, 18)]
            rows = [(nm, t) for nm, t in rows if t.strip()]
            if rows: out.append(('profile.' + rel, rows))
            continue
        rows = [(str(n), b'\n'.join(lines)) for n, lines in text_records(data)]
        if rows: out.append(('story.%s.%s' % (rel, m.group(1)), rows))
    return out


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


LIMITS = os.path.join(ROOT, 'tools', 'data', 'limits.txt')
MAX_LETTERS = 32
PROFILE_LETTERS = 17          # a profile's line (PERSONAL DATA and the rest)


def read_table(path):
    """{id: text} of a table file (strings.txt or a translation), \\x escapes turned into characters"""
    out, section = {}, ''
    for n, line in enumerate(open(path, encoding='utf-8-sig'), 1):
        s = line.strip()
        if not s or s.startswith('#'): continue
        if s.startswith('['): section = s.strip('[]').strip(); continue
        m = re.match(r'([^=\s]+)\s*=\s*"((?:[^"\\]|\\.)*)"', s)
        if not m: print('%s:%d: not id = "text"' % (path, n)); continue
        text = re.sub(r'\\x([0-9A-Fa-f]{2})|\\n|\\(.)',
                      lambda e: chr(int(e.group(1), 16)) if e.group(1) else '\n' if e.group(0) == '\\n' else e.group(2), m.group(2))
        out[(section + '.' if section else '') + m.group(1)] = text
    return out


def read_limits(path=LIMITS):
    """[(name, width, letters, set of English, [id prefixes], wrap)]: a place's lines by their English, or by
    their ids (a line `ids PREFIX`: every id that starts with it, for text whose English is drawn elsewhere
    too, as the menus' tiles' names are); wrap N: the game joins an id's lines (NAME_1, NAME_2, ...) and
    wraps them again at the width, in N lines at most (0: drawn as written)"""
    out = []
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        s = line.split('#', 1)[0].strip() if not line.lstrip().startswith('"') else line.strip()
        if not s: continue
        m = re.fullmatch(r'\[(\w+)\]\s+width\s+(\d+)\s+letters\s+"([^"]*)"(?:\s+wrap\s+(\d+))?', s)
        if m: out.append((m.group(1), int(m.group(2)), set(m.group(3)), set(), [], int(m.group(4) or 0))); continue
        m = re.fullmatch(r'ids\s+(\S+)', s)
        if m and out: out[-1][4].append(m.group(1)); continue
        m = re.fullmatch(r'"([^"]*)"', s)
        if not m or not out: raise SystemExit('%s:%d: expected [name] width N letters "..." or "ENGLISH"' % (path, n))
        out[-1][3].add(m.group(1))
    return out


def wrap_lines(text, width):
    """text wrapped at width letters a line, as translations_menu.c wraps the ISM PLUS descriptions: at the
    last space that fits, a word longer than a line cut"""
    lines, rest = [], text.strip()
    while rest:
        if len(rest) <= width: lines.append(rest); break
        cut = rest.rfind(' ', 0, width + 1)
        if cut <= 0: cut = width
        lines.append(rest[:cut].rstrip()); rest = rest[cut:].lstrip()
    return lines


def check(language, region='us'):
    """the translation's lines that won't fit: too long for their place, or a character its font hasn't"""
    english = read_table(os.path.join(ROOT, 'assets', region, 'strings.txt'))
    path = os.path.join(ROOT, 'assets', 'translations', language.lower() + '.txt')
    theirs = read_table(path)
    limits = read_limits()
    problems = 0
    for k, t in theirs.items():
        en = english.get(k)
        if en is None:
            print('%s: %s is not in strings.txt' % (language, k)); problems += 1; continue
        placed = [l for l in limits if en in l[3] or any(k.startswith(p) for p in l[4])]   # a place's own width replaces the 32
        most = PROFILE_LETTERS if k.startswith('profile.') else MAX_LETTERS   # (each line of a story record)
        if not placed and any(len(line) > most for line in t.split('\n')):
            print('%s: %s has a line over %d letters: "%s"' % (language, k, most, t)); problems += 1
        if k.startswith('story.') and t.count('\n') > 1:
            print('%s: %s has more than two lines: "%s"' % (language, k, t)); problems += 1
        for name, width, letters, which, prefixes, wrap in limits:
            if en not in which and not any(k.startswith(p) for p in prefixes): continue
            longest = max(len(line) for line in t.split('\n'))   # (each line: a tile's name can have two)
            if longest > width:
                print('%s: %s is drawn in the %s box, %d letters a line at most: "%s" has %d' % (language, k, name, width, t, longest)); problems += 1
            bad = [] if '*' in letters else sorted(set(c for c in t if c not in letters and c != '\n'))
            if bad:
                print('%s: %s is drawn in the %s font, which has no %s: "%s"' % (language, k, name, ' '.join(repr(c) for c in bad), t)); problems += 1
    # the places that wrap their lines again: each text's lines joined must fit in its lines
    for name, width, letters, which, prefixes, wrap in limits:
        if not wrap: continue
        texts = {}
        for k, t in theirs.items():
            if not any(k.startswith(p) for p in prefixes): continue
            m = re.fullmatch(r'(.*)_(\d+)', k)
            if m: texts.setdefault(m.group(1), []).append((int(m.group(2)), t))
        for base, parts in sorted(texts.items()):
            joined = ' '.join(t for _, t in sorted(parts))
            lines = wrap_lines(joined, width)
            if len(lines) > wrap:
                print('%s: %s is wrapped again in the %s box, %d lines of %d letters at most: "%s" takes %d' % (language, base, name, wrap, width, joined, len(lines))); problems += 1
    print('%s: %d line(s), %d problem(s)' % (language, len(theirs), problems))
    return problems


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--region', default='us')
    ap.add_argument('--work')
    ap.add_argument('--survey', nargs='+', metavar='LOG')
    ap.add_argument('--check', nargs='+', metavar='LANGUAGE', help='report lines of these translations that will not fit')
    a = ap.parse_args()
    if a.survey: survey(a.survey, a.work)
    elif a.check: sys.exit(1 if sum(check(l, a.region) for l in a.check) else 0)
    else: write(a.region, a.work)


if __name__ == '__main__':
    main()
