"""Startup-state diff (dev only): the original exe and the custom exe run to the same point, and every writable global of
the exe (.data with its zero-fill) is compared with what our image holds for it, value by value. One run lists every
global the startup left different, instead of one crash per build.

  stop points  an exe address both processes reach (default 0x00416AD0, WinMain's entry: every static initializer has
               run) and, for ours, the image address the build's address map gives it (build/custom-exe/addrmap.json,
               written by tools/custom_exe.py build: every exe range the image holds, source or exe-filled);
  comparison   each exe .data range our image holds is read in both processes. A dword the exe relocates (a pointer
               in the exe's image), or whose value lies in the exe's image, is a pointer: it matches when ours points
               at the image address of the same exe address (the address map), null matches null, and two values
               outside both images (heap, stack, DLLs) count as matching when both are set. Other bytes compare as they
               are;
  rows         per differing range (a source symbol of ours or an exe-filled piece): kind (null vs set, set vs null,
               wrong pointer target, pointer into nothing of ours, wrong scalar), the first differing offsets and
               values. Exe ranges our image holds nothing for are listed with whether the exe holds a non-zero value.

Both runs start in the given folder (a copy of the game's bin_ship without mods, e.g. bin_decomp) with that folder as
working directory, under the exe_triage debug loop; each process is ended at its stop point.
usage: python tools/link/snapshot_diff.py --gog <dir>/DAOrigins_gog.exe --ours <dir>/DAOrigins_decomp.exe
                                         [--stop 0x00416AD0] [--timeout 120] [--out build/custom-exe/snapshot.json]
"""

import argparse
import bisect
import ctypes
import json
import os
import struct
import sys
import time
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
import exe_triage as T  # noqa: E402
import exefill as X  # noqa: E402
import linklib as L  # noqa: E402
from coff import Pe  # noqa: E402

k32 = T.k32


def run_to(exe, cwd, stop, ranges, timeout):
    """Start exe in cwd under the debugger, stop at address stop (once), read the [(address, size)] ranges and end
    the process. Returns ({address: bytes}, note)."""
    os.environ["_NO_DEBUG_HEAP"] = "1"
    si = T.STARTUPINFO()
    si.cb = ctypes.sizeof(si)
    pi = T.PROCESS_INFORMATION()
    if not k32.CreateProcessW(
        None,
        ctypes.create_unicode_buffer('"%s"' % exe),
        None,
        None,
        False,
        T.DEBUG_ONLY_THIS_PROCESS,
        None,
        str(cwd),
        ctypes.byref(si),
        ctypes.byref(pi),
    ):
        raise SystemExit("CreateProcess failed: %d" % ctypes.get_last_error())
    ev = T.DEBUG_EVENT()
    t0, out, note = time.time(), None, "timeout"
    try:
        while time.time() - t0 < timeout:
            if not k32.WaitForDebugEvent(ctypes.byref(ev), 500):
                continue
            status, code = T.DBG_CONTINUE, ev.dwDebugEventCode
            if code == T.CREATE_PROCESS_DEBUG_EVENT:
                if ev.u.CreateProcessInfo.hFile:
                    k32.CloseHandle(ev.u.CreateProcessInfo.hFile)
                T.read(pi.hProcess, stop, 1)
                k32.WriteProcessMemory(
                    pi.hProcess, ctypes.c_void_p(stop), b"\xcc", 1, None
                )
                k32.FlushInstructionCache(pi.hProcess, ctypes.c_void_p(stop), 1)
            elif code == T.LOAD_DLL_DEBUG_EVENT:
                if ev.u.LoadDll.hFile:
                    k32.CloseHandle(ev.u.LoadDll.hFile)
            elif code == T.EXCEPTION_DEBUG_EVENT:
                rec = ev.u.Exception.ExceptionRecord
                if (
                    rec.ExceptionCode in (T.STATUS_BREAKPOINT, T.STATUS_WX86_BREAKPOINT)
                    and (rec.ExceptionAddress or 0) == stop
                ):
                    out = {a: T.read(pi.hProcess, a, n) for a, n in ranges}
                    note = "stopped after %.1f s" % (time.time() - t0)
                    k32.TerminateProcess(pi.hProcess, 0)
                elif (
                    rec.ExceptionCode in (T.STATUS_BREAKPOINT, T.STATUS_WX86_BREAKPOINT)
                    and ev.u.Exception.dwFirstChance
                ):
                    pass
                elif ev.u.Exception.dwFirstChance:
                    status = T.DBG_EXCEPTION_NOT_HANDLED
                else:
                    note = "crashed before the stop point: 0x%08X at 0x%08X" % (
                        rec.ExceptionCode,
                        rec.ExceptionAddress or 0,
                    )
                    k32.TerminateProcess(pi.hProcess, 1)
                    status = T.DBG_EXCEPTION_NOT_HANDLED
            elif code == T.EXIT_PROCESS_DEBUG_EVENT:
                k32.ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, T.DBG_CONTINUE)
                break
            k32.ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, status)
    finally:
        k32.TerminateProcess(pi.hProcess, 0)
        k32.DebugActiveProcessStop(pi.dwProcessId)
        k32.CloseHandle(pi.hThread)
        k32.CloseHandle(pi.hProcess)
    return out, note


class AddrMap:
    def __init__(self, rows):
        self.rows = sorted(rows)
        self.los = [r[0] for r in self.rows]

    def find(self, a):
        k = bisect.bisect_right(self.los, a) - 1
        if k >= 0 and self.rows[k][0] <= a < self.rows[k][1]:
            return self.rows[k]
        return None

    def ours(self, a):
        r = self.find(a)
        return None if r is None else r[2] + a - r[0]


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--gog", required=True, help="the original exe in the run folder")
    ap.add_argument("--ours", required=True, help="the custom exe in the run folder")
    ap.add_argument(
        "--addrmap", default=str(L.ROOT / "build" / "custom-exe" / "addrmap.json")
    )
    ap.add_argument(
        "--stop",
        default="0x00416AD0",
        help="an exe address both reach (default: WinMain)",
    )
    ap.add_argument("--timeout", type=int, default=120)
    ap.add_argument(
        "--out", default=str(L.ROOT / "build" / "custom-exe" / "snapshot.json")
    )
    a = ap.parse_args()
    exe = X.Exe(L.daodb.EXE)
    amap = AddrMap(
        [tuple(r) for r in json.loads(Path(a.addrmap).read_text(encoding="utf-8"))]
    )
    stop = int(a.stop, 16)
    our_stop = amap.ours(stop)
    if our_stop is None:
        raise SystemExit("the stop point 0x%08X is not in our image" % stop)
    data = exe.sections[".data"]
    gog_mem, gog_note = run_to(
        Path(a.gog).resolve(),
        Path(a.gog).resolve().parent,
        stop,
        [(data["lo"], data["hi"] - data["lo"])],
        a.timeout,
    )
    print("[snapshot] original: %s" % gog_note, flush=True)
    rows_in = [r for r in amap.rows if r[1] > data["lo"] and r[0] < data["hi"]]
    our_mem, our_note = run_to(
        Path(a.ours).resolve(),
        Path(a.ours).resolve().parent,
        our_stop,
        [(r[2], r[1] - r[0]) for r in rows_in],
        a.timeout,
    )
    print("[snapshot] ours: %s" % our_note, flush=True)
    if not gog_mem or not our_mem:
        raise SystemExit("a process did not reach the stop point")
    g = gog_mem[data["lo"]]
    our_pe = Pe(str(Path(a.ours).resolve()))

    def same_target(v, w):
        # a pointer to constant data the address map does not hold (a merged string literal, a constant table):
        # the same bytes there in both files
        try:
            return exe.read(v, 16) == our_pe.read(w, 16)
        except Exception:
            return False

    in_exe = lambda v: exe.base <= v < exe.sections[".reloc"]["lo"]  # noqa: E731
    our_lo, our_hi = (
        min(r[2] for r in amap.rows),
        max(r[2] + r[1] - r[0] for r in amap.rows),
    )
    rows, kinds = [], Counter()
    for lo, hi, il, what in rows_in:
        lo2, hi2 = max(lo, data["lo"]), min(hi, data["hi"])
        ex = g[lo2 - data["lo"] : hi2 - data["lo"]]
        ou = our_mem.get(il) or b""
        ou = ou[lo2 - lo : hi2 - lo]
        if len(ou) < len(ex):
            rows.append(
                dict(
                    exe="0x%08X" % lo,
                    ours="0x%08X" % il,
                    what=what,
                    kinds=["unreadable in ours"],
                )
            )
            kinds["unreadable in ours"] += 1
            continue
        found, first = Counter(), []
        k = 0
        while k < len(ex):
            a_ = lo2 + k
            if k + 4 <= len(ex) and (
                a_ in exe.relocs
                or (a_ % 4 == 0 and in_exe(struct.unpack_from("<I", ex, k)[0]))
            ):
                v, w = (
                    struct.unpack_from("<I", ex, k)[0],
                    struct.unpack_from("<I", ou, k)[0],
                )
                if a_ not in exe.relocs and v == w:
                    kind = None  # not a pointer in the exe (text, a scalar that looks like an address): equal bytes
                elif (
                    in_exe(v)
                    and amap.ours(v) != w
                    and our_lo <= w < our_hi
                    and same_target(v, w)
                ):
                    kind = None
                elif in_exe(v):
                    want = amap.ours(v)
                    kind = (
                        None
                        if want == w
                        else "pointer into nothing of ours"
                        if want is None
                        else "set vs null"
                        if w == 0
                        else "wrong pointer target"
                    )
                elif (v == 0) != (w == 0):
                    kind = "null vs set" if v == 0 else "set vs null"
                else:
                    kind = (
                        None
                        if v == w or (v and w and not (our_lo <= w < our_hi))
                        else "wrong pointer target"
                    )
                if kind:
                    found[kind] += 1
                    if len(first) < 4:
                        first.append("+0x%X exe %08X ours %08X (%s)" % (k, v, w, kind))
                k += 4
                continue
            if a_ % 4 == 0 and k + 4 <= len(ex):
                v, w = (
                    struct.unpack_from("<I", ex, k)[0],
                    struct.unpack_from("<I", ou, k)[0],
                )

                def heap(x):
                    return x > 0xFFFF and not in_exe(x) and not our_lo <= x < our_hi

                if (heap(v) or v == 0) and (heap(w) or w == 0) and (v or w):
                    # pointers outside both images (heap, stack, DLLs): set or null is what can differ
                    if (v == 0) != (w == 0):
                        kind = "null vs set" if v == 0 else "set vs null"
                        found[kind] += 1
                        if len(first) < 4:
                            first.append(
                                "+0x%X exe %08X ours %08X (%s)" % (k, v, w, kind)
                            )
                    k += 4
                    continue
            if ex[k] != ou[k]:
                kind = (
                    "exe set, ours zero"
                    if ou[k] == 0
                    else "exe zero, ours set"
                    if ex[k] == 0
                    else "wrong scalar"
                )
                found[kind] += 1
                if len(first) < 4:
                    first.append(
                        "+0x%X exe %s ours %s (%s)"
                        % (k, ex[k : k + 8].hex(), ou[k : k + 8].hex(), kind)
                    )
            k += 1
        if found:
            kinds.update(set(found))
            rows.append(
                dict(
                    exe="0x%08X" % lo,
                    ours="0x%08X" % il,
                    size=hi - lo,
                    what=what,
                    kinds=dict(found),
                    first=first,
                )
            )
    # exe globals our image holds nothing for
    held = sorted((r[0], r[1]) for r in rows_in)
    missing, pos = [], data["lo"]
    for lo, hi in held + [(data["hi"], data["hi"])]:
        if lo > pos:
            seg = g[pos - data["lo"] : lo - data["lo"]]
            missing.append(
                dict(
                    exe="0x%08X" % pos, size=lo - pos, nonzero=sum(1 for b in seg if b)
                )
            )
        pos = max(pos, hi)
    tab = L.daodb.table()
    for r in rows + missing:
        n = tab.get(int(r["exe"], 16), {}).get("name")
        if n:
            r["exe_name"] = n
    result = dict(
        stop="0x%08X" % stop,
        original=gog_note,
        ours=our_note,
        ranges_compared=len(rows_in),
        differing=len(rows),
        by_kind=dict(kinds.most_common()),
        exe_ranges_without_counterpart=len(missing),
        without_counterpart_nonzero=sum(1 for m in missing if m["nonzero"]),
        rows=rows,
        missing=missing,
    )
    Path(a.out).write_text(json.dumps(result, indent=1), encoding="utf-8")
    print(
        "[snapshot] %d ranges compared, %d differ: %s; %d exe ranges without a counterpart (%d hold non-zero "
        "bytes); %s"
        % (
            len(rows_in),
            len(rows),
            dict(kinds.most_common()),
            len(missing),
            result["without_counterpart_nonzero"],
            a.out,
        )
    )


if __name__ == "__main__":
    main()
