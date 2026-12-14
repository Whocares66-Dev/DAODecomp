#!/usr/bin/env python3
"""Fetch and unpack the open-source headers the game's code includes from third_party/src (BUILD.md section 4): EASTL
with EABase, from the dao-decomp branch of the EASTL fork, at the commit pinned by daodb.EASTL_COMMIT. Nothing is built
or installed; nothing downloaded is run.

usage: python tools/third_party/fetch_sources.py

The archive goes to third_party/dl/eastl/, is checked against the sha256 recorded here (BUILD.md section 4 has the same
table), and is unpacked by tools/third_party/extract.py into third_party/src/eastl-dao-<commit>/ (the folder that
daodb.THIRD_PARTY_INCLUDE names). A folder that is already there is left alone. In a git worktree the main checkout's
third_party/ is used (daodb.third_party). Needs curl.
"""

import argparse
import hashlib
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import daodb  # noqa: E402

FORK = "https://github.com/Whocares66-Dev/EASTL"
ITEMS = {
    "eastl": dict(
        url="%s/archive/%s.zip" % (FORK, daodb.EASTL_COMMIT),
        sha256="cf6579019a761a56c7559287d99d1b8770b903822c007b0a8377262ddab1d995",  # GitHub's archive of daodb.EASTL_COMMIT (stable across downloads; equals `git archive --prefix=EASTL-<sha>/`)
        folder=daodb.EASTL_FOLDER,
    ),
}


def fetch(it):
    if not it["sha256"]:
        sys.exit("%s: no sha256 recorded for this archive yet" % it["url"])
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
    argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    ).parse_args()
    for name, it in ITEMS.items():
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
        "/".join(parts)
        for parts in daodb.THIRD_PARTY_INCLUDE
        if parts[0] == "src"
        and parts[1] in {it["folder"] for it in ITEMS.values()}
        and not daodb.third_party(*parts).is_dir()
    ]
    if missing:
        sys.exit("missing include folders: %s" % missing)


if __name__ == "__main__":
    main()
