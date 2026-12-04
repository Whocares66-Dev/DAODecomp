#!/usr/bin/env python3
"""List functions to decompile next: engine and library code (not compiler-generated, not a library's own object code),
not yet matched, not claimed, easiest first. Unnamed library functions come as FUN_<addr>: the agent proposes a name.
A NONMATCHING function (unmatched but logically equivalent, tools/nonmatching.py) keeps its annotation: decompiled.

usage: python tools/next.py [--n 20] [--min 8] [--max 200] [--subsystem Core] [--claim AGENT]
       python tools/next.py --release 0x00401030

Easiest = small, named, every callee named, one address range, few branches. --claim writes the first pick to
build/claims/<addr> with the agent's label (a claim older than 3 hours is free again) and prints only its address.
"""

import argparse
import json
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import nonmatching  # noqa: E402

CLAIMS = daodb.REPO / "build" / "claims"
FAILED = daodb.REPO / "build" / "attempts.jsonl"


def matched():
    out = set()
    for p in (daodb.REPO / "src").rglob("*.cpp"):
        try:
            text = p.read_text(errors="replace")
        except OSError:
            continue  # renamed or sent back while we listed src/ (a sync, 2026-11-20)
        for m in re.finditer(r"//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)", text):
            out.add(int(m.group(1), 16))
    return out


def claimed():
    out = set()
    if CLAIMS.exists():
        for p in CLAIMS.glob("0x*"):
            try:
                if (
                    time.time() - p.stat().st_mtime < 3 * 3600
                    or p.read_text().startswith("vm-batch ")
                ):
                    out.add(int(p.name, 16))
            except FileNotFoundError:
                continue
    return out


def gave_up():
    out = {}
    if FAILED.exists():
        for line in FAILED.read_text(encoding="utf-8").splitlines():
            r = json.loads(line)
            if not r["address"].startswith("0x"):
                continue
            a = int(r["address"], 16)
            if r.get("result") == "giveup":
                out[a] = out.get(a, 0) + 1
            elif (
                r.get("result") == "note"
            ):  # a coordinator's note says how to do it: retry soon
                out[a] = 0
    return out


# triage reasons that hold a function back: a name problem (the bytes match; a rename for the address library) and a
# tool problem (the checker first). A custom register convention is ordinary work: the function needs its partner's
# body in its own file (AGENTS.md). Not triage's 'compiler-generated': the 30 so marked are real code
# (EclipseGame::Initialize ...); compiler output is recognised from the code instead (candidates()).
SET_ASIDE = ("name problem", "tool problem")


def set_aside():
    """Addresses no agent can fix by decompiling, by their triage reason (build/triage): a name problem (the bytes
    match; a rename for the address library), compiler-generated (no source of its own), a tool problem (the checker
    first); and anything dropped. The user, 2026-11-22: never
    send these to agents."""
    out = set()
    triage = daodb.REPO / "build" / "triage"
    for p in list(triage.glob("0x*.json")) + list(
        (triage / "dropped").glob("0x*.json")
    ):
        try:
            a = int(p.stem, 16)
        except ValueError:
            continue
        if p.parent.name == "dropped":
            out.add(a)
            continue
        try:
            reason = str(json.loads(p.read_text(encoding="utf-8")).get("reason", ""))
        except (OSError, ValueError):
            continue
        if any(reason.startswith(k) or k + ":" in reason for k in SET_ASIDE):
            out.add(a)
    return out


def queue_included():
    """Third-party functions the coordinator queued for agents (build/queue-include.txt, one address a line): a
    library addr-lib-agent marked ready, whose code no source or library build reproduces."""
    p = daodb.REPO / "build" / "queue-include.txt"
    if not p.exists():
        return set()
    return {
        int(line.split()[0], 16)
        for line in p.read_text(encoding="utf-8").splitlines()
        if line.strip().startswith("0x")
    }


def library_covered():
    """Functions that are a library's own object code byte for byte (DAOAddressLibrary data/libmatch.csv, how=bytes):
    the original source exists and compiles to them, so no agent rewrites them; the final build links the library."""
    import csv

    p = daodb.ADDRLIB / "data" / "libmatch.csv"
    out = set()
    if p.exists():
        with open(p, encoding="utf-8") as f:
            for r in csv.DictReader(f):
                if r.get("how") == "bytes":
                    out.add(int(r["address"], 16))
    return out


def compiler_made():
    """Addresses verified to be compiler-generated code still carrying a source-like name in the table (deleting
    destructors named ~Class, adjustor thunks): dev/to-addr-lib-*-deleting-dtors.tsv until the rename lands, plus
    any function whose body is the deleting-destructor pattern by itself."""
    out = set()
    # compiler code addr-lib-agent cannot attribute yet (no owner or target named): set aside whatever its name
    left = daodb.ADDRLIB / "build" / "for-decomp" / "compiler-generated-left.tsv"
    if left.exists():
        for line in left.read_text(encoding="utf-8").splitlines()[1:]:
            m = re.match(r"\s*(0x[0-9A-Fa-f]{8})", line)
            if m:
                out.add(int(m.group(1), 16))
    for p in (daodb.REPO / "dev").glob("to-addr-lib-*deleting-dtors.tsv"):
        for line in p.read_text(encoding="utf-8").splitlines()[1:]:
            if line.strip():
                out.add(int(line.split("\t")[0], 16))
    return out


_CACHE = {}
# the open-source libraries the build compiles from their own sources (BUILD.md section 4): their code is linked, never
# decompiled (the user, 2026-12-02); NxuStream2 is named NXU:: in the PhysX bucket, its TinyXML copy NXU:: or TiXml.. A function
# of these buckets our source writes on purpose (the game's own zlib allocator hooks) stays listed.
BUILT_FROM_SOURCE = (
    "ThirdParty:TinyXML",
    "ThirdParty:expat",
    "ThirdParty:zlib",
    "ThirdParty:libjpeg",
)


def library_code():
    """Addresses of library code: the VC8 standard library (named std:: or in the ThirdParty:STL bucket; unnamed
    ones are FUN_... there), the C runtime (ThirdParty:CRT) and the open-source libraries built from source
    (BUILT_FROM_SOURCE, NXU::). The compiler produces the templates from the real
    headers where the engine uses them, the rest is linked from the runtime: never decompiled (the user, 2026-11-22)."""
    lib = _CACHE.get("library")
    if lib is None:
        subs = daodb.subsystems()
        lib = {
            addr
            for addr, t in daodb.table().items()
            if t["kind"] == "function"
            and (
                (t["name"] or "").startswith("std::")
                or (subs.get(t["id"]) or ("",))[0]
                in ("ThirdParty:STL", "ThirdParty:CRT")
            )
        }
        ours = matched()
        lib |= {
            addr
            for addr, t in daodb.table().items()
            if t["kind"] == "function"
            and addr not in ours
            and (
                (subs.get(t["id"]) or ("",))[0] in BUILT_FROM_SOURCE
                or (t["name"] or "").startswith(("NXU::", "TiXml"))
            )
        }
        # every function removed as library code, including copies the address library files under another library
        # (e.g. 0x00898FC0, std::vector's _Xlen in the Logitech LCD library): dev/std-functions-removed.tsv
        removed = daodb.REPO / "dev" / "std-functions-removed.tsv"
        if removed.exists():
            for line in removed.read_text(encoding="utf-8").splitlines()[1:]:
                head = line.split("\t", 1)[0].strip()
                if head.lower().startswith("0x"):
                    lib.add(int(head, 16))
        _CACHE["library"] = lib
    return lib


WORKLIST = daodb.REPO / "dev" / "worklist.tsv"


def worklist(where="cpp"):
    """The checklist's functions still to decompile whose source goes where `where` says (dev/worklist.tsv, written by
    tools/worklist.py): what next.py offers. None if the list does not exist."""
    if not WORKLIST.exists():
        return None
    out = set()
    for line in WORKLIST.read_text(encoding="utf-8").splitlines()[1:]:
        f = line.split("	")
        if len(f) >= 4 and f[2] == where and f[3] == "no":
            out.add(int(f[0], 16))
    return out


def candidates(lo, hi, subsystem=None, *, only=None, from_list=True, set_asides=True):
    """Functions to offer, easiest first: from the checklist (dev/worklist.tsv) unless from_list is False (how
    tools/worklist.py builds that list)."""
    if only is None and from_list:
        only = worklist()
    done, held, fails = matched(), claimed(), gave_up()
    covered = (
        library_covered() | compiler_made() | (set_aside() if set_asides else set())
    )
    library = library_code()
    included = queue_included()
    subs = daodb.subsystems()
    for addr, t in daodb.table().items():
        if only is not None and addr not in only:
            continue
        if t["kind"] != "function" or addr in done or addr in held:
            continue
        sub, _cls, how = (subs.get(t["id"]) or ("unknown", "", ""))[:3]
        # libraries are queued too (the user, 2026-11-20), mixed in by difficulty; the compiler's and linker's own
        # code is not
        if (
            sub.startswith(("Compiler:", "Linker:"))
            or sub == "unknown"
            or (subsystem and sub != subsystem)
        ):
            continue
        if (
            how == "owner"
        ):  # part of another function's exception handling: comes with that function
            continue
        name = t["name"]
        if not name:
            if not sub.startswith("ThirdParty:") and addr not in included:
                continue  # an unnamed engine function: 17 left (2026-11-20), named before they are queued
            name = (
                "FUN_%08X" % addr
            )  # an unnamed library function: the agent proposes its name
        if name.startswith(("Stub::", "Unwind@", "Catch@", "Catch_All@", "EhHandler@")):
            continue
        if (
            "`" in name
        ):  # compiler-generated (deleting destructors, adjustor thunks): checked through vftables
            continue
        if name.endswith(
            "::except_block"
        ):  # a piece of its owner function (addr-lib-agent, 2026-11-20)
            continue
        if addr in library:
            # the VC8 standard library and C runtime: the compiler produces the templates from the real headers where
            # the engine uses them; the rest is linked from Microsoft's runtime. Never written by hand (the user,
            # 2026-11-22). By the address library's subsystem too: unnamed STL functions are FUN_... there.
            continue
        if addr in covered:
            continue
        if "<" in name.split("(")[0].rsplit("::", 1)[0]:
            continue  # a member of a template instance (ECDynArray<T>, WStringMap<V> ...): the compiler instantiates it
            # from the template in the class's header; it has no source of its own
        size = daodb.extent(addr)
        if size is None or not lo <= size <= hi:
            continue
        f = daodb.facts(addr)
        if not f:
            continue
        dis = f.get("disassembly", "")
        if (
            re.search(
                r": (?:SUB|ADD) ECX, ?-?0x[0-9a-f]+\s*\n[0-9a-f]{8}: JMP ", dis, re.I
            )
            and f.get("instructions", 9) <= 2
        ):
            continue  # an adjustor thunk the compiler writes
        m = re.search(r"^[0-9a-f]{8}: JMP 0x([0-9a-f]{8})\s*$", dis, re.I | re.M)
        if (
            m
            and f.get("instructions", 9) == 1
            and daodb.table().get(int(m.group(1), 16), {}).get("name") == name
        ):
            continue  # one jmp to a function of the same name: compiler-made, no source of its own (addr-lib #19)
        n = f.get("instructions", 9)
        if n == 1 and re.search(
            r"^[0-9a-f]{8}: JMP dword ptr \[0x[0-9a-f]+\]\s*$", dis, re.I | re.M
        ):
            continue  # an import thunk (jmp through the import table): the linker writes it
        if n == 2 and re.search(
            r"^[0-9a-f]{8}: MOV EAX, ?dword ptr \[ECX\]\s*\n[0-9a-f]{8}: JMP dword ptr \[EAX"
            r"(?: ?\+ ?0x[0-9a-f]+)?\]\s*$",
            dis,
            re.I | re.M,
        ):
            continue  # a vcall thunk (a member-function pointer to a virtual): the compiler writes it
        if name.rsplit("::", 1)[-1].startswith("~") and (
            n == 2
            and re.search(
                r"^[0-9a-f]{8}: MOV dword ptr \[ECX\], ?0x[0-9a-f]+\s*\n[0-9a-f]{8}: RET\s*$",
                dis,
                re.I | re.M,
            )
            or n == 1
            and re.search(r"^[0-9a-f]{8}: JMP 0x[0-9a-f]+\s*$", dis, re.I | re.M)
        ):
            continue  # a destructor that only resets the vftable or only jumps to another destructor: an inline
            # (or implicit) destructor's out-of-line copy, which comes from the class's header
        callees = [c for c in f.get("callees", []) if not c.get("external")]
        unnamed = sum(
            1
            for c in callees
            if not daodb.table().get(int(c["address"], 16), {}).get("name")
        )
        # harder kinds come after the easy ones: a switch's jump table, a template instance (its arguments are often
        # unknown, <?>), a function whose exception-handling pieces sit elsewhere (several ranges)
        switch = any(
            i.get("kind") == "jump" and "*" in (i.get("ins") or "")
            for i in (f.get("indirect") or [])
        )
        cost = (
            size
            + 40 * unnamed
            + 30 * len(f.get("branches", []))
            + 200 * fails.get(addr, 0)
            + (300 if switch else 0)
            + (150 if "<" in name else 0)
            + (100 if len(f.get("ranges", [])) > 1 else 0)
        )
        yield cost, addr, size, sub, name


def claim(rows, label):
    """Exclusively claim the first still-free candidate in the supplied order."""
    CLAIMS.mkdir(parents=True, exist_ok=True)
    for _, addr, *_ in rows:
        try:  # exclusive create: two agents claiming at once never get the same function
            with open(CLAIMS / ("0x%08X" % addr), "x") as f:
                f.write(label)
        except FileExistsError:
            continue
        return "0x%08X" % addr
    return None


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--n", type=int, default=20)
    ap.add_argument("--min", type=int, default=8)
    ap.add_argument("--max", type=int, default=200)
    ap.add_argument("--subsystem")
    ap.add_argument("--claim")
    ap.add_argument("--release")
    a = ap.parse_args()
    if a.release:
        f = CLAIMS / ("0x%08X" % int(a.release, 16))
        print("released %s" % f.name if f.exists() else "no claim on %s" % f.name)
        f.unlink(missing_ok=True)
        return 0
    rows = sorted(candidates(a.min, a.max, a.subsystem))
    if a.claim:
        if not rows:
            print("none")
            return 1
        addr = claim(rows, a.claim)
        if addr:
            print(addr)
            return 0
        print("none")
        return 1
    for _cost, addr, size, sub, name in rows[: a.n]:
        print("0x%08X %5d %-12s %s" % (addr, size, sub, name))
    print(
        "(%d candidates; %d NONMATCHING functions count as decompiled)"
        % (len(rows), len(nonmatching.equivalent()))
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
