#!/usr/bin/env python3
"""Bring the decompilation up to date with what addr-lib-agent and Ghidra have changed since the last run.

usage: python tools/sync_upstream.py [--force] [--jobs 8]

New data reaches new work by itself: packets and checks read DAOAddressLibrary's table, signature fixes, layouts and
the facts and vtables stores directly. What it does not reach is work already done. So, when the address library's
data or the facts store changed since the last run (build/out/upstream.json holds their fingerprint):

1. Every file in src/ is checked again. One that now fails only on names (its bytes still match, the library renamed
   something it calls or declares) is moved back to the queue: its code becomes build/attempts/<addr>.cpp, the
   starting point of the next agent, with a note listing the names the checker now wants, and a requeue on the
   cheapest tier. One whose bytes no longer match is reported, not touched: that is a fault to look at.
2. Give-ups, triage and held entries are checked again (tools/recheck.py): what now matches is filed.

tools/drive.py runs this every few minutes while it runs; by hand: --force runs it even with nothing changed.
"""

import argparse
import datetime
import hashlib
import json
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import jsonlog  # noqa: E402

REPO = daodb.REPO
STATE = REPO / "build" / "out" / "upstream.json"
BELOW_NORMAL = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)


def fingerprint():
    """What our work depends on upstream: the library's data files and the facts store's newest record."""
    parts = []
    for name in ("addresses.csv", "ghidra_fixes.csv", "structs.csv", "subsystems.csv"):
        p = daodb.ADDRLIB / "data" / name
        parts.append("%s:%d" % (name, p.stat().st_mtime_ns if p.exists() else 0))
    head = subprocess.run(
        ["git", "-C", str(daodb.ADDRLIB), "rev-parse", "HEAD"],
        capture_output=True,
        text=True,
        check=False,
    ).stdout.strip()
    parts.append("head:" + head)
    for store in (daodb.FACTS, daodb.VTABLES):
        newest = (
            max((p.stat().st_mtime_ns for p in store.iterdir()), default=0)
            if store.exists()
            else 0
        )
        parts.append("%s:%d" % (store.name, newest))
    return hashlib.sha1("|".join(parts).encode()).hexdigest(), head


SNAPSHOT = REPO / "build" / "out" / "upstream-snapshot.json"
REFS = REPO / "build" / "out" / "refs-index.json"


def snapshot():
    """What a file's verdict can depend on upstream, per address: its name and kind in the table, its rows in
    ghidra_fixes.csv (signatures decide some name checks), and for matched functions their extent."""
    names = {
        "%08X" % a: "%s|%s" % (r.get("kind"), r.get("name") or "")
        for a, r in daodb.table().items()
    }
    fixes = {
        "%08X" % a: hashlib.sha1(repr(v).encode()).hexdigest()[:12]
        for a, v in daodb.fixes().items()
    }
    import next as picker

    ext = {"%08X" % a: daodb.extent(a) for a in picker.matched()}
    return dict(names=names, fixes=fixes, extents=ext)


def changed_addresses(old, new):
    out = set()
    for key in ("names", "fixes", "extents"):
        a, b = old.get(key, {}), new.get(key, {})
        out |= {int(k, 16) for k in set(a) | set(b) if a.get(k) != b.get(k)}
    return out


def refs_of(res):
    """The addresses a file's verdict involves: its own functions and every symbol the checker resolved."""
    out = set()
    for r in res:
        try:
            out.add(int(r["address"], 16))
        except (KeyError, TypeError, ValueError):
            pass
        for v in (r.get("learned") or {}).values():
            try:
                out.add(int(v, 16) if isinstance(v, str) else int(v))
            except (TypeError, ValueError):
                pass
    return sorted(out)


def check(p, tries=3):
    """daocheck --json on one file; a run that crashed (no JSON: a transient clash with other processes) is retried
    before the file counts as broken."""
    out = ""
    for _ in range(tries):
        r = subprocess.run(
            [sys.executable, str(REPO / "tools" / "daocheck.py"), str(p), "--json"],
            cwd=REPO,
            capture_output=True,
            text=True,
            creationflags=BELOW_NORMAL,
            check=False,
        )
        out = r.stdout + r.stderr
        try:
            return p, json.loads(r.stdout[r.stdout.index("[") :])
        except ValueError:
            continue
    return p, [
        dict(
            match=False,
            address="?",
            byte_diffs=None,
            errors=["check crashed: " + out.strip()[-300:]],
        )
    ]


def longer_now(r):
    """The only failure is that the original is now longer than the match (a Ghidra extent corrected upstream):
    the matched part is right, the rest of the function is missing."""
    errs = r.get("errors") or []
    m = [re.match(r"size: yours is (\d+) bytes, the original (\d+)", e) for e in errs]
    return bool(errs) and all(m) and all(int(x.group(2)) > int(x.group(1)) for x in m)


KEEP_MATCHED = True  # the user, 2026-11-25: a matched file stays in src/; only renames rename.py can do are applied


def send_back(path, results, why="names"):
    """A matched file whose names went stale: back to the queue with its code and the names now wanted. While
    KEEP_MATCHED is set it stays in src/ instead (listed in build/out/stale-names.tsv for a later rename)."""
    if KEEP_MATCHED:
        first = next((e for r in results for e in (r.get("errors") or [])), "")
        with open(
            REPO / "build" / "out" / "stale-names.tsv", "a", encoding="utf-8"
        ) as f:
            f.write(
                "%s\t%s\t%s\n"
                % (
                    path.relative_to(REPO).as_posix(),
                    why,
                    first[:300].replace("\t", " "),
                )
            )
        return path.name
    wanted = []
    for r in results:
        for e in r.get("errors") or []:
            m = re.search(r"rename your declaration to (.+?) \(namespace", e)
            if m:
                wanted.append(m.group(1))
            m = re.search(
                r"your (.+?) is at the address of '(.+?)' \((0x[0-9a-f]{8})\)", e
            )
            if m and not any(m.group(2) in w for w in wanted):
                wanted.append(
                    "%s at %s (in place of your %s)"
                    % (m.group(2), m.group(3), m.group(1))
                )
    m_addr = re.match(r"(0x[0-9A-Fa-f]{8})", path.name)
    if not m_addr:
        # a consolidated class file (named after its class, many functions): not a function to send back; list it for a
        # class-file name fix (2026-11-22: a rename in it crashed the sync)
        with open(
            REPO / "build" / "consolidate" / "stale-class-files.txt",
            "a",
            encoding="utf-8",
        ) as f:
            f.write(
                "\t".join(
                    [
                        datetime.datetime.now().isoformat(timespec="seconds"),
                        path.relative_to(REPO).as_posix(),
                        "; ".join(sorted(set(wanted))),
                    ]
                )
                + "\n"
            )
        return
    addr = "0x%08X" % int(m_addr.group(1), 16)
    when = datetime.datetime.now().isoformat(timespec="seconds")
    dest = REPO / "build" / "attempts" / (addr + ".cpp")
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(
        "// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating\n"
        + path.read_text(encoding="utf-8", errors="replace"),
        encoding="utf-8",
    )
    hint = (
        "This matched before the address library renamed things it uses: the bytes still match. Start from the "
        "closest earlier attempt and only rename declarations to what the checker asks for%s."
        % (": " + "; ".join(sorted(set(wanted))) if wanted else "")
    )
    if why == "extent":
        hint = (
            "An earlier match covered only the start of this function: Ghidra had cut it short, and its extent is "
            "now longer. Start from the closest attempt (right for its first part) and complete it to its real end."
        )
    jsonlog.append(
        REPO / "build" / "attempts.jsonl",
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
    # work metadata (drive.py classify()): stale names are a rename on the cheap layer; a longer extent is more work
    # a name rename.py could not apply is structural (a base class, a member that was free): the standard layer
    meta = (
        dict(kind="fix-names", layer=1, effort="medium", budget=12)
        if why == "names"
        else dict(kind="continue", tier="sonnet")
    )
    jsonlog.append(
        REPO / "build" / "requeue.jsonl",
        json.dumps(dict(address=addr, hint=hint, when=when, why=why, **meta)),
    )
    subprocess.run(
        ["git", "rm", "-q", "--cached", str(path)],
        cwd=REPO,
        capture_output=True,
        check=False,
    )
    path.unlink()
    return addr


def publish():
    """Keep the two files addr-lib-agent works from current: what matched code proves (dev/proven-definitions.tsv)
    and the order our queue will take the open functions in (dev/upcoming-queue.tsv)."""
    import export_layouts
    import export_proven
    import next as picker

    export_proven.main()
    export_layouts.main()
    deferred = []
    for p in (REPO / "build" / "triage").glob("0x*.json"):
        try:
            it = json.loads(p.read_text(encoding="utf-8"))
        except (OSError, ValueError):
            continue
        if it.get("reason", "").startswith("deferred"):
            last = (it.get("attempts") or [{}])[-1]
            note = (last.get("notes") or "").replace("\t", " ").replace("\n", " ")[:300]
            deferred.append((it["size"], it["address"], it["name"], note))
    with open(REPO / "dev" / "deferred-functions.tsv", "w", encoding="utf-8") as f:
        f.write("address\tsize\tname\tlast_attempt_notes\n")
        for size, a, name, note in sorted(deferred):
            f.write("%s\t%s\t%s\t%s\n" % (a, size, name, note))
    rows = sorted(picker.candidates(8, 4000))
    with open(REPO / "dev" / "upcoming-queue.tsv", "w", encoding="utf-8") as f:
        f.write("rank\taddress\tsize\tsubsystem\tname\n")
        for i, (_, a, s, sub, name) in enumerate(rows):
            f.write("%d\t0x%08X\t%d\t%s\t%s\n" % (i, a, s, sub, name))


def twin_pass(log=print):
    """Every new match can be the twin of an open function (same instruction shape): adapt and file those without a
    model (tools/twin_adapt.py; about a minute)."""
    r = subprocess.run(
        [
            sys.executable,
            str(REPO / "tools" / "twin_adapt.py"),
            "--jobs",
            "4",
            "--fresh",
        ],
        cwd=REPO,
        capture_output=True,
        text=True,
        creationflags=BELOW_NORMAL,
        timeout=1800,
        check=False,
    )
    m = re.search(r"(\d+) matched of (\d+) tried", r.stdout)
    n = int(m.group(1)) if m else 0
    if n:
        log(
            "[%s] twin pass: %d function(s) matched by adapting a twin"
            % (datetime.datetime.now().strftime("%H:%M:%S"), n)
        )


def named_since(log=print):
    """Files filed under a placeholder (src/*/0x<addr>_FUN_<addr>.cpp: the function had no name then) whose function
    the address library names now. The checker accepts a FUN_ name at its own address forever, so nothing else would
    notice: rename the function in place (tools/rename.py, verified by daocheck) and give the file its name; a rename
    rename.py cannot do (a free FUN_ function that is now a member) goes back to an agent as a rename."""
    done, sent = [], []
    for p in sorted((REPO / "src").rglob("0x*_FUN_*.cpp")):
        addr = int(p.name[:10], 16)
        want = (daodb.table().get(addr) or {}).get("name") or ""
        if not want:
            continue
        res = check(p)[1]
        have = next((r.get("name") for r in res if int(r["address"], 16) == addr), None)
        if (
            have is None
            or daodb.strip_templates(have).split("::")[-2:]
            == daodb.strip_templates(want).split("::")[-2:]
        ):
            ok = True
        else:
            ok = (
                subprocess.run(
                    [
                        sys.executable,
                        str(REPO / "tools" / "rename.py"),
                        str(p),
                        "--from",
                        have,
                        "--to",
                        want,
                    ],
                    cwd=REPO,
                    capture_output=True,
                    text=True,
                    creationflags=BELOW_NORMAL,
                    timeout=600,
                    check=False,
                ).returncode
                == 0
            )
        if ok:
            safe = re.sub(r"[^A-Za-z0-9_]+", "_", daodb.strip_templates(want)).strip(
                "_"
            )[:80]
            dest = p.with_name("0x%08X_%s.cpp" % (addr, safe))
            subprocess.run(
                ["git", "rm", "-q", "--cached", str(p)],
                cwd=REPO,
                capture_output=True,
                check=False,
            )
            p.replace(dest)
            done.append(dest.name)
        else:
            sent.append(
                send_back(
                    p,
                    [
                        dict(
                            errors=[
                                "your %s is at the address of %r; names differ -- the address is right; "
                                "rename your declaration to %s (namespace::class::member)"
                                % (have, want, want)
                            ]
                        )
                    ],
                )
            )
    if done or sent:
        log(
            "[%s] named since filed: %d renamed in place, %d sent back to an agent"
            % (datetime.datetime.now().strftime("%H:%M:%S"), len(done), len(sent))
        )
    return done, sent


def run(force=False, jobs=8, log=print):
    stamp = REPO / "build" / "out" / "published.stamp"
    if force or not stamp.exists() or time.time() - stamp.stat().st_mtime > 3600:
        # hourly, not every cycle (2026-11-20: ~10 minutes of exports every 10 minutes)
        try:
            publish()
            stamp.parent.mkdir(parents=True, exist_ok=True)
            stamp.write_text(datetime.datetime.now().isoformat(timespec="seconds"))
        except Exception as e:  # never let the publishing stop the sync
            log("publishing for addr-lib-agent failed: %r" % e)
    try:
        twin_pass(log)
    except Exception as e:
        log("twin pass failed: %r" % e)
    fp, head = fingerprint()
    state = json.loads(STATE.read_text()) if STATE.exists() else {}
    if not force and state.get("fingerprint") == fp:
        return dict(changed=False)
    log(
        "[%s] upstream changed (address library %s): re-verifying src/ and re-checking give-ups"
        % (datetime.datetime.now().strftime("%H:%M:%S"), head[:8])
    )
    try:
        named_since(log)
    except Exception as e:
        log("named-since pass failed: %r" % e)
    every = sorted((REPO / "src").rglob("*.cpp"))
    # only the files a change can touch (2026-11-20: re-checking all 18,000 took an hour at ~5 cores, after every
    # commit upstream): those referencing an address whose name, signature or extent changed, and files not indexed yet
    snap = snapshot()
    try:
        old, index = json.loads(SNAPSHOT.read_text()), json.loads(REFS.read_text())
    except (OSError, ValueError):
        old, index = None, {}
    if old is None or force:
        files = every
        why = "all %d files" % len(every)
    else:
        changed = changed_addresses(old, snap)

        def rel(p):
            return p.relative_to(REPO).as_posix()

        files = [
            p
            for p in every
            if rel(p) not in index or changed.intersection(index[rel(p)])
        ]
        why = "%d of %d files (%d addresses changed)" % (
            len(files),
            len(every),
            len(changed),
        )
    log("[%s] re-verifying %s" % (datetime.datetime.now().strftime("%H:%M:%S"), why))
    renamed, broken, fixed_in_place = [], [], []
    with ThreadPoolExecutor(jobs) as ex:
        for p, res in ex.map(check, files):
            if res and res[0].get("address") != "?":
                index[p.relative_to(REPO).as_posix()] = refs_of(res)
            if all(r.get("match") for r in res):
                continue
            if all(
                r.get("byte_diffs") == 0
                and not any(e.startswith("size:") for e in r.get("errors") or [])
                for r in res
            ):
                # names only: a pure rename (the library renamed a class or function we use) is applied in place
                # by tools/rename.py (libclang, verified by daocheck); only what it cannot do goes back to an agent
                fix = subprocess.run(
                    [
                        sys.executable,
                        str(REPO / "tools" / "rename.py"),
                        str(p),
                        "--auto",
                    ],
                    cwd=REPO,
                    capture_output=True,
                    text=True,
                    creationflags=BELOW_NORMAL,
                    timeout=600,
                    check=False,
                )
                if fix.returncode == 0:
                    fixed_in_place.append(p.relative_to(REPO).as_posix())
                    continue
                renamed.append(send_back(p, res))
            elif all(longer_now(r) for r in res if not r.get("match")):
                renamed.append(send_back(p, res, why="extent"))
            else:
                broken.append(
                    (
                        p.relative_to(REPO).as_posix(),
                        (res[0].get("errors") or [""])[0][:200],
                    )
                )
    live = {p.relative_to(REPO).as_posix() for p in (REPO / "src").rglob("*.cpp")}
    REFS.write_text(json.dumps({k: v for k, v in index.items() if k in live}))
    SNAPSHOT.write_text(json.dumps(snap))
    rc = subprocess.run(
        [sys.executable, str(REPO / "tools" / "recheck.py"), "--max-score", "60"],
        cwd=REPO,
        capture_output=True,
        text=True,
        creationflags=BELOW_NORMAL,
        check=False,
    )
    filed = re.search(r"(\d+) filed", rc.stdout)
    STATE.parent.mkdir(parents=True, exist_ok=True)
    STATE.write_text(
        json.dumps(
            dict(
                fingerprint=fp,
                head=head,
                when=datetime.datetime.now().isoformat(timespec="seconds"),
                renamed=len(renamed),
                broken=len(broken),
            )
        )
    )
    log(
        "[%s] upstream sync: %d file(s) renamed in place, %d of %d sent back for renamed names, %d give-up(s) now filed, %d broken%s"
        % (
            datetime.datetime.now().strftime("%H:%M:%S"),
            len(fixed_in_place),
            len(renamed),
            len(files),
            int(filed.group(1)) if filed else 0,
            len(broken),
            "".join("\n  BROKEN %s: %s" % b for b in broken[:10]),
        )
    )
    return dict(changed=True, renamed=renamed, broken=broken)


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--jobs", type=int, default=8)
    a = ap.parse_args()
    r = run(a.force, a.jobs)
    if not r["changed"]:
        print("nothing changed upstream since the last sync")
    return 1 if r.get("broken") else 0


if __name__ == "__main__":
    raise SystemExit(main())
