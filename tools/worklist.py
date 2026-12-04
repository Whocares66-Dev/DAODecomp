"""Write dev/worklist.tsv, the checklist of every function this project has to write source for, one row each:
address, name, where its source goes, decompiled (yes; stand-ins = matched but on its own copies of classes, still to
move onto the real headers; no). A NONMATCHING function (unmatched but logically equivalent, tools/nonmatching.py) is
decompiled (yes), counted apart in the summary line. tools/next.py offers the rows with where = cpp that are not
decompiled.
where:
  cpp     a function of its own in a src/ file: what agents decompile
  header  an inline definition in its class's header (a small function nothing calls, only a vftable or nothing
          references: under /Ob1 an inline function is inlined at every call, so its out-of-line copy is the
          compiler's, emitted from the header line; GetObjectType/GetKind copies)
  rename  the bytes already match; only a name the address library gives blocks filing (triage: name problem)
Compiler- and linker-produced code (thunks, deleting destructors, template and standard-library instances, the
runtime's and libraries' own object code) is not listed at all (tools/next.py's rules).
usage: python tools/worklist.py   (from a master checkout; triage records are read from the main checkout's build/)"""

import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import accept  # noqa: E402
import daodb  # noqa: E402
import next as N  # noqa: E402
import nonmatching  # noqa: E402

TRIAGE = Path(r"C:\project\DAODecomp\build\triage")
# decompiled = matched in a src/ file that defines no class of its own (AGENTS.md: headers, never stand-ins); a
# match on stand-ins still has to move onto the real headers

done, standin = set(), set()
for _p in (daodb.REPO / "src").rglob("*.cpp"):
    _t = _p.read_text(encoding="utf-8", errors="replace")
    _a = {int(m, 16) for m in re.findall(r"//\s*FUNCTION:\s*(0x[0-9A-Fa-f]+)", _t)}
    (standin if accept.standins(_t) else done).update(_a)
standin -= done
N.matched = set  # list decompiled functions too
N.CLAIMS = daodb.REPO / "build" / "no-claims"  # and claimed ones
rows = sorted(
    (addr, size, name)
    for _, addr, size, _, name in N.candidates(
        0, 10**9, from_list=False, set_asides=False
    )
)
rename = set()
for p in TRIAGE.glob("0x*.json"):
    try:
        if str(json.loads(p.read_text(encoding="utf-8")).get("reason", "")).startswith(
            "name problem"
        ):
            rename.add(int(p.stem, 16))
    except (OSError, ValueError):
        continue
image = Path(daodb.EXE).read_bytes()


def where(addr, size, name):
    if addr in rename:
        return "rename"
    if re.search(r"::(GetObjectType|GetKind)$", name) and size <= 16:
        return "header"
    f = daodb.facts(addr) or {}
    callers = [c for c in f.get("callers", []) if not c.get("external")]
    dis = f.get("disassembly", "")
    small = size <= 8 or (
        f.get("instructions") == 1
        and re.search(r"^[0-9a-f]{8}: JMP ", dis, re.I | re.M)
    )
    if small and not callers:
        return "header"
    return "cpp"


out = daodb.REPO / "dev" / "worklist.tsv"
counts = {}
with open(out, "w", encoding="utf-8", newline="\n") as fh:
    fh.write("address\tname\twhere\tdecompiled\n")
    for addr, size, name in rows:
        w = where(addr, size, name)
        d = "yes" if addr in done else ("stand-ins" if addr in standin else "no")
        counts[(w, d)] = counts.get((w, d), 0) + 1
        fh.write("0x%08X\t%s\t%s\t%s\n" % (addr, name, w, d))
left = sum(v for (w, d), v in counts.items() if d != "yes")
st = sum(v for (w, d), v in counts.items() if d == "stand-ins")
equiv = set(nonmatching.equivalent()) & {addr for addr, _, _ in rows}
print(
    "%d functions; not decompiled yet: %d (matched on stand-ins %d; not matched %d: cpp %d, header %d, rename %d); "
    "NONMATCHING (equivalent, counted decompiled) %d -> %s"
    % (
        len(rows),
        left,
        st,
        left - st,
        counts.get(("cpp", "no"), 0),
        counts.get(("header", "no"), 0),
        counts.get(("rename", "no"), 0),
        len(equiv),
        out,
    )
)
