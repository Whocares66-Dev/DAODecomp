#!/usr/bin/env python3
"""Pilot: replace each file's own declaration of a class by `#include <path/Class.h>`; keep only what still MATCHes.

usage: python tools/consolidate.py GUI::GUIPaperdoll GUI/GUIPaperdoll.h [--defines A,B] [--jobs 8] [--limit N] [--dry]
                                   [--files-from list.txt]

For every src/**/*.cpp with a `class X {...};` / `struct X {...};` block for the (namespace-qualified) class:
  1. the block is replaced by the include (an enclosing namespace is closed around the include and reopened);
     --defines adds `#define A` lines before the include (per-file switches);
  2. daocheck runs on the changed file (jobs in parallel, below-normal priority);
  3. a file that is not MATCH is restored byte for byte and a `// keeps its own X: <reason>` line is NOT written
     unless --mark is given; the reason is always logged to scratch/consolidate/<Class>.jsonl.
Files already containing `#include <path>` or a `keeps its own X` comment are skipped.
Nothing else in a file is changed.
"""

import argparse
import json
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
SRC = REPO / "src"
LOGDIR = REPO / "scratch" / "consolidate"
RETRY = [
    (r"error C262[0123]", "DAOH_NOUNION"),
    (r"error C2118", "DAOH_NOUNION_PAD"),
]  # failure text -> per-file switch to retry with
BELOW_NORMAL = 0x00004000 if os.name == "nt" else 0


def mask(text):
    """text with comments and string/char literals blanked (same length), for brace matching."""
    out = list(text)
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            for k in range(i, j):
                out[k] = " "
            i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            for k in range(i, j):
                if out[k] != "\n":
                    out[k] = " "
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            for k in range(i + 1, min(j, n)):
                out[k] = " "
            i = j + 1
        else:
            i += 1
    return "".join(out)


TOK = re.compile(
    r"\b(namespace)\s+(\w+)\s*\{|\b(class|struct)\s+(\w+)\s*(?::[^{;]*)?\{|\{|\}"
)


def find_blocks(text, qual):
    """[(start, end, [enclosing namespaces])] of definitions of the class `qual` ('A::B::Name') at namespace scope."""
    m = mask(text)
    want = qual.split("::")
    stack = []  # entries: ('ns', name) / ('cls', name, start) / ('blk',)
    found = []
    for t in TOK.finditer(m):
        s = t.group(0)
        if t.group(1):
            stack.append(("ns", t.group(2)))
        elif t.group(3):
            stack.append(("cls", t.group(4), t.start()))
        elif s == "{":
            stack.append(("blk",))
        else:
            if not stack:
                continue
            e = stack.pop()
            if e[0] == "cls":
                nss = [x[1] for x in stack if x[0] == "ns"]
                only_ns = all(x[0] == "ns" for x in stack)
                if only_ns and nss + [e[1]] == want:
                    end = t.end()
                    rest = re.match(r"\s*;", m[end:])
                    if rest:
                        end += rest.end()
                        found.append((e[2], end, nss))
    return found


def defined_classes(text, upto):
    """qualified names of all classes/structs completely defined at namespace scope before offset `upto`."""
    m = mask(text[:upto])
    stack, names = [], set()
    for t in TOK.finditer(m):
        s = t.group(0)
        if t.group(1):
            stack.append(("ns", t.group(2)))
        elif t.group(3):
            stack.append(("cls", t.group(4)))
        elif s == "{":
            stack.append(("blk",))
        elif stack:
            e = stack.pop()
            if e[0] == "cls" and all(x[0] == "ns" for x in stack):
                names.add("::".join([x[1] for x in stack] + [e[1]]))
    return names


def need_text(header):
    try:
        return (REPO / "include" / header).read_text()
    except OSError:
        return ""


def header_needs(header):
    """DAOH_HAS_<type> switches the header tests: it offers a by-value member only when the file defines that type."""
    try:
        return set(
            re.findall(
                r"#ifdef (DAOH_HAS_\w+)", (REPO / "include" / header).read_text()
            )
        )
    except OSError:
        return set()


def convert(text, qual, header, defines):
    blocks = find_blocks(text, qual)
    if len(blocks) != 1:
        return None, "blocks=%d" % len(blocks)
    a, b, nss = blocks[0]
    need = header_needs(header)
    idioms = []
    blk = text[a:b]
    body_ = blk[blk.index("{") + 1 :]
    mg = re.search(r"struct\s+GetClassInfo\s*\{\s*static\s+(\w+)\s+s_guard", body_)
    if mg and "DAOH_GCI_GUARD_T" in need_text(header):
        idioms.append("DAOH_GCI_GUARD_T %s" % mg.group(1))
    flat_ = re.sub(r"(?:struct|class)\s+\w+\s*\{[^{}]*\}\s*;", "", body_)
    idioms.extend(
        "DAOH_STATIC_%s %s" % (ms.group(2), ms.group(1))
        for ms in re.finditer(r"static\s+([\w:]+)\s+(\w+)\s*;", flat_)
        if ("DAOH_STATIC_%s" % ms.group(2)) in need_text(header)
    )
    have = sorted("DAOH_HAS_" + n.replace("::", "_") for n in defined_classes(text, a))
    defines = list(defines) + [h for h in have if h in need] + idioms
    inc = "".join("#define %s\n" % d for d in defines) + "#include <%s>\n" % header
    close = "".join("}\n" for _ in nss)
    reopen = "".join("namespace %s {\n" % n for n in nss)
    # swallow the line break after the block so no blank-line churn builds up
    tail = text[b:]
    if tail.startswith("\r\n"):
        tail = tail[2:]
    elif tail.startswith("\n"):
        tail = tail[1:]
    return text[:a] + close + inc + reopen + tail, None


def why(out):
    for ln in out.splitlines():
        if "error" in ln:
            mm = re.search(r"error (C\d+): (.*)", ln)
            return ("%s %s" % (mm.group(1), mm.group(2)) if mm else ln.strip())[:160]
    for ln in out.splitlines():
        if (
            ln.strip().startswith(("DIFF", "MISMATCH", "DIFFERS"))
            or " bytes" in ln
            and "MATCH" not in ln
        ):
            return ln.strip()[:160]
    return (out.strip().splitlines() or ["?"])[0][:160]


def run_check(path):
    r = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path)],
        capture_output=True,
        text=True,
        creationflags=BELOW_NORMAL,
        timeout=600,
        check=False,
    )
    out = r.stdout + r.stderr
    ok = r.returncode == 0 and "MATCH" in out
    return ok, out


def work(path, qual, header, defines, mark, dry):
    rel = str(path.relative_to(REPO))
    try:
        orig = path.read_bytes().decode("utf-8")
    except OSError as e:
        return dict(file=rel, status="gone", why=str(e))
    store = (
        LOGDIR
        / "orig"
        / qual.split("::")[-1]
        / rel.replace("\\", "__").replace("/", "__")
    )
    if "#include <%s>" % header in orig and not store.exists():
        g = subprocess.run(
            ["git", "show", "HEAD:" + rel.replace("\\", "/")],
            capture_output=True,
            cwd=str(REPO),
            check=False,
        )
        if g.returncode == 0 and "#include <%s>" % header not in g.stdout.decode(
            "utf-8", "replace"
        ):
            store.parent.mkdir(parents=True, exist_ok=True)
            store.write_bytes(g.stdout)
        elif (
            g.returncode == 0
        ):  # somebody committed the converted file: the original is the parent of the adding commit
            c = subprocess.run(
                [
                    "git",
                    "log",
                    "-1",
                    "--format=%H",
                    "-S#include <%s>" % header,
                    "--",
                    rel.replace("\\", "/"),
                ],
                capture_output=True,
                text=True,
                cwd=str(REPO),
                check=False,
            ).stdout.strip()
            g2 = (
                subprocess.run(
                    ["git", "show", c + "^:" + rel.replace("\\", "/")],
                    capture_output=True,
                    cwd=str(REPO),
                    check=False,
                )
                if c
                else None
            )
            if g2 is not None and g2.returncode == 0:
                store.parent.mkdir(parents=True, exist_ok=True)
                store.write_bytes(g2.stdout)
    if "#include <%s>" % header in orig and store.exists():
        orig = store.read_bytes().decode(
            "utf-8"
        )  # redo from the saved original: the header may have changed
    elif "#include <%s>" % header in orig or re.search(
        r"keeps its own %s\b" % re.escape(qual.split("::")[-1]), orig
    ):
        return dict(file=rel, status="skip", why="already converted or marked")
    new, err = convert(orig, qual, header, defines)
    if new is None:
        return dict(file=rel, status="skip", why=err)
    if dry:
        return dict(file=rel, status="dry", why="")
    store.parent.mkdir(parents=True, exist_ok=True)
    if not store.exists():
        store.write_bytes(orig.encode("utf-8"))
    nl = "\r\n" if "\r\n" in orig else "\n"
    new = new.replace("\r\n", "\n").replace("\n", nl)
    try:
        path.write_bytes(new.encode("utf-8"))
        ok, out = run_check(path)
        # automatic per-file switches: when a failure names a known cause, retry once with the define that fixes it
        cur = list(defines)
        for pat, define in RETRY:
            if not ok and re.search(pat, out) and define not in cur:
                cur.append(define)
                new2, _ = convert(orig, qual, header, cur)
                new = new2.replace("\r\n", "\n").replace("\n", nl)
                path.write_bytes(new.encode("utf-8"))
                ok, out = run_check(path)
    except Exception as e:  # noqa
        ok, out = False, "exception %s" % e
    if ok:
        return dict(file=rel, status="ok", why="")
    reason = why(out)
    try:
        cur = path.read_bytes().decode("utf-8")
        if cur == new.replace("\r\n", "\n").replace("\n", nl) or True:
            if mark:
                a = find_blocks(orig, qual)[0][0]
                comment = "// keeps its own %s: %s%s" % (
                    qual.split("::")[-1],
                    reason.replace("\n", " "),
                    nl,
                )
                orig = orig[:a] + comment + orig[a:]
            path.write_bytes(orig.encode("utf-8"))
    except OSError:
        pass
    return dict(file=rel, status="kept", why=reason)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cls")
    ap.add_argument("header")
    ap.add_argument("--defines", default="")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--dry", action="store_true")
    ap.add_argument(
        "--mark",
        action="store_true",
        help="write the keeps-its-own comment into files that stay",
    )
    ap.add_argument("--files-from", help="only these files (one path per line)")
    ap.add_argument(
        "--retry-only",
        action="store_true",
        help="only files the previous run of this class kept",
    )
    a = ap.parse_args()
    defines = [d for d in a.defines.split(",") if d]
    short = a.cls.split("::")[-1]
    pat = re.compile(r"\b(class|struct)\s+%s\b[^;{]*\{" % re.escape(short))
    if a.files_from:
        files = [
            REPO / ln.strip()
            if not Path(ln.strip()).is_absolute()
            else Path(ln.strip())
            for ln in open(a.files_from)
            if ln.strip()
        ]
    else:
        files = []
        for p in SRC.rglob("*.cpp"):
            try:
                s_ = p.read_bytes().decode("utf-8", "replace")
                if pat.search(s_) or "#include <%s>" % a.header in s_:
                    files.append(p)
            except OSError:
                pass
    if a.retry_only:
        prev = LOGDIR / (short + ".jsonl")
        keep = {
            json.loads(line)["file"]
            for line in open(prev)
            if json.loads(line)["status"] == "kept"
        }
        files = [f for f in files if str(f.relative_to(REPO)) in keep]
    files.sort()
    if a.limit:
        files = files[: a.limit]
    LOGDIR.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    with ThreadPoolExecutor(a.jobs) as ex:
        res = list(
            ex.map(lambda p: work(p, a.cls, a.header, defines, a.mark, a.dry), files)
        )
    with open(LOGDIR / (short + ".jsonl"), "a") as f:
        for r in res:
            r["t"] = int(t0)
            f.write(json.dumps(r) + "\n")
    cnt = {}
    for r in res:
        cnt[r["status"]] = cnt.get(r["status"], 0) + 1
    print(a.cls, cnt, "%.0fs" % (time.time() - t0))
    reasons = {}
    for r in res:
        if r["status"] in ("kept", "skip"):
            k = re.sub(r"'[^']*'", "'_'", r["why"])
            reasons[k] = reasons.get(k, 0) + 1
    for k, v in sorted(reasons.items(), key=lambda x: -x[1])[:15]:
        print("%5d  %s" % (v, k))


if __name__ == "__main__":
    main()
