#!/usr/bin/env python3
"""Turn a fake all-static `class X {...}` standing for a namespace into the real namespace.

usage: unfake_ns.py --cls Renderer --files list.txt [--jobs 6] [--dry-run] [--json out.json]
  --in-ns: the class sits inside `namespace X {` (GraphicsStructures::GraphicsStructures); the wrapper is dropped
           and `X::X::` qualifications become `X::`.
  otherwise a global `class X {` becomes `namespace X {` (static members become namespace-level).
A file is rewritten only if every function that matched before still matches (daocheck).
"""

import argparse
import json
import re
import sys
import tempfile
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import move_view as M  # noqa


def block_end(text, open_idx):
    d = 0
    for i in range(open_idx, len(text)):
        c = text[i]
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
            if d == 0:
                return i
    return -1


def split_members(body):
    out, d, start, i = [], 0, 0, 0
    while i < len(body):
        c = body[i]
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
            if d == 0:
                j = i + 1
                m = re.match(r"\s*;", body[j:])
                if m:
                    j += m.end()
                out.append(body[start:j])
                start = j
                i = j
                continue
        elif c == ";" and d == 0:
            out.append(body[start : i + 1])
            start = i + 1
        i += 1
    if body[start:].strip():
        out.append(body[start:])
    return out


def convert_body(body):
    res = []
    for st in split_members(body):
        s = re.sub(r"^(\s*(//[^\n]*)?\s*)*", "", st)
        s = re.sub(r"^(public|private|protected)\s*:\s*", "", s).strip()
        if not s:
            continue
        if re.match(r"(class|struct|enum|union)\b", s) or s.startswith(
            ("typedef", "using")
        ):
            res.append(s)
            continue
        if not re.match(r"static\b", s):
            return None
        s3 = re.sub(r"^static\s+", "", s)
        head = s3.split("{")[0]
        if "(" not in head and not s3.startswith(("__forceinline", "inline")):
            s3 = "extern " + s3
        res.append(s3)
    return "\n".join(res)


def rewrite(text, cls, in_ns, qual=None):
    if in_ns:
        pat = re.compile(
            r"^namespace "
            + cls
            + r"\s*\{\s*\n(?:\s*//[^\n]*\n)*(?:class|struct) "
            + cls
            + r"\s*\{",
            re.M,
        )
    else:
        pat = re.compile(r"^(?:class|struct) " + cls + r"\s*\{", re.M)
    m = pat.search(text)
    if not m:
        return None, "shape"
    op = m.end() - 1
    cl = block_end(text, op)
    tail = (
        re.match(r"\s*;[ \t]*\n[ \t]*\}" if in_ns else r"\s*;", text[cl + 1 :])
        if cl > 0
        else None
    )
    if not tail:
        return None, "tail"
    body = convert_body(text[op + 1 : cl])
    if body is None:
        return None, "non-static member"
    new = (
        text[: m.start()]
        + "namespace "
        + cls
        + " {\n"
        + body
        + "\n}"
        + text[cl + 1 + tail.end() :]
    )
    if in_ns:
        new = new.replace(cls + "::" + cls + "::", cls + "::")
    return new, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cls", required=True)
    ap.add_argument("--files", required=True)
    ap.add_argument(
        "--qual",
        help="the real qualified namespace when the fake class has a different scope, e.g. TexManager::DDS",
    )
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--json")
    a = ap.parse_args()
    files = [line.strip() for line in open(a.files) if line.strip()]
    root = M.REPO
    work = Path(
        tempfile.mkdtemp(prefix="unfake", dir=str((root / "build").resolve()))
    ).resolve()

    def one(f):
        src = root / f
        raw = src.read_bytes().decode("utf-8", "replace")
        crlf = "\r\n" in raw
        t0 = raw.replace("\r\n", "\n")
        if a.qual:
            new, why = rewrite(t0, a.cls, False, a.qual)
        else:
            new, why = rewrite(t0, a.cls, True)
            if new is None:
                new, why = rewrite(t0, a.cls, False)
        if new is None:
            return f, "left: " + why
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
        res = dict(ex.map(one, files))
    for f, r in res.items():
        print("%-8s %s" % (r.split(":")[0], f) + ("" if r == "moved" else "  " + r))
    print("moved %d of %d" % (sum(1 for r in res.values() if r == "moved"), len(res)))
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1))


if __name__ == "__main__":
    main()
