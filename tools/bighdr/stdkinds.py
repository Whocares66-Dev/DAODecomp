"""What the namespace std blocks define, per tree (src or include): classes named in each block, counted.

usage: python tools/bighdr/stdkinds.py include|src
"""

import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from inventory import blocks, std_files, ROOT  # noqa: E402


def main():
    tree = sys.argv[1]
    kinds, ex = collections.Counter(), {}
    classes = collections.Counter()
    for f in std_files():
        if not f.startswith(tree + "/"):
            continue
        t = (ROOT / f).read_bytes().decode("utf-8", "replace")
        for _, _, b in blocks(t):
            names = sorted(
                set(
                    re.findall(
                        r"\b(?:class|struct)\s+(\w+)\s*(?:<[^>{;]*>)?\s*(?::[^{;]*)?\{",
                        b,
                    )
                )
            )
            fns = "template<>" in b.replace(" ", "")
            key = ",".join(names) or ("specializations" if fns else "other")
            kinds[key] += 1
            ex.setdefault(key, f)
            for n in names:
                classes[n] += 1
    for k, v in kinds.most_common(40):
        print(v, k, "|", ex[k])
    print("--- classes defined:", dict(classes.most_common(30)))


if __name__ == "__main__":
    main()
