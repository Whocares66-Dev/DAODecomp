"""Switch a list of headers to the real string type with destandin, all at once (the variant per header given, or ec,
then std, the first that applies). Reports what it did per header; changes the files in place.

usage: python tools/bighdr/group_switch.py <headers.txt> [variant]
"""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import destandin  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]


def main():
    heads = [
        line.strip() for line in open(sys.argv[1], encoding="utf-8") if line.strip()
    ]
    order = [sys.argv[2]] if len(sys.argv) > 2 else ["ec", "std"]
    for h in heads:
        p = ROOT / h
        text = p.read_bytes().decode("utf-8", "surrogateescape")
        done = None
        for v in order:
            new, note = destandin.transform(text, v)
            if new is not None:
                p.write_bytes(new.encode("utf-8", "surrogateescape"))
                done = (v, note)
                break
        print("%-45s %s" % (h, done if done else "unchanged: " + str(note)))


if __name__ == "__main__":
    main()
