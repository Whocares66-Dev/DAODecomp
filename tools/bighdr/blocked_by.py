"""For units, which of the out-of-group blockers they include transitively (LocString.h / StdWString.h, CTlkTable.h,
Messages/Private/MemberFunctionMessageHandler.h, Messages/... headers).
usage: python tools/bighdr/blocked_by.py <now.jsonl> <baseline.jsonl>   (lists the worse units)
"""

import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import apply  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
INCLUDE = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
BLOCKERS = (
    "StdWString.h",
    "LocString.h",
    "CTlkTable.h",
    "MemberFunctionMessageHandler.h",
)
headers = {}
for p in (ROOT / "include").rglob("*.h"):
    headers.setdefault(p.name, []).append(p)


def closure(f):
    seen, todo, out = set(), [ROOT / f], set()
    while todo:
        p = todo.pop()
        if p in seen or not p.exists():
            continue
        seen.add(p)
        for inc in INCLUDE.findall(p.read_text(encoding="utf-8", errors="replace")):
            base = inc.replace("\\", "/").split("/")[-1]
            if base in BLOCKERS:
                out.add(base)
            cand = ROOT / "include" / inc
            if cand.exists():
                todo.append(cand)
            else:
                todo.extend(headers.get(base, []))
    return out


now = {
    json.loads(line)["file"]: json.loads(line)
    for line in open(sys.argv[1], encoding="utf-8")
}
base = {
    json.loads(line)["file"]: json.loads(line)
    for line in open(sys.argv[2], encoding="utf-8")
}
worse = [f for f, r in now.items() if not apply.no_worse(r, base.get(f))]
n = 0
for f in sorted(worse):
    b = closure(f)
    n += bool(b)
    print("%-90s %s" % (f, ",".join(sorted(b)) if b else "-"))
print("worse %d, reaching a blocker %d" % (len(worse), n))
