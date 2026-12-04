#!/usr/bin/env python3
"""Match open functions without a model: copy a matched twin (same instruction shape), substitute the names, check.

usage: python tools/twin_adapt.py [--limit N] [--only 0xADDR ...] [--dry] [--jobs 4] [--retry | --fresh] [--twins 3]
                                  [--family SUBSTRING]

Per open function with a twin (tools/shapes.py): the twin's file gets the target's address; the differing middle of
the twin's and the target's own qualified name is substituted everywhere, then the same for callees paired by position,
then the checker's own rename hints (3 rounds), then differing immediates/displacements as source literals.
A MATCH is filed through tools/accept.py (claim build/claims/<addr> written first). Every attempt is one line of
scratch/twins/results.jsonl (address, twin, status, score, reason); addresses already there are skipped unless --retry.
"""

import argparse
import concurrent.futures as cf
import json
import re
import subprocess
import sys
import threading
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import shapes  # noqa: E402
import next as nx  # noqa: E402

REPO = daodb.REPO
RESULTS = REPO / "scratch" / "twins" / "results.jsonl"
LOCK = threading.Lock()
ANNOT = re.compile(r"(//\s*FUNCTION:\s*)0x[0-9a-fA-F]+")
HINT = re.compile(
    r"your (.+?) is at the address of '([^']*)' \(0x[0-9a-f]+\); names differ"
)


def words_diff(a, b):
    """(x, y): the differing middles of a and b, widened to CamelCase / underscore / :: word boundaries."""
    if a == b:
        return None
    n = min(len(a), len(b))
    p = 0
    while p < n and a[p] == b[p]:
        p += 1
    s = 0
    while s < n - p and a[len(a) - 1 - s] == b[len(b) - 1 - s]:
        s += 1

    def boundary(t, i):
        if i <= 0 or i >= len(t):
            return True
        c, d = t[i - 1], t[i]
        return (
            (d.isupper() and not c.isupper())
            or c in "_:"
            or d in "_:"
            or (c.isdigit() != d.isdigit())
            or (c.isupper() and d.isupper() and i + 1 < len(t) and t[i + 1].islower())
        )

    def ok_p(q):
        return boundary(a, q) and boundary(b, q)

    while p > 0 and not ok_p(p):
        p -= 1
    while s > 0 and not (boundary(a, len(a) - s) and boundary(b, len(b) - s)):
        s -= 1
    x, y = a[p : len(a) - s], b[p : len(b) - s]
    while (
        not x or not y
    ) and p > 0:  # a pure insertion: widen by a word so something is replaced
        p -= 1
        while p > 0 and not ok_p(p):
            p -= 1
        x, y = a[p : len(a) - s], b[p : len(b) - s]
    return (x, y) if x and y and x != y else None


def simname(a, b):
    n = 0
    for c, d in zip(a, b, strict=False):
        if c != d:
            break
        n += 1
    return n


def callee_names(addr):
    f = daodb.facts(addr) or {}
    return [
        (c.get("name") or "") for c in f.get("callees", []) if not c.get("external")
    ]


def check(path):
    p = subprocess.run(
        [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path), "--json"],
        capture_output=True,
        text=True,
        check=False,
    )
    try:
        return json.loads(p.stdout[p.stdout.index("[") :])[0]
    except (ValueError, IndexError):
        return dict(
            match=False, score=None, errors=[(p.stdout + p.stderr).strip()[-400:]]
        )


def apply1(text, x, y):
    if x.startswith("@W"):
        return re.sub(r"(?<![\w])%s(?![\w])" % re.escape(x[2:]), y, text)
    return text.replace(x, y)


def last(name):
    return (name.split("::") or [""])[-1]


def adapt(addr, twin_path, name):
    """-> (status, score, reason, notes)"""
    twin_addr = int(twin_path.name[:10], 16)
    twin_name = daodb.table().get(twin_addr, {}).get("name") or ""
    text = ANNOT.sub(
        lambda m: m.group(1) + "0x%08X" % addr, twin_path.read_text(errors="replace")
    )
    pairs = []

    def add(x, y):
        if x and y and x != y and (x, y) not in pairs:
            pairs.append((x, y))
            return True
        return False

    ta, tb = twin_name.split("::"), name.split("::")
    if len(ta) == len(tb) and len(ta) > 1 and "<" not in twin_name:
        for u, v in zip(
            ta[:-1], tb[:-1], strict=True
        ):  # classes / namespaces: whole words
            if u != v:
                add("\b%s\b" % re.escape(u), v)
        d = words_diff(ta[-1], tb[-1])
    else:
        d = words_diff(twin_name, name)
    if d:
        add(*d)
    for a, b in zip(callee_names(twin_addr), callee_names(addr), strict=False):
        if a and b and a != b:
            d = words_diff(a, b)
            if d and len(d[0]) >= 3:
                add(*d)
    out = text
    for x, y in pairs:
        out = apply1(out, x, y)
    notes = ["subst " + ", ".join("%s->%s" % p for p in pairs if len(p) == 2)]
    d = REPO / "scratch" / ("0x%08X" % addr)
    d.mkdir(parents=True, exist_ok=True)
    cand = d / "candidate.cpp"
    res = {}
    for rnd in range(4):
        cand.write_text(out)
        res = check(cand)
        if res.get("match"):
            return "match", 0, "; ".join(notes), notes
        if rnd == 3:
            break
        new = []
        for e in res.get("errors", []):
            m = HINT.search(e)
            if not m:
                continue
            mine, want = m.group(1), m.group(2)
            for dd in (words_diff(mine, want), words_diff(last(mine), last(want))):
                if dd and dd[0] in out and (dd not in pairs):
                    new.append(dd)
                    break
        if not new:
            # constants: the target's immediates/displacements that differ from the twin's, in order
            lit = literal_pairs(twin_addr, addr)
            done = False
            for x, y in lit:
                for fx, fy in ((x, y), (str(int(x, 16)), str(int(y, 16)))):
                    if (
                        re.search(r"(?<![\w.])%s(?![\w.])" % re.escape(fx), out)
                        and ("c", fx, fy) not in pairs
                    ):
                        out = re.sub(r"(?<![\w.])%s(?![\w.])" % re.escape(fx), fy, out)
                        pairs.append(("c", fx, fy))
                        notes.append("const %s->%s" % (fx, fy))
                        done = True
                        break
            if not done:
                break
            continue
        for p in new:
            pairs.append(p)
            notes.append("hint %s->%s" % p)
            out = apply1(out, *p)
    errs = res.get("errors", [])
    reason = (errs[0] if errs else "bytes differ")[:300]
    return "fail", res.get("score"), reason, notes


def literal_pairs(a, b):
    """Hex immediates/displacements that differ between two functions' disassembly, in order: [(0x.., 0x..)]."""

    def consts(addr):
        out = []
        for line in ((daodb.facts(addr) or {}).get("disassembly") or "").splitlines():
            m = re.match(r"^[0-9a-f]{8}: (\S+)(.*)$", line)
            if m and not m.group(1).upper().startswith(("CALL", "J")):
                out += re.findall(r"-?0x[0-9a-f]+|(?<![\w])\d+(?![\w])", m.group(2))
        return out

    ca, cb = consts(a), consts(b)
    if len(ca) != len(cb):
        return []
    out = []
    for x, y in zip(ca, cb, strict=True):
        if x != y:
            try:
                if int(x, 0) >= 0x400000 or int(y, 0) >= 0x400000:
                    continue  # addresses, not source constants
            except ValueError:
                continue
            if (x, y) not in out:
                out.append((x, y))
    return out


def process(addr, ntwins, dry):
    name = daodb.table().get(addr, {}).get("name") or ""
    tw = shapes.twins(addr, 400)
    key = name.replace("::", "_")
    tw.sort(key=lambda p: -simname(p.name[11:], key))
    best = None
    for t in tw[:ntwins]:
        try:
            status, score, reason, notes = adapt(addr, t, name)
        except Exception as e:  # noqa: BLE001
            status, score, reason, notes = "error", None, repr(e), []
        rec = dict(
            address="0x%08X" % addr,
            name=name,
            twin=t.name,
            status=status,
            score=score,
            reason=reason,
        )
        if status == "match":
            if dry:
                return rec
            claim = REPO / "build" / "claims" / ("0x%08X" % addr)
            claim.parent.mkdir(parents=True, exist_ok=True)
            try:
                with open(claim, "x") as f:
                    f.write("twin_adapt")
            except FileExistsError:
                rec.update(status="claimed", reason="already claimed")
                return rec
            p = subprocess.run(
                [
                    sys.executable,
                    str(REPO / "tools" / "accept.py"),
                    str(REPO / "scratch" / ("0x%08X" % addr) / "candidate.cpp"),
                    "--model",
                    "twin_adapt",
                    "--checks",
                    str(len(notes)),
                    "--notes",
                    ("twin %s; %s" % (t.name, "; ".join(notes)))[:900],
                ],
                capture_output=True,
                text=True,
                check=False,
            )
            if "MATCH" not in p.stdout:
                claim.unlink(missing_ok=True)
                rec.update(status="accept-failed", reason=(p.stdout + p.stderr)[-300:])
            else:
                rec["filed"] = True
            return rec
        if best is None or (
            score is not None and (best["score"] is None or score < best["score"])
        ):
            best = rec
    return best or dict(
        address="0x%08X" % addr,
        name=name,
        twin=None,
        status="notwin",
        score=None,
        reason="no twin",
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--limit", type=int)
    ap.add_argument("--only", action="append")
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--retry", action="store_true")
    ap.add_argument(
        "--fresh",
        action="store_true",
        help="retry a function only when it has more matched twins than at "
        "its last attempt (what the sync runs: a full --retry took 20 minutes every 10)",
    )
    ap.add_argument("--twins", type=int, default=3, help="twins tried per function")
    ap.add_argument("--family", help="only functions whose name contains this")
    ap.add_argument(
        "--every",
        type=int,
        default=0,
        help="sample: take every Nth function (mixed kinds)",
    )
    a = ap.parse_args()
    done = set()
    if RESULTS.exists() and not (a.retry or a.fresh):
        for line in RESULTS.read_text().splitlines():
            try:
                done.add(int(json.loads(line)["address"], 16))
            except (ValueError, KeyError):
                pass
    if a.only:
        todo = [int(x, 16) for x in a.only]
    else:
        by, _ = shapes.index()
        todo = [
            addr
            for _, addr, _, _, nm in sorted(nx.candidates(1, 100000))
            if shapes.shape(addr) in by and (not a.family or a.family in nm)
        ]
        if a.fresh:
            seen = {}
            for line in RESULTS.read_text().splitlines() if RESULTS.exists() else []:
                try:
                    r = json.loads(line)
                    seen[int(r["address"], 16)] = r.get("ntwins", 0)
                except (ValueError, KeyError):
                    pass
            count = {x: len([t for t in by[shapes.shape(x)] if t != x]) for x in todo}
            todo = [x for x in todo if x not in seen or count[x] > seen[x]]
        else:
            todo = [x for x in todo if x not in done]
    if a.every:
        todo = todo[:: a.every]
    if a.limit:
        todo = todo[: a.limit]
    print("%d functions to try" % len(todo), flush=True)
    RESULTS.parent.mkdir(parents=True, exist_ok=True)
    n = m = 0
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        by_now, _ = shapes.index()
        for x, rec in zip(
            todo, ex.map(lambda x: process(x, a.twins, a.dry), todo), strict=True
        ):
            rec["ntwins"] = len([t for t in by_now.get(shapes.shape(x), []) if t != x])
            n += 1
            m += rec["status"] == "match"
            with LOCK, open(RESULTS, "a") as f:
                f.write(json.dumps(rec) + "\n")
            print(
                "%s %-8s %s %s"
                % (
                    rec["address"],
                    rec["status"],
                    rec["name"],
                    (rec["reason"] if rec["status"] != "match" else "")[:160],
                ),
                flush=True,
            )
    print("%d matched of %d tried" % (m, n))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
