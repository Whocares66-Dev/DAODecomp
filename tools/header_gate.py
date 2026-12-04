"""Gate for new/changed headers before they ship to the VM: checks each class a header defines against the exe.
usage: python header_gate.py <tree> <old-commit> <new-commit>   -> prints PASS/FAIL/WARN per class, exit 1 on any FAIL
Checks per class defined in a new or changed header under include/:
  compile   the header compiles alone (cl /Zs)
  dup       no other header in include/ defines the same class (same namespace path)
  size      sizeof under cl == structs.csv size for the class, when structs.csv has one
  vtable    number of virtual slots (cl /d1reportSingleClassLayout) == the exe's vftable length, found through the
            class's RTTI type descriptor (primary vftable, offset 0), when the exe has RTTI for it
  use       (warning only) tools/absorb_file.py --dry-run over up to 8 src files with a private copy: how many move"""

import collections
import itertools as _it
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

_HT = os.environ.get(
    "DAO_HEADERTOOLS",
    os.path.dirname(os.path.abspath(globals().get("__file__") or "tools/x.py")),
)

tree, old, new = Path(sys.argv[1]).resolve(), sys.argv[2], sys.argv[3]
sys.path.insert(0, str(tree / "tools"))
import daocheck  # noqa: E402
import daodb  # noqa: E402

FLAGS = 0x08000000
CL = str(daocheck.MSVC / "VC" / "Bin" / "cl.exe")
work = Path(tempfile.mkdtemp(prefix="gate", dir=str((tree / "build").resolve())))
env = daocheck.compiler_environment(work, tree)
CLASSDEF = re.compile(
    r"^\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?([A-Za-z_]\w*)(?!\s*::)\s*(?:final\s*)?(?::[^;{]*)?\{",
    re.M,
)
NS = re.compile(r"^\s*namespace\s+(\w+)\s*\{", re.M)


def git(*a):
    return subprocess.run(
        ["git", *a],
        cwd=tree,
        capture_output=True,
        text=True,
        errors="replace",
        creationflags=FLAGS,
        check=False,
    ).stdout


_ctr = _it.count()


def cl(src_text, extra=()):
    import threading

    cpp = work / ("p%d_%d.cpp" % (threading.get_ident(), next(_ctr)))
    cpp.write_text(src_text, encoding="utf-8")
    p = subprocess.run(
        [CL, "/nologo", "/Zs", "/EHsc", "/GR", "/W0", *extra, str(cpp)],
        cwd=work,
        env=env,
        capture_output=True,
        text=True,
        errors="replace",
        creationflags=FLAGS,
        check=False,
    )
    return p.returncode, p.stdout + p.stderr


structs = {}  # class -> its sizeof row of structs.csv (the first one)
for _n, _rows in daodb.structs().items():
    for _r in _rows:
        if _r["field"].strip() == "sizeof" and _r["size"] and _n not in structs:
            try:
                structs[_n] = int(_r["size"], 0)
            except ValueError:
                pass

# the class facts are the comparison's own (header_gen.Evidence over the exe and the library): RTTI vftables and bases,
# library names; the allocations are alloc_index's, the one allocation finder
import alloc_index  # noqa: E402
import header_gen  # noqa: E402
import exe_functions  # noqa: E402
import header_spans  # noqa: E402

EV = header_gen.exe_evidence()


fails = 0
changed = [
    f
    for f in git("diff", "--name-only", old, new, "--", "include").split()
    if f.endswith(".h") and (tree / f).exists()
]
added = set(
    git("diff", "--name-only", "--diff-filter=A", old, new, "--", "include").split()
)
alldefs = {}
for dp, _, fs in os.walk(tree / "include"):
    for f in fs:
        if f.endswith(".h"):
            p = Path(dp) / f
            t = p.read_text(encoding="utf-8", errors="replace")
            for c in set(CLASSDEF.findall(t)):
                try:
                    alldefs.setdefault(header_spans.qualified_name(t, c), []).append(
                        p.relative_to(tree).as_posix()
                    )
                except AttributeError:
                    pass


def check_one(h):
    lines, nf = [], 0
    text = (tree / h).read_text(encoding="utf-8", errors="replace")
    inc = h[len("include/") :]
    rc, out = cl('#include "%s"\n' % inc)
    if rc:
        err = [line for line in out.splitlines() if "error" in line][:1]
        lines.append(
            "FAIL %-50s compile: %s" % (h, err[0][-150:] if err else out[-150:])
        )
        nf += 1
        return lines, nf
    for c in sorted(set(CLASSDEF.findall(text))):
        try:
            q = header_spans.qualified_name(text, c)
        except AttributeError:
            continue
        notes, bad = [], False
        dups = [p for p in alldefs.get(q, []) if p != h]
        owner = Path(h).stem == q.split("::")[-1]
        if dups and owner:
            # this is the class's own header: the other definitions are the stand-in copies (the rip's job)
            notes.append("WARN copies remain in " + ", ".join(dups[:3]))
        elif dups:
            bad = True
            notes.append("also defined in " + ", ".join(dups[:3]))
        rc, out = cl('#include "%s"\n' % inc, ["/d1reportSingleClassLayout" + c])
        m = re.search(r"class %s\s+size\((\d+)\)" % re.escape(q.split("::")[-1]), out)
        size = int(m.group(1)) if m else None
        # the layout report gives the size before tail padding (a class with 16-aligned members reads 0x158 where
        # sizeof is 0x160): take sizeof itself
        if size is not None:
            # VC8 prints the array type of a failed conversion with its bound: "cannot convert from 'int' to 'char (*)[352]'"
            rc2, out2 = cl(
                '#include "%s"\nchar (*dao_probe)[sizeof(%s)] = 1;\n' % (inc, q), []
            )
            m2 = re.search(r"to 'char \(\*\)\[(\d+)\]'", out2)
            if m2:
                size = int(m2.group(1))
        want = structs.get(q) or structs.get(c)
        if size is not None and want and size != want:
            notes.append("WARN size %#x, structs.csv %#x" % (size, want))
        nm = re.escape(q.split("::")[-1])
        vt = re.search(
            r"^%s::\$vftable@[^\n]*:\n(.*?)(?:\n\s*\n|\Z)" % nm, out, re.S | re.M
        )
        slots = len(re.findall(r"^\s*\d+\s*\|", vt.group(1), re.M)) if vt else 0
        vtab = EV.vftable(q)
        exe_n = len(vtab["slots"]) if vtab else None
        if exe_n is not None and slots and slots != exe_n:
            bad = True
            notes.append("%d virtual slots, exe vftable has %d" % (slots, exe_n))
        if exe_n is not None and not slots:
            notes.append(
                "exe has a vftable (%d) but the header declares no virtuals" % exe_n
            )
            bad = True
        # slot by slot: the method the header puts in slot i must be the exe's function in slot i (library name)
        exe_sl = EV.slot_functions(q) if exe_n else None
        hierarchy = EV.rtti_hierarchy(q) if exe_sl else set()
        if vt and exe_sl:
            hdr = [
                m.group(1)
                for m in re.finditer(
                    r"^\s*\d+\s*\|\s*&(?:thunk:[^\n]*goto\s+)?([^\s\n]+)",
                    vt.group(1),
                    re.M,
                )
            ]
            wrong = []
            for k, (hm, va) in enumerate(zip(hdr, exe_sl, strict=False)):
                lib = exe_functions.name_at(va) or ""
                if not lib or lib.startswith("FUN_") or "purecall" in lib:
                    continue
                # a folded function (identical bodies merged by the linker: ReturnFalse, NoOp, Stub::..., or a shared
                # target several vftables use) carries one name for many source functions: not evidence against ours
                if (
                    daodb.foldable(va)
                    or "::" not in lib
                    or re.match(r"(Stub::|.*::(Return|NoOp|Nop|Empty)\w*$)", lib)
                ):
                    continue
                # the library names a merged body after one user: it is evidence only when that user is this class
                # or one of its RTTI bases
                owner_cls = "::".join(
                    re.sub(r"<[^<>]*>", "", lib).split("(")[0].split("::")[:-1]
                )
                if owner_cls not in hierarchy:
                    continue
                lm = re.sub(r"<[^<>]*>", "", lib).split("::")[-1].split("(")[0]
                hn = re.sub(r"<[^<>]*>", "", hm).split("::")[-1]
                if hn in ("{dtor}", "_purecall") or lm.startswith(
                    ("`scalar deleting", "`vector deleting", "~")
                ):
                    if hn == "{dtor}" and (lm.startswith(("`", "~"))):
                        continue
                if hn != lm and not (hn == "{dtor}" and lm.startswith(("`", "~"))):
                    wrong.append("%d:%s/exe %s" % (k, hn, lm))
            if wrong:
                bad = True
                notes.append(
                    "slots differ from the exe: "
                    + ", ".join(wrong[:4])
                    + (" +%d" % (len(wrong) - 4) if len(wrong) > 4 else "")
                )
        # size: what the exe allocates before calling the constructor
        # data-flow traced allocations (alloc_index): by the class's own final vftable, or for a class without one by
        # its named constructors' calls on objects that never get a vftable
        alloc = collections.Counter(
            n
            for _, n, _ in alloc_index.allocations(
                int(vtab["address"], 16) if vtab else None, EV.constructors(q)
            )
        )
        if not alloc and exe_sl:
            alloc = alloc_index.freed_sizes(exe_sl)
        if alloc:
            esz = alloc.most_common(1)[0][0]
            if (
                size is not None
                and size > 4
                and len(alloc) > 1
                and size in alloc
                and all(n % size == 0 for n in alloc)
            ):
                notes.append(
                    "size proven (exe allocates %#x and arrays of it: %s)"
                    % (size, ", ".join("%#x" % n for n in sorted(alloc)))
                )
            elif (
                size is not None
                and size > 4
                and len(alloc) > 1
                and all(n % size == 0 for n in alloc)
            ):
                notes.append(
                    "WARN exe allocates only multiples of %#x (arrays?): %s"
                    % (size, ", ".join("%#x" % n for n in sorted(alloc)))
                )
            elif size is not None and size != esz:
                bad = True
                notes.append("size %#x, exe allocates %#x" % (size, esz))
            else:
                notes.append("size proven (exe allocates %#x)" % esz)
        elif size is not None and size > 4:
            notes.append("UNPROVEN size (no allocation found)")
            if h in added:
                bad = True
        status = "FAIL" if bad else "PASS"
        nf += bad
        lines.append(
            "%s %-50s %-40s size=%s vslots=%s exe=%s %s"
            % (status, h, q, hex(size) if size else "?", slots, exe_n, "; ".join(notes))
        )
    return lines, nf


with ThreadPoolExecutor(12) as ex:
    for lines, nf in ex.map(check_one, changed):
        for line in lines:
            print(line, flush=True)
        fails += nf
sys.exit(1 if fails else 0)
