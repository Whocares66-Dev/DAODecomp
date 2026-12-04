"""Dev-only crash triage for the custom exe (tools/custom_exe.py): runs an exe under a small debugger and reports what
kills it, symbolized with the build's map. Not part of the exe; writes nothing into the game folder (the game itself
writes its usual user files).

  - first-chance exceptions are counted and passed on (the game handles many itself); the first few of each kind are
    printed with their symbol;
  - an unhandled exception (second chance) prints the faulting instruction, the registers, the frame-pointer chain and
    the stack's code addresses, each as symbol+offset from the map; then the process is ended;
  - the process's top-level windows are printed when they appear (a window title is the first sign of life);
  - --timeout ends the process after that many seconds.

usage: python tools/exe_triage.py --exe <game>/bin_ship/DAOrigins_decomp.exe --map build/custom-exe/DAOrigins.map
                                  [--timeout 120] [--first-chance 20]
The working directory is the exe's folder, as when the game is started normally.
"""

import argparse
import os
import bisect
import ctypes
import re
import struct
import time
from ctypes import wintypes
from pathlib import Path

k32 = ctypes.WinDLL("kernel32", use_last_error=True)
u32 = ctypes.WinDLL("user32", use_last_error=True)
DEBUG_ONLY_THIS_PROCESS = 0x2
EXCEPTION_DEBUG_EVENT, CREATE_PROCESS_DEBUG_EVENT, EXIT_PROCESS_DEBUG_EVENT = 1, 3, 5
LOAD_DLL_DEBUG_EVENT, OUTPUT_DEBUG_STRING_EVENT = 6, 8
DBG_CONTINUE, DBG_EXCEPTION_NOT_HANDLED = 0x00010002, 0x80010001
STATUS_BREAKPOINT, STATUS_WX86_BREAKPOINT = 0x80000003, 0x4000001F
WOW64_CONTEXT_FULL = 0x00010000 | 0x1 | 0x2 | 0x4


class STARTUPINFO(ctypes.Structure):
    _fields_ = [
        ("cb", wintypes.DWORD),
        ("lpReserved", wintypes.LPWSTR),
        ("lpDesktop", wintypes.LPWSTR),
        ("lpTitle", wintypes.LPWSTR),
        ("dwX", wintypes.DWORD),
        ("dwY", wintypes.DWORD),
        ("dwXSize", wintypes.DWORD),
        ("dwYSize", wintypes.DWORD),
        ("dwXCountChars", wintypes.DWORD),
        ("dwYCountChars", wintypes.DWORD),
        ("dwFillAttribute", wintypes.DWORD),
        ("dwFlags", wintypes.DWORD),
        ("wShowWindow", wintypes.WORD),
        ("cbReserved2", wintypes.WORD),
        ("lpReserved2", ctypes.c_void_p),
        ("hStdInput", wintypes.HANDLE),
        ("hStdOutput", wintypes.HANDLE),
        ("hStdError", wintypes.HANDLE),
    ]


class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [
        ("hProcess", wintypes.HANDLE),
        ("hThread", wintypes.HANDLE),
        ("dwProcessId", wintypes.DWORD),
        ("dwThreadId", wintypes.DWORD),
    ]


class EXCEPTION_RECORD(ctypes.Structure):
    pass


EXCEPTION_RECORD._fields_ = [
    ("ExceptionCode", wintypes.DWORD),
    ("ExceptionFlags", wintypes.DWORD),
    ("ExceptionRecord", ctypes.c_void_p),
    ("ExceptionAddress", ctypes.c_void_p),
    ("NumberParameters", wintypes.DWORD),
    ("ExceptionInformation", ctypes.c_size_t * 15),
]


class EXCEPTION_DEBUG_INFO(ctypes.Structure):
    _fields_ = [
        ("ExceptionRecord", EXCEPTION_RECORD),
        ("dwFirstChance", wintypes.DWORD),
    ]


class CREATE_PROCESS_DEBUG_INFO(ctypes.Structure):
    _fields_ = [
        ("hFile", wintypes.HANDLE),
        ("hProcess", wintypes.HANDLE),
        ("hThread", wintypes.HANDLE),
        ("lpBaseOfImage", ctypes.c_void_p),
        ("dwDebugInfoFileOffset", wintypes.DWORD),
        ("nDebugInfoSize", wintypes.DWORD),
        ("lpThreadLocalBase", ctypes.c_void_p),
        ("lpStartAddress", ctypes.c_void_p),
        ("lpImageName", ctypes.c_void_p),
        ("fUnicode", wintypes.WORD),
    ]


class LOAD_DLL_DEBUG_INFO(ctypes.Structure):
    _fields_ = [
        ("hFile", wintypes.HANDLE),
        ("lpBaseOfDll", ctypes.c_void_p),
        ("dwDebugInfoFileOffset", wintypes.DWORD),
        ("nDebugInfoSize", wintypes.DWORD),
        ("lpImageName", ctypes.c_void_p),
        ("fUnicode", wintypes.WORD),
    ]


class OUTPUT_DEBUG_STRING_INFO(ctypes.Structure):
    _fields_ = [
        ("lpDebugStringData", ctypes.c_void_p),
        ("fUnicode", wintypes.WORD),
        ("nDebugStringLength", wintypes.WORD),
    ]


class _U(ctypes.Union):
    _fields_ = [
        ("Exception", EXCEPTION_DEBUG_INFO),
        ("CreateProcessInfo", CREATE_PROCESS_DEBUG_INFO),
        ("LoadDll", LOAD_DLL_DEBUG_INFO),
        ("DebugString", OUTPUT_DEBUG_STRING_INFO),
        ("raw", ctypes.c_byte * 256),
    ]


class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [
        ("dwDebugEventCode", wintypes.DWORD),
        ("dwProcessId", wintypes.DWORD),
        ("dwThreadId", wintypes.DWORD),
        ("u", _U),
    ]


class WOW64_CONTEXT(ctypes.Structure):
    _fields_ = [
        ("ContextFlags", wintypes.DWORD),
        ("Dr", wintypes.DWORD * 6),
        ("FloatSave", ctypes.c_byte * 112),
        ("SegGs", wintypes.DWORD),
        ("SegFs", wintypes.DWORD),
        ("SegEs", wintypes.DWORD),
        ("SegDs", wintypes.DWORD),
        ("Edi", wintypes.DWORD),
        ("Esi", wintypes.DWORD),
        ("Ebx", wintypes.DWORD),
        ("Edx", wintypes.DWORD),
        ("Ecx", wintypes.DWORD),
        ("Eax", wintypes.DWORD),
        ("Ebp", wintypes.DWORD),
        ("Eip", wintypes.DWORD),
        ("SegCs", wintypes.DWORD),
        ("EFlags", wintypes.DWORD),
        ("Esp", wintypes.DWORD),
        ("SegSs", wintypes.DWORD),
        ("ExtendedRegisters", ctypes.c_byte * 512),
    ]


k32.OpenThread.restype = wintypes.HANDLE
k32.ReadProcessMemory.argtypes = [
    wintypes.HANDLE,
    ctypes.c_void_p,
    ctypes.c_void_p,
    ctypes.c_size_t,
    ctypes.POINTER(ctypes.c_size_t),
]
k32.Wow64GetThreadContext.argtypes = [wintypes.HANDLE, ctypes.POINTER(WOW64_CONTEXT)]
k32.WaitForDebugEvent.argtypes = [ctypes.POINTER(DEBUG_EVENT), wintypes.DWORD]
k32.ContinueDebugEvent.argtypes = [wintypes.DWORD, wintypes.DWORD, wintypes.DWORD]
k32.CloseHandle.argtypes = [wintypes.HANDLE]
k32.WriteProcessMemory.argtypes = [
    wintypes.HANDLE,
    ctypes.c_void_p,
    ctypes.c_char_p,
    ctypes.c_size_t,
    ctypes.c_void_p,
]
k32.FlushInstructionCache.argtypes = [wintypes.HANDLE, ctypes.c_void_p, ctypes.c_size_t]
k32.Wow64SetThreadContext.argtypes = [wintypes.HANDLE, ctypes.POINTER(WOW64_CONTEXT)]
k32.TerminateProcess.argtypes = [wintypes.HANDLE, wintypes.UINT]


class Symbols:
    """Address -> symbol+offset from a link.exe map (publics and statics, with their object)."""

    def __init__(self, path):
        rows = []
        for line in Path(path).read_text(errors="replace").splitlines():
            p = line.split()
            if (
                len(p) >= 4
                and re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{8}", p[0])
                and not p[0].startswith("0000:")
                and re.fullmatch(r"[0-9a-fA-F]{8}", p[2])
            ):
                rows.append((int(p[2], 16), p[1], p[-1]))
        rows.sort()
        self.addrs = [r[0] for r in rows]
        self.rows = rows

    def address(self, spec):
        if re.fullmatch(r"0x[0-9A-Fa-f]+", spec):
            return int(spec, 16)
        m = re.fullmatch(r"(.+?)(?:\+(0x[0-9A-Fa-f]+|\d+))?", spec)
        hits = [a for a, s, _o in self.rows if s == m.group(1)]
        if not hits:
            raise SystemExit("no symbol %s in the map" % m.group(1))
        return hits[0] + (int(m.group(2), 0) if m.group(2) else 0)

    def name(self, a):
        k = bisect.bisect_right(self.addrs, a) - 1
        if k < 0:
            return "0x%08X" % a
        addr, sym, obj = self.rows[k]
        return "%s+0x%X (%s)" % (sym, a - addr, obj)


def read(hproc, a, n):
    buf = ctypes.create_string_buffer(n)
    got = ctypes.c_size_t()
    if not k32.ReadProcessMemory(hproc, ctypes.c_void_p(a), buf, n, ctypes.byref(got)):
        return b""
    return buf.raw[: got.value]


def windows_of(pid):
    out = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def cb(h, _):
        p = wintypes.DWORD()
        u32.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid and u32.IsWindowVisible(h):
            t = ctypes.create_unicode_buffer(256)
            u32.GetWindowTextW(h, t, 256)
            out.append(t.value)
        return True

    u32.EnumWindows(cb, 0)
    return out


def report(hproc, tid, rec, syms, lo, hi):
    import capstone

    code = rec.ExceptionCode
    addr = rec.ExceptionAddress or 0
    print("UNHANDLED 0x%08X at 0x%08X: %s" % (code, addr, syms.name(addr)))
    if code == 0xC0000005 and rec.NumberParameters >= 2:
        print(
            "  access: %s 0x%08X"
            % (
                {0: "read", 1: "write", 8: "execute"}.get(
                    rec.ExceptionInformation[0], "?"
                ),
                rec.ExceptionInformation[1],
            )
        )
    h = k32.OpenThread(0x001F03FF, False, tid)
    ctx = WOW64_CONTEXT()
    ctx.ContextFlags = WOW64_CONTEXT_FULL
    if not h or not k32.Wow64GetThreadContext(h, ctypes.byref(ctx)):
        print("  (no thread context: %d)" % ctypes.get_last_error())
        return
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for i in md.disasm(read(hproc, ctx.Eip, 16), ctx.Eip, count=1):
        print("  instruction: %s %s" % (i.mnemonic, i.op_str))
    regs = ("Eax", "Ebx", "Ecx", "Edx", "Esi", "Edi", "Ebp", "Esp", "Eip")
    for r in regs:
        v = getattr(ctx, r)
        print("  %s %08X %s" % (r.lower(), v, syms.name(v) if lo <= v < hi else ""))
    for r in ("Esi", "Ecx", "Edi", "Ebx"):
        v = getattr(ctx, r)
        b = read(hproc, v, 0x80)
        if len(b) == 0x80:
            words = struct.unpack("<32I", b)
            print("  [%s] %s" % (r.lower(), " ".join("%08X" % w for w in words)))
    print("  frame-pointer chain:")
    ebp = ctx.Ebp
    for _ in range(24):
        b = read(hproc, ebp, 8)
        if len(b) < 8:
            break
        nxt, ret = struct.unpack("<II", b)
        print("    %08X %s" % (ret, syms.name(ret) if lo <= ret < hi else ""))
        if nxt <= ebp:
            break
        ebp = nxt
    print("  code addresses on the stack:")
    stack = read(hproc, ctx.Esp, 0x400)
    shown = 0
    for k in range(0, len(stack) - 3, 4):
        (v,) = struct.unpack_from("<I", stack, k)
        if lo <= v < hi:
            print("    [esp+%03X] %08X %s" % (k, v, syms.name(v)))
            shown += 1
            if shown >= 40:
                break


def show_stop(hproc, tid, spec, syms, lo, hi, peeks=()):
    """At a breakpoint: registers, the first stack words, and what each points at (bytes and UTF-16 text)."""
    h = k32.OpenThread(0x001F03FF, False, tid)
    ctx = WOW64_CONTEXT()
    ctx.ContextFlags = WOW64_CONTEXT_FULL
    k32.Wow64GetThreadContext(h, ctypes.byref(ctx))
    print(
        "  stop at %s: eax %08X ecx %08X edx %08X ebx %08X esi %08X edi %08X ebp %08X esp %08X"
        % (spec, ctx.Eax, ctx.Ecx, ctx.Edx, ctx.Ebx, ctx.Esi, ctx.Edi, ctx.Ebp, ctx.Esp)
    )
    words = struct.unpack("<8I", read(hproc, ctx.Esp, 32).ljust(32, b"\0"))
    print(
        "  [esp] %s (return %s)"
        % (" ".join("%08X" % w for w in words), syms.name(words[0]))
    )
    raw = b""
    for off in range(0, 0x2000, 0x100):
        chunk = read(hproc, ctx.Esp + off, 0x100)
        if len(chunk) < 0x100:
            break
        raw += chunk
    deep = struct.unpack("<%dI" % (len(raw) // 4), raw)
    print(
        "  callers: %s"
        % " ".join("%08X" % w for w in deep if 0x401000 <= w < 0xB00000)[:900]
    )
    for label, v in (
        [("ecx", ctx.Ecx)]
        + [("arg%d" % k, words[k]) for k in range(1, 5)]
        + [(p, syms.address(p)) for p in peeks]
    ):
        b = read(hproc, v, 0x40)
        if len(b) == 0x40:
            ptr = struct.unpack_from("<I", b, 4)[0]
            text = read(hproc, ptr, 0x80)
            s = text.decode("utf-16-le", "replace").split("\0", 1)[0] if text else ""
            print("  %s -> %s | +4 -> %s" % (label, b[:0x20].hex(), ascii(s[:60])))
    return h, ctx


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--exe", required=True)
    ap.add_argument("--map", required=True)
    ap.add_argument(
        "--cwd",
        help="the working directory (default: the exe's folder; the game finds its data from it)",
    )
    ap.add_argument("--timeout", type=int, default=120)
    ap.add_argument(
        "--first-chance", type=int, default=20, help="first-chance exceptions to print"
    )
    ap.add_argument(
        "--break",
        dest="breaks",
        action="append",
        default=[],
        help="a map symbol[+0xOFF] to stop at once: registers, stack words and the memory they point at "
        "are printed (repeatable)",
    )
    ap.add_argument(
        "--trace",
        action="append",
        default=[],
        help="a map symbol of an import address slot (e.g. __imp__CreateFileW@28): every call prints its "
        "first argument as text (a file name), up to --trace-limit",
    )
    ap.add_argument("--trace-limit", type=int, default=3000)
    ap.add_argument(
        "--peek",
        action="append",
        default=[],
        help="a map symbol[+0xOFF] whose memory each stop prints",
    )
    ap.add_argument("args", nargs="*", help="command-line arguments for the game")
    a = ap.parse_args()
    exe = Path(a.exe).resolve()
    syms = Symbols(a.map)
    # a process started under a debugger gets Windows' debug heap (other fill patterns, other timing): not the game's
    os.environ["_NO_DEBUG_HEAP"] = "1"
    si = STARTUPINFO()
    si.cb = ctypes.sizeof(si)
    pi = PROCESS_INFORMATION()
    cmd = '"%s" %s' % (exe, " ".join(a.args))
    if not k32.CreateProcessW(
        None,
        ctypes.create_unicode_buffer(cmd),
        None,
        None,
        False,
        DEBUG_ONLY_THIS_PROCESS,
        None,
        str(Path(a.cwd).resolve() if a.cwd else exe.parent),
        ctypes.byref(si),
        ctypes.byref(pi),
    ):
        raise SystemExit("CreateProcess failed: %d" % ctypes.get_last_error())
    t0 = time.time()
    lo, hi = 0x400000, 0x400000 + 0x2000000
    first, counts, seen_windows, stops = 0, {}, set(), {}
    traces, rearm, traced, left = {}, {}, 0, {}
    ev = DEBUG_EVENT()
    result = "timeout"
    try:
        while True:
            if time.time() - t0 > a.timeout:
                break
            if not k32.WaitForDebugEvent(ctypes.byref(ev), 500):
                for w in windows_of(pi.dwProcessId):
                    if w not in seen_windows:
                        seen_windows.add(w)
                        print(
                            "[%5.1f s] window: %r" % (time.time() - t0, w), flush=True
                        )
                continue
            status = DBG_CONTINUE
            code = ev.dwDebugEventCode
            if code == CREATE_PROCESS_DEBUG_EVENT:
                info = ev.u.CreateProcessInfo
                lo = info.lpBaseOfImage or lo
                head = read(pi.hProcess, lo, 0x400)
                if len(head) == 0x400:
                    (pe,) = struct.unpack_from("<I", head, 0x3C)
                    hi = (
                        lo + struct.unpack_from("<I", head, pe + 24 + 56)[0]
                    )  # SizeOfImage
                    entry = lo + struct.unpack_from("<I", head, pe + 24 + 16)[0]
                    if a.trace:  # the imports are bound once the entry point runs: arm the traces there
                        stops[entry] = ("entry point", read(pi.hProcess, entry, 1))
                        k32.WriteProcessMemory(
                            pi.hProcess, ctypes.c_void_p(entry), b"\xcc", 1, None
                        )
                if info.hFile:
                    k32.CloseHandle(info.hFile)
                print(
                    "[%5.1f s] started, image base 0x%08X" % (time.time() - t0, lo),
                    flush=True,
                )
                for raw_spec in a.breaks:
                    spec, _, times = raw_spec.partition(
                        "#"
                    )  # SYMBOL[+off]#N: the first N hits
                    left[syms.address(spec)] = int(times or 1)
                    at = syms.address(spec)
                    orig = read(pi.hProcess, at, 1)
                    k32.WriteProcessMemory(
                        pi.hProcess, ctypes.c_void_p(at), b"\xcc", 1, None
                    )
                    k32.FlushInstructionCache(pi.hProcess, ctypes.c_void_p(at), 1)
                    stops[at] = (spec, orig)
            elif code == LOAD_DLL_DEBUG_EVENT:
                if ev.u.LoadDll.hFile:
                    k32.CloseHandle(ev.u.LoadDll.hFile)
            elif code == OUTPUT_DEBUG_STRING_EVENT:
                d = ev.u.DebugString
                raw = read(
                    pi.hProcess,
                    d.lpDebugStringData,
                    d.nDebugStringLength * (2 if d.fUnicode else 1),
                )
                s = raw.decode(
                    "utf-16-le" if d.fUnicode else "latin-1", "replace"
                ).rstrip("\0\r\n")
                print("[%5.1f s] debug: %s" % (time.time() - t0, s[:200]), flush=True)
            elif code == EXCEPTION_DEBUG_EVENT:
                rec = ev.u.Exception.ExceptionRecord
                ec = rec.ExceptionCode
                at = rec.ExceptionAddress or 0
                if ec in (STATUS_BREAKPOINT, STATUS_WX86_BREAKPOINT) and at in traces:
                    name, orig = traces[at]
                    h = k32.OpenThread(0x001F03FF, False, ev.dwThreadId)
                    ctx = WOW64_CONTEXT()
                    ctx.ContextFlags = WOW64_CONTEXT_FULL
                    k32.Wow64GetThreadContext(h, ctypes.byref(ctx))
                    (arg,) = struct.unpack(
                        "<I",
                        read(
                            pi.hProcess,
                            ctx.Esp + 4 * int(os.environ.get("TRACE_ARG", "1")),
                            4,
                        ).ljust(4, b"\0"),
                    )  # TRACE_ARG=n: the n-th stack argument
                    stk = struct.unpack(
                        "<64I", read(pi.hProcess, ctx.Esp, 256).ljust(256, bytes(1))
                    )
                    rets = [hex(v) for v in stk if 0x401000 <= v < 0xB00000][
                        :12
                    ]  # return addresses: who called it
                    if name.startswith(
                        "__imp_"
                    ):  # an API: its first argument is a wide string
                        text = (
                            read(pi.hProcess, arg, 520)
                            .decode("utf-16-le", "replace")
                            .split("\0", 1)[0]
                        )
                    else:  # an engine function: its first argument is an ECString (inline under 8 characters)
                        b = read(pi.hProcess, arg, 0x1C).ljust(0x1C, bytes(1))
                        size, cap = struct.unpack_from("<II", b, 0x14)
                        raw = (
                            b[4 : 4 + 2 * min(size, 7)]
                            if cap < 8
                            else read(
                                pi.hProcess,
                                struct.unpack_from("<I", b, 4)[0],
                                2 * min(size, 260),
                            )
                        )
                        text = raw.decode("utf-16-le", "replace")
                    if traced < a.trace_limit:
                        traced += 1
                        print(
                            "[%5.1f s] %s %s %s"
                            % (time.time() - t0, name, ascii(text), " ".join(rets)),
                            flush=True,
                        )
                    k32.WriteProcessMemory(
                        pi.hProcess, ctypes.c_void_p(at), orig, 1, None
                    )
                    ctx.Eip = at
                    ctx.EFlags |= 0x100  # one step, then the breakpoint goes back
                    k32.Wow64SetThreadContext(h, ctypes.byref(ctx))
                    k32.CloseHandle(h)
                    rearm[ev.dwThreadId] = at
                elif ec in (0x80000004, 0x4000001E) and ev.dwThreadId in rearm:
                    k32.WriteProcessMemory(
                        pi.hProcess,
                        ctypes.c_void_p(rearm.pop(ev.dwThreadId)),
                        b"\xcc",
                        1,
                        None,
                    )
                elif ec in (STATUS_BREAKPOINT, STATUS_WX86_BREAKPOINT) and at in stops:
                    spec, orig = stops.pop(at)
                    if spec == "entry point":
                        k32.WriteProcessMemory(
                            pi.hProcess, ctypes.c_void_p(at), orig, 1, None
                        )
                        h = k32.OpenThread(0x001F03FF, False, ev.dwThreadId)
                        ctx = WOW64_CONTEXT()
                        ctx.ContextFlags = WOW64_CONTEXT_FULL
                        k32.Wow64GetThreadContext(h, ctypes.byref(ctx))
                        ctx.Eip = at
                        k32.Wow64SetThreadContext(h, ctypes.byref(ctx))
                        k32.CloseHandle(h)
                        for name in a.trace:
                            fn = (
                                struct.unpack(
                                    "<I", read(pi.hProcess, syms.address(name), 4)
                                )[0]
                                if name.startswith("__imp_")
                                else syms.address(name)
                            )
                            traces[fn] = (name, read(pi.hProcess, fn, 1))
                            k32.WriteProcessMemory(
                                pi.hProcess, ctypes.c_void_p(fn), b"\xcc", 1, None
                            )
                        k32.ContinueDebugEvent(
                            ev.dwProcessId, ev.dwThreadId, DBG_CONTINUE
                        )
                        continue
                    print(
                        "[%5.1f s] breakpoint %s (thread %d)"
                        % (time.time() - t0, spec, ev.dwThreadId),
                        flush=True,
                    )
                    h, ctx = show_stop(
                        pi.hProcess, ev.dwThreadId, spec, syms, lo, hi, a.peek
                    )
                    k32.WriteProcessMemory(
                        pi.hProcess, ctypes.c_void_p(at), orig, 1, None
                    )
                    k32.FlushInstructionCache(pi.hProcess, ctypes.c_void_p(at), 1)
                    ctx.Eip = at
                    left[at] = left.get(at, 1) - 1
                    if (
                        left[at] > 0
                    ):  # stop here again: one step, then the breakpoint goes back
                        stops[at] = (spec, orig)
                        ctx.EFlags |= 0x100
                        rearm[ev.dwThreadId] = at
                    k32.Wow64SetThreadContext(h, ctypes.byref(ctx))
                    k32.CloseHandle(h)
                elif (
                    ec in (STATUS_BREAKPOINT, STATUS_WX86_BREAKPOINT)
                    and ev.u.Exception.dwFirstChance
                ):
                    pass  # the loaders' breakpoints (native and WOW64): continue
                elif ev.u.Exception.dwFirstChance:
                    counts[ec] = counts.get(ec, 0) + 1
                    if (
                        first < a.first_chance
                        and ec not in (0x406D1388, 0xE06D7363)
                        or counts[ec] <= 2
                    ):
                        first += 1
                        print(
                            "[%5.1f s] first chance 0x%08X at 0x%08X: %s"
                            % (
                                time.time() - t0,
                                ec,
                                rec.ExceptionAddress or 0,
                                syms.name(rec.ExceptionAddress or 0),
                            ),
                            flush=True,
                        )
                    status = DBG_EXCEPTION_NOT_HANDLED
                else:
                    print("[%5.1f s] " % (time.time() - t0), end="")
                    report(pi.hProcess, ev.dwThreadId, rec, syms, lo, hi)
                    result = "crashed"
                    k32.TerminateProcess(pi.hProcess, 1)
                    status = DBG_EXCEPTION_NOT_HANDLED
            elif code == EXIT_PROCESS_DEBUG_EVENT:
                if result != "crashed":
                    result = "exited"
                print("[%5.1f s] process exited" % (time.time() - t0), flush=True)
                k32.ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, DBG_CONTINUE)
                break
            k32.ContinueDebugEvent(ev.dwProcessId, ev.dwThreadId, status)
    finally:
        if result == "timeout":
            print(
                "[%5.1f s] timeout: ending the process; windows seen: %s"
                % (time.time() - t0, sorted(seen_windows))
            )
            k32.TerminateProcess(pi.hProcess, 0)
            k32.DebugActiveProcessStop(pi.dwProcessId)
        k32.CloseHandle(pi.hThread)
        k32.CloseHandle(pi.hProcess)
    print(
        "result: %s; first-chance exceptions: %s"
        % (result, {("0x%08X" % k): v for k, v in counts.items()})
    )


if __name__ == "__main__":
    main()
