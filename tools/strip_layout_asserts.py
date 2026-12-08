"""Remove the layout-assert typedefs (`typedef char X[cond ? 1 : -1];`) from the project's headers and sources.

The original source had none: each one is two declarations VC8 counts (dev/linking.md section 2, declaration-count
ties). Layouts are proven by comparing every function with the exe and recorded as `// +0xNN` comments on members.

Removes every assert statement (one line or wrapped over several, at namespace, class or block scope) in the tracked
*.h / *.hpp / *.inl / *.cpp / *.c files, except src/ThirdParty_* and include/gfx. Also removes a blank line or a
comment about the checks left orphaned directly above a removed block. Line endings are kept. Idempotent.

    python tools/strip_layout_asserts.py            # report what would go
    python tools/strip_layout_asserts.py --apply    # remove
    python tools/strip_layout_asserts.py --apply FILE...
"""

import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
EXTS = (".h", ".hpp", ".inl", ".cpp", ".c")
START = re.compile(r"^\s*typedef\s+char\b")
ASSERT = re.compile(
    r"^\s*typedef\s+char\s+\w+\s*\[.*\?\s*1\s*:\s*-1\s*\]\s*;\s*(?://.*)?$", re.S
)
# a comment line about the checks themselves (left alone otherwise)
CHECK_COMMENT = re.compile(
    r"^\s*//.*\b(layout|compile[- ]time|static|size|offset)\s*(checks?|asserts?|assertions?|proofs?)\b"
    r"|^\s*// size check left out:",
    re.I,
)
COMMENT = re.compile(r"^\s*//")


def skipped(rel):
    parts = rel.split("/")
    return rel.startswith("include/gfx/") or any(
        p.startswith("ThirdParty_") for p in parts[:2]
    )


def tracked():
    out = subprocess.run(
        ["git", "ls-files"], cwd=REPO, capture_output=True, text=True, check=True
    ).stdout
    return [
        r
        for r in out.splitlines()
        if r.lower().endswith(EXTS) and r.startswith(("include/", "src/"))
    ]


def body(line):
    return line.rstrip("\r\n")


def find_asserts(lines):
    """[(first, last)] line indices of every assert statement (one line or wrapped)."""
    found = []
    i = 0
    while i < len(lines):
        ln = body(lines[i])
        if START.match(ln) and not ln.rstrip().endswith("\\"):
            j = i
            stmt = ln
            while ";" not in body(lines[j]) and j + 1 < len(lines) and j - i < 6:
                j += 1
                stmt += "\n" + body(lines[j])
            if ASSERT.match(stmt) and stmt.count("[") == stmt.count("]"):
                found.append((i, j))
                i = j + 1
                continue
        i += 1
    return found


def drop_orphan_blank_above(lines, keep, a, b):
    """Drop the blank line directly above removed lines a..b when the removal left it orphaned: the next kept line
    is blank, closes a scope (`}`, `#endif`) or is the end of the file."""
    p = a - 1
    nxt = b + 1
    while nxt < len(lines) and not keep[nxt]:
        nxt += 1
    after = body(lines[nxt]).strip() if nxt < len(lines) else ""
    if (
        p >= 0
        and keep[p]
        and not body(lines[p]).strip()
        and (nxt >= len(lines) or not after or after.startswith(("}", "#endif")))
    ):
        keep[p] = False


def strip(text, orphan=None):
    """(new text, [(first line no, line count, assert count)] per removed block, keep flags, lines, names the
    removed asserts referred to). orphan(name) says whether a `typedef T name;` alias the asserts used is now
    unreferenced anywhere (pass 2 of main(); None: aliases stay)."""
    lines = text.splitlines(keepends=True)
    keep = [True] * len(lines)
    found = find_asserts(lines)
    # group consecutive asserts (nothing between them) into blocks
    blocks = []
    for a, b in found:
        if blocks and blocks[-1][1] == a - 1:
            blocks[-1][1] = b
            blocks[-1][2] += 1
        else:
            blocks.append([a, b, 1])
    removed = []
    referred = set()
    for a, b, nstmt in blocks:
        for k in range(a, b + 1):
            keep[k] = False
        stmt = "".join(lines[a : b + 1])
        referred.update(re.findall(r"\b[A-Za-z_]\w*\b", stmt))
        # an orphaned comment about the checks directly above: the whole comment run directly above, when its first
        # line is about the checks
        p = a - 1
        q = p
        while q >= 0 and keep[q] and COMMENT.match(body(lines[q])):
            q -= 1
        top = a
        if q < p and CHECK_COMMENT.match(body(lines[q + 1])):
            for k in range(q + 1, p + 1):
                keep[k] = False
            top = q + 1
        drop_orphan_blank_above(lines, keep, top, b)
        removed.append((a + 1, b - a + 1, nstmt))
    if removed and orphan is not None:
        drop_orphaned_aliases(lines, keep, referred, orphan)
    new = "".join(line for line, k in zip(lines, keep, strict=True) if k)
    return new, removed, keep, lines, referred


ALIAS = re.compile(r"^\s*typedef\s+[^;]+?\s+(\w+)\s*;\s*$")


def drop_orphaned_aliases(lines, keep, referred, orphan):
    """The `typedef T Name;` aliases only the removed asserts used (no comment of their own directly above), and an
    anonymous namespace they leave empty (with one blank line above it when a blank line follows)."""
    for i in [i for i, k in enumerate(keep) if k]:
        m = ALIAS.match(body(lines[i]))
        if (
            m
            and m.group(1) in referred
            and orphan(m.group(1))
            and not (i > 0 and keep[i - 1] and COMMENT.match(body(lines[i - 1])))
        ):
            keep[i] = False
            drop_orphan_blank_above(lines, keep, i, i)
    live = [i for i, k in enumerate(keep) if k]
    t = 0
    while t < len(live):
        s = body(lines[live[t]]).strip()
        u = None
        if (
            s == "namespace"
            and t + 1 < len(live)
            and body(lines[live[t + 1]]).strip() == "{"
        ):
            u = t + 2
        elif s == "namespace {":
            u = t + 1
        if u is not None:
            while u < len(live) and not body(lines[live[u]]).strip():
                u += 1
            if (
                u < len(live)
                and re.match(r"^\}\s*(//.*)?$", body(lines[live[u]]).strip())
                and any(not keep[k] for k in range(live[t], live[u]))
            ):
                for k in live[t : u + 1]:
                    keep[k] = False
                nxt = live[u + 1] if u + 1 < len(live) else None
                if (
                    t > 0
                    and not body(lines[live[t - 1]]).strip()
                    and (nxt is None or not body(lines[nxt]).strip())
                ):
                    keep[live[t - 1]] = False
                t = u + 1
                continue
        t += 1


def scope_of(lines, idx):
    """'class' when the line sits inside a class/struct/union body, else 'namespace' (or 'block')."""
    depth = []
    text = "".join(lines[:idx])
    text = re.sub(r"//[^\n]*", "", text)
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)
    text = re.sub(r"'(?:\\.|[^'\\\n])*'", "''", text)
    last = 0
    for m in re.finditer(r"[{}]", text):
        if m.group() == "{":
            head = text[last : m.start()]
            seg = head[max(head.rfind(";"), head.rfind("}"), head.rfind("{")) + 1 :]
            if re.search(r"\b(class|struct|union)\b[^()]*$", seg) and not re.search(
                r"\benum\b", seg
            ):
                depth.append("class")
            elif re.search(r"\bnamespace\b", seg) or re.search(r'extern\s*""\s*$', seg):
                depth.append("namespace")
            else:
                depth.append("block")
        else:
            if depth:
                depth.pop()
        last = m.end()
    return depth[-1] if depth else "namespace"


def identifiers(text):
    return re.findall(r"\b[A-Za-z_]\w*\b", text)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    apply = "--apply" in sys.argv
    every = tracked()
    rels = (
        [Path(a).resolve().relative_to(REPO).as_posix() for a in args]
        if args
        else every
    )
    # pass 1: the tree without the asserts, to count who still names an alias the asserts used
    counts = {}
    texts = {}
    for rel in every:
        text = (REPO / rel).read_bytes().decode("utf-8", "replace")
        if not skipped(rel):
            texts[rel] = text
            text = strip(text)[0]
        for name in identifiers(text):
            counts[name] = counts.get(name, 0) + 1
    stats = {}
    files = 0
    for rel in rels:
        if skipped(rel):
            continue
        path = REPO / rel
        text = texts.get(rel) or path.read_bytes().decode("utf-8")
        # an alias is orphaned when this file names it once (its typedef) and, for a header, no other file names it
        local = {}
        for name in identifiers(strip(text)[0]):
            local[name] = local.get(name, 0) + 1
        source = rel.endswith((".cpp", ".c"))
        new, removed, keep, lines, _ = strip(
            text,
            lambda n, local=local, source=source: (
                local.get(n, 0) == 1 and (source or counts.get(n, 0) == 1)
            ),
        )
        if not removed:
            continue
        files += 1
        kind = "cpp" if rel.endswith((".cpp", ".c")) else "header"
        dropped = sum(1 for k in keep if not k)
        n_assert = 0
        for first, count, nstmt in removed:
            sc = scope_of(lines, first - 1)
            st = stats.setdefault((kind, sc), [0, 0, 0])
            st[0] += 1  # blocks
            st[1] += nstmt  # assert statements
            st[2] += count  # physical lines
            n_assert += count
        stats.setdefault((kind, "extra"), [0, 0, 0])[2] += dropped - n_assert
        stats.setdefault(("all", "files"), [0, 0, 0])[1 if kind == "cpp" else 0] += 1
        if apply:
            path.write_bytes(new.encode("utf-8"))
    fs = stats.pop(("all", "files"), [0, 0, 0])
    total = sum(v[1] for k, v in stats.items() if k[1] != "extra")
    for (kind, sc), (blocks, nstmt, nlines) in sorted(stats.items()):
        if sc == "extra":
            print(
                "%-6s other lines (orphaned blank/comment lines, assert-only aliases, emptied namespaces): %d"
                % (kind, nlines)
            )
        else:
            print(
                "%-6s %-9s blocks %5d  asserts %5d  lines %5d"
                % (kind, sc, blocks, nstmt, nlines)
            )
    print(
        "%s: %d asserts in %d files (%d headers, %d sources)"
        % ("removed" if apply else "would remove", total, files, fs[0], fs[1])
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
