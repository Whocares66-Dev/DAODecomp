#!/usr/bin/env python3
"""Fetch and unpack the open-source headers the game's code includes from third_party/src (BUILD.md section 4): EASTL
and EABase. Nothing is built or installed; nothing downloaded is run.

usage: python tools/third_party/fetch_sources.py [--only eastl-2010|eastl-2016]

Each archive goes to third_party/dl/eastl/, is checked against the sha256 recorded here (BUILD.md section 4 has the same
table), and is unpacked by tools/third_party/extract.py into third_party/src/<folder>/. A folder that is already there is
left alone. The compiles find the headers through daodb.THIRD_PARTY_INCLUDE; this script checks that each of its folders
is present afterwards. In a git worktree the main checkout's third_party/ is used (daodb.third_party). Needs curl.
"""

import argparse
import hashlib
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import daodb  # noqa: E402

GITHUB = "https://github.com/%s/archive/%s.zip"
ITEMS = {
    # EASTL as published in 2010 (EA's BSD release): vector, list, string, the fixed containers, red-black tree,
    # hashtable; its own EABase copy is older than the 2016 one and is shadowed by it
    "eastl-2010": dict(
        url=GITHUB % ("paulhodge/EASTL", "b76917f2a8e6348a2dfd9068c4a2e5462ad31461"),
        sha256="c945cf669714ed11f7661788c26c87b4d856fd03b0139a84aee4742a2fdcc0d9",
        folder="eastl-b76917f2a8e6",
    ),
    # EASTL 3.0 (electronicarts/EASTL, BSD): vector_map.h, which the 2010 tree lacks, and EABase
    # (test/packages/EABase/include/Common)
    "eastl-2016": dict(
        url=GITHUB % ("electronicarts/EASTL", "ef2dac0531b3cb2cc2a1ff68e5507adfb2579fbf"),
        sha256="0afae761079e5f6a044295e0fc2f2b305f2ee79ff4fcd73c3f395ec97f76aad4",
        folder="eastl-ef2dac0531b3",
    ),
}


def fetch(it):
    d = daodb.third_party("dl") / "eastl"
    d.mkdir(parents=True, exist_ok=True)
    f = d / ("EASTL-" + it["url"].rsplit("/", 1)[1])
    if not f.exists():
        subprocess.run(["curl", "-sSL", "-o", str(f), it["url"]], check=True)
    h = hashlib.sha256(f.read_bytes()).hexdigest()
    if h != it["sha256"]:
        sys.exit("%s: sha256 %s, expected %s" % (f, h, it["sha256"]))
    return f


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--only", choices=sorted(ITEMS))
    a = ap.parse_args()
    for name, it in ITEMS.items():
        if a.only and name != a.only:
            continue
        dest = daodb.third_party("src") / it["folder"]
        if dest.exists():
            print("%s: %s already there" % (name, dest))
            continue
        archive = fetch(it)
        subprocess.run(
            [sys.executable, "-I", str(HERE / "extract.py"), str(archive), str(dest)],
            check=True,
        )
        print("%s -> %s" % (name, dest))
    missing = [
        parts
        for parts in daodb.THIRD_PARTY_INCLUDE
        if parts[0] in {it["folder"] for it in ITEMS.values()}
        and not daodb.third_party("src", *parts).is_dir()
    ]
    if missing and not a.only:
        sys.exit("missing include folders: %s" % ["/".join(p) for p in missing])


if __name__ == "__main__":
    main()
