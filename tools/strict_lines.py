"""Strict check of a header change: every data member a branch adds or changes in include/ must be confirmed by the exe,
and every addressed method declaration must pass tools/method_check.py.
A member line passes when the comparison (tools/compare_subset.py or header_gen --compare, run on the branch) has, for
its class and member name, an `agrees` verdict for its offset and one for its width, and no `contradicts`. A member
the comparison has no row for, or only `header-only` / `ambiguous` rows, fails as unproven, except an `ambiguous`
(single-operand) member in a run bounded on both sides by confirmed members of the same class. Members named pad_* (an
explicit unproven extent) are exempt.
usage: python tools/strict_lines.py <compare-dir> <base> [HEAD]   exit 1 if any changed line fails"""

import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import header_spans  # noqa: E402
import method_check  # noqa: E402
from header_spans import PADRE  # noqa: E402

cdir, base = Path(sys.argv[1]), sys.argv[2]
head = sys.argv[3] if len(sys.argv) > 3 else "HEAD"
ledger = cdir / "contradictions.jsonl"
verdicts = collections.defaultdict(
    lambda: collections.defaultdict(set)
)  # (class, member) -> kind -> verdicts
with open(ledger, encoding="utf-8") as f:
    for line in f:
        r = json.loads(line)
        if r.get("member") and r.get("kind") in ("field offset", "field width"):
            verdicts[(r["class"], r["member"])][r["kind"]].add(r["verdict"])

MEMBER = re.compile(
    r"^\s*(?!return\b|typedef\b|using\b|friend\b|public\b|private\b|protected\b|enum\b|class\b|struct\b"
    r"|namespace\b|template\b|#)[\w:<>,\s\*&]+?[\s\*&](?P<name>\w+)\s*(?:\[[^\]]*\])*\s*;"
)


def lookup(cls, member):
    if (cls, member) in verdicts:
        return verdicts[(cls, member)]
    short = cls.split("::")[-1]
    for (c, m), v in verdicts.items():
        if m == member and c.split("<")[0].split("::")[-1] == short:
            return v
    return None


def status(v):
    if v is None:
        return "none"
    allv = v.get("field offset", set()) | v.get("field width", set())
    if "contradicts" in allv:
        return "contradicts"
    if "agrees" in v.get("field offset", set()) and "agrees" in v.get(
        "field width", set()
    ):
        return "agrees"
    if allv and allv <= {"ambiguous", "agrees"}:
        return "ambiguous"
    return "weak"


def bounded_ambiguous(text, all_lines, offsets):
    """line numbers of ambiguous members inside a run bounded by confirmed members, per class body"""
    members = []  # (line, class, status) in file order, data members only, pads break nothing but bound nothing
    for i, line in enumerate(all_lines, 1):
        code = line.split("//")[0]
        if "(" in code or "static" in code.split():
            continue
        m = MEMBER.match(code)
        if not m:
            continue
        cls = "::".join(header_spans.scope_at(text, offsets[i - 1]))
        if PADRE.match(code.rstrip()):
            members.append((i, cls, "pad"))
        else:
            members.append((i, cls, status(lookup(cls, m.group("name")))))
    ok = set()
    j = 0
    while j < len(members):
        if members[j][2] != "ambiguous":
            j += 1
            continue
        k = j
        while (
            k < len(members)
            and members[k][2] == "ambiguous"
            and members[k][1] == members[j][1]
        ):
            k += 1
        before = members[j - 1] if j > 0 else None
        after = members[k] if k < len(members) else None
        if (
            before
            and after
            and before[1] == after[1] == members[j][1]
            and before[2] == "agrees"
            and after[2] == "agrees"
        ):
            ok.update(x[0] for x in members[j:k])
        j = k
    return ok


fails = 0
changed = header_spans.changed_lines(base, head)
for header, lines in sorted(changed.items()):
    p = Path(header)
    if not p.exists():
        continue
    text = p.read_text(encoding="utf-8", errors="replace")
    all_lines = text.split("\n")
    offsets = [0]
    for line in all_lines:
        offsets.append(offsets[-1] + len(line) + 1)
    bounded = bounded_ambiguous(text, all_lines, offsets)
    for ln in sorted(lines):
        if not 0 < ln <= len(all_lines):
            continue
        src = all_lines[ln - 1].split("//")[0]
        if "(" in src or "static" in src.split():
            continue  # methods (method_check below) and statics
        m = MEMBER.match(src)
        if not m:
            continue
        name = m.group("name")
        if PADRE.match(src.rstrip()):
            continue  # a pad (the generator's own definition, header_spans.PADRE): an explicit unproven extent
        cls = "::".join(header_spans.scope_at(text, offsets[ln - 1]))
        v = lookup(cls, name)
        if v is None:
            problem = "no exe fact for this member (unproven)"
        elif "contradicts" in v.get("field offset", set()) | v.get(
            "field width", set()
        ):
            problem = "the exe contradicts it: %s" % dict(
                (k, sorted(x)) for k, x in v.items()
            )
        elif "agrees" not in v.get("field offset", set()) or "agrees" not in v.get(
            "field width", set()
        ):
            if ln in bounded:
                problem = ""  # single-operand facts between two confirmed members: the layout is exact
            else:
                problem = "not confirmed: %s" % dict(
                    (k, sorted(x)) for k, x in v.items()
                )
        else:
            problem = ""
        fails += bool(problem)
        print(
            "%s %s:%d %s::%s %s"
            % ("FAIL" if problem else "PASS", header, ln, cls, name, problem)
        )
mfails = sum(
    method_check.check(h, sorted(ls)) for h, ls in changed.items() if Path(h).exists()
)
print("%d member lines and %d method declarations fail" % (fails, mfails))
sys.exit(1 if fails or mfails else 0)
