#!/usr/bin/env python3
"""Instruction shapes: a function's disassembly with every constant and address masked, so two functions compiled
from the same source with different types, names or field offsets have the same shape.

usage: python tools/shapes.py 0x005AFF90          the matched functions with this function's shape
       python tools/shapes.py --stats             how many open functions have a matched twin

tools/packet.py shows a matched twin's file to the agent: the same code, to adapt rather than decompile. The index of
matched shapes is cached in build/out/cache/shapes.json and grows with src/.
"""

import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

CACHE = daodb.REPO / "build" / "out" / "cache" / "shapes.json"
MIN_INSTRUCTIONS = 4  # shorter shapes (ret, mov eax / ret) say nothing about the source


def shape(address):
    """The masked instruction sequence of a function, or None (no disassembly, or too short to mean anything)."""
    f = daodb.facts(address) or {}
    out = []
    for line in (f.get("disassembly") or "").splitlines():
        m = re.match(r"^[0-9a-f]{8}: (\S+)(.*)$", line)
        if not m:
            continue
        ops = re.sub(r"0x[0-9a-f]+", "N", m.group(2))
        out.append(m.group(1) + re.sub(r"\b\d+\b", "N", ops))
    return "\n".join(out) if len(out) >= MIN_INSTRUCTIONS else None


def matched_files():
    """address -> its file in src/ (one function a file, named 0xADDR_Name.cpp)."""
    out = {}
    for p in daodb.src_files():
        if p.parent.parent != daodb.REPO / "src" or not p.name.startswith("0x"):
            continue  # glob('*/0x*.cpp'): one level down, named by address
        try:
            out[int(p.name[:10], 16)] = p
        except ValueError:
            pass
    return out


def index():
    """shape -> [addresses of matched functions with it]; the per-address shapes are cached, new files added."""
    files = matched_files()
    try:
        cache = json.loads(CACHE.read_text())
    except (OSError, ValueError):
        cache = {}
    changed = False
    for a in files:
        k = "0x%08X" % a
        if k not in cache:
            cache[k] = shape(a)
            changed = True
    for k in [k for k in cache if int(k, 16) not in files]:
        del cache[k]  # sent back or removed
        changed = True
    if changed:
        CACHE.parent.mkdir(parents=True, exist_ok=True)
        tmp = CACHE.with_suffix(".%d.tmp" % id(cache))
        tmp.write_text(json.dumps(cache))
        try:
            tmp.replace(CACHE)
        except OSError:
            tmp.unlink(
                missing_ok=True
            )  # another process wrote it first: theirs is as good
    by = {}
    for k, s in cache.items():
        if s:
            by.setdefault(s, []).append(int(k, 16))
    return by, files


def twins(address, limit=2):
    """Matched files whose functions have exactly this function's shape (closest in size first)."""
    s = shape(address)
    if not s:
        return []
    by, files = index()
    hits = [a for a in by.get(s, []) if a != address]
    return [files[a] for a in hits[:limit] if a in files]


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("address", nargs="?")
    ap.add_argument("--stats", action="store_true")
    a = ap.parse_args()
    if a.stats:
        import next as picker

        by, _ = index()
        rows = list(picker.candidates(1, 100000))
        n = sum(1 for _, addr, _, _, _ in rows if shape(addr) in by)
        print("%d of %d open functions have a matched twin" % (n, len(rows)))
        return 0
    for p in twins(int(a.address, 16), limit=10):
        print(p.relative_to(daodb.REPO).as_posix())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
