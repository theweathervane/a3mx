#!/usr/bin/env python3
"""The notes of a release (the release jobs in .github/workflows/ci.yml, and in .gitlab-ci.yml for the GitLab mirror): how to get and build it on each system,
then what's new for players, then the technical details, from every CHANGELOG.md section since the
previous release.

A release's own section can start with a `### Release summary` part (a few bullets in players' words): then the
notes are that summary and a link to CHANGELOG.md, not every version's bullets, for a release that gathers many
versions. Without one, the notes are built as below.

Each section has a `### For players` part (plain bullets: what a player notices) and a `### Technical`
part (a section with neither, a flat list of bullets as the changelog has been written since 0.55.0, is all
"for players"). The notes list every version's For players bullets together, newest first, under "What's new",
then each version's Technical part under its number. A section with neither heading counts as
technical only.

Usage: release_notes.py VERSION [--since PREVIOUS] > notes.md
       release_notes.py --check VERSION [--since PREVIOUS]
       release_notes.py --nightly VERSION-nightly.DATE+COMMIT [--since PREVIOUS] > notes.md

A release covers every version after PREVIOUS (the last release's tag, without its v) up to VERSION,
newest first, so versions merged between releases are not lost from the notes. Without --since (no
release yet) it covers the whole changelog. --nightly writes the rolling nightly pre-release's notes:
a warning that it is not a supported release, then what has changed since the last release. --check only validates: VERSION is MAJOR.MINOR.PATCH,
newer than PREVIOUS, and has a CHANGELOG.md section; it prints why not and exits 1.
"""
import argparse, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))


def on_github():
    """In a GitHub Actions run (the project's workflow, .github/workflows/ci.yml)."""
    return os.environ.get('GITHUB_ACTIONS') == 'true' and bool(os.environ.get('GITHUB_REPOSITORY'))


def on_gitlab():
    """In a GitLab pipeline (the GitLab mirror's, .gitlab-ci.yml): its links are written GitLab's way."""
    return os.environ.get('GITLAB_CI') == 'true' and bool(os.environ.get('CI_PROJECT_URL')) and not on_github()


def project_url():
    """The project's address: the repository of a GitHub Actions run, CI_PROJECT_URL in a GitLab pipeline
    (so a mirror's release links stay on the mirror), otherwise the project's home on GitHub."""
    if on_github():
        return (os.environ.get('GITHUB_SERVER_URL', 'https://github.com') + '/' + os.environ['GITHUB_REPOSITORY']).rstrip('/')
    if on_gitlab():
        return os.environ['CI_PROJECT_URL'].rstrip('/')
    return 'https://github.com/theweathervane/a3mx'


def header(url, name, ref):
    """HEADER for this release: the project's address, file names and ref. HEADER's links to files are
    written GitLab's way (/-/blob/); GitHub's have no /-/."""
    text = HEADER if on_gitlab() else HEADER.replace('{url}/-/blob/', '{url}/blob/')
    return text.replace('{url}', url).replace('{name}', name).replace('{ref}', ref)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

HEADER = """> **No game is included.** You build it from your own copy of the game: the US PSP disc, *A3MX* (`ULUS-10062`), as an ISO. Until the decomp is complete, the parts not yet decompiled are translated from your disc when you build, so a ready-made program cannot be offered.

**Download the zip for your system** below (`a3mx-{name}-windows-x64.zip`, `-linux-x64.zip` or `-macos-arm64.zip`) and unzip it. Then open **`a3mx-launcher`** in the unzipped folder, choose your ISO with **Browse...** (or put it in `imports/psp/`) and press **Run**. The launcher is prebuilt; it builds the game on your machine from your disc, with its progress in the console underneath.

| System | Once, before the first Run | Notes |
|---|---|---|
| **Windows** (x64) | nothing: Python and the build tools are downloaded into `.tools\\` the first time | The launcher isn't signed: if Windows SmartScreen stops it, choose **More info > Run anyway**. |
| **Linux** (x64) | `sudo apt install cmake ninja-build clang python3` plus SDL's libraries ([list]({url}/-/blob/{ref}/docs/BUILDING.md#tools)) | Built on Ubuntu 24.04. On an older system, build the launcher yourself with `./launcher.sh`. |
| **macOS** (Apple Silicon) | `xcode-select --install` (Apple's command line tools); CMake and Ninja are downloaded into `.tools/` by the build | If a release has no macOS zip (its build didn't finish), take **Source code (zip)** and run `./launcher.sh`. Open **A3MX Launcher.app** (native on Apple silicon, macOS 11 or later; no Rosetta). It isn't notarised by Apple, so macOS blocks it the first time: open it once, then **System Settings > Privacy & Security > Open Anyway** (or right-click it and choose **Open**). Or skip the download's launcher: `./launcher.sh` builds one on your Mac, which macOS doesn't block. |

The first build extracts and checks your disc and compiles everything (a few minutes). After that, Run starts the game straight away (it rebuilds only what changed), or play with `build/a3mx --work work` (`build\\a3mx.exe` on Windows). Prefer the command line? `build.cmd --run` / `./build.sh --run` do the same. **Source code (zip)** is the same source without the launcher. Details: [Building]({url}/-/blob/{ref}/docs/BUILDING.md).

**Building from the source** (a clone, or **Source code (zip)**): `launcher.cmd` on Windows, `./launcher.sh` on Linux and macOS, builds the launcher and opens it; its **Dependencies** tab lists everything the build downloads, with each SHA-256, and downloads nothing until you agree. Nothing compiled is committed to the repository ([DEPENDENCIES.md]({url}/-/blob/{ref}/docs/DEPENDENCIES.md)).

"""


SEMVER = re.compile(r'^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)$')


def key(v):
    m = SEMVER.match(v)
    return tuple(int(x) for x in m.groups()) if m else None


def sections(changelog):
    """[(version, text)] in the file's order (newest first)."""
    out, cur, lines = [], None, []
    for line in open(changelog, encoding='utf-8'):
        if line.startswith('## '):
            if cur: out.append((cur, ''.join(lines).strip()))
            cur, lines = line[3:].strip(), []
            continue
        if cur: lines.append(line)
    if cur: out.append((cur, ''.join(lines).strip()))
    return out


def summary(text):
    """the `### Release summary` part of a section's text, or '' """
    m = re.search(r'^### Release summary[ \t]*\n', text, re.M)
    if not m: return ''
    rest = text[m.end():]
    n = re.search(r'^### ', rest, re.M)
    return (rest[:n.start()] if n else rest).strip()


def split(text):
    """(for_players, technical) of one section's text"""
    m_p = re.search(r'^### For players[ \t]*\n', text, re.M)
    m_t = re.search(r'^### Technical[ \t]*\n', text, re.M)
    if not m_p and not m_t: return text.strip(), ''   # a flat list of bullets (0.55.0 on): all of it is for players
    if not m_p:
        tech = text[m_t.end():] if m_t else text
        return '', tech.strip()
    end_p = m_t.start() if m_t and m_t.start() > m_p.start() else len(text)
    players = text[m_p.end():end_p].strip()
    tech = text[m_t.end():].strip() if m_t else ''
    return players, tech


def check(v, since, secs):
    if not key(v): return 'VERSION %r is not MAJOR.MINOR.PATCH (e.g. 1.2.0)' % v
    if since and not key(since): return 'the previous release %r is not MAJOR.MINOR.PATCH' % since
    if since and key(v) <= key(since): return 'VERSION %s is not newer than the last release, v%s' % (v, since)
    if v not in dict(secs): return 'CHANGELOG.md has no section for %s' % v
    if not split(dict(secs)[v])[0]:
        return "CHANGELOG.md's section for %s is empty: list what changed, as bullets" % v
    return None


def body_for(chosen, title):
    """What's new (every version's For players part, newest first), then the technical details."""
    players = [split(t)[0] for _, t in chosen]
    players = [p for p in players if p and not p.startswith('- Nothing you')]
    out = '## %s\n\n' % title
    out += ('\n'.join(players) + '\n\n') if players else "Nothing a player will notice: behind-the-scenes work only.\n\n"
    if not any(split(t)[1] for _, t in chosen): return out   # flat sections only: nothing more to say
    out += '## Technical details\n\n'
    if len(chosen) > 1: out += '%d versions, newest first.\n\n' % len(chosen)
    out += ''.join('### %s\n\n%s\n\n' % (n, split(t)[1] or '(nothing technical)') for n, t in chosen)
    return out


# GitHub refuses a release whose notes are longer than 125,000 characters (HTTP 422, "body is too long"); the
# notes since a release long ago can be twice that. Kept a little under, the same on GitLab.
LIMIT = 120000


def changelog_link(url, ref):
    return ('%s/-/blob/%s/CHANGELOG.md' if on_gitlab() else '%s/blob/%s/CHANGELOG.md') % (url, ref)


def fitted(prefix, chosen, title, link, limit=LIMIT):
    """prefix + body_for(chosen, title), cut to fit in limit characters: first the technical details give
    way to a link to CHANGELOG.md, then the oldest versions' For players bullets do."""
    full = prefix + body_for(chosen, title)
    if len(full) <= limit: return full
    rest = 'Every change, version by version, with the technical details (%d versions): [CHANGELOG.md](%s).\n' % (len(chosen), link)
    players = [(n, split(t)[0]) for n, t in chosen]
    players = [(n, p) for n, p in players if p and not p.startswith('- Nothing you')]
    out = prefix + '## %s\n\n' % title
    kept, size = [], len(out) + len(rest) + 300     # 300: the "left out" line below
    for _, p in players:
        if size + len(p) + 1 > limit: break
        kept.append(p); size += len(p) + 1
    older = len(players) - len(kept)
    out += '\n'.join(kept) + '\n'
    if older: out += '\n%d older versions (down to %s) left out to fit: see CHANGELOG.md.\n' % (older, players[-1][0])
    return out + '\n' + rest


NIGHTLY = """> **Nightly build: not an official release.** Built automatically from `main` as it was on {date} (commit [`{commit}`]({url}/-/commit/{commit})), after passing the same builds as a release. It is for trying what's new; it may be broken, and it isn't supported. For the supported version, use the [latest release]({url}/-/releases/permalink/latest). The next nightly replaces this one.
>
> Bug reports from it are welcome: the launcher's bug button fills in its version, `v{v}`, so we know which build it was.

"""


def nightly_notes(v, since, secs):
    m = re.match(r'^(\d+\.\d+\.\d+)-nightly\.(\d{4})(\d{2})(\d{2})\+([0-9a-f]+)$', v)
    if not m: sys.exit('release_notes.py: %r is not MAJOR.MINOR.PATCH-nightly.YYYYMMDD+COMMIT' % v)
    base, date, commit = m.group(1), '%s-%s-%s' % m.group(2, 3, 4), m.group(5)
    url = project_url()
    text = NIGHTLY if on_gitlab() else NIGHTLY.replace('{url}/-/commit/', '{url}/commit/').replace('{url}/-/releases/permalink/latest', '{url}/releases/latest')
    head = text.replace('{url}', url).replace('{v}', v).replace('{date}', date).replace('{commit}', commit)
    how = header(url, v.replace('+', '.'), commit)
    chosen = [(n, t) for n, t in secs if key(n) and key(n) <= key(base) and (not since or key(n) > key(since))]
    chosen.sort(key=lambda x: key(x[0]), reverse=True)
    if not chosen: return head + how + 'Nothing in CHANGELOG.md since the last release.\n'
    title = "What's new since %s" % ('the last release, v' + since if since else 'the start (there is no release yet)')
    return fitted(head + how, chosen, title, changelog_link(url, commit))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('version'); ap.add_argument('--since'); ap.add_argument('--check', action='store_true')
    ap.add_argument('--nightly', action='store_true')
    a = ap.parse_args()
    v, since = a.version.strip(), (a.since or '').strip().lstrip('v') or None
    secs = sections(os.path.join(ROOT, 'CHANGELOG.md'))
    if a.nightly:
        sys.stdout.write(nightly_notes(v, since, secs)); return
    err = check(v, since, secs)
    if err:
        print('release_notes.py: ' + err, file=sys.stderr); sys.exit(1)
    if a.check: return
    chosen = [(n, t) for n, t in secs if key(n) and key(n) <= key(v) and (not since or key(n) > key(since))]
    chosen.sort(key=lambda x: key(x[0]), reverse=True)
    title = "What's new in v%s" % v if len(chosen) == 1 else "What's new since v%s" % since if since else "What's new"
    short = summary(dict(secs)[v])
    if short:      # the release's own summary, and where the rest is
        url, ref = project_url(), 'v' + v
        link = changelog_link(url, ref)
        body = '## %s\n\n%s\n\nEvery change, version by version (%d versions): [CHANGELOG.md](%s).\n' % (title, short, len(chosen), link)
        sys.stdout.write(header(project_url(), v, 'v' + v) + body)
    else:
        sys.stdout.write(fitted(header(project_url(), v, 'v' + v), chosen, title, changelog_link(project_url(), 'v' + v)))


if __name__ == '__main__':
    main()
