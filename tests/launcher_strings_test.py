#!/usr/bin/env python3
"""The launcher's translations (assets/translations/launcher/<language>.txt, src/launcher/lang.h) against
its source: every English string a file translates is one the launcher still shows, and each translation
keeps the English's printf formats (%s, %d, ...) in the same order. Prints how much of the launcher each
file covers. Standard library only.

    python tests/launcher_strings_test.py            the check (ctest: launcher_strings)
    python tests/launcher_strings_test.py --missing  also lists the English each file leaves out
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'src', 'launcher', 'launcher.cpp')
FEATURES = os.path.join(ROOT, 'src', 'platform', 'ext_features.h')
DIR = os.path.join(ROOT, 'assets', 'translations', 'launcher')
BS = chr(92)

LITERAL = re.compile(r'"((?:[^"' + re.escape(BS) + r']|' + re.escape(BS) + r'.)*)"')
FORMAT = re.compile(r'%[-+ #0]*[0-9*]*(?:\.[0-9*]+)?[a-zA-Z]')


def unescape(s):
    out, i = [], 0
    while i < len(s):
        if s[i] == BS and i + 1 < len(s):
            c = s[i + 1]
            out.append({'n': '\n', 't': '\t'}.get(c, c))
            i += 2
        else:
            out.append(s[i])
            i += 1
    return ''.join(out)


def literal_runs(text):
    """each run of adjacent C string literals in TEXT, joined and unescaped"""
    runs, pos = [], 0
    while True:
        m = LITERAL.search(text, pos)
        if not m:
            return runs
        parts, end = [m.group(1)], m.end()
        while True:
            n = re.match(r'\s*"((?:[^"' + re.escape(BS) + r']|' + re.escape(BS) + r'.)*)"', text[end:])
            if not n:
                break
            parts.append(n.group(1))
            end += n.end()
        runs.append(unescape(''.join(parts)))
        pos = end


def english():
    """every string the launcher passes through tr(), or shows from its tables"""
    src = open(SRC, encoding='utf-8').read()
    found = set()
    for m in re.finditer(r'\btr(?:_list)?\(', src):
        depth, i = 0, m.end()
        while i < len(src):            # the argument, to its closing parenthesis
            c = src[i]
            if c == '"':
                j = i + 1
                while src[j] != '"':
                    j += 2 if src[j] == BS else 1
                i = j
            elif c == '(':
                depth += 1
            elif c == ')':
                if depth == 0:
                    break
                depth -= 1
            i += 1
        arg = src[m.end():i]
        runs = literal_runs(arg)
        if runs and arg.lstrip().startswith('"'):
            found.add(runs[0].split('##')[0])
    for table in ('TAB_NAMES', 'TAB_TIPS', 'PRESETS', 'SCALES', 'RENDERERS'):
        m = re.search(table + r'\[[^\]]*\]\s*=\s*\{(.*?)\};', src, re.S)
        for s in literal_runs(m.group(1)) if m else []:
            if table != 'RENDERERS' or not s.islower():
                found.add(s)
    feats = open(FEATURES, encoding='utf-8').read()
    for m in re.finditer(r'\{\s*"(\w+)",\s*("(?:[^"]|' + re.escape(BS) + r'")*")\s*,(.*?)\},\n', feats, re.S):
        if 'WHERE_LAUNCHER' in m.group(3):
            runs = literal_runs(m.group(2) + ',' + m.group(3))
            found.update(runs[:2])
    return {s for s in found if re.search('[A-Za-z]', s)}


def read_translation(path):
    entries, bad = {}, []
    for n, line in enumerate(open(path, encoding='utf-8'), 1):
        line = line.strip()
        if not line or line[0] in '#[':
            continue
        m = re.match(r'("(?:[^"' + re.escape(BS) + r']|' + re.escape(BS) + r'.)*"|\w+)\s*=\s*"((?:[^"' + re.escape(BS) + r']|' + re.escape(BS) + r'.)*)"\s*$', line)
        if not m:
            bad.append('%d: not  "English" = "translation"' % n)
            continue
        if m.group(1).startswith('"'):
            entries[unescape(m.group(1)[1:-1])] = unescape(m.group(2))
    return entries, bad


def main():
    shown = english()
    failed = False
    files = sorted(f for f in os.listdir(DIR) if f.endswith('.txt')) if os.path.isdir(DIR) else []
    for f in files:
        entries, bad = read_translation(os.path.join(DIR, f))
        for b in bad:
            print('%s:%s' % (f, b)); failed = True
        for en, tx in entries.items():
            if en not in shown:
                print('%s: not in the launcher (changed or removed?): %r' % (f, en)); failed = True
            elif FORMAT.findall(en) != FORMAT.findall(tx):
                print('%s: its formats differ from the English: %r' % (f, en)); failed = True
        have = len([e for e in entries if e in shown])
        print('%s: %d of the launcher\'s %d strings' % (f, have, len(shown)))
        if '--missing' in sys.argv:
            for s in sorted(shown - set(entries)):
                print('  missing: %r' % s)
    if '--dump' in sys.argv:
        for s in sorted(shown):
            print(repr(s))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
