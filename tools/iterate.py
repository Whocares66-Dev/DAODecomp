"""Iterate decompilation, consolidation and adoption while the rounds keep improving (the user, 2026-11-22: "Continue
iterating between consolidation and adoption & decompilation. Keep going as long as the scores show improvement.")

    python -u tools/iterate.py            # run detached; log: build/iterate/iterate.log, rounds: build/iterate/rounds.jsonl
    python -u tools/iterate.py --status

A round has three phases, each until its work is done on both machines:
  decompile   work=both: functions (requeued set-asides) and any class jobs that become possible
  consolidate the mechanical class pass, then work=classes until no class job is left
  adopt       the mechanical adoption pass, then work=adopt until no adoption job is left
After adopt it measures the round (new matched functions, verified classes, adopted files) and requeues the set-asides
whose classes gained a verified header since their last attempt. It stops when a round adds fewer than --min-functions
new functions and fewer than --min-classes classes. Both machines follow `work` in their control.json (the VM's batches
are reserved by this machine's mode and the VM's own control is set to match).
"""

import argparse
import datetime
import json
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools"))
OUT = REPO / "build" / "iterate"
STATE = OUT / "state.json"


def now():
    return datetime.datetime.now().isoformat(timespec="seconds")


def log(msg):
    OUT.mkdir(parents=True, exist_ok=True)
    line = "[%s] %s" % (now()[11:], msg)
    print(line, flush=True)
    with open(OUT / "iterate.log", "a", encoding="utf-8") as f:
        f.write(line + "\n")


def read(p, default=None):
    try:
        return json.loads(Path(p).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return default


def run(args, timeout=7200):
    r = subprocess.run(
        [sys.executable, *args],
        cwd=REPO,
        capture_output=True,
        text=True,
        errors="replace",
        timeout=timeout,
        check=False,
    )
    return r.returncode, (r.stdout + r.stderr)[-2000:]


def set_work(mode):
    p = REPO / "build" / "control.json"
    c = read(p, {})
    if c.get("work") != mode:
        c["work"] = mode
        p.write_text(json.dumps(c), encoding="utf-8")
        log("work: %s (this machine)" % mode)
    # The VM's mode is not set: each batch's driver selects its work from the job kinds in the batch, and a live
    # 'work' override on the VM made it drop every job of another kind (2026-11-22 17:45: 139 adoption jobs, 0 runs).


def active_kinds():
    """Jobs running on this machine, by kind."""
    out = {"function": 0, "class": 0, "adopt": 0}
    for f in (REPO / "build" / "jobs" / "active").glob("*/job.json"):
        j = read(f, {})
        k = str((j.get("job") or [""])[0])
        out[
            "class"
            if k.startswith("class:")
            else "adopt"
            if k.startswith("adopt:")
            else "function"
        ] += 1
    return out


def vm_left():
    s = read(REPO / "build" / "vm" / "vm-status.json", {})
    return (
        int(s.get("left") or 0)
        if s and time.time() - float(s.get("time") or 0) < 1800
        else 0
    )


def inventory(mode):
    import source_jobs

    return sum(1 for _ in source_jobs.inventory(REPO, mode))


def function_queue():
    import next as nx

    # compare as integers: upper-casing '0x...' stems gave '0X...', which never matched '0x%08X' (2026-11-22)
    tri = {int(p.stem, 16) for p in (REPO / "build" / "triage").glob("0x*.json")}
    return sum(1 for r in nx.candidates(8, 10**9) if r[1] not in tri)


def metrics():
    import next as nx
    import packet_extras as px
    import daodb

    adopted = sum(
        1
        for line in open(REPO / "build" / "driver.jsonl", encoding="utf-8")
        if '"adopt:' in line and '"result": "match"' in line
    )
    adopted += sum(
        1
        for line in open(
            REPO / "build" / "consolidate" / "adopt.jsonl", encoding="utf-8"
        )
        if '"ok": true' in line
    )
    return dict(
        functions=len(nx.matched()),
        classes=len(px.verified_headers(daodb)),
        adopted=adopted,
        when=now(),
    )


def requeue_setasides(verified_before):
    """Set-asides that failed every layer whose class gained a verified header since the round began, once each."""
    import packet_extras as px
    import daodb
    import triage

    verified = set(px.verified_headers(daodb))
    new = verified - set(verified_before)
    t = daodb.table()
    n = 0
    for p in (REPO / "build" / "triage").glob("0x*.json"):
        it = read(p, {})
        if not str(it.get("reason", "")).startswith("gave up at the top tier"):
            continue
        name = str((t.get(int(p.stem, 16)) or {}).get("name") or it.get("name") or "")
        owner = name.rsplit("::", 1)[0] if "::" in name else ""
        if owner in new:
            triage.requeue(
                p.stem,
                "",
                "RETRY, new context: class %s now has a verified header (include/), which this "
                "function did not have at its last attempt. Start from the best earlier attempt."
                % owner,
                kind="deep",
                layer=2,
                effort="xhigh",
                budget=40,
                why="iterate: class %s verified" % owner,
            )
            n += 1
    return n


_last_ship = [0.0]


def mech_running():
    """Is a mechanical adoption pass (tools/adopt.py --all) running?"""
    r = subprocess.run(
        [
            "powershell",
            "-NoProfile",
            "-Command",
            "@(Get-CimInstance Win32_Process -Filter \"Name='python.exe'\" | Where-Object "
            "{ $_.CommandLine -match 'adopt.py --all' }).Count",
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    try:
        return int(r.stdout.strip() or 0) > 0
    except ValueError:
        return False


def ship(why):
    """Commit and push what was filed: drive.py commits only after 50 new function matches, so adopted and consolidated
    files were not being shipped (2026-11-22 14:23: 106 files waiting)."""
    try:
        import gitsync

        r = gitsync.commit_and_push(push=True, log=lambda m: log("ship: %s" % m))
        log("ship (%s): %s" % (why, r))
    except Exception as e:
        log("ship (%s) failed: %s" % (why, type(e).__name__))
    _last_ship[0] = time.time()


def wait(cond, what, poll=120, limit=6 * 3600):
    t0 = time.time()
    while time.time() - t0 < limit:
        if time.time() - _last_ship[0] > 1800:
            ship("every 30 minutes")
        if cond():
            ship("end of " + what)
            return True
        time.sleep(poll)
    log("%s: still not done after %d h; moving on" % (what, limit // 3600))
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-functions", type=int, default=10)
    ap.add_argument("--min-classes", type=int, default=2)
    ap.add_argument("--status", action="store_true")
    a = ap.parse_args()
    if a.status:
        for line in (
            (OUT / "rounds.jsonl").read_text(encoding="utf-8").splitlines()
            if (OUT / "rounds.jsonl").exists()
            else []
        ):
            print(line)
        print(read(STATE, {}))
        return 0
    state = read(STATE, {}) or {}
    rnd = state.get("round", 0)
    while True:
        rnd += 1
        if (
            state.get("current", {}).get("round") == rnd
        ):  # a restart in the middle of this round: keep its baseline
            start, verified_before = (
                state["current"]["start"],
                state["current"]["verified_before"],
            )
            log("round %d resumes (baseline %s)" % (rnd, start))
        else:
            start = metrics()
            verified_before = list(
                __import__("packet_extras").verified_headers(__import__("daodb"))
            )
            state["current"] = dict(
                round=rnd, start=start, verified_before=verified_before
            )
            STATE.write_text(json.dumps(state), encoding="utf-8")
            log("round %d begins: %s" % (rnd, start))
        # a restart resumes at the phase it was in, not the first (2026-11-22 14:24: a restart in the adopt phase went
        # back to decompile and would have redone consolidation)
        done = state["current"].setdefault("done", [])

        def finished(phase, done=done, state=state):
            done.append(phase)
            STATE.write_text(json.dumps(state), encoding="utf-8")
            log("phase %s done" % phase)

        if "decompile" not in done:
            # 1. decompile: functions (and any class jobs) until the function queue is empty on both machines
            set_work("all")
            time.sleep(120)
            # done when nothing is running on either machine: the queue also lists functions whose last attempt gave up,
            # which the pipeline does not retry until they are requeued, so it never reaches zero (2026-11-22)
            # a phase is done when at most 5 jobs are left on both machines: the last deep retries take up to 40 minutes
            # and the next phase runs alongside them instead of both machines idling (2026-11-22 12:41)
            wait(lambda: active_kinds()["function"] + vm_left() <= 5, "decompile")
            finished("decompile")
        if "consolidate" not in done:
            # 2. consolidate: mechanical pass, then class jobs until none is left
            rc, out = run(["tools/consolidate_drive.py", "script"])
            rc, out = run(["tools/consolidate_drive.py", "recheck"])
            if inventory("classes"):
                set_work("all")
                time.sleep(120)
                wait(
                    lambda: (
                        inventory("classes") == 0
                        and active_kinds()["class"] + vm_left() <= 5
                    ),
                    "consolidate",
                )
            finished("consolidate")
        # 3. adopt: the mechanical pass in the background and adoption jobs at once (the pass can take hours; a job
        # whose file the pass changes is rejected and retried, so the two are safe together; 2026-11-22)
        if "adopt" not in done:
            # a pass left running by a previous loop process is waited for, not started twice
            if mech_running():

                def mech_done():
                    return not mech_running()
            else:
                mech = subprocess.Popen(
                    [sys.executable, "tools/adopt.py", "--all", "--min-files", "2"],
                    cwd=REPO,
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                )

                def mech_done(proc=mech):
                    return proc.poll() is not None

            set_work("all")
            time.sleep(
                120
            )  # let both machines dispatch before judging; files that failed every layer stay counted
            wait(
                lambda check=mech_done: (
                    check() and active_kinds()["adopt"] + vm_left() <= 5
                ),
                "adopt",
                limit=6 * 3600,
            )
            finished("adopt")
        end = metrics()
        gained = dict(
            functions=end["functions"] - start["functions"],
            classes=end["classes"] - start["classes"],
            adopted=end["adopted"] - start["adopted"],
        )
        # review before anything goes back on the queue (the user, 2026-11-22: "Before we just throw something onto
        # the queue again, analyze the findings and see if there's anything we can improve to help the next round")
        go = OUT / ("continue-%d" % rnd)
        (OUT / ("review-%d.json" % rnd)).write_text(
            json.dumps(
                dict(round=rnd, start=start, end=end, gained=gained, when=now())
            ),
            encoding="utf-8",
        )
        set_work("all")
        log(
            "round %d measured: gained %s; waiting for review (create %s to continue)"
            % (rnd, gained, go.name)
        )
        while not go.exists():
            time.sleep(60)
        requeued = requeue_setasides(verified_before)
        row = dict(round=rnd, start=start, end=end, gained=gained, requeued=requeued)
        with open(OUT / "rounds.jsonl", "a", encoding="utf-8") as f:
            f.write(json.dumps(row) + "\n")
        state = dict(
            round=rnd, last=row
        )  # 'current' cleared: the next round takes a new baseline
        STATE.write_text(json.dumps(state), encoding="utf-8")
        log(
            "round %d done: gained %s; requeued %d set-asides" % (rnd, gained, requeued)
        )
        if (
            gained["functions"] < a.min_functions
            and gained["classes"] < a.min_classes
            and requeued == 0
        ):
            set_work("all")
            log(
                "STOP: round %d added %d functions and %d classes (below %d and %d); no more improvement"
                % (
                    rnd,
                    gained["functions"],
                    gained["classes"],
                    a.min_functions,
                    a.min_classes,
                )
            )
            return 0


if __name__ == "__main__":
    raise SystemExit(main())
