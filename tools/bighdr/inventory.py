"""Inventory the stand-in library classes in namespace std blocks: which classes, which bodies, which members.

usage: python tools/bighdr/inventory.py [class]   (default wstring) -> prints distinct bodies and member declarations
"""

import collections
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def blocks(t):
    for m in re.finditer(r"namespace\s+std\s*\{", t):
        i, d = m.end(), 1
        while d and i < len(t):
            d += {"{": 1, "}": -1}.get(t[i], 0)
            i += 1
        yield m.start(), i, t[m.end() : i - 1]


def class_bodies(b, name):
    for cm in re.finditer(
        r"(?:class|struct)\s+%s\s*(?::[^{;]*)?\{" % re.escape(name), b
    ):
        i, d = cm.end(), 1
        while d and i < len(b):
            d += {"{": 1, "}": -1}.get(b[i], 0)
            i += 1
        yield b[cm.end() : i - 1]


def std_files():
    out = subprocess.run(
        [
            "git",
            "-C",
            str(ROOT),
            "grep",
            "-lE",
            r"namespace\s+std\s*\{",
            "--",
            "src",
            "include",
        ],
        capture_output=True,
        text=True,
        check=False,
    ).stdout
    return out.split()


def main():
    name = sys.argv[1] if len(sys.argv) > 1 else "wstring"
    mem, bodies = collections.Counter(), collections.Counter()
    for f in std_files():
        t = (ROOT / f).read_bytes().decode("utf-8", "replace")
        for _, _, b in blocks(t):
            for body in class_bodies(b, name):
                bodies[re.sub(r"\s+", " ", body).strip()[:160]] += 1
                for line in body.split(";"):
                    decl = re.sub(r"\s+", " ", line).strip()
                    if "(" in decl:
                        mem[re.sub(r"\{.*", "{...}", decl)[:100]] += 1
    print(len(bodies), "distinct bodies,", sum(bodies.values()), "classes")
    for k, v in bodies.most_common(15):
        print(v, k)
    print("--- members")
    for k, v in mem.most_common(60):
        print(v, k)


if __name__ == "__main__":
    main()
