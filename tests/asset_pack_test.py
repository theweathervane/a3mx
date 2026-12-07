#!/usr/bin/env python3
"""The asset pack (src/platform/asset_pack.h, tools/a3mx_pack.c) on a small copy of assets/:

  - made from three archives' folders, every image is byte for byte the disc's archive (read back by
    tools/asset_pack.py, an independent reader) and a3mx-pack --verify agrees with the folders;
  - made again with nothing changed, every archive is kept from the old pack;
  - a PNG dated later (an edit), a file the build looked for and did not find appearing, a changed raw
    file and a changed disc archive each make only their archive out of date (--status);
  - made again after that, only that archive is built;
  - a pack from another version, a damaged one, and one made for another index.json are not used.

  asset_pack_test.py --pack-exe PATH --assets assets/us --disc work/iso/PSP_GAME/USRDIR/usa/data --out DIR
"""
import argparse, json, os, shutil, subprocess, sys, time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tools'))
import asset_pack

CHOSEN = ('ascii', 'ake', 'bd00_u', 'pl00_u')   # a font, a screen, a fighter's bio, a fighter (sprites/ looked for)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pack-exe', required=True)
    ap.add_argument('--assets', required=True)
    ap.add_argument('--disc', required=True)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    fails = []

    def check(ok, what):
        print(('ok    ' if ok else 'FAIL  ') + what)
        if not ok: fails.append(what)

    if os.path.isdir(a.out): shutil.rmtree(a.out)
    assets, disc = os.path.join(a.out, 'assets', 'us'), os.path.join(a.out, 'disc')
    os.makedirs(assets); os.makedirs(disc)
    index = json.load(open(os.path.join(a.assets, 'index.json')))['archives']
    mine = {}
    for stem in CHOSEN:
        mine[stem] = index[stem]
        shutil.copytree(os.path.join(a.assets, *index[stem].split('/')), os.path.join(assets, *index[stem].split('/')))
        shutil.copy2(os.path.join(a.disc, stem + '.pac'), disc)
    json.dump({'archives': mine}, open(os.path.join(assets, 'index.json'), 'w'), indent=1)
    pack = os.path.join(a.out, 'assets-us.pack')
    base = [a.pack_exe, '--assets', assets, '--disc', disc, '--out', pack]

    def run(*extra):
        r = subprocess.run(base + list(extra), capture_output=True, text=True)
        return r.returncode, r.stdout + r.stderr

    rc, out = run('--depfile', os.path.join(a.out, 'pack.d'))
    check(rc == 0 and '4 built' in out, 'made from 4 folders: ' + out.strip())
    p = asset_pack.Pack(pack)
    check(sorted(x['stem'] for x in p.archives) == sorted(CHOSEN), 'the pack holds the four archives')
    for x in p.archives:
        check(p.image(x) == open(os.path.join(disc, x['stem'] + '.pac'), 'rb').read(), '%s: the image is the disc archive byte for byte' % x['stem'])
        check(len(x['deps']) >= 2 and all(d['exists'] or d['size'] == -1 for d in x['deps']), '%s: %d files listed' % (x['stem'], len(x['deps'])))
    p.close()                            # an open pack cannot be replaced on Windows
    dep = open(os.path.join(a.out, 'pack.d')).read()
    check('index.json' in dep and 'manifest.json' in dep, 'the depfile lists index.json and the manifests')
    rc, out = run('--verify')
    check(rc == 0, 'a3mx-pack --verify: ' + out.strip().splitlines()[-1])
    rc, out = run('--status')
    check(rc == 0 and '4 of 4' in out, '--status, nothing changed: ' + out.strip())
    rc, out = run()
    check(rc == 0 and '0 built, 4 kept' in out, 'made again, nothing changed: every archive kept')

    def later(path):                     # dated two seconds after now: an edit
        t = time.time() + 2
        os.utime(path, (t, t))

    folder = lambda stem: os.path.join(assets, *mine[stem].split('/'))
    m = json.load(open(os.path.join(folder('ascii'), 'manifest.json')))
    png = next((e['png'] for e in m['entries'] if e.get('png')), None)
    check(png is not None, 'ascii has a PNG to edit')
    if png:
        later(os.path.join(folder('ascii'), *png.split('/')))
        rc, out = run('--status')
        check(rc == 3 and 'ascii' in out and '3 of 4' in out, 'a PNG dated later: only ascii is out of date: ' + out.strip().replace('\n', ' | '))
        rc, out = run()
        check(rc == 0 and '1 built, 3 kept' in out, 'made again: only ascii built: ' + out.strip())
        rc, out = run('--status')
        check(rc == 0, 'then up to date')

    with asset_pack.Pack(pack) as p:
        absent = [d['path'] for x in p.archives for d in x['deps'] if not d['exists']]
    if absent:                           # e.g. a fighter's sprites/metadata.json: looked for, not there
        path = os.path.join(assets, *absent[0].split('/'))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        open(path, 'w').write('{}')
        rc, out = run('--status')
        check(rc == 3 and 'added' in out, 'a file the build looked for appears: out of date: ' + out.strip().replace('\n', ' | '))
        os.remove(path)
        rc, out = run('--status')
        check(rc == 0, 'and up to date again once it is gone')

    raw = os.path.join(folder('ake'), *json.load(open(os.path.join(folder('ake'), 'manifest.json')))['entries'][0]['raw'].split('/'))
    st = os.stat(raw)
    open(raw, 'ab').write(b'\0')
    os.utime(raw, ns=(st.st_atime_ns, st.st_mtime_ns))   # the same time, a different size
    rc, out = run('--status')
    check(rc == 3 and 'ake' in out, 'a raw file of another size (same time): ake out of date')
    open(raw, 'r+b').truncate(st.st_size); os.utime(raw, ns=(st.st_atime_ns, st.st_mtime_ns))
    later(os.path.join(disc, 'bd00_u.pac'))
    rc, out = run('--status')
    check(rc == 3 and 'bd00_u' in out and 'disc' in out, "the disc's archive changed: bd00_u out of date")
    rc, out = run()
    rc, out = run('--status')
    check(rc == 0, 'made again: up to date')

    good = open(pack, 'rb').read()
    open(pack, 'wb').write(good[:8].replace(b'A3MXPAK1', b'A3MXPAK2') + good[8:])
    rc, out = run('--status')
    check(rc == 4, 'a damaged header: no usable pack')
    open(pack, 'wb').write(good[:64] + b'v0.0.0'.ljust(32, b'\0') + good[96:])
    rc, out = run('--status')
    check(rc == 4 and 'made by v0.0.0' in out, 'a pack from another version: not used: ' + out.strip())
    open(pack, 'wb').write(good)
    later(os.path.join(assets, 'index.json'))
    rc, out = run('--status')
    check(rc == 4 and 'index.json' in out, 'index.json changed: the whole pack not used')

    print('\n%d failed' % len(fails) if fails else '\nall passed')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
