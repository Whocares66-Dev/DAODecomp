#!/usr/bin/env python3
"""Brute-force the last few bytes of a near miss, with no model: mutate the function's source, keep what scores better.

usage: python tools/permuter.py 0x00ABCDEF [--iters 400] [--seconds 600]
       python tools/permuter.py --all [--max-score 30] [--jobs 4] [--iters 300] [--limit N]

Starts from the best attempt (build/attempts/<addr>.cpp), or a file given with --file. Each step applies one random
source mutation to the function body (the code after its `// FUNCTION:` annotation): swap two adjacent statements,
flip an if/else, swap a commutative operand pair, rewrite a comparison (x != 0 <-> x, a < b <-> b > a), change an
increment (i++ / ++i / i += 1), reorder two local declarations, add or drop a cast, turn a for into a while. Every
variant is judged by daocheck (bytes, then references); a variant scoring no worse is kept (a random walk that can
cross plateaus), and the best is kept apart. A MATCH is filed through tools/accept.py as `permuter`; otherwise a
better best replaces build/attempts/<addr>.cpp when it beats it, so the next agent starts closer.

Skips: functions already in src/, set aside (triage: compiler-generated), and near misses whose bytes already
match (only names differ: a rename, not a search). Results: one line each in build/out/permuter.jsonl.
"""

import argparse
import concurrent.futures as cf
import json
import random
import re
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
WORK = REPO / "scratch" / "permuter"
LOG = REPO / "build" / "out" / "permuter.jsonl"
ANNOT = re.compile(r"//\s*FUNCTION:\s*0x[0-9A-Fa-f]+[^\n]*\n")


def check(path):
    """(score, byte differences, match) from daocheck --json; None when it does not compile."""
    r = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path), "--json"],
        cwd=REPO,
        capture_output=True,
        text=True,
        timeout=300,
        creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
        check=False,
    )
    try:
        res = json.loads(r.stdout[r.stdout.index("[") :])
    except ValueError:
        return None
    return (
        sum(x["score"] for x in res),
        sum(x.get("byte_diffs") or 0 for x in res),
        all(x.get("match") for x in res),
    )


def split(src):
    """(head, body, tail): body is the function after the annotation, from its first { to the matching }."""
    m = ANNOT.search(src)
    if not m:
        return None
    i = src.find("{", m.end())
    depth, j = 0, i
    while j < len(src):
        depth += {"{": 1, "}": -1}.get(src[j], 0)
        j += 1
        if depth == 0:
            break
    return src[:i], src[i:j], src[j:]


# ---------- mutations: each takes the body and a Random, returns a new body or None ----------

OPND = r"(?:[A-Za-z_]\w*(?:(?:\.|->)[A-Za-z_]\w*)*|\d+|0x[0-9A-Fa-f]+)"
STMT = re.compile(r"^(\s*)([^\n{}]*;)\s*$")


def _lines(body):
    return body.split("\n")


def swap_statements(b, rnd):
    ls = _lines(b)
    cand = [
        i
        for i in range(len(ls) - 1)
        if STMT.match(ls[i])
        and STMT.match(ls[i + 1])
        and STMT.match(ls[i]).group(1) == STMT.match(ls[i + 1]).group(1)
        and not re.search(r"\b(return|break|continue|goto)\b", ls[i] + ls[i + 1])
    ]
    if not cand:
        return None
    i = rnd.choice(cand)
    ls[i], ls[i + 1] = ls[i + 1], ls[i]
    return "\n".join(ls)


def flip_if(b, rnd):
    # if (C) { A } else { B }  ->  if (!(C)) { B } else { A }   (single-level blocks only)
    pat = re.compile(r"if \(((?:[^()]|\([^()]*\))+)\) \{([^{}]*)\} else \{([^{}]*)\}")
    ms = list(pat.finditer(b))
    if not ms:
        return None
    m = rnd.choice(ms)
    return (
        b[: m.start()]
        + "if (!(%s)) {%s} else {%s}" % (m.group(1), m.group(3), m.group(2))
        + b[m.end() :]
    )


def swap_commutative(b, rnd):
    pat = re.compile(
        r"(?<![\w.>\]])(%s) (==|!=|\+|\*|&|\||\^) (%s)(?![\w(\[.])" % (OPND, OPND)
    )
    ms = [
        m
        for m in pat.finditer(b)
        if m.group(2) != "*" or not re.match(r"\s*[A-Za-z_]", b[m.end() : m.end() + 1])
    ]
    if not ms:
        return None
    m = rnd.choice(ms)
    return (
        b[: m.start()]
        + "%s %s %s" % (m.group(3), m.group(2), m.group(1))
        + b[m.end() :]
    )


def rewrite_comparison(b, rnd):
    opts = [
        (m, "(%s)" % m.group(1))
        for m in re.finditer(r"\(([A-Za-z_][\w.\->\[\]]*) != 0\)", b)
    ]
    opts.extend(
        (m, "(!%s)" % m.group(1))
        for m in re.finditer(r"\(([A-Za-z_][\w.\->\[\]]*) == 0\)", b)
    )
    opts.extend(
        (m, "(%s == 0)" % m.group(1))
        for m in re.finditer(r"\(!([A-Za-z_][\w.\->\[\]]*)\)", b)
    )
    opts.extend(
        (
            m,
            "%s %s %s"
            % (
                m.group(3),
                {"<": ">", ">": "<", "<=": ">=", ">=": "<="}[m.group(2)],
                m.group(1),
            ),
        )
        for m in re.finditer(
            r"\b([A-Za-z_][\w.\->\[\]]*) (<|>|<=|>=) ([A-Za-z_0-9][\w.\->\[\]]*)\b", b
        )
    )
    if not opts:
        return None
    m, rep = rnd.choice(opts)
    return b[: m.start()] + rep + b[m.end() :]


def change_increment(b, rnd):
    opts = []
    for m in re.finditer(r"\b([A-Za-z_]\w*)\+\+", b):
        opts += [(m, "++" + m.group(1)), (m, m.group(1) + " += 1")]
    for m in re.finditer(r"\+\+([A-Za-z_]\w*)\b", b):
        opts += [(m, m.group(1) + "++")]
    for m in re.finditer(r"\b([A-Za-z_]\w*) \+= 1\b", b):
        opts += [(m, m.group(1) + "++")]
    if not opts:
        return None
    m, rep = rnd.choice(opts)
    return b[: m.start()] + rep + b[m.end() :]


DECL = re.compile(
    r"^(\s*)(?:const\s+)?(?:unsigned\s+|signed\s+)?[A-Za-z_][\w:<>,\s*&]*\s+\**[A-Za-z_]\w*(?:\s*=\s*[^;]+)?;\s*$"
)


def reorder_declarations(b, rnd):
    ls = _lines(b)
    cand = [
        i
        for i in range(len(ls) - 1)
        if DECL.match(ls[i])
        and DECL.match(ls[i + 1])
        and not re.search(r"\breturn\b", ls[i] + ls[i + 1])
    ]
    if not cand:
        return None
    i = rnd.choice(cand)
    a, c = ls[i], ls[i + 1]
    name_a = re.findall(r"([A-Za-z_]\w*)\s*(?:=|;)", a)
    if name_a and re.search(r"\b%s\b" % re.escape(name_a[0]), c):
        return None  # the second uses the first
    ls[i], ls[i + 1] = c, a
    return "\n".join(ls)


def toggle_cast(b, rnd):
    opts = [
        (m, "")
        for m in re.finditer(
            r"\((?:int|unsigned int|unsigned|char|unsigned char|short|unsigned short)\)\s*(?=[A-Za-z_(])",
            b,
        )
    ]
    for m in re.finditer(r"(?<=[=(,] )([A-Za-z_][\w.\->]*)(?=[;),])", b):
        opts.extend(
            (m, "(%s)%s" % (t, m.group(1)))
            for t in ("int", "unsigned int", "unsigned char")
        )
    if not opts:
        return None
    m, rep = rnd.choice(opts)
    return b[: m.start()] + rep + b[m.end() :]


def for_to_while(b, rnd):
    pat = re.compile(r"for \(([^;()]*); ([^;()]*); ([^;()]*)\) \{([^{}]*)\}")
    ms = list(pat.finditer(b))
    if not ms:
        return None
    m = rnd.choice(ms)
    init, cond, step, body = m.groups()
    ind = re.search(r"\n(\s*)$", b[: m.start()])
    pad = ind.group(1) if ind else "    "
    return (
        b[: m.start()]
        + "%s;\n%swhile (%s) {%s    %s;\n%s}"
        % (init, pad, cond or "1", body.rstrip(" "), step, pad)
        + b[m.end() :]
    )


MUTATIONS = [
    swap_statements,
    flip_if,
    swap_commutative,
    rewrite_comparison,
    change_increment,
    reorder_declarations,
    toggle_cast,
    for_to_while,
]


# ---------- the search ----------

STATS = REPO / "build" / "out" / "permuter-stats.json"
# what a difference in the instructions suggests (the first differing rows of daocheck's listing)
HINTS = [
    (
        r"\bj(?:a|b|ae|be|g|l|ge|le)\b.*\|.*\bj(?:e|ne)\b|\bj(?:e|ne)\b.*\|.*\bj(?:a|b|ae|be|g|l|ge|le)\b",
        ("zero", "sign", "decl-sign", "mirror"),
    ),
    (
        r"\bj(?:a|b|ae|be)\b.*\|.*\bj(?:g|l|ge|le)\b|\bj(?:g|l|ge|le)\b.*\|.*\bj(?:a|b|ae|be)\b",
        ("sign", "decl-sign", "mirror"),
    ),
    (r"\[(e\w\w) \+ (e\w\w)[^|]*\|[^|]*\[\2 \+ \1", ("subscript", "commute")),
    (
        r"\[esp \+ (?:0x[0-9a-f]+|\d+)\][^|]*\|[^|]*\[esp \+ (?:0x[0-9a-f]+|\d+)\]",
        ("raise", "sink", "swap"),
    ),
    (r"\b(?:sbb|setne|sete|cmov\w*)\b", ("ternary", "zero")),
    (r"\bf(?:ld|stp|st)\b", ("swap", "temp")),
    (r"\b(?:mov|lea|push|call|cmp)\b", ("hoist", "inline", "temp", "swap")),
]


def diff_hints(path):
    """Mutation kinds the first differing instructions point to (heuristic), from daocheck's listing."""
    r = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path)],
        cwd=REPO,
        capture_output=True,
        text=True,
        timeout=300,
        check=False,
    )
    rows = [line for line in r.stdout.splitlines() if line.startswith("  XX")][:6]
    out = {}
    for row in rows:
        for pat, ks in HINTS:
            if re.search(pat, row):
                for k in ks:
                    out[k] = out.get(k, 0) + 1
                break
    return out


def kind_weights(hints):
    """A weight per mutation kind: its record so far (wins per try, smoothed) times what this diff points to."""
    try:
        st = json.loads(STATS.read_text())
    except (OSError, ValueError):
        st = {}
    w = {}
    for k, (n, won) in st.items():
        w[k] = (won + 1.0) / (n + 20.0) * 20.0  # 1.0 with no record; more with wins
    for k, h in hints.items():
        w[k] = w.get(k, 1.0) * (1 + 2 * h)
    return w


def record_stats(tries, wins):
    try:
        st = json.loads(STATS.read_text())
    except (OSError, ValueError):
        st = {}
    for k, n in tries.items():
        cur = st.get(k, [0, 0])
        st[k] = [cur[0] + n, cur[1] + wins.get(k, 0)]
    for k, n in wins.items():
        if k not in tries:
            cur = st.get(k, [0, 0])
            st[k] = [cur[0], cur[1] + n]
    STATS.parent.mkdir(parents=True, exist_ok=True)
    tmp = STATS.with_suffix(".%d.tmp" % random.randrange(1 << 30))
    tmp.write_text(json.dumps(st, indent=1))
    try:
        tmp.replace(STATS)
    except OSError:
        tmp.unlink(missing_ok=True)


def permute_clang(addr, src, iters, seconds, seed=0):
    """The search over libclang's structural mutations (tools/permuter_clang.py); None when clang cannot parse it."""
    import permuter_clang as pc

    rnd = random.Random(seed or addr)
    d = WORK / ("0x%08X" % addr)
    d.mkdir(parents=True, exist_ok=True)
    path, var = d / "candidate.cpp", d / "variant.cpp"
    path.write_text(src, encoding="utf-8")
    base = check(path)
    if base is None:
        return dict(address="0x%08X" % addr, status="does-not-compile")
    score, diffs, ok = base
    if ok:
        return dict(address="0x%08X" % addr, status="already-matches", score=0, src=src)
    if diffs == 0:
        return dict(address="0x%08X" % addr, status="names-only", score=score)
    got = pc.edits(path, addr)
    if not got or not got[1]:
        return None
    cur_src, eds = got
    start = best = cur = score
    best_src = cur_src
    t0, tried, kept = time.time(), 0, 0
    kinds, wins, tries = {}, {}, {}
    weights = kind_weights(diff_hints(path))
    # first, every instance of the kinds that have worked best so far, once each (the user, 2026-11-20: a pattern that
    # fixes one function is likely to fix others)
    order = sorted({k for k, _ in eds}, key=lambda k: -weights.get(k, 1.0))[:3]
    queue = [x for k in order for x in eds if x[0] == k][:30]
    while tried < iters and time.time() - t0 < seconds and best > 0 and eds:
        if queue:
            kind, e = queue.pop(0)
        else:
            kind, e = rnd.choices(eds, weights=[weights.get(k, 1.0) for k, _ in eds])[0]
        tries[kind] = tries.get(kind, 0) + 1
        nv = pc.apply(cur_src, e)
        pc.write(var, nv)
        res = check(var)
        tried += 1
        if res is None:
            continue
        s, _, ok = res
        if ok:
            best, best_src = 0, nv
            kinds[kind] = kinds.get(kind, 0) + 1
            wins[kind] = (
                wins.get(kind, 0) + 3
            )  # a match counts more than an improvement
            break
        if s <= cur:
            kept += 1
            kinds[kind] = kinds.get(kind, 0) + 1
            if s < cur:
                wins[kind] = wins.get(kind, 0) + 1
            cur, cur_src = s, nv
            if s < best:
                best, best_src = s, nv
            pc.write(path, cur_src)
            got = pc.edits(path, addr)  # the kept variant's own mutations
            eds = got[1] if got else []
            queue = []
    record_stats(tries, wins)
    text = (
        best_src.encode("latin-1")
        .decode("utf-8", errors="replace")
        .replace(chr(13) + chr(10), chr(10))
    )  # written back as text
    return dict(
        address="0x%08X" % addr,
        status="match" if best == 0 else ("better" if best < start else "no-gain"),
        start=start,
        score=best,
        tried=tried,
        kept=kept,
        seconds=round(time.time() - t0),
        mode="clang",
        kinds=kinds,
        src=text,
    )


def permute(addr, src, iters, seconds, seed=0):
    try:
        r = permute_clang(addr, src, iters, seconds, seed)
    except Exception:  # noqa: BLE001  (a clang failure falls back to the text mutations)
        r = None
    if r is not None:
        return r
    return permute_text(addr, src, iters, seconds, seed)


def permute_text(addr, src, iters, seconds, seed=0):
    rnd = random.Random(seed or addr)
    parts = split(src)
    if not parts:
        return dict(address="0x%08X" % addr, status="no-annotation")
    head, body, tail = parts
    d = WORK / ("0x%08X" % addr)
    d.mkdir(parents=True, exist_ok=True)
    path = d / "candidate.cpp"
    path.write_text(src, encoding="utf-8")
    base = check(path)
    if base is None:
        return dict(address="0x%08X" % addr, status="does-not-compile")
    score, diffs, ok = base
    if ok:
        return dict(address="0x%08X" % addr, status="already-matches", score=0, src=src)
    if diffs == 0:
        return dict(address="0x%08X" % addr, status="names-only", score=score)
    start, best, best_body, cur, cur_body = score, score, body, score, body
    t0, tried, kept = time.time(), 0, 0
    while tried < iters and time.time() - t0 < seconds and best > 0:
        mut = rnd.choice(MUTATIONS)
        nb = mut(cur_body, rnd)
        if not nb or nb == cur_body:
            idle = locals().get("idle", 0) + 1
            if idle > 200:
                break  # no mutation applies to this body: nothing to search
            continue
        idle = 0
        path.write_text(head + nb + tail, encoding="utf-8")
        res = check(path)
        tried += 1
        if res is None:
            continue
        s, _, ok = res
        if ok:
            best, best_body = 0, nb
            break
        if s <= cur:
            cur, cur_body = s, nb
            kept += 1
            if s < best:
                best, best_body = s, nb
    return dict(
        address="0x%08X" % addr,
        status="match" if best == 0 else ("better" if best < start else "no-gain"),
        start=start,
        score=best,
        tried=tried,
        kept=kept,
        seconds=round(time.time() - t0),
        src=head + best_body + tail,
    )


def finish(rec):
    """File a match, or keep a better best attempt; log the result."""
    addr = rec["address"]
    if rec["status"] in ("match", "already-matches"):
        p = WORK / addr / "match.cpp"
        p.write_text(rec["src"], encoding="utf-8")
        r = subprocess.run(
            [
                sys.executable,
                str(REPO / "tools" / "accept.py"),
                str(p),
                "--model",
                "permuter",
                "--checks",
                str(rec.get("tried", 0)),
                "--notes",
                "permuter: from score %s by %d source mutations"
                % (rec.get("start"), rec.get("kept", 0)),
            ],
            cwd=REPO,
            capture_output=True,
            text=True,
            check=False,
        )
        rec["filed"] = r.returncode == 0
    elif rec["status"] == "better":
        keep = REPO / "build" / "attempts" / (addr + ".cpp")
        keep.write_text(
            "// best attempt, score %d (0 = match), permuter: from %s by source mutations\n%s"
            % (rec["score"], rec["start"], rec["src"]),
            encoding="utf-8",
        )
    LOG.parent.mkdir(parents=True, exist_ok=True)
    with open(LOG, "a", encoding="utf-8") as f:
        f.write(json.dumps({k: v for k, v in rec.items() if k != "src"}) + "\n")
    return rec


def targets(max_score):
    import next as nx

    done = set(nx.matched())
    triaged = {
        int(p.stem, 16): json.loads(p.read_text(encoding="utf-8")).get("reason", "")
        for p in (REPO / "build" / "triage").glob("0x*.json")
    }
    tried = set()
    if LOG.exists():
        for line in LOG.read_text(encoding="utf-8").splitlines():
            try:
                tried.add(int(json.loads(line)["address"], 16))
            except (ValueError, KeyError):
                pass
    out = []
    for p in (REPO / "build" / "attempts").glob("0x*.cpp"):
        try:
            addr = int(p.stem, 16)
        except ValueError:
            continue
        if (
            addr in done
            or addr in tried
            or triaged.get(addr, "").startswith("compiler-generated")
        ):
            continue
        first = p.read_text(encoding="utf-8", errors="replace").split("\n", 1)
        m = re.search(r"score (\d+)", first[0])
        if m and 0 < int(m.group(1)) <= max_score:
            out.append((int(m.group(1)), addr, first[1] if len(first) > 1 else ""))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("address", nargs="?")
    ap.add_argument("--file")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--max-score", type=int, default=30)
    ap.add_argument("--iters", type=int, default=300)
    ap.add_argument("--seconds", type=int, default=600)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int)
    a = ap.parse_args()
    if a.address:
        addr = int(a.address, 16)
        src = (
            Path(a.file).read_text(encoding="utf-8")
            if a.file
            else (REPO / "build" / "attempts" / ("0x%08X.cpp" % addr))
            .read_text(encoding="utf-8")
            .split("\n", 1)[1]
        )
        rec = finish(permute(addr, src, a.iters, a.seconds))
        print({k: v for k, v in rec.items() if k != "src"})
        return 0 if rec["status"] == "match" else 1
    todo = (
        targets(a.max_score)[: a.limit] if a.limit is not None else targets(a.max_score)
    )
    print(
        "%d near misses to permute (score <= %d)" % (len(todo), a.max_score), flush=True
    )
    Counter = {}
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        futs = [
            ex.submit(permute, addr, src, a.iters, a.seconds) for _, addr, src in todo
        ]
        for fu in cf.as_completed(futs):
            try:
                rec = finish(fu.result())
            except Exception as e:  # noqa: BLE001
                print("error: %r" % e, flush=True)
                continue
            Counter[rec["status"]] = Counter.get(rec["status"], 0) + 1
            print(
                "%s %-14s %s -> %s  (%s tried, %ss)"
                % (
                    rec["address"],
                    rec["status"],
                    rec.get("start"),
                    rec.get("score"),
                    rec.get("tried"),
                    rec.get("seconds"),
                ),
                flush=True,
            )
    print(Counter)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
