"""Generate build/stl-overlay/: the toolchain's STL headers with `__declspec(noinline)` added to the in-class
definitions listed in tools/stl_outofline.tsv, and nothing else.

The exe calls certain std member templates out of line everywhere (vector::~vector, list::push_back ...) while
others (size(), operator[]) are inlined; no compiler flag reproduces that, the attribute does
(docs/compiler_tips.md, dev/2026-11-24-stl-outofline.md). The overlay is made from the installed headers on first use,
is never committed, and holds only the headers that have an entry. tools/daocheck.py puts it first on INCLUDE.

  python tools/stl_overlay.py            make it if missing or stale
  python tools/stl_overlay.py --force    remake
  python tools/stl_overlay.py --verify   regenerate in a scratch folder and prove the only change is the attribute

DAO_STL_OVERLAY=off disables it (for A/B measurement only).
"""
import argparse
import hashlib
import os
import re
import shutil
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
MSVC = Path(os.environ.get('DAO_MSVC8_ROOT', r'C:\toolchains\msvc8'))
SRC = MSVC / 'VC' / 'INCLUDE'
LIST = Path(__file__).resolve().parent / 'stl_outofline.tsv'
OVERLAY = REPO / 'build' / 'stl-overlay'
TOKEN = b'__declspec(noinline) '
STAMP = '.stamp'


def entries():
    """[(header, regex on the definition line, occurrence numbers or 'all')] from the list; # starts a comment."""
    out = []
    for raw in LIST.read_text(encoding='utf-8').splitlines():
        line = raw.split('#', 1)[0].rstrip() if not raw.lstrip().startswith('#') else ''
        if not line.strip():
            continue
        cols = line.split('\t')
        header, rx, which = cols[0], cols[1], cols[2] if len(cols) > 2 else '1'
        out.append((header, rx, which))
    return out


def patch(header, items):
    """Return the header bytes with the attribute added to the listed lines; raise if an entry does not match."""
    lines = (SRC / header).read_bytes().splitlines(keepends=True)
    for _, rx, which in items:
        pat = re.compile(rx.encode())
        hits = [i for i, l in enumerate(lines) if pat.search(l.rstrip(b'\r\n')) and TOKEN not in l]
        want = hits if which == 'all' else [hits[int(n) - 1] for n in which.split(',') if int(n) <= len(hits)]
        if not hits or (which != 'all' and len(want) != len(which.split(','))):
            raise SystemExit('stl_outofline.tsv: %s /%s/ %s: %d matching lines' % (header, rx, which, len(hits)))
        for i in want:
            m = re.search(rb'\S', lines[i])
            lines[i] = lines[i][:m.start()] + TOKEN + lines[i][m.start():]
    return b''.join(lines)


def signature():
    h = hashlib.sha1(LIST.read_bytes())
    h.update(Path(__file__).read_bytes())
    for header in sorted({e[0] for e in entries()}):
        h.update((SRC / header).read_bytes())
    return h.hexdigest()


def generate(dest):
    by = {}
    for e in entries():
        by.setdefault(e[0], []).append(e)
    dest.mkdir(parents=True, exist_ok=True)
    for header, items in by.items():
        (dest / header).write_bytes(patch(header, items))
    (dest / STAMP).write_text(signature())


def ensure(force=False):
    """The overlay folder, made if missing or stale; None when disabled or there is nothing to overlay."""
    if os.environ.get('DAO_STL_OVERLAY', '').lower() == 'off' or not LIST.exists() or not SRC.is_dir():
        return None
    sig = signature()
    stamp = OVERLAY / STAMP
    if not force and stamp.exists() and stamp.read_text() == sig:
        return OVERLAY
    tmp = Path(tempfile.mkdtemp(prefix='stl-overlay-', dir=OVERLAY.parent if OVERLAY.parent.is_dir() else None))
    try:
        generate(tmp)
        try:  # concurrent first uses: the last complete folder wins, readers never see a half-written one
            if stamp.exists() and stamp.read_text() == sig and not force:
                return OVERLAY
            if OVERLAY.exists():
                shutil.rmtree(OVERLAY, ignore_errors=True)
            os.replace(tmp, OVERLAY)
        except OSError:
            pass
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return OVERLAY if (OVERLAY / STAMP).exists() else None


def verify():
    """Prove the overlay differs from the installed headers only by inserted attribute tokens."""
    tmp = Path(tempfile.mkdtemp(prefix='stl-overlay-verify-'))
    try:
        generate(tmp)
        total = 0
        for f in sorted(p for p in tmp.iterdir() if p.name != STAMP):
            a, b = (SRC / f.name).read_bytes(), f.read_bytes()
            n = b.count(TOKEN)
            if b.replace(TOKEN, b'') != a:
                raise SystemExit('%s: differs by more than the attribute' % f.name)
            total += n
            print('%-10s %d definition(s)' % (f.name, n))
        print('ok: %d tokens, nothing else changed' % total)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--force', action='store_true')
    ap.add_argument('--verify', action='store_true')
    a = ap.parse_args()
    if a.verify:
        verify()
    else:
        print(ensure(a.force))
