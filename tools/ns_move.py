#!/usr/bin/env python3
"""Replace the private all-static class views of a namespace-like class with one real namespace header.

usage: ns_move.py --cls GdaTables --header GdaTables.h [--write-header] [--jobs 6] [--json out.json]
Lists the files from git grep. The header (namespace <cls> { declarations }) is built from the private views:
for each name the declaration from the file that defines it (`// FUNCTION:` + `<cls>::name(`) wins, else the first one.
A file changes only if every function that matched still matches (daocheck); a file whose view has non-static
members is left alone.
"""

import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import move_view as M  # noqa
import unfake_ns as U  # noqa


def statements(text, cls):
    m = re.search(r"^(?:class|struct) " + cls + r"\b[^;{]*\{", text, re.M)
    if not m:
        return None
    e = U.block_end(text, m.end() - 1)
    tail = re.match(r"[ \t]*;[ \t]*", text[e + 1 :])
    if e < 0 or not tail:
        return None
    out = []
    for st in U.split_members(text[m.end() : e]):
        s = re.sub(r"^(\s*(//[^\n]*)?\s*)*", "", st)
        s = re.sub(r"^(public|private|protected)\s*:\s*", "", s).strip()
        if s:
            out.append(s)
    return m.start(), e + 1 + tail.end(), out


def name_of(st):
    head = re.split(r"[({]", st)[0]
    mm = re.findall(r"\w+", head)
    return mm[-1] if mm else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cls", required=True)
    ap.add_argument("--header", required=True)
    ap.add_argument("--write-header", action="store_true")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--json")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    root = M.REPO
    fs = subprocess.run(
        ["git", "grep", "-lE", r"^(class|struct) %s\b[^;]*\{" % a.cls, "--", "src"],
        capture_output=True,
        text=True,
        cwd=root,
        check=False,
    ).stdout.split()
    decls, defined = {}, {}
    usable = []
    for f in fs:
        t = (root / f).read_bytes().decode("utf-8", "replace").replace("\r\n", "\n")
        r = statements(t, a.cls)
        if not r:
            continue
        sts = r[2]
        if any(
            not re.match(r"(class|struct|enum|union|typedef|using)\b", s)
            and not s.startswith("static")
            for s in sts
        ):
            continue
        usable.append(f)
        mine = set(
            re.findall(
                r"FUNCTION: 0x[0-9A-Fa-f]+\s*\n[^\n{]*?\b" + a.cls + r"::(\w+)\s*\(", t
            )
        )
        for s in sts:
            if re.match(r"(class|struct|enum|union|typedef|using)\b", s):
                continue
            n = name_of(s)
            if n is None:
                continue
            d = re.sub(r"^static\s+", "", s)
            if n in mine:
                defined[n] = d
            decls.setdefault(n, d)
    final = {n: defined.get(n, d) for n, d in decls.items()}
    hdr = (
        "#pragma once\n// %s: free functions (a namespace; the address library names them %s::name).\nnamespace %s {\n"
        % (a.cls, a.cls, a.cls)
    )
    for d in final.values():
        if "(" not in d.split("{")[0]:
            continue  # static data: its type is the file's own; such files stay
        hdr += d.replace("\n", "\n") + "\n"
    hdr += "}\n"
    hp = root / "include" / a.header
    if a.write_header:
        hp.parent.mkdir(parents=True, exist_ok=True)
        hp.write_text(hdr, encoding="utf-8", newline="")
    work = Path(
        tempfile.mkdtemp(prefix="nsmove", dir=str((root / "build").resolve()))
    ).resolve()

    def one(f):
        src = root / f
        raw = src.read_bytes().decode("utf-8", "replace")
        crlf = "\r\n" in raw
        t = raw.replace("\r\n", "\n")
        r = statements(t, a.cls)
        s0, e0, _ = r
        new = t[:s0] + '#include "%s"\n' % a.header + t[e0:]
        # a namespace wrapper holding only the block
        if crlf:
            new = new.replace("\n", "\r\n")
        before = M.check(src, root)
        tmp = work / re.sub(r"[^A-Za-z0-9_.]", "_", f)
        tmp.write_text(new, encoding="utf-8", newline="")
        after = M.check(tmp, root)
        if after is None:
            return f, "left: compile error after the move"
        lost = [x for x, m in (before or {}).items() if m and not after.get(x)]
        if lost:
            return f, "left: would lose " + ",".join(lost)
        if not a.dry_run:
            src.write_text(new, encoding="utf-8", newline="")
        return f, "moved"

    with ThreadPoolExecutor(a.jobs) as ex:
        res = dict(ex.map(one, usable))
    for f in fs:
        if f not in res:
            res[f] = "left: non-static members"
    for f, r in res.items():
        print("%-8s %s" % (r.split(":")[0], f) + ("" if r == "moved" else "  " + r))
    print("moved %d of %d" % (sum(1 for r in res.values() if r == "moved"), len(res)))
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1))


if __name__ == "__main__":
    main()
