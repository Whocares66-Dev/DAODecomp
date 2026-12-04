"""Contradictions between include/ headers and the exe, from a header_gen --compare run.
usage: python header_triage.py <compare-dir> [out.tsv]
Prints per-kind counts, the headers with most contradictions, and writes one row per (header, class, kind, subject):
header, class, kind, subject, header value, exe value, including units, first evidence."""

import collections
import json
import sys
from pathlib import Path

d = Path(sys.argv[1])
out = Path(sys.argv[2]) if len(sys.argv) > 2 else d / "include-contradictions.tsv"
src = d / "contradicts-only.jsonl"
if not src.exists():
    src = d / "contradictions.jsonl"
rows = {}
kinds = collections.Counter()
per_header = collections.Counter()
impact = collections.Counter()
allc = 0
with open(src, encoding="utf-8") as f:
    for line in f:
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get("verdict") != "contradicts":
            continue
        allc += 1
        h = (r.get("declaration_file") or r.get("header") or "").replace("\\", "/")
        if not h.startswith("include/"):
            continue
        key = (h, r.get("class"), r.get("kind"), str(r.get("subject")))
        if key in rows:
            continue
        ev = r.get("evidence") or []
        if isinstance(ev, dict):
            ev = [str(x) for x in ev.values()]
        elif isinstance(ev, str):
            ev = [ev]
        rows[key] = (
            r.get("header_value"),
            r.get("exe_value"),
            r.get("including_units") or 0,
            ev[0] if ev else "",
        )
        kinds[r.get("kind")] += 1
        per_header[h] += 1
        impact[h] = max(impact[h], r.get("including_units") or 0)
print(
    "contradictions in the run: %d; in include/ headers: %d (distinct), in %d headers"
    % (allc, len(rows), len(per_header))
)
for k, v in kinds.most_common():
    print("  %6d  %s" % (v, k))
print("headers with most contradictions (max including units):")
for h, v in per_header.most_common(25):
    print("  %5d  %5d units  %s" % (v, impact[h], h))
with open(out, "w", encoding="utf-8") as f:
    for (h, c, k, s), (hv, ev, units, wit) in sorted(
        rows.items(), key=lambda x: (-x[1][2], x[0])
    ):
        f.write("\t".join(map(str, (h, c, k, s, hv, ev, units, wit))) + "\n")
print("written", out)
