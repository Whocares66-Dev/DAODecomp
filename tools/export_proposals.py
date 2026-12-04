"""usage: python tools/export_proposals.py        writes dev/proposed-names.tsv

Names agents propose for unnamed functions they matched (AGENTS.md, "Unnamed functions"): every
`PROPOSE: <address> <name> | <evidence>` line in the notes of a match in build/attempts.jsonl, for functions the address
library still has no name for. addr-lib-agent checks each one; the next sync renames our files to the names it takes.
"""

import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

PAT = re.compile(r"PROPOSE:\s*(0x[0-9A-Fa-f]{8})\s+(\S+)\s*\|\s*(.+)")


def main():
    t = daodb.table()
    subs = daodb.subsystems()
    best = {}
    for line in (
        (daodb.REPO / "build" / "attempts.jsonl")
        .read_text(encoding="utf-8", errors="replace")
        .splitlines()
    ):
        try:
            r = json.loads(line)
        except ValueError:
            continue
        if r.get("result") != "match":
            continue
        for m in PAT.finditer(r.get("notes") or ""):
            addr = int(m.group(1), 16)
            if addr != int(r["address"], 16):
                continue  # a proposal counts only for the function that matched
            name = m.group(2).strip()
            if re.search(
                r"(?:^|::)(?:FUN_|vfunction\d|thunk_|sub_|func_|unk_|LAB_)|_[0-9A-Fa-f]{8}$",
                name,
            ):
                continue  # a placeholder (Ghidra's FUN_/vfunctionN), not a name
            row = t.get(addr)
            if not row or row.get("name"):
                continue  # named meanwhile
            best[addr] = (
                row["id"],
                name,
                " ".join(m.group(3).split())[:400],
                r.get("model", ""),
                r.get("when", ""),
            )
    out = daodb.REPO / "dev" / "proposed-names.tsv"
    out.parent.mkdir(exist_ok=True)
    with out.open("w", encoding="utf-8") as f:
        f.write("id\taddress\tsubsystem\tproposed_name\tevidence\tmodel\twhen\n")
        for addr, (i, name, ev, model, when) in sorted(best.items()):
            sub = (subs.get(i) or ("",))[0]
            f.write(
                "%s\t0x%08X\t%s\t%s\t%s\t%s\t%s\n"
                % (i, addr, sub, name, ev.replace("\t", " "), model, when)
            )
    print("%d proposal(s) written to %s" % (len(best), out.relative_to(daodb.REPO)))


if __name__ == "__main__":
    main()
