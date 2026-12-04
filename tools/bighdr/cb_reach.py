"""The units a set of headers reaches (transitive includers among src/*.cpp, class files included), for the central
blockers' baselines and gates.
usage: python tools/bighdr/cb_reach.py <out.txt> <header>...   (headers as include/...)
"""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from group_units import includer_index, reach  # noqa: E402


def main():
    out, heads = sys.argv[1], sys.argv[2:]
    units = sorted(reach(heads, includer_index()))
    Path(out).parent.mkdir(parents=True, exist_ok=True)
    Path(out).write_text("\n".join(units) + "\n", encoding="utf-8")
    print("units:", len(units))


if __name__ == "__main__":
    main()
