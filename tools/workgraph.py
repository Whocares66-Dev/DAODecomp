"""The work dependency graph: which shared headers still carry stand-ins, what each depends on, what it blocks, and
which are ready to be fixed next (every header they include is already clean).

Nodes are the headers in include/. A header is DIRTY when it carries stand-in machinery: a `namespace std {` block,
a #define renaming std/wstring/string/vector/allocator/ECBase/Vector4f, its own wstring/basic_string class, or a
definition of a class that another header also defines (a private copy of a shared class), or an explicit
specialization of a member of a std class template (`template <> void std::vector<int>::resize(size_type);`, with or
without a body: dev/compiler_tips.md, "Template members called out of line"; a unit that used the member before the
header fails with C2908). Third-party SDK headers (header_scopes.SDK_DIRS) are never dirty. Edges are #includes,
resolved as cl does: `<x>` from include/ only, `"x"` also next to the including header (and by unique file name).
Impact comes from the latest full check: a failing function (bytes differ, or only a name) counts against every dirty
header its unit includes, directly or transitively; a header's reach is how many src units include it transitively.

READY = dirty, and none of the headers it includes (transitively) is dirty. Ranked by blocked functions, then reach.
usage: python tools/workgraph.py <master worktree> [check.jsonl]
  -> build/out/workgraph.json and a printed summary
"""

import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import header_scopes  # noqa: E402

LEGACY = "--legacy-copies" in sys.argv

INC = re.compile(r'^[ \t]*#[ \t]*include[ \t]*[<"]([^">]+)[">]', re.M)
DIRTY = re.compile(
    r"namespace\s+std\s*\{|#\s*define\s+(std|wstring|string|vector|allocator|ECBase|Vector4f|Messages)\b"
    r"|\b(class|struct)\s+(wstring|basic_string)\b"
)
INC_DELIM = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^">]+)[">]', re.M)
# an explicit specialization of a std class template's member: `template <> ... std::X<...>::member`
STD_MEMBER_SPEC = re.compile(
    r"template\s*<\s*>[^;{}]*?\bstd::\w+\s*<[^;{}]*>\s*::\s*~?\w+[^;{}]*[;{]"
)
_COMMENTS = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)


def std_member_specs(text):
    """The std member specializations a header declares: `template <> ... std::X<...>::m`, and `template <>` inside a
    `namespace std { }` block (the decl-only block _strip_decl_only_std accepts in a .cpp is still one in a header)."""
    t = _COMMENTS.sub(" ", text)
    inside = [
        s
        for m in re.finditer(r"namespace\s+std\s*\{([^{}]*)\}", t)
        for s in re.findall(r"template\s*<\s*>[^;{}]*[;{]", m.group(1))
    ]
    return STD_MEMBER_SPEC.findall(t) + inside


CLASSDEF = re.compile(
    r"^\s*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+([A-Za-z_]\w*)\s*(?::[^;{]*)?\{",
    re.M,
)


# a `namespace std { ... }` block holding only `template<>` declarations (members the exe calls out of line, no bodies)
# or `template __declspec(noinline)` instantiations of them (the same members, defined in the calling unit)
# is the accepted form, not stand-in machinery
_STD_BLOCK = re.compile(r"namespace\s+std\s*\{([^{}]*)\}")


def _strip_decl_only_std(text):
    def keep(m):
        lines = [line.split("//")[0].strip() for line in m.group(1).splitlines()]
        joined = " ".join(line for line in lines if line)
        if not joined or not joined.endswith(";"):
            return m.group(0)
        stmts = [s.strip() for s in joined[:-1].split(";")]
        if stmts and all(
            re.match(r"^template\s*(<\s*>|__declspec\(noinline\)\s)", s) for s in stmts
        ):
            return ""
        return m.group(0)

    return _STD_BLOCK.sub(keep, text)


def legacy_copies(text):
    """The rule before 2026-11-24: any header defining a class whose own header (named after it) is another file,
    matched by short name (nested types counted too). Kept for comparison: --legacy-copies."""
    definers = defaultdict(set)
    for rel, t in text.items():
        for n in CLASSDEF.findall(t):
            definers[n].add(rel)
    own = defaultdict(set)
    for n, hs in definers.items():
        for h in hs:
            if h.rsplit("/", 1)[-1][:-2] == n:
                own[n].add(h)
    return {
        rel: sorted(
            n
            for n, hs in definers.items()
            if rel in hs and own.get(n) and rel not in own[n]
        )
        for rel in text
    }


def main(tree, check):
    tree = Path(tree).resolve()
    inc_root = tree / "include"
    headers = {p.relative_to(inc_root).as_posix(): p for p in inc_root.rglob("*.h")}
    by_base = defaultdict(list)
    for rel in headers:
        by_base[rel.rsplit("/", 1)[-1]].append(rel)
    text = {
        rel: p.read_text(encoding="utf-8", errors="replace")
        for rel, p in headers.items()
    }

    def resolve(name, here, quoted=True):
        name = name.replace("\\", "/")
        # "x": next to the including header first (include/gfx/GFxFontResource.h's "GFxFont.h" is gfx/GFxFont.h)
        cand = (here.rsplit("/", 1)[0] + "/" + name) if "/" in here else name
        if quoted and cand in headers:
            return cand
        if name in headers:
            return name
        if not quoted:  # <x>: include/ itself, then the compiler's and SDKs' directories (not ours)
            return None
        hits = by_base.get(name.rsplit("/", 1)[-1], [])
        return hits[0] if len(hits) == 1 else None

    def includes(t, here):
        return set(
            filter(None, (resolve(n, here, d == '"') for d, n in INC_DELIM.findall(t)))
        )

    deps = {rel: includes(t, rel) - {rel} for rel, t in text.items()}
    # a copy: the header defines a class another header owns (header_scopes: by qualified name, nested types only
    # by exact name, SDK headers own what they define). Where no header owns the class, it has no canonical home yet:
    # not counted here (it is the class-extraction work)
    shared_copy = header_scopes.copies(text) if not LEGACY else legacy_copies(text)
    dirty = {
        rel: not header_scopes.is_sdk(rel)
        and (
            bool(DIRTY.search(_strip_decl_only_std(t)))
            or bool(std_member_specs(t))
            or bool(shared_copy[rel])
        )
        for rel, t in text.items()
    }

    closure = {}

    def down(rel, stack=()):
        if rel in closure:
            return closure[rel]
        if rel in stack:
            return set()
        s = set()
        for d in deps[rel]:
            s |= {d} | down(d, stack + (rel,))
        closure[rel] = s
        return s

    for rel in headers:
        down(rel)

    # src units: their headers (direct + transitive) and their failing functions
    src_root = tree / "src"
    unit_hdrs = {}
    for p in src_root.rglob("*.cpp"):
        rel = p.relative_to(tree).as_posix()
        t = p.read_text(encoding="utf-8", errors="replace")
        direct = includes(t, "")
        hs = set(direct)
        for d in direct:
            hs |= closure.get(d, set())
        unit_hdrs[rel] = hs
    failing = defaultdict(int)
    if check and Path(check).exists():
        for line in open(check, encoding="utf-8"):
            row = json.loads(line)
            failing[row["file"]] = sum(1 for x in row["results"] if not x.get("match"))
    reach, blocked = defaultdict(int), defaultdict(int)
    for unit, hs in unit_hdrs.items():
        for h in hs:
            reach[h] += 1
            if dirty.get(h):
                blocked[h] += failing.get(unit, 0)

    nodes = {}
    for rel in headers:
        dirty_below = sorted(d for d in closure[rel] if dirty[d])
        nodes[rel] = dict(
            dirty=dirty[rel],
            reach=reach[rel],
            blocked_functions=blocked[rel] if dirty[rel] else 0,
            shared_class_copies=shared_copy[rel],
            std_member_specs=len(std_member_specs(text[rel])),
            depends_on_dirty=dirty_below,
            ready=dirty[rel] and not dirty_below,
        )
    # layers: a dirty header's layer is 1 + the max layer of the dirty headers below it
    layer = {}

    def lay(rel):
        if rel in layer:
            return layer[rel]
        below = [d for d in nodes[rel]["depends_on_dirty"] if d != rel]
        layer[rel] = 0
        layer[rel] = 1 + max((lay(d) for d in below), default=-1)
        return layer[rel]

    for rel, n in nodes.items():
        if n["dirty"]:
            n["layer"] = lay(rel)
    outs = [a[6:] for a in sys.argv if a.startswith("--out=")]
    out = (
        Path(outs[0])
        if outs
        else tree.parent
        / "out"
        / ("workgraph-legacy.json" if LEGACY else "workgraph.json")
    )
    out.write_text(json.dumps(nodes, indent=1, sort_keys=True), encoding="utf-8")

    d = [r for r, n in nodes.items() if n["dirty"]]
    ready = sorted(
        (r for r in d if nodes[r]["ready"]),
        key=lambda r: (-nodes[r]["blocked_functions"], -nodes[r]["reach"]),
    )
    print(
        "headers %d | dirty %d | ready now %d | layers %d"
        % (
            len(nodes),
            len(d),
            len(ready),
            1 + max((nodes[r]["layer"] for r in d), default=-1),
        )
    )
    for k in range(0, 1 + max((nodes[r]["layer"] for r in d), default=-1)):
        print(
            "  layer %d: %d headers" % (k, sum(1 for r in d if nodes[r]["layer"] == k))
        )
    print("ready, by blocked functions (then reach):")
    for r in ready[:25]:
        n = nodes[r]
        print(
            "  %-55s blocks %4d  reach %4d  std specs:%d  copies:%s"
            % (
                r,
                n["blocked_functions"],
                n["reach"],
                n["std_member_specs"],
                ",".join(n["shared_class_copies"][:4]),
            )
        )
    print("largest blockers overall (any layer):")
    for r in sorted(d, key=lambda r: -nodes[r]["blocked_functions"])[:12]:
        n = nodes[r]
        print(
            "  %-55s blocks %4d  reach %4d  layer %d  waits on %d"
            % (
                r,
                n["blocked_functions"],
                n["reach"],
                n["layer"],
                len(n["depends_on_dirty"]),
            )
        )


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    main(args[0], args[1] if len(args) > 1 else None)
