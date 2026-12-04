"""Group the units that are worse than the baseline by their first compiler error (file + code + normalized text).
usage: python tools/bighdr/group_causes.py <baseline.jsonl> <now.jsonl> [N] [--files KEYSUBSTRING]
"""

import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import apply  # noqa: E402


def load(p):
    return {
        json.loads(line)["file"]: json.loads(line) for line in open(p, encoding="utf-8")
    }


def key(r):
    if not r.get("ok"):
        e = (r.get("error") or ["?"])[0]
        m = re.search(
            r"([\w./\\-]+\.(?:h|cpp))\(\d+\) : (?:fatal )?error (C\d+): (.*)", e
        )
        if m:
            f = m.group(1).replace("\\", "/").split("/")[-1]
            msg = re.sub(r"'[^']*'", "'X'", m.group(3))[:70]
            return "%s %s %s" % (
                f if f.endswith(".h") or "INCLUDE" in e else "<self>",
                m.group(2),
                msg,
            )
        return e[:100]
    return "compiles, worse"


def main():
    base, now = load(sys.argv[1]), load(sys.argv[2])
    n = int(sys.argv[3]) if len(sys.argv) > 3 and sys.argv[3].isdigit() else 30
    groups = collections.defaultdict(list)
    for f, r in now.items():
        if not apply.no_worse(r, base.get(f)):
            groups[key(r)].append(f)
    print("worse units:", sum(len(v) for v in groups.values()))
    for k, v in sorted(groups.items(), key=lambda kv: -len(kv[1]))[:n]:
        print("%4d  %s   e.g. %s" % (len(v), k, v[0]))
    if "--files" in sys.argv:
        sub = sys.argv[sys.argv.index("--files") + 1]
        for k, v in groups.items():
            if sub in k:
                print("\n".join(v))


if __name__ == "__main__":
    main()
