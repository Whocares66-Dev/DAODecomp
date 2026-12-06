#!/usr/bin/env python3
"""Concurrency stress test for tools/pch_build.py project PCHs.

Starts many worker processes that compile project-PCH consumers through tools/daocheck.py's
compile_unit() (the same path build_objs.py and every daocheck run take), optionally while other
processes force-rebuild the PCHs those consumers read, and reports every failed compile with its
exit code and output. A healthy PCH cache gives 0 failures however hard it is pushed.

Run it against an isolated cache so live worktrees are never disturbed:

  set DAO_PCH_CACHE_ROOT=C:\\project\\DAODecomp\\build\\pch-stress
  python tools/pch_stress.py --workers 12 --seconds 120 --rebuilders 2

  --cold          empty the (isolated) cache first, so every worker races to build the same PCHs
  --rebuilders N  N processes that keep force-rebuilding the sample's PCHs while workers compile
  --kill-every S  also kill one of this test's own cl.exe (never another worktree's) about every S
                  seconds, as another agent's `Stop-Process` on every cl.exe did on 2026-12-05
  --files ...     consumer sources to compile (default: a sample from several PCHs, both buckets)
"""

import argparse
import json
import os
from pathlib import Path
import random
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

DEFAULT_FILES = [
    "src/Rendering/ValueRef.cpp",  # GraphicsPCH, bucket B (/Z7)
    "src/Rendering/VertexPool.cpp",  # GraphicsPCH, bucket B (/Z7)
    "src/Rendering/SoundPlayParams.cpp",  # GraphicsPCH, bucket A
    "src/World/CCModule.cpp",  # WorldPCH, bucket A
    "src/World/CCTrigger.cpp",  # WorldPCH, bucket A
    "src/World/ModelPlacementOverrides.cpp",  # WorldPCH, bucket B
    "src/Core/CoreListIterator.cpp",  # CorePCH, bucket A
    "src/Core/WStringPair.cpp",  # CorePCH, bucket B
    "src/GUI/GUIPaperdollStl.cpp",  # GUIPCH, bucket A
    "src/Game/MoveUpdateFrame.cpp",  # GamePCH, bucket A
    "src/Physics/ClothMeshPrototype.cpp",  # PhysicsPCH, bucket B
    "src/AI/AStarNodeMap.cpp",  # AIPCH, bucket B
]

NO_WINDOW_LOW = 0x08000000 | 0x00004000


def _flags(src):
    import daocheck

    return daocheck.source_flags(src).split()


def worker(args):
    """Compile the given sources in a loop until the deadline; one JSON line per compile."""
    import daocheck

    files = [ROOT / f for f in args.files]
    deadline = time.time() + args.seconds
    out = open(args.out, "a", encoding="utf-8")
    tmp_root = ROOT / "build" / "out" / "tmp"
    tmp_root.mkdir(parents=True, exist_ok=True)
    rnd = random.Random(os.getpid())
    while time.time() < deadline:
        src = rnd.choice(files)
        wd = Path(tempfile.mkdtemp(prefix="pchstress", dir=str(tmp_root)))
        t0 = time.time()
        try:
            try:
                code, text, obj, _asm = daocheck.compile_unit(src, _flags(src), wd)
                exc = None
            except BaseException as e:  # noqa: BLE001 - a crash is a result here
                code, text, obj, exc = None, "", None, "%s: %s" % (type(e).__name__, e)
            rec = {
                "src": src.relative_to(ROOT).as_posix(),
                "code": code,
                "ok": code == 0 and obj is not None and obj.exists(),
                "out": text[-800:],
                "exc": exc,
                "secs": round(time.time() - t0, 2),
            }
        finally:
            shutil.rmtree(wd, ignore_errors=True)
        out.write(json.dumps(rec) + "\n")
        out.flush()
    out.close()
    return 0


def rebuilder(args):
    """Force-rebuild the sample's PCHs over and over until the deadline."""
    import pch_build

    reg = pch_build.discover_pchs(ROOT)
    plans = {}
    for f in args.files:
        src = ROOT / f
        text = src.read_text(encoding="utf-8", errors="replace")
        spec = pch_build.detect_pch(src, text=text, root=ROOT, registry=reg)
        if spec is not None:
            fl = _flags(src)
            plans[(spec["name"], tuple(pch_build.normalize_flags(fl)[0]))] = (spec, fl)
    deadline = time.time() + args.seconds
    out = open(args.out, "a", encoding="utf-8")
    rnd = random.Random(os.getpid() + 1)
    items = list(plans.values())
    while time.time() < deadline:
        spec, fl = rnd.choice(items)
        t0 = time.time()
        try:
            res = pch_build.ensure_pch(spec, fl, force=True, root=ROOT)
            ok, err = res["ok"], res["error"]
        except BaseException as e:  # noqa: BLE001
            ok, err = False, "%s: %s" % (type(e).__name__, e)
        out.write(
            json.dumps(
                {
                    "rebuild": spec["name"],
                    "ok": ok,
                    "err": (err or "")[-400:],
                    "secs": round(time.time() - t0, 2),
                }
            )
            + "\n"
        )
        out.flush()
        time.sleep(args.pause)
    out.close()
    return 0


def killer(args):
    """Like another agent's `Get-Process cl | Stop-Process -Force`, but only ever this test's own cl.exe
    (consumer compiles in pchstress work folders, PCH builds in the isolated cache): every
    --kill-every seconds one of them, at random, is killed mid-compile."""
    import pch_build

    cache = str(pch_build.pch_cache_root(ROOT)).lower()
    mine = str(ROOT / "build" / "out" / "tmp" / "pchstress").lower()
    query = (
        "Get-CimInstance Win32_Process -Filter \"Name='cl.exe'\" | "
        "ForEach-Object { '{0}|{1}' -f $_.ProcessId, $_.CommandLine }"
    )
    deadline = time.time() + args.seconds
    out = open(args.out, "a", encoding="utf-8")
    rnd = random.Random(os.getpid() + 2)
    while time.time() < deadline:
        time.sleep(args.kill_every * rnd.uniform(0.5, 1.5))
        listing = subprocess.run(
            ["powershell", "-NoProfile", "-Command", query],
            capture_output=True,
            text=True,
            creationflags=NO_WINDOW_LOW if os.name == "nt" else 0,
        ).stdout
        victims = []
        for line in listing.splitlines():
            pid, _, cmd = line.partition("|")
            low = cmd.lower()
            if pid.strip().isdigit() and (mine in low or cache in low):
                victims.append((int(pid), "pch" if "/yc" in low else "consumer"))
        if not victims:
            continue
        pid, kind = rnd.choice(victims)
        r = subprocess.run(
            ["taskkill", "/F", "/PID", str(pid)],
            capture_output=True,
            text=True,
            creationflags=NO_WINDOW_LOW if os.name == "nt" else 0,
        )
        out.write(json.dumps({"kill": kind, "pid": pid, "ok": r.returncode == 0}) + "\n")
        out.flush()
    out.close()
    return 0


def summarize(paths):
    compiles, fails, rebuilds, rb_fail, kills = 0, [], 0, [], 0
    for p in paths:
        if not Path(p).exists():
            continue
        for line in Path(p).read_text(encoding="utf-8").splitlines():
            r = json.loads(line)
            if "kill" in r:
                kills += r["ok"]
                continue
            if "rebuild" in r:
                rebuilds += 1
                if not r["ok"]:
                    rb_fail.append(r)
                continue
            compiles += 1
            if not r["ok"]:
                fails.append(r)
    print(
        "compiles %d, failed %d; forced PCH rebuilds %d, failed %d; cl.exe killed %d"
        % (compiles, len(fails), rebuilds, len(rb_fail), kills)
    )
    groups = {}
    for r in fails:
        lines = [ln.strip() for ln in (r["out"] or "").splitlines() if ln.strip()]
        errs = [ln for ln in lines if "error" in ln.lower()]
        first = r["exc"] or (errs or lines or ["<no text>"])[0]
        key = (r["code"], first[:160])
        groups.setdefault(key, []).append(r["src"])
    for (code, first), srcs in sorted(groups.items(), key=lambda kv: -len(kv[1])):
        print("  %4d x  exit=%s  %s   e.g. %s" % (len(srcs), code, first or "<no text>", srcs[0]))
    for r in rb_fail[:5]:
        print("  rebuild FAIL %s: %s" % (r["rebuild"], r["err"]))
    return len(fails)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--workers", type=int, default=12)
    ap.add_argument("--rebuilders", type=int, default=0)
    ap.add_argument("--seconds", type=float, default=120)
    ap.add_argument("--pause", type=float, default=1.0, help="rebuilder pause between forced builds")
    ap.add_argument("--cold", action="store_true", help="empty the PCH cache first")
    ap.add_argument(
        "--kill-every",
        type=float,
        default=0,
        help="also kill one of this test's cl.exe about every N seconds (0: never)",
    )
    ap.add_argument("--files", nargs="*", default=DEFAULT_FILES)
    ap.add_argument("--role", choices=("worker", "rebuilder", "killer"), help=argparse.SUPPRESS)
    ap.add_argument("--out", help=argparse.SUPPRESS)
    ap.add_argument("--summarize", nargs="*", help="only summarize existing result files")
    args = ap.parse_args()

    if args.summarize is not None:
        return 1 if summarize(args.summarize) else 0
    if args.role == "worker":
        return worker(args)
    if args.role == "rebuilder":
        return rebuilder(args)
    if args.role == "killer":
        return killer(args)

    import pch_build

    cache = pch_build.pch_cache_root(ROOT)
    if not os.environ.get("DAO_PCH_CACHE_ROOT"):
        print("refusing to run without DAO_PCH_CACHE_ROOT (an isolated PCH cache)", file=sys.stderr)
        return 2
    print("PCH cache: %s" % cache)
    if args.cold and cache.exists():
        shutil.rmtree(cache)
    res_dir = Path(tempfile.mkdtemp(prefix="pchstress-results-", dir=str(ROOT / "build" / "out")))
    procs, outs = [], []
    common = ["--seconds", str(args.seconds), "--pause", str(args.pause)]
    common += ["--kill-every", str(args.kill_every), "--files"] + list(args.files)
    roles = (("killer", 1 if args.kill_every > 0 else 0), ("rebuilder", args.rebuilders), ("worker", args.workers))
    for role, n in roles:
        for i in range(n):
            o = res_dir / ("%s%02d.jsonl" % (role, i))
            outs.append(o)
            procs.append(
                subprocess.Popen(
                    [sys.executable, __file__, "--role", role, "--out", str(o)] + common,
                    cwd=str(ROOT),
                    creationflags=NO_WINDOW_LOW if os.name == "nt" else 0,
                )
            )
    for p in procs:
        p.wait()
    print("results: %s" % res_dir)
    return 1 if summarize(outs) else 0


if __name__ == "__main__":
    raise SystemExit(main())
