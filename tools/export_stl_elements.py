"""usage: python tools/export_stl_elements.py        writes dev/stl-element-classes.tsv

For addr-lib-agent's stlmatch: element classes of the still-unmatched STL functions, with their size and the inline
special members our matched files declare for them (constructor, destructor, copy constructor, operator=)."""

import collections
import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, "tools")
import daodb  # noqa: E402
import next as nx  # noqa: E402

REPO = Path(".")
done = set(nx.matched()) | set(nx.library_covered())
t = daodb.table()


def args_of(name):
    """Top-level template arguments in a name, flattened through nested templates."""
    out, depth, cur = [], 0, ""
    for ch in name:
        if ch == "<":
            depth += 1
            if depth == 1:
                cur = ""
                continue
        elif ch == ">":
            depth -= 1
            if depth == 0:
                out.append(cur)
                cur = ""
                continue
        if depth >= 1:
            if ch == "," and depth == 1:
                out.append(cur)
                cur = ""
            else:
                cur += ch
    flat = []
    for a in out:
        flat += re.findall(r"[A-Za-z_][\w:]*", a)
    return flat


SKIP = {
    "std",
    "stdext",
    "allocator",
    "less",
    "char_traits",
    "basic_string",
    "wstring",
    "string",
    "pair",
    "const",
    "unsigned",
    "int",
    "char",
    "short",
    "long",
    "float",
    "double",
    "bool",
    "wchar_t",
    "void",
    "_Tmap_traits",
    "_Tset_traits",
    "hash_compare",
    "random_access_iterator_tag",
    "forward_iterator_tag",
    "bidirectional_iterator_tag",
    "_Nonscalar_ptr_iterator_tag",
    "_Scalar_ptr_iterator_tag",
    "_Range_checked_iterator_tag",
    "_Vector_iterator",
    "_Vector_const_iterator",
    "T",
}
uses = collections.Counter()
for a, r in t.items():
    if (
        r.get("kind") != "function"
        or a in done
        or not daodb.subsystem(a).startswith("ThirdParty:STL")
    ):
        continue
    for cls in set(args_of(r.get("name") or "")):
        short = cls.split("::")[-1]
        if short not in SKIP and not short.startswith("_"):
            uses[cls] += 1

sizes = {}
with open("dev/proven-class-sizes.tsv", encoding="utf-8") as f:
    for row in csv.reader(f, delimiter="\t"):
        if len(row) >= 2 and row[1].strip().isdigit():
            sizes.setdefault(row[0].split("::")[-1], set()).add(int(row[1]))

texts = []
for p in Path("src").rglob("*.cpp"):
    try:
        texts.append(p.read_text(encoding="utf-8", errors="replace"))
    except OSError:
        pass


def special_members(short):
    """Inline special members of class `short` across matched files: kind -> the most common body."""
    found = collections.defaultdict(collections.Counter)
    pat_cls = re.compile(r"\b(?:class|struct)\s+%s\b[^;{]*\{" % re.escape(short))
    for txt in texts:
        for m in pat_cls.finditer(txt):
            depth, i = 1, m.end()
            while i < len(txt) and depth:
                depth += {"{": 1, "}": -1}.get(txt[i], 0)
                i += 1
            body = txt[m.end() : i - 1]
            for kind, rx in (
                ("ctor", r"(?<![~\w])%s\s*\(\s*\)\s*(?::[^{]*)?\{([^{}]*)\}"),
                ("dtor", r"~%s\s*\(\s*\)\s*\{([^{}]*)\}"),
                (
                    "copy",
                    r"(?<![~\w])%s\s*\(\s*const\s+%s\s*&[^)]*\)\s*(?::[^{]*)?\{([^{}]*)\}",
                ),
                ("assign", r"operator\s*=\s*\(\s*const\s+%s\s*&[^)]*\)\s*\{([^{}]*)\}"),
            ):
                n = rx.count("%s")
                for mm in re.finditer(rx % ((re.escape(short),) * n), body):
                    found[kind][" ".join(mm.group(1).split())[:100] or "(empty)"] += 1
    return {k: v.most_common(1)[0][0] for k, v in found.items()}


rows = []
for cls, n in uses.most_common():
    short = cls.split("::")[-1]
    sm = special_members(short)
    sz = sorted(sizes.get(short, []))
    rows.append(
        (
            cls,
            n,
            ",".join(map(str, sz)) or "?",
            sm.get("ctor", ""),
            sm.get("dtor", ""),
            sm.get("copy", ""),
            sm.get("assign", ""),
        )
    )
out = Path("dev/stl-element-classes.tsv")
with out.open("w", encoding="utf-8") as f:
    f.write(
        "element_class\tunmatched_stl_functions\tsize\tinline_ctor\tinline_dtor\tinline_copy_ctor\tinline_operator_assign\n"
    )
    for r in rows:
        f.write("\t".join(str(x).replace("\t", " ") for x in r) + "\n")
print(
    len(rows),
    "element classes;",
    sum(n for _, n, *_ in rows),
    "uses by unmatched STL functions",
)
for r in rows[:15]:
    print(
        "%-45s %3d  size %-6s ctor=%s | dtor=%s"
        % (r[0][:45], r[1], r[2], r[3][:30], r[4][:30])
    )
