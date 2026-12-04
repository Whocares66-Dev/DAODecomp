#!/usr/bin/env python3
"""Write the class layouts that matched code proves, for addr-lib-agent's data/structs.csv (and so Ghidra).

usage: python tools/export_layouts.py        writes dev/proven-layouts.tsv

For each file in src/, the compiler itself reports the layout of every class the file declares
(cl /Zs /d1reportAllClassLayout: offsets and sizes exactly as compiled). Those declarations compiled to the
original's bytes, so a member a matched function uses is proven at its offset, with its width bounded by the next
member. Each row: class, offset, width (to the next member, or to the class's end), type as declared, member name,
how many files declare it so, how many matched function bodies use it, and one example file. Members only padded
over (pad*, <alignment member>) are left out; `unk<offset>` names are placeholders whose offset and width are
proven where used. Where files disagree at an offset, every version is listed: the ones used in a body are the
evidence. Reports are cached per file in build/out/cache/layouts.json.
"""

import json
import os
import re
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
MSVC = Path(os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8"))
CACHE = REPO / "build" / "out" / "cache" / "layouts.json"
SKIP = re.compile(r"^(_PMD|_TypeDescriptor|_s__|__s_GUID|\w*Attribute$|\$)")
ANNOT = re.compile(r"//\s*FUNCTION:\s*0x[0-9a-fA-F]+")


def report(path):
    env = dict(
        os.environ,
        INCLUDE=";".join(
            [
                str(REPO / "include"),
                str(MSVC / "VC" / "INCLUDE"),
                str(MSVC / "SDK" / "Include"),
            ]
        ),
        PATH=str(MSVC / "VC" / "Bin") + os.pathsep + os.environ.get("PATH", ""),
    )
    import tempfile

    # a full compile (/Zs lays out only some classes); the object goes to a temporary folder
    with tempfile.TemporaryDirectory(prefix="daolay") as tmp:
        p = subprocess.run(
            [
                str(MSVC / "VC" / "Bin" / "cl.exe"),
                "/nologo",
                "/c",
                "/O2",
                "/Oy",
                "/GS",
                "/EHsc",
                "/Gy",
                "/GF",
                "/MT",
                "/GR",
                "/d1reportAllClassLayout",
                "/Fo" + str(Path(tmp) / "x.obj"),
                str(path),
            ],
            env=env,
            capture_output=True,
            text=True,
            errors="replace",
            creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
            check=False,
        )
    return p.stdout


def parse(text):
    """{class: (size, [(offset, name)])}: the members directly in each class, not inside its bases. The report is
    `class X size(N):`, a `+---` line, member lines `off | name` (a base class opens `| +--- (base class B)` and
    closes `| +---`), and a closing `+---`; vftable listings that follow are not members."""
    out = {}
    lines = text.splitlines()
    i = 0
    while i < len(lines):
        m = re.match(r"^class (.+?)\s+size\((\d+)\):", lines[i])
        i += 1
        if not m:
            continue
        name, size, members, depth, bases = m.group(1), int(m.group(2)), [], 0, []
        while i < len(lines):
            line = lines[i]
            i += 1
            st = line.strip()
            if not st:
                if depth == 0:
                    continue
                break
            if st.startswith("+---"):  # the class's own opening or closing line
                if depth == 0:
                    depth = 1
                    continue
                break
            if "| +---" in line:
                b = re.search(r"\((?:base class|virtual base) ([^)]+)\)", line)
                if b and depth == 1:
                    bases.append(b.group(1).strip())
                depth += 1 if "(base class" in line or "(virtual base" in line else -1
                continue
            mm = re.match(r"^\s*(\d+)\s*\|\s*(.+?)\s*$", line)
            if mm and depth == 1:
                n = mm.group(2)
                if n.startswith(("{vfptr}", "{vbptr}", "<alignment", "&")):
                    continue
                members.append((int(mm.group(1)), n.split()[-1]))
        out[name] = (size, members, bases)
    return out


def declared_types(text):
    """member name -> declared type, from `type name;` / `type name[N];` lines of the file."""
    types = {}
    for m in re.finditer(
        r"^\s*((?:const\s+|unsigned\s+|signed\s+|struct\s+|class\s+)*[\w:<>,\s*&]+?)\s*\b(\w+)\s*(\[[^\]]*\])?\s*;",
        text,
        re.M,
    ):
        t, n, arr = " ".join(m.group(1).split()), m.group(2), m.group(3) or ""
        if (
            not t
            or t in ("return", "delete", "goto", "using", "typedef", "friend")
            or "(" in t
            or ":" in t.replace("::", "")
            or re.search(r"\x08(public|private|protected|return|case|else)\x08", t)
        ):
            continue
        types.setdefault(n, (t + arr).strip())
    return types


def bodies(text):
    i = ANNOT.search(text)
    return text[i.start() :] if i else ""


def main():
    files = sorted((REPO / "src").rglob("*.cpp"))
    cache = json.loads(CACHE.read_text()) if CACHE.exists() else {}

    def one(p):
        key = p.as_posix()
        try:
            mt = p.stat().st_mtime_ns
        except OSError:
            return key, None
        if cache.get(key, {}).get("mtime") == mt:
            return key, cache[key]
        try:
            src = p.read_text(encoding="utf-8", errors="replace")
        except OSError:
            return key, None
        lay = parse(report(p))
        # the report names classes without their namespace: take the qualified name from the file's own declarations
        import classdb

        qual = {}
        for q, _ in classdb.scan(p)[0]:
            qual.setdefault(q.split("::")[-1], set()).add(q)
        named = {}
        for c, v in lay.items():
            if SKIP.match(c):
                continue
            qs = qual.get(c.split("::")[-1], set())
            named[next(iter(qs)) if len(qs) == 1 else c] = v
        return key, dict(
            mtime=mt,
            layouts={c: list(v) for c, v in named.items()},
            types=declared_types(src),
            body=bodies(src),
        )

    with ThreadPoolExecutor(8) as ex:
        results = list(ex.map(one, files))
    cache = {k: v for k, v in results if v}
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps(cache))
    rows = defaultdict(lambda: dict(files=0, used=0, example=""))
    for key, raw_entry in cache.items():
        try:
            src = Path(key).read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        entry = dict(raw_entry, types=declared_types(src), body=bodies(src))
        body = entry["body"]
        # the matched functions' own classes, and every class the compiler laid out as a base of one of them:
        # a base's members are proven only as far as the derived object goes (an agent may have declared a
        # derived class's member flat in the base), so those rows are marked
        import classdb

        owners = {
            o.split("::")[-1]
            for _, _, o in [(None, None, f[2]) for f in classdb.scan(Path(key))[1]]
            if o
        }
        bases_of_owner = set()
        for cls2, v in entry["layouts"].items():
            if cls2.split("::")[-1] in owners and len(v) > 2:
                stack = list(v[2])
                while stack:
                    b = stack.pop()
                    if b in bases_of_owner:
                        continue
                    bases_of_owner.add(b)
                    for c3, v3 in entry["layouts"].items():
                        if c3.split("::")[-1] == b.split("::")[-1] and len(v3) > 2:
                            stack += v3[2]
        for cls, v in entry["layouts"].items():
            size, members = v[0], sorted(v[1])
            short = cls.split("::")[-1]
            role = (
                "own"
                if short in owners
                else "base-of-matched"
                if short in {b.split("::")[-1] for b in bases_of_owner}
                else "used"
            )
            # an unnamed function's class is Ghidra's guess, and folded code can sit in unrelated classes' vtables
            # (0x0091FC80, 2026-11-21): mark its rows so the importer can weigh them as such
            if role != "used" and "_FUN_" in Path(key).name:
                role += "-unnamed"
            for i, (off, name) in enumerate(members):
                if re.match(r"^(pad|_pad|padding|filler|reserved)\w*$", name, re.I):
                    continue
                width = (members[i + 1][0] if i + 1 < len(members) else size) - off
                t = entry["types"].get(name, "?").replace("	", " ")
                r = rows[(cls, off, width, t, name, role)]
                r["files"] += 1
                r["used"] += 1 if re.search(r"\b%s\b" % re.escape(name), body) else 0
                r["example"] = (
                    r["example"] or Path(key).relative_to(REPO).as_posix()
                    if Path(key).is_absolute()
                    else key
                )
    out = REPO / "dev" / "proven-layouts.tsv"
    lines = [
        "class\toffset\twidth\ttype\tfield\tfiles\tused_in_bodies\texample_file\trole"
    ]
    for (cls, off, width, t, name, role), r in sorted(
        rows.items(), key=lambda kv: (kv[0][0], kv[0][1], -kv[1]["used"])
    ):
        lines.append(
            "%s\t0x%X\t%d\t%s\t%s\t%d\t%d\t%s\t%s"
            % (cls, off, width, t, name, r["files"], r["used"], r["example"], role)
        )
    out.write_text("\n".join(lines) + "\n", encoding="utf-8")
    # each class's size as the compiler laid it out (a class-typed member's width is the size of its class)
    sizes = defaultdict(lambda: defaultdict(int))
    for entry in cache.values():
        for cls, v in entry["layouts"].items():
            size = v[0]
            if not cls.startswith("<"):
                sizes[cls][size] += 1
    lines2 = ["class	sizeof	files	other_sizes"]
    for cls in sorted(sizes):
        ranked = sorted(sizes[cls].items(), key=lambda kv: -kv[1])
        lines2.append(
            "%s	%d	%d	%s"
            % (
                cls,
                ranked[0][0],
                ranked[0][1],
                " ".join("%d(%d)" % kv for kv in ranked[1:]),
            )
        )
    (REPO / "dev" / "proven-class-sizes.tsv").write_text(
        chr(10).join(lines2) + chr(10), encoding="utf-8"
    )
    classes = len({k[0] for k in rows})
    print(
        "%d member rows over %d classes from %d files written to %s"
        % (len(rows), classes, len(cache), out.relative_to(REPO))
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
