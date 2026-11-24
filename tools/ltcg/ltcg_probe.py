"""Does the whole-program build (/GL + /LTCG) reproduce a function the per-file check sets aside as LTCG?

A minimal whole program is linked around one target function:
  - the target's unit and any helper units (src files or scratch files with callee bodies) are compiled with the game's
    flags, plus /GL in the LTCG mode;
  - link.exe links them (/LTCG in the LTCG mode) with /FORCE:UNRESOLVED (callees with no body stay unresolved: the code
    generator then knows nothing about them, as for a DLL import), /INCLUDE of the target and /ENTRY at the target, so
    no CRT is needed;
  - the target's code is read from the linked image (its address from the map) and compared with the exe's, instruction
    by instruction, with absolute addresses and call/jump targets outside the function masked (the program's layout
    differs; the instructions, registers, stack offsets and branch structure must not).

usage: python tools/ltcg/ltcg_probe.py <address> <target.cpp> [helper.cpp ...] [--mode ltcg|plain|both] [--out DIR]
Prints, per mode, identical or the first differing instructions. Exit 0 always (an experiment, not a gate).
"""
import argparse
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import daocheck  # noqa: E402
import daodb  # noqa: E402
import capstone  # noqa: E402
import pefile  # noqa: E402

MSVC = daocheck.MSVC
FLAGS_RE = re.compile(r'^\s*//\s*FLAGS:\s*(/[^\r\n]+?)\s*$', re.M)


def unit_flags(src):
    m = FLAGS_RE.search(Path(src).read_text(encoding='utf-8', errors='replace'))
    return (m.group(1) if m else daocheck.DEFAULT_FLAGS).split()


def compile_one(src, workdir, gl):
    workdir.mkdir(parents=True, exist_ok=True)
    flags = unit_flags(src) + (['/GL'] if gl else [])
    rc, out, obj, asm = daocheck.compile_unit(Path(src).resolve(), flags, workdir)
    return rc, out, obj


def target_symbol(src, address):
    """The decorated symbol daocheck binds to the address (it compiles the unit per file)."""
    r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'daocheck.py'), str(src), '--json'], capture_output=True,
                       text=True, cwd=str(ROOT), creationflags=0x08000000 | 0x00004000)
    res = json.loads(r.stdout[r.stdout.index('['):])
    for x in res:
        if int(x['address'], 16) == address:
            return x['symbol'], x
    raise SystemExit('no annotation for 0x%08X in %s' % (address, src))


def link(objs, sym, out_exe, ltcg, own_entry=False, include=False):
    env = os.environ.copy()
    env.update(LIB=';'.join(str(p) for p in [MSVC / 'VC' / 'LIB', MSVC / 'SDK' / 'Lib']),
               PATH=str(MSVC / 'VC' / 'Bin') + os.pathsep + env.get('PATH', ''),
               TMP=str(out_exe.parent), TEMP=str(out_exe.parent))
    # the entry is a separate do-nothing function: made the entry itself, the target would be treated as called by the
    # OS (LTCG realigns its stack); /INCLUDE keeps it as an externally visible function, with its standard convention
    stub = out_exe.parent / 'ltcg_entry.c'
    stub.write_text('void __cdecl ltcg_entry(void) { }' + chr(10), encoding='ascii')
    stub_obj = None
    if not own_entry:
        rc, _, stub_obj = compile_one(stub, out_exe.parent / 'entry', False)
    cmd = [str(MSVC / 'VC' / 'Bin' / 'link.exe'), '/nologo', '/OUT:' + str(out_exe), '/MAP:' + str(out_exe.with_suffix('.map')),
           '/SUBSYSTEM:CONSOLE', '/MACHINE:X86', '/NODEFAULTLIB', '/FORCE:UNRESOLVED', '/OPT:REF', '/OPT:NOICF',
           '/ENTRY:ltcg_entry'] + ([] if own_entry and not include else ['/INCLUDE:' + sym]) + (['/LTCG'] if ltcg else []) + [str(o) for o in objs] + ([str(stub_obj)] if stub_obj else [])
    p = subprocess.run(cmd, env=env, capture_output=True, text=True, errors='replace',
                       creationflags=0x08000000 | 0x00004000)
    return p.returncode, p.stdout + p.stderr


def map_address(mapfile, sym):
    for line in Path(mapfile).read_text(errors='replace').splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] == sym and re.fullmatch(r'[0-9a-fA-F]{8}', p[2]):
            return int(p[2], 16)
    return None


def norm(insns, start, size):
    out = []
    for i in insns:
        ops = i.op_str
        if i.mnemonic.startswith(('call', 'j')) and re.fullmatch(r'0x[0-9a-f]+', ops):
            t = int(ops, 16)
            ops = ('+0x%x' % (t - start)) if start <= t < start + size else 'EXT'
        ops = re.sub(r'0x[0-9a-f]{5,}', 'ABS', ops)
        out.append('%s %s' % (i.mnemonic, ops))
    return out


def disasm(data, base, limit):
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for i in md.disasm(data, base):
        if i.address - base >= limit:
            break
        out.append(i)
    return out


def compare(image, sym, address, size):
    pe = pefile.PE(str(image), fast_load=True)
    a = map_address(Path(image).with_suffix('.map'), sym)
    if a is None:
        return None, 'target not in the map (inlined away or not linked)'
    mine = disasm(pe.get_data(a - pe.OPTIONAL_HEADER.ImageBase, size + 64), a, size + 64)
    exe = pefile.PE(str(daodb.EXE), fast_load=True)
    orig = disasm(exe.get_data(address - exe.OPTIONAL_HEADER.ImageBase, size), address, size)
    n_mine, n_orig = norm(mine, a, size), norm(orig, address, size)
    # cut mine at the original's instruction count + the ret it should end with
    for k, (x, y) in enumerate(zip(n_orig, n_mine)):
        if x != y:
            lo = max(0, k - 2)
            rows = ['  exe  %-40s | ours %s' % (n_orig[j] if j < len(n_orig) else '', n_mine[j] if j < len(n_mine) else '')
                    for j in range(lo, min(k + 6, max(len(n_orig), len(n_mine))))]
            return False, 'first difference at instruction %d of %d\n%s' % (k, len(n_orig), '\n'.join(rows))
    return True, 'identical over %d instructions (%d bytes)' % (len(n_orig), size)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('address')
    ap.add_argument('target')
    ap.add_argument('helpers', nargs='*')
    ap.add_argument('--mode', default='both', choices=['ltcg', 'plain', 'both'])
    ap.add_argument('--out', default=None)
    ap.add_argument('--include-target', action='store_true', help='also /INCLUDE the target (a virtual reached only through a vtable)')
    ap.add_argument('--caller', default=None, help='a unit defining extern "C" void __cdecl ltcg_entry(void) that calls the target (compiled like the target)')
    a = ap.parse_args()
    address = int(a.address, 16)
    out = Path(a.out or (ROOT / 'build' / 'ltcg' / ('%08X' % address))).resolve()
    sym, res = target_symbol(a.target, address)
    size = int(re.search(r'\d+', str(res.get('size') or '')).group(0)) if res.get('size') else None
    if size is None:
        t = daodb.table()
        nxt = min(x for x in t if x > address)
        size = nxt - address
    print('target 0x%08X %s (%d bytes), %d helper unit(s); per-file check: %s' % (
        address, sym, size, len(a.helpers), 'MATCH' if res.get('match') else 'score %s' % res.get('score')))
    for mode in (['plain', 'ltcg'] if a.mode == 'both' else [a.mode]):
        gl = mode == 'ltcg'
        objs = []
        for k, src in enumerate([a.target] + a.helpers + ([a.caller] if a.caller else [])):
            rc, msg, obj = compile_one(src, out / mode / ('u%d' % k), gl)
            if rc:
                print('[%s] compile failed: %s\n%s' % (mode, src, msg[-800:]))
                break
            objs.append(obj)
        else:
            exe = out / mode / 'probe.exe'
            rc, msg = link(objs, sym, exe, gl, own_entry=bool(a.caller), include=a.include_target)
            if not exe.exists():
                print('[%s] link failed (rc %d)\n%s' % (mode, rc, msg[-1200:]))
                continue
            ok, text = compare(exe, sym, address, size)
            print('[%s] %s: %s' % (mode, {True: 'IDENTICAL', False: 'DIFFERS', None: '??'}[ok], text))


if __name__ == '__main__':
    main()
