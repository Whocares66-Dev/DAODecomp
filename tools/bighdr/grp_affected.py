"""A header group's affected units: its headers' transitive includers among src/*.cpp, plus the group's own files.

usage: python tools/bighdr/grp_affected.py <groups.json> <key> <outdir>
Writes <outdir>/headers.txt and <outdir>/affected.txt.
"""

import json
import re
import subprocess
import sys
from pathlib import Path


def main(groups, key, outdir):
    d = json.load(open(groups))[key]
    headers = [h for g in d for h in g["headers"]]
    files = set(f for g in d for f in g["files"])
    allf = subprocess.run(
        ["git", "ls-files", "src", "include"],
        capture_output=True,
        text=True,
        check=False,
    ).stdout.split()
    texts = {
        f: open(f, encoding="utf-8", errors="replace").read()
        for f in allf
        if f.endswith((".cpp", ".h", ".hpp", ".inl"))
    }
    seen, todo, units = set(), [h[len("include/") :] for h in headers], set()
    while todo:
        rel = todo.pop()
        if rel in seen:
            continue
        seen.add(rel)
        pat = re.compile(
            r'#\s*include\s*[<"]([^">]*/)?' + re.escape(rel.split("/")[-1]) + '[">]'
        )
        for f, t in texts.items():
            if pat.search(t):
                if f.startswith("src/") and f.endswith(".cpp"):
                    units.add(f)
                elif f.startswith("include/"):
                    todo.append(f[len("include/") :])
    units |= files
    out = Path(outdir)
    out.mkdir(parents=True, exist_ok=True)
    (out / "headers.txt").write_text("\n".join(headers) + "\n", newline="\n")
    (out / "affected.txt").write_text("\n".join(sorted(units)) + "\n", newline="\n")
    print(
        "headers",
        len(headers),
        "| direct files",
        len(files),
        "| affected units (transitive)",
        len(units),
        "| headers reached",
        len(seen),
    )


if __name__ == "__main__":
    main(*sys.argv[1:4])
