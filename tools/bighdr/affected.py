"""Step 1 of the big-header batch: the headers and source files it changes, and every unit they reach.

Changed headers: ECBase/ECString.h, ECMemory/StringAllocator.h, Math/Vector4f.h, every include/ header with a
`namespace std {` block, a `#define std|wstring|string`, or its own Vector4f / ECString class.
Changed sources: every src/ file with any of those itself.
Affected units: changed sources plus every src/ .cpp that includes a changed header, transitively.

usage: python tools/bighdr/affected.py   -> build/bighdr/affected.txt, build/bighdr/changed.json
"""

import json
import re
import subprocess
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "build" / "bighdr"
STD_BLOCK = re.compile(r"namespace\s+std\s*\{")
DEFINE = re.compile(r"^\s*#\s*define\s+(std|wstring|string)\b", re.M)
COPY = re.compile(
    r"^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?(Vector4f|ECString)\b[^;]*$",
    re.M,
)
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
FIXED = {
    "include/ECBase/ECString.h",
    "include/ECMemory/StringAllocator.h",
    "include/Math/Vector4f.h",
}


def files(pattern):
    return [
        f
        for f in subprocess.run(
            ["git", "-C", str(ROOT), "ls-files", pattern],
            capture_output=True,
            text=True,
            check=False,
        ).stdout.split()
    ]


def text(f):
    return (ROOT / f).read_bytes().decode("utf-8", "replace")


def why(f, t):
    r = []
    if STD_BLOCK.search(t):
        r.append("std-block")
    if DEFINE.search(t):
        r.append("define")
    r.extend("copy:" + m.group(1) for m in COPY.finditer(t))
    return sorted(set(r))


def include_graph(headers, sources, texts):
    hset = set(headers)
    inc_by = defaultdict(set)
    for f in headers + sources:
        d = Path(f).parent
        for name in INCLUDE.findall(texts[f]):
            for cand in ((d / name).as_posix(), "include/" + name):
                parts = []
                for p in cand.split("/"):
                    if p == ".." and parts:
                        parts.pop()
                    elif p not in (".", ""):
                        parts.append(p)
                norm = "/".join(parts)
                if norm in hset:
                    inc_by[norm].add(f)
                    break
    return inc_by


def reach(start_headers, inc_by):
    out, todo, seen = set(), list(start_headers), set(start_headers)
    while todo:
        h = todo.pop()
        for f in inc_by[h]:
            if f in seen:
                continue
            seen.add(f)
            if f.startswith("include/"):
                todo.append(f)
            else:
                out.add(f)
    return out


def reach_main(paths, out):
    headers = files("include")
    sources = [f for f in files("src") if f.endswith(".cpp")]
    texts = {f: text(f) for f in headers + sources}
    inc_by = include_graph(headers, sources, texts)
    units = reach([p for p in paths if p.startswith("include/")], inc_by) | {
        p for p in paths if p.startswith("src/") and p.endswith(".cpp")
    }
    Path(out).write_text("".join(u + chr(10) for u in sorted(units)), encoding="utf-8")
    print("units reached:", len(units))


def main():
    import sys

    if len(sys.argv) > 2 and sys.argv[1] == "--reach":
        return reach_main(
            open(sys.argv[2], encoding="utf-8").read().split(), sys.argv[3]
        )
    OUT.mkdir(parents=True, exist_ok=True)
    headers = files("include")
    sources = [f for f in files("src") if f.endswith(".cpp")]
    texts = {f: text(f) for f in headers + sources}
    changed_h = {}
    for f in headers:
        w = why(f, texts[f])
        if w or f in FIXED:
            changed_h[f] = w or ["fixed"]
    changed_s = {f: why(f, texts[f]) for f in sources if why(f, texts[f])}
    # include graph: file -> resolved repo paths it includes
    hset = set(headers)
    inc_by = defaultdict(set)  # header -> files that include it directly
    for f in headers + sources:
        d = Path(f).parent
        for name in INCLUDE.findall(texts[f]):
            for cand in ((d / name).as_posix(), "include/" + name):
                norm = str(Path(cand).as_posix())
                # normalize ../
                parts = []
                for p in norm.split("/"):
                    if p == ".." and parts:
                        parts.pop()
                    elif p not in (".", ""):
                        parts.append(p)
                norm = "/".join(parts)
                if norm in hset:
                    inc_by[norm].add(f)
                    break
    reach = set()
    todo = list(changed_h)
    seen = set(todo)
    while todo:
        h = todo.pop()
        for f in inc_by[h]:
            if f in seen:
                continue
            seen.add(f)
            if f.startswith("include/"):
                todo.append(f)
            else:
                reach.add(f)
    affected = sorted(reach | set(changed_s))
    (OUT / "affected.txt").write_text("\n".join(affected) + "\n", encoding="utf-8")
    json.dump(
        {"headers": changed_h, "sources": changed_s},
        open(OUT / "changed.json", "w"),
        indent=1,
    )
    kinds = defaultdict(int)
    for w in list(changed_h.values()):
        for k in w:
            kinds["header " + k] += 1
    for w in changed_s.values():
        for k in w:
            kinds["source " + k] += 1
    print("changed headers:", len(changed_h), "| changed sources:", len(changed_s))
    for k, v in sorted(kinds.items()):
        print("  %5d %s" % (v, k))
    print(
        "units reached through headers:",
        len(reach),
        "| affected units total:",
        len(affected),
        "of",
        len(sources),
    )


if __name__ == "__main__":
    main()
