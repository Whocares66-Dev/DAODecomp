"""For each header: switch it alone (destandin ec, else std), measure its reach against the baseline, restore it.
Writes one JSON row per header: the worse units with their first error. Changes nothing permanently.

usage: python tools/bighdr/hdr_probe.py <headers.txt> <baseline.jsonl> <out.jsonl> [threads]
"""

import json
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import apply  # noqa: E402
import destandin  # noqa: E402
from group_units import includer_index, reach  # noqa: E402
from measure import check  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def main():
    heads = [
        line.strip() for line in open(sys.argv[1], encoding="utf-8") if line.strip()
    ]
    base = {
        json.loads(line)["file"]: json.loads(line)
        for line in open(sys.argv[2], encoding="utf-8")
    }
    threads = int(sys.argv[4]) if len(sys.argv) > 4 else 16
    idx = includer_index()
    with open(sys.argv[3], "w", encoding="utf-8") as fo:
        for h in sorted(heads, key=lambda h: len(reach([h], idx))):
            p = ROOT / h
            orig = p.read_bytes()
            text = orig.decode("utf-8", "surrogateescape")
            row = {"header": h}
            for v in ("ec", "std"):
                new, note = destandin.transform(text, v)
                if new is not None:
                    row["variant"], row["note"] = v, note
                    break
            else:
                row["skip"] = note
                fo.write(json.dumps(row) + "\n")
                print(h, "skip:", note, flush=True)
                continue
            p.write_bytes(new.encode("utf-8", "surrogateescape"))
            units = sorted(reach([h], idx))
            try:
                with ThreadPoolExecutor(threads) as ex:
                    res = dict(
                        zip(
                            units,
                            ex.map(lambda u: check(str(ROOT), u), units),
                            strict=True,
                        )
                    )
            finally:
                p.write_bytes(orig)
            worse = {
                u: (res[u].get("error") or ["compiles, worse"])[0][:220]
                for u in units
                if not apply.no_worse(res[u], base.get(u))
            }
            gained = sum(
                sum(f["match"] for f in res[u]["functions"]) if res[u].get("ok") else 0
                for u in units
            ) - sum(
                sum(f["match"] for f in base[u]["functions"])
                if base.get(u, {}).get("ok")
                else 0
                for u in units
            )
            row.update(units=len(units), worse=worse, gained=gained)
            fo.write(json.dumps(row) + "\n")
            fo.flush()
            print(
                "%-45s units %4d worse %4d gained %+d"
                % (h, len(units), len(worse), gained),
                flush=True,
            )


if __name__ == "__main__":
    main()
