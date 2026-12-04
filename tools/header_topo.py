#!/usr/bin/env python3
"""Topological dependency graph, SCCs, and stand-in poison-pill audit for include/.

Scans every header under include/, resolves local #include edges, computes Tarjan SCCs
and bottom-up topological tiers (Tier 0 = leaves with no local header deps), and flags
stand-in poison pills (`namespace std`, `#define std/wstring/...`, duplicate class
definitions across include/, Legacy/ transitional headers).

Usage:
    python tools/header_topo.py                     # summary + poison-pill tiers
    python tools/header_topo.py --poison            # list every poison-pill header in bottom-up order
    python tools/header_topo.py --tier 0            # list headers in a specific tier
    python tools/header_topo.py --header ECBase/ECString.h   # show deps & reach of one header
    python tools/header_topo.py --json out.json     # write full graph and metrics as JSON
"""

import argparse
import collections
import json
import os
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import header_spans  # noqa: E402

INC_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)
NS_STD_RE = re.compile(r"\bnamespace\s+std\b")
DEF_STD_RE = re.compile(
    r"^\s*#\s*define\s+(?:std|wstring|string|vector|list|map|pair|hash_map)\b", re.M
)


def has_std_standin(raw_text, clean_text):
    """True if the header defines a stand-in type in namespace std/stdext (not merely explicit template<> member specializations)."""
    for name, _, _ in header_spans.class_spans(raw_text):
        if name.startswith(("std::", "stdext::")):
            return True
    # Also flag forward-declaring internal VC8 std types inside namespace std { class ...; }
    for m in re.finditer(r"\bnamespace\s+std(?:ext)?\s*\{", clean_text):
        # Extract balanced block
        d, i = 1, m.end()
        while i < len(clean_text) and d > 0:
            if clean_text[i] == "{":
                d += 1
            elif clean_text[i] == "}":
                d -= 1
            i += 1
        body = clean_text[m.end() : i - 1]
        # Strip valid explicit template<> function/method specializations (ending in ';', no class/struct body)
        rem = re.sub(r"template\s*<\s*>\s*[^;{}]+;", "", body).strip()
        if rem:
            return True
    return False


def strip_comments(text):
    return re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)


def resolve_include(inc_root, from_rel, target, by_base, header_set):
    norm = target.replace("\\", "/")
    if os.path.isabs(norm) or ":" in norm:
        return None
    # Relative to including header first
    rel_cand = (Path(from_rel).parent / norm).as_posix()
    rel_parts = os.path.normpath(rel_cand).replace("\\", "/")
    if rel_parts in header_set:
        return rel_parts
    # Relative to include/ root
    root_norm = os.path.normpath(norm).replace("\\", "/")
    if root_norm in header_set:
        return root_norm
    # Fallback by unique basename
    cands = by_base.get(os.path.basename(norm), [])
    if len(cands) == 1:
        return cands[0]
    return None


def tarjan_scc(nodes, edges):
    """Returns SCCs in reverse topological order (sinks / leaves first)."""
    index = 0
    indices = {}
    lowlink = {}
    stack = []
    on_stack = set()
    sccs = []

    sys.setrecursionlimit(max(sys.getrecursionlimit(), len(nodes) * 4 + 1000))

    def strongconnect(v):
        nonlocal index
        indices[v] = lowlink[v] = index
        index += 1
        stack.append(v)
        on_stack.add(v)
        for w in edges.get(v, ()):
            if w not in indices:
                strongconnect(w)
                lowlink[v] = min(lowlink[v], lowlink[w])
            elif w in on_stack:
                lowlink[v] = min(lowlink[v], indices[w])
        if lowlink[v] == indices[v]:
            comp = []
            while True:
                w = stack.pop()
                on_stack.remove(w)
                comp.append(w)
                if w == v:
                    break
            sccs.append(sorted(comp))

    for n in sorted(nodes):
        if n not in indices:
            strongconnect(n)
    return sccs


def analyze(repo):
    inc_root = repo / "include"
    headers = sorted(p.relative_to(inc_root).as_posix() for p in inc_root.rglob("*.h"))
    header_set = set(headers)
    by_base = collections.defaultdict(list)
    for h in headers:
        by_base[os.path.basename(h)].append(h)

    edges = {}
    rdeps = collections.defaultdict(set)
    defs_by_hdr = {}
    class_owners = collections.defaultdict(list)
    poison = {}

    for h in headers:
        raw = (inc_root / h).read_text(encoding="utf-8", errors="replace")
        clean = strip_comments(raw)
        deps = set()
        for inc in INC_RE.findall(clean):
            tgt = resolve_include(inc_root, h, inc, by_base, header_set)
            if tgt and tgt != h:
                deps.add(tgt)
        edges[h] = sorted(deps)
        for d in deps:
            rdeps[d].add(h)

        classes = sorted({n for n, _, _ in header_spans.class_spans(raw)})
        defs_by_hdr[h] = classes
        for c in classes:
            class_owners[c].append(h)

        flags = []
        if has_std_standin(raw, clean):
            flags.append("namespace_std")
        if DEF_STD_RE.search(clean):
            flags.append("define_std")
        if h.startswith("Legacy/"):
            flags.append("legacy_standin")
        poison[h] = flags

    # Mark duplicate definitions (non-canonical copies)
    dups = {c: sorted(set(hs)) for c, hs in class_owners.items() if len(set(hs)) > 1}
    for c, hs in dups.items():
        short = c.split("::")[-1]
        canon = next(
            (h for h in hs if Path(h).stem == short and not h.startswith("Legacy/")),
            None,
        )
        for h in hs:
            if h != canon:
                if "dup_class" not in poison[h]:
                    poison[h].append("dup_class")

    sccs = tarjan_scc(headers, edges)
    scc_of = {h: i for i, comp in enumerate(sccs) for h in comp}
    tier_of_scc = {}
    for i, comp in enumerate(sccs):
        dep_tiers = [
            tier_of_scc[scc_of[d]] for h in comp for d in edges[h] if scc_of[d] != i
        ]
        tier_of_scc[i] = (max(dep_tiers) + 1) if dep_tiers else 0

    tier_of = {h: tier_of_scc[scc_of[h]] for h in headers}

    # Count direct src/ includers per header
    src_includers = collections.defaultdict(set)
    src_root = repo / "src"
    if src_root.is_dir():
        for p in src_root.rglob("*.cpp"):
            rel = p.relative_to(repo).as_posix()
            txt = p.read_text(encoding="utf-8", errors="replace")
            for inc in INC_RE.findall(txt):
                tgt = resolve_include(inc_root, "", inc, by_base, header_set)
                if tgt:
                    src_includers[tgt].add(rel)

    def transitive_src_reach(h):
        seen = {h}
        stack = [h]
        srcs = set()
        while stack:
            cur = stack.pop()
            srcs |= src_includers.get(cur, set())
            for parent in rdeps.get(cur, ()):
                if parent not in seen:
                    seen.add(parent)
                    stack.append(parent)
        return len(srcs), len(seen) - 1

    return dict(
        headers=headers,
        edges=edges,
        rdeps={k: sorted(v) for k, v in rdeps.items()},
        sccs=sccs,
        tier_of=tier_of,
        poison=poison,
        dups=dups,
        defs_by_hdr=defs_by_hdr,
        src_includers={k: len(v) for k, v in src_includers.items()},
        reach=transitive_src_reach,
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--repo", default=".", help="repository root")
    ap.add_argument(
        "--poison",
        action="store_true",
        help="list all poison-pill headers in topological order",
    )
    ap.add_argument(
        "--tier", type=int, default=None, help="list headers in this topological tier"
    )
    ap.add_argument(
        "--header", default=None, help="inspect one header (relative to include/)"
    )
    ap.add_argument("--json", default=None, help="write full analysis JSON to path")
    args = ap.parse_args()

    repo = Path(args.repo).resolve()
    data = analyze(repo)
    headers = data["headers"]
    tier_of = data["tier_of"]
    poison = data["poison"]
    sccs = data["sccs"]

    if args.json:
        out = dict(
            total_headers=len(headers),
            max_tier=max(tier_of.values()) if tier_of else 0,
            cyclic_sccs=[c for c in sccs if len(c) > 1],
            tiers={
                str(t): sorted(h for h, v in tier_of.items() if v == t)
                for t in sorted(set(tier_of.values()))
            },
            poison={h: flags for h, flags in sorted(poison.items()) if flags},
            duplicate_classes=data["dups"],
        )
        Path(args.json).write_text(json.dumps(out, indent=2), encoding="utf-8")
        print("wrote", args.json)
        return 0

    if args.header:
        h = args.header.replace("\\", "/")
        if h.startswith("include/"):
            h = h[len("include/") :]
        if h not in tier_of:
            print("header not found:", h)
            return 1
        src_n, hdr_n = data["reach"](h)
        print("Header: %s" % h)
        print("  tier: %d" % tier_of[h])
        print("  poison flags: %s" % (", ".join(poison[h]) or "CLEAN"))
        print(
            "  local deps (%d): %s"
            % (len(data["edges"][h]), ", ".join(data["edges"][h]) or "(none)")
        )
        print(
            "  direct header rdeps: %d; transitive header rdeps: %d; transitive src reach: %d"
            % (len(data["rdeps"].get(h, ())), hdr_n, src_n)
        )
        print(
            "  classes defined (%d): %s"
            % (len(data["defs_by_hdr"][h]), ", ".join(data["defs_by_hdr"][h]))
        )
        poison_deps = [d for d in data["edges"][h] if poison[d]]
        if poison_deps:
            print("  POISON DEPS (fix first): %s" % ", ".join(poison_deps))
        return 0

    if args.tier is not None:
        hs = sorted(h for h, t in tier_of.items() if t == args.tier)
        print("Tier %d (%d headers):" % (args.tier, len(hs)))
        for h in hs:
            src_n, hdr_n = data["reach"](h)
            pf = ",".join(poison[h]) if poison[h] else "clean"
            print("  %-55s src=%4d hdr=%3d  [%s]" % (h, src_n, hdr_n, pf))
        return 0

    if args.poison:
        ph = [
            h
            for h in headers
            if any(
                f in poison[h]
                for f in ("namespace_std", "define_std", "legacy_standin")
            )
        ]
        ph.sort(key=lambda h: (tier_of[h], -data["reach"](h)[0], h))
        print(
            "Poison-pill headers (namespace_std / define_std / legacy_standin): %d"
            % len(ph)
        )
        for h in ph:
            src_n, hdr_n = data["reach"](h)
            pdeps = [
                d
                for d in data["edges"][h]
                if any(
                    f in poison[d]
                    for f in ("namespace_std", "define_std", "legacy_standin")
                )
            ]
            ready = "READY" if not pdeps else "waits:" + ",".join(pdeps[:2])
            print(
                "  T%-2d %-50s src=%4d hdr=%3d  %-24s %s"
                % (tier_of[h], h, src_n, hdr_n, ",".join(poison[h]), ready)
            )
        return 0

    # Default summary
    by_tier = collections.Counter(tier_of.values())
    cycles = [c for c in sccs if len(c) > 1]
    n_ns = sum(1 for f in poison.values() if "namespace_std" in f)
    n_def = sum(1 for f in poison.values() if "define_std" in f)
    n_leg = sum(1 for f in poison.values() if "legacy_standin" in f)
    n_dup = sum(1 for f in poison.values() if "dup_class" in f)
    print(
        "include/ topology: %d headers, %d tiers (0..%d), %d cyclic SCCs"
        % (len(headers), len(by_tier), max(by_tier) if by_tier else 0, len(cycles))
    )
    for t in sorted(by_tier):
        tp = sum(
            1
            for h, v in tier_of.items()
            if v == t
            and any(
                x in poison[h]
                for x in ("namespace_std", "define_std", "legacy_standin")
            )
        )
        print(
            "  Tier %2d: %4d headers (%2d std/legacy poison pills)"
            % (t, by_tier[t], tp)
        )
    print(
        "Poison summary: namespace_std=%d, define_std=%d, legacy=%d, non-canonical dup_class=%d (across %d duplicated class names)"
        % (n_ns, n_def, n_leg, n_dup, len(data["dups"]))
    )
    if cycles:
        print("Cyclic SCCs:")
        for c in cycles[:10]:
            print("  cycle (%d): %s" % (len(c), ", ".join(c)))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
