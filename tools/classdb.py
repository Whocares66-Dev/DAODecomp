#!/usr/bin/env python3
"""What the matched code in src/ proves about classes and functions, for the packets.

Every file in src/ compiles to the original's bytes, so the declarations in it are proven where they mattered:
member offsets, virtual slot order, parameter lists. This indexes them:
- classes: qualified name -> the class/struct blocks declared for it, in every file (the most complete is the best
  starting point; the others may name members it lacks);
- functions: address -> the exact definition line of each matched function, and its class.

usage: python tools/classdb.py Eclipse::DAThreadManager        what is known about one class
       python tools/classdb.py 0x004017D0                       the proven definition of one function
The index is cached in build/out/cache/classdb.pickle and rebuilt when src/ changes.
"""

import pickle
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
CACHE = REPO / "build" / "out" / "cache" / "classdb.pickle"
ANNOT = re.compile(r"//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)")
OPEN = re.compile(
    r"\b(namespace|class|struct|union)\s+([A-Za-z_]\w*)\s*(?::[^{;()]*)?\{"
)


_STRIP_RX = re.compile(
    r"//[^\n]*|/\*.*?\*/|L?\"(?:\\.|[^\"\\\n])*\"|L?'(?:\\.|[^'\\\n])*'",
    re.S,
)


def strip(text):
    """Comments, string literals and char literals blanked out (same length), so braces inside them do not count."""

    def _blank(m):
        s = m.group(0)
        if s.startswith("/*"):
            return re.sub(r"[^\n]", " ", s)
        if s.startswith(('"', 'L"')):
            q = s.index('"')
            return s[: q + 1] + " " * (len(s) - q - 2) + '"'
        if s.startswith(("'", "L'")):
            q = s.index("'")
            return s[: q + 1] + " " * (len(s) - q - 2) + "'"
        return " " * len(s)

    return _STRIP_RX.sub(_blank, text)


def scan(path):
    """[(qualified class name, block text)] and [(address, definition line, class)] of one file."""
    text = path.read_text(encoding="utf-8", errors="replace")
    code = strip(text)
    classes, stack, i = [], [], 0
    opens = {m.end() - 1: m for m in OPEN.finditer(code)}
    for i, ch in enumerate(code):
        if ch == "{":
            m = opens.get(i)
            if m:
                stack.append((m.group(1), m.group(2), m.start()))
            else:
                stack.append((None, None, i))
        elif ch == "}" and stack:
            kind, name, start = stack.pop()
            if kind in ("class", "struct", "union"):
                scope = [
                    n for k, n, _ in stack if k in ("namespace", "class", "struct")
                ]
                end = code.find(";", i)
                block = text[start : (end + 1 if 0 <= end - i < 3 else i + 1)]
                classes.append(("::".join(scope + [name]), block))
    funcs = []
    lines = text.splitlines()
    for n, line in enumerate(lines):
        m = ANNOT.search(line)
        if not m:
            continue
        sig = []
        for ln in lines[n + 1 : n + 12]:
            st = ln.strip()
            if not sig and ("(" not in st or st.startswith(("namespace", "//", "#"))):
                continue  # a namespace opening or a comment between the annotation and the definition
            sig.append(st)
            if "{" in ln or ln.rstrip().endswith(")"):
                break
        definition = " ".join(sig).split("{")[0].strip()
        owner = re.search(r"([A-Za-z_][\w:<>,\s*]*?)::~?[A-Za-z_]\w*\s*\(", definition)
        funcs.append(
            (
                int(m.group(1), 16),
                definition,
                owner.group(1).split()[-1] if owner else "",
            )
        )
    return classes, funcs


def _listing():
    """rel path -> mtime for every src/*/*.cpp, from directory listings (os.scandir: on Windows the times come with
    the listing, so no stat per file)."""
    import os

    out = {}
    for d in os.scandir(REPO / "src"):
        if not d.is_dir():
            continue
        for e in os.scandir(d.path):
            if e.name.endswith(".cpp"):
                try:
                    out["src/%s/%s" % (d.name, e.name)] = e.stat().st_mtime_ns
                except OSError:
                    pass
    return out


def build():
    """The index of classes and function definitions across src/. Cached per file (2026-11-20: rescanning all 18,000
    files whenever any one changed cost every packet ~10 CPU-seconds): only new or changed files are read again."""
    import os
    import uuid

    listing = _listing()
    try:
        with open(CACHE, "rb") as f:
            got = pickle.load(f)
        per_file = got.get("files", {}) if isinstance(got, dict) else {}
    except (OSError, EOFError, pickle.UnpicklingError, ValueError, AttributeError):
        per_file = {}
    dirty = False
    for rel in list(per_file):
        if rel not in listing:
            del per_file[rel]
            dirty = True
    for rel, mt in listing.items():
        if rel in per_file and per_file[rel][0] == mt:
            continue
        try:
            cs, fs = scan(REPO / rel)
        except OSError:  # removed while we read: a file sent back for a rename
            continue
        per_file[rel] = (mt, cs, fs)
        dirty = True
    classes, funcs = {}, {}
    for rel in sorted(per_file):
        _, cs, fs = per_file[rel]
        for name, block in cs:
            classes.setdefault(name, []).append((rel, block))
        for addr, definition, owner in fs:
            funcs[addr] = (definition, owner, rel)
    idx = dict(classes=classes, funcs=funcs)
    if dirty:
        # many agents' packet.py may update this at once: each writes its own temp file and a failed replace only
        # means another process won the race
        CACHE.parent.mkdir(parents=True, exist_ok=True)
        tmp = CACHE.with_name("classdb.%d.%s.tmp" % (os.getpid(), uuid.uuid4().hex[:8]))
        try:
            with open(tmp, "wb") as f:
                pickle.dump(dict(files=per_file), f, protocol=pickle.HIGHEST_PROTOCOL)
            os.replace(tmp, CACHE)
        except OSError:
            tmp.unlink(missing_ok=True)
    return idx


def _members(block):
    return len([line for line in block.splitlines() if line.strip().endswith(";")])


def lookup_class(cls, idx=None):
    """The blocks declared for cls (exact qualified name, or the unqualified name when nothing qualified matches),
    most complete first."""
    idx = idx or build()
    blocks = idx["classes"].get(cls)
    if not blocks:
        short = cls.split("::")[-1]
        blocks = [
            b
            for n, bs in idx["classes"].items()
            if n.split("::")[-1] == short
            for b in bs
        ]
    return sorted(blocks or [], key=lambda rb: -_members(rb[1]))


def class_methods(cls, idx=None):
    """[(address, definition, file)] of matched functions of cls."""
    idx = idx or build()
    short = cls.split("::")[-1]
    out = []
    for a, (d, owner, f) in idx["funcs"].items():
        if owner.split("::")[-1] == short and (
            owner == cls or cls.endswith(owner) or owner.endswith(short)
        ):
            out.append((a, d, f))
    return sorted(out)


def function(addr, idx=None):
    return (idx or build())["funcs"].get(addr)


def context_section(cls, callees, idx=None, max_chars=9000):
    """Markdown for a packet: the proven declaration of cls, its matched methods, and proven callee definitions."""
    idx = idx or build()
    md = []
    if cls:
        blocks = lookup_class(cls, idx)
        if blocks:
            rel, block = blocks[0]
            md.append("\n## %s as already proven by matched code\n" % cls)
            md.append(
                "This declaration compiled to matching bytes in %s (one of %d files that declare it). Its member "
                "offsets and virtual order are right as far as that function needed them: reuse it and add what "
                "yours needs.\n" % (rel, len(blocks))
            )
            md.append("```cpp\n%s\n```" % block[:4000])
            extra = set()
            for _, b in blocks[1:6]:
                for line in b.splitlines():
                    s = line.strip()
                    if s.endswith(";") and s not in block:
                        extra.add(s)
            if extra:
                md.append(
                    "Members other matched files declare that this one lacks:\n```cpp\n%s\n```"
                    % "\n".join(sorted(extra)[:40])
                )
        meths = class_methods(cls, idx)
        if meths:
            md.append("\nMatched methods of %s (exact signatures):\n```cpp" % cls)
            md += ["%s  // 0x%08X" % (d, a) for a, d, _ in meths[:40]]
            md.append("```")
    known = [(a, function(a, idx)) for a in callees if function(a, idx)]
    if known:
        md.append(
            "\n## Callees already matched: their exact definitions (declare yours to match)\n```cpp"
        )
        md += ["%s;  // 0x%08X, %s" % (f[0], a, f[2]) for a, f in known]
        md.append("```")
    text = "\n".join(md)
    return text if len(text) <= max_chars else text[:max_chars] + "\n... (cut)"


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 0
    idx = build()
    q = sys.argv[1]
    if q.lower().startswith("0x"):
        print(function(int(q, 16), idx))
    else:
        print(context_section(q, [], idx))
    print(
        "\n(%d classes, %d functions indexed)"
        % (len(idx["classes"]), len(idx["funcs"]))
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
