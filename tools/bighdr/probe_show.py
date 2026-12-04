"""Show hdr_probe's worse units for some headers, with their first error, and flag the ones blocked by headers outside
the group (LocString.h / StdWString.h, CTlkTable.h, Messages/Private/MemberFunctionMessageHandler.h).
usage: python tools/bighdr/probe_show.py <probe.jsonl> [header-substring]
"""

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BLOCKERS = (
    "LocString.h",
    "StdWString.h",
    "CTlkTable.h",
    "MemberFunctionMessageHandler.h",
)
sub = sys.argv[2] if len(sys.argv) > 2 else ""
for line in open(sys.argv[1], encoding="utf-8"):
    r = json.loads(line)
    if sub not in r["header"] or "worse" not in r:
        continue
    blocked = 0
    lines = []
    for u, e in r["worse"].items():
        t = (ROOT / u).read_text(encoding="utf-8", errors="replace")
        b = [x for x in BLOCKERS if x in t]
        blocked += bool(b)
        lines.append(
            "   %s %s\n      %s" % ("[blocked: %s]" % ",".join(b) if b else "", u, e)
        )
    print(
        "%s: worse %d, of which include a blocker directly: %d"
        % (r["header"], len(r["worse"]), blocked)
    )
    if sub:
        print("\n".join(lines))
