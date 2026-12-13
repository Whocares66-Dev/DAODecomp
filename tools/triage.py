#!/usr/bin/env python3
"""The coordinator's side of the pipeline: functions it could not settle wait in build/triage/, one JSON each.

usage: python tools/triage.py                          list them, grouped by reason
       python tools/triage.py show 0x00401234           everything known: attempts, notes, last reports, best code
       python tools/triage.py requeue 0x00401234 [--tier opus] --hint "the field at +8 is a bit-field: see tips"
       python tools/triage.py requeue --reason "no-result" --tier sonnet --hint "..."   every one with that reason
       python tools/triage.py drop 0x00401234 --why "not a function: data the disassembler took for code"

requeue: the hint goes into build/attempts.jsonl as a note (the next agent's packet shows it), the decision into
build/requeue.jsonl (the pipeline puts the function at the front of the queue, on the named tier), and the triage
file is removed. drop: the file moves to build/triage/dropped/ and the function is no longer queued.
"""

import argparse
import collections
import datetime
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import work_id
import jsonlog  # noqa: E402

REPO = daodb.REPO
TRIAGE = REPO / "build" / "triage"


def items():
    """The triaged functions, minus any matched since (recheck.py or an agent filed it): those files are removed."""
    if not TRIAGE.exists():
        return []
    from next import matched

    done = matched()
    out = []
    for p in sorted(TRIAGE.glob("*.json")):
        if p.stem.startswith("0x") and int(p.stem, 16) in done:
            p.unlink()
            continue
        out.append(json.loads(p.read_text(encoding="utf-8")))
    return out


def identifier(value):
    if ":" in value:
        return work_id.validate(value)
    return "0x%08X" % int(value, 16)


def requeue(addr, tier, hint, *, repo=REPO, release_claim=True, **meta):
    """meta: work metadata for drive.py (kind: decompile|retry|continue|rename|escalate, effort, budget, layer, why)."""
    addr = identifier(addr)
    when = datetime.datetime.now().isoformat(timespec="seconds")
    if hint and work_id.kind(addr) == "function":
        jsonlog.append(
            repo / "build" / "attempts.jsonl",
            json.dumps(
                dict(
                    address=addr,
                    name="",
                    model="coordinator",
                    checks=0,
                    result="note",
                    score=None,
                    notes=hint,
                    when=when,
                )
            ),
        )
    rec = dict(address=addr, tier=tier, hint=hint, when=when)
    rec.update({k: v for k, v in meta.items() if v not in (None, "")})
    jsonlog.append(repo / "build" / "requeue.jsonl", json.dumps(rec))
    (repo / "build" / "triage" / (work_id.filename(addr) + ".json")).unlink(missing_ok=True)
    if release_claim and work_id.kind(addr) == "function":
        (repo / "build" / "claims" / addr).unlink(missing_ok=True)
    print("requeued %s%s" % (addr, " on " + tier if tier else ""))


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "action", nargs="?", default="list", choices=["list", "show", "requeue", "drop"]
    )
    ap.add_argument("address", nargs="?")
    ap.add_argument(
        "--tier",
        help="a step of drive.py --tiers: haiku, sonnet, opus, terra, hydrogen... (with :effort)",
    )
    ap.add_argument("--hint", default="")
    ap.add_argument(
        "--kind",
        help="work metadata: decompile, retry, continue, rename (cheap layer, low effort), escalate",
    )
    ap.add_argument("--effort", choices=["low", "medium", "high", "xhigh", "max"])
    ap.add_argument("--budget", type=int, help="daocheck runs allowed")
    ap.add_argument(
        "--layer", type=int, help="the layer of drive.py --tiers to run it on"
    )
    ap.add_argument(
        "--reason",
        help="requeue: every triaged function whose reason contains this text",
    )
    ap.add_argument("--why", default="")
    a = ap.parse_args()
    if a.action == "list":
        its = items()
        by = collections.defaultdict(list)
        for it in its:
            by[it["reason"].split(" (")[0]].append(it)
        print("%d job(s) in triage" % len(its))
        for reason, group in sorted(by.items(), key=lambda kv: -len(kv[1])):
            print("\n%s: %d" % (reason, len(group)))
            functions = []
            for it in group:
                if work_id.kind(it["address"]) == "function":
                    functions.append(it)
                else:
                    import source_jobs

                    detail = source_jobs.triage_details(REPO, it["address"])
                    print("  %s  %s" % (it["address"], detail["best_result"]))
            for it in functions[:15]:
                last = (it.get("attempts") or [{}])[-1]
                print(
                    "  %s %5sB %-55s %s"
                    % (
                        it["address"],
                        it["size"],
                        it["name"][:55],
                        (last.get("notes") or "")[:90],
                    )
                )
            if len(functions) > 15:
                print("  ... %d more" % (len(functions) - 15))
        return 0
    if a.action == "show":
        it = json.loads(
            (TRIAGE / (work_id.filename(identifier(a.address)) + ".json")).read_text(
                encoding="utf-8"
            )
        )
        if work_id.kind(it["address"]) != "function":
            import source_jobs

            it.update(source_jobs.triage_details(REPO, it["address"]))
        print(json.dumps({k: v for k, v in it.items() if k != "runs"}, indent=1))
        for r in it.get("runs", []):
            print(
                "\n--- run: %s %s $%s\n%s"
                % (r["tier"], r["result"], r["cost"], r["report"])
            )
        if it.get("best_code"):
            print("\n--- best code: %s" % it["best_code"])
        return 0
    if a.action == "requeue":
        targets = (
            [a.address]
            if a.address
            else [
                it["address"] for it in items() if a.reason and a.reason in it["reason"]
            ]
        )
        for t in targets:
            requeue(
                t,
                a.tier,
                a.hint,
                kind=a.kind,
                effort=a.effort,
                budget=a.budget,
                layer=a.layer,
            )
        return 0
    if a.action == "drop":
        addr = identifier(a.address)
        src = TRIAGE / (work_id.filename(addr) + ".json")
        it = json.loads(src.read_text(encoding="utf-8"))
        it["dropped"] = a.why
        (TRIAGE / "dropped").mkdir(exist_ok=True)
        (TRIAGE / "dropped" / (work_id.filename(addr) + ".json")).write_text(
            json.dumps(it, indent=1), encoding="utf-8"
        )
        src.unlink()
        print("dropped %s" % addr)
        return 0


if __name__ == "__main__":
    raise SystemExit(main())
