"""Show a measurement file's per-function results for some units.
usage: python tools/bighdr/base_show.py <results.jsonl> <unit>...
"""

import json
import sys

rows = {}
for line in open(sys.argv[1], encoding="utf-8"):
    r = json.loads(line)
    rows[r["file"]] = r
for f in sys.argv[2:]:
    r = rows.get(f)
    if r is None:
        print(f, "not measured")
        continue
    if not r.get("ok"):
        print(f, "does not compile:", (r.get("error") or [""])[:1])
        continue
    print(
        f,
        [
            (x["address"], "MATCH" if x["match"] else "score %s" % x["score"])
            for x in r["functions"]
        ],
    )
