#!/usr/bin/env python3
"""Compile a candidate .cpp with Visual C++ 2005 SP1 and compare each annotated function with DAOrigins.exe (GOG 1.05).

usage: python tools/daocheck.py <file.cpp> [--flags "/O2 /Oy ..."] [--json] [--full]

Mark each function to check with a comment on the line (or lines) right above its definition:

    // FUNCTION: 0x00401030
    Eclipse::DAThreadManager::~DAThreadManager() { ... }

A function the file only instantiates or emits out of line (a template member, an inline from a header) is named
instead: `// FUNCTION: 0x0092FD40 GASStringContext::CreateString`. Where several compiled functions carry that name
(overloads), write the parameters as the compiler spells them (typedefs resolved) to pick one:
`// FUNCTION: 0x0092FD10 GASEnvironment::CreateString(const wchar_t *)`; without them the one whose bytes and
reference targets agree best with the original's is checked.

For each one it prints MATCH, or the first differences as an aligned instruction listing (original on the left,
yours on the right). Exit code 0 only if every annotated function matches, or is NONMATCHING: marked
`// NONMATCHING: <n> bytes differ; <what differs>` on the line right above its annotation and registered in
dev/nonmatching.tsv (tools/nonmatching.py; AGENTS.md). Such a function prints EQUIVALENT (its listing with --full) and
in --json gets "match": false, "nonmatching": true. A marker without a registry row fails as before, saying so.

How references are checked: every call, jump and data address inside your function is a relocation in the object.
- To another annotated function of the same file: must be that function's address.
- To a name already bound in build/symbols.json: must be that address.
- To a string or float literal: the original's target must hold the same bytes.
- To anything else (a function or global defined elsewhere): the address the original uses there is learned, and
  the name is checked against the address library's name for that address (last two parts of the qualified name).
  A name with an address in it (FUN_00412340, DAT_00b0c0d0, g_00b0c0d0) must be that address. One symbol must
  learn one address. A direct call may reach that address through a verified single-jump thunk.
  --bind writes what was learned on a MATCH into build/symbols.json.
- To a static variable of your file: learned the same way (first from its annotated dynamic initializer or atexit
  destructor), never from its offset to another symbol of its section; two statics must not learn one address.
- Code the compiler put in another section of your object (exception-handling funclets, __ehhandler$ stubs) is
  learned the same way and its bytes compared at the learned address.
"""

import argparse
import difflib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402
import nonmatching  # noqa: E402
import pch_build  # noqa: E402
from pch_build import explain_exit, silent_failure  # noqa: E402
from coff import Coff, Pe, REL32, DIR32, DIR32NB, SECREL  # noqa: E402

MSVC = Path(os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8"))
# A file may name another build of the compiler (`// TOOLCHAIN: rtm`): some of the game's prebuilt libraries (DirtySDK,
# AtiMultiGPU) were compiled with VC8 RTM 14.00.50727.42, before SP1's peepholes (BUILD.md).
TOOLCHAINS = {
    "rtm": Path(os.environ.get("DAO_MSVC8_RTM_ROOT", r"C:\toolchains\msvc8-rtm"))
}
TOOLCHAIN = re.compile(r"^[ \t]*//[ \t]*TOOLCHAIN:[ \t]*(\w+)[ \t]*$", re.M)
# NVIDIA PhysX SDK 2.8.1, the version the game was built with (BUILD.md): its headers, so a function can use
# NxActor*, NxScene* ... by their real declarations (#include <NxPhysics.h>); used only where it is installed
PHYSX = Path(
    os.environ.get(
        "DAO_PHYSX_ROOT",
        r"C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1",
    )
)
PHYSX_INCLUDE = [
    p
    for p in (
        PHYSX / "SDKs" / d / "include"
        for d in ("Physics", "Foundation", "PhysXLoader", "NxCharacter", "Cooking")
    )
    if p.is_dir()
]
# FMOD Ex 4.24.16 (FMOD's 4.24 branch; the game ships 4.24.24): its headers declare the game's 67 FMOD imports with
# exactly the exe's decorated names (checked 2026-11-23). #define WIN32 before #include <fmod.hpp> / <fmod_event.hpp>
# (their F_API is __stdcall only under WIN32); used only where it is installed (BUILD.md)
FMOD = Path(os.environ.get("DAO_FMOD_ROOT", r"C:\toolchains\fmod-4.24.16"))
FMOD_INCLUDE = [
    p
    for p in (FMOD / "api" / "inc", FMOD / "fmoddesignerapi" / "api" / "inc")
    if p.is_dir()
]
# Open-source headers from third_party/src (BUILD.md section 4, not committed): TinyXML 2.5.3 (the engine's XML code
# includes its real <tinyxml.h>), zlib 1.2.3 (network and Scaleform streams), libjpeg 6b with the jconfig.h it was
# built with (Scaleform's jpeg reader and writer), Expat 1.95.7 (XML builders) and EASTL/EABase (FESL containers),
# in daodb.THIRD_PARTY_INCLUDE's order
THIRD_PARTY_INCLUDE = daodb.third_party_include()
# /Ob1: only functions marked inline (or defined in a class body) are inlined. The game's expat was built so
# (addr-lib-agent, 2026-11-20: 222 of 257 functions by bytes, /O2 alone fewer); 400 matched files checked identical
# under it, and 2 deferred functions matched only with it.
DEFAULT_FLAGS = os.environ.get("DAO_FLAGS", "/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR")
SYMBOLS = daodb.REPO / "build" / "symbols.json"
ANNOT = re.compile(r"//\s*FUNCTION:\s*(?:DAO\s+)?(0x[0-9a-fA-F]+)[ \t]*([^\r\n]*)")
LITERAL = re.compile(r"^(\$SG\d+$|\?\?_C@|__real@[0-9a-f]+$|__xmm@)")


HDRSTOP = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+hdrstop\b[^\r\n]*", re.M)
CL_ATTEMPTS = pch_build.CL_ATTEMPTS


def run_cl(cmd, env, echo_name, outputs=(), what="cl.exe"):
    """Run one cl.exe compile: `(exit code, its output without the echoed file name)`.

    A run that fails without a diagnostic (another process killed it, it crashed, or CreateProcess
    failed) never looked at the source, so it is run again, up to CL_ATTEMPTS times; a compile error is
    never retried. Every retry is reported on stderr, and a final failure names the exit code."""
    low = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)  # never crowd out other work
    for attempt in range(1, CL_ATTEMPTS + 1):
        for f in outputs:  # a killed run may leave a partial object or listing
            Path(f).unlink(missing_ok=True)
        try:
            p = subprocess.run(
                cmd,
                env=env,
                capture_output=True,
                text=True,
                errors="replace",
                stdin=subprocess.DEVNULL,
                creationflags=low,
                check=False,
            )
            code = p.returncode
            out = "\n".join(
                line
                for line in (p.stdout + p.stderr).splitlines()
                if line.strip() and line.strip() != echo_name
            )
        except OSError as e:
            code, out = 2, ""
            reason = "%s could not start: %s" % (what, e)
        else:
            if not silent_failure(code, out):
                return code, out
            reason = explain_exit(code, "", what)
        if attempt == CL_ATTEMPTS:
            return code, (out + "\n" + reason) if out else reason
        print(
            "daocheck: %s (attempt %d of %d); running it again"
            % (reason, attempt, CL_ATTEMPTS),
            file=sys.stderr,
            flush=True,
        )
        time.sleep(0.5 * attempt)


def unit_toolchain(text):
    """The compiler root for a unit: the default, or the one its `// TOOLCHAIN: <name>` line names."""
    m = TOOLCHAIN.search(text)
    if not m:
        return MSVC
    if m.group(1).lower() not in TOOLCHAINS:
        raise SystemExit(
            "unknown // TOOLCHAIN: %s (known: %s)"
            % (m.group(1), ", ".join(sorted(TOOLCHAINS)))
        )
    return TOOLCHAINS[m.group(1).lower()]


def compile_unit(src, flags, workdir):
    obj, asm = workdir / "unit.obj", workdir / "unit.asm"
    text = Path(src).read_text(encoding="utf-8", errors="replace")
    MSVC = unit_toolchain(text)
    env = os.environ.copy()
    env.update(
        INCLUDE=";".join(str(p) for p in pch_build.include_dirs(MSVC, daodb.REPO)),
        LIB=";".join(str(p) for p in [MSVC / "VC" / "LIB", MSVC / "SDK" / "Lib"]),
        PATH=str(MSVC / "VC" / "Bin") + os.pathsep + env.get("PATH", ""),
        # cl's own temporary files go next to the unit (inside the project, which Defender skips), not to %TMP%
        TMP=str(workdir),
        TEMP=str(workdir),
    )
    cl = str(MSVC / "VC" / "Bin" / "cl.exe")
    try:
        pch_args, pch_info = pch_build.prepare_pch_for_source(
            src, flags, toolchain=MSVC, text=text, env=env
        )
    except Exception as e:  # noqa: BLE001 - report why, never an empty COMPILE ERROR
        return 2, "project PCH setup failed: %s: %s" % (type(e).__name__, e), obj, asm
    if pch_info is not None:
        if not pch_info["ok"]:
            return (
                2,
                "project PCH %s (%s) failed:\n%s"
                % (pch_info["pch_name"], pch_info["hash"], pch_info["error"]),
                obj,
                asm,
            )
        if pch_info["debug_mode"] == "Zi":
            flags = [f for f in flags if not f.startswith("/Fd")]
        hm = None  # project PCH supersedes legacy #pragma hdrstop
    else:
        hm = HDRSTOP.search(text)
    if hm:
        # /Yc /Z7 + /Yu /Z7 embeds a PCH type-table reference (-INCLUDE:___@@_PchSym_... and
        # LF_PRECOMP) to the discarded _pch.obj -> LNK2011 at link time. Switching to /Zi with
        # a per-workdir temp PDB keeps identical associative .debug$S sections inside unit.obj
        # (preserving Bucket B /OPT:ICF EH folding) with zero PchSym references and zero LNK2011.
        # Note: VC8 has no /Yl- disable switch (/Yl- was added in VC9; VC8 parses it as /Yl<sym>
        # with sym="-", forcing PchSym on every /Zi unit). Also, Scaleform's GEXPORT expands to
        # __declspec(dllexport) unless GFC_BUILD_STATICLIB is defined, which makes VC8 emit
        # exported inline methods into _pch.obj and inject -INCLUDE:___@@_PchSym_... into
        # unit.obj under both Bucket A and Bucket B; defining GFC_BUILD_STATICLIB on non-Scaleform
        # PCH units keeps _pch.obj free of dllexport code while ThirdParty_Scaleform/*.cpp still
        # emits all 153 exe exports.
        use_zi = any(f in ("/Z7", "/Zi") for f in flags)
        if use_zi:
            flags = [
                f for f in flags if f not in ("/Z7", "/Zi") and not f.startswith("/Fd")
            ]
            flags = flags + ["/Zi", "/Fd" + str(workdir / "unit.pdb")]
        if "ThirdParty_Scaleform" not in Path(src).resolve().parts and not any(
            f in ("/DGFC_BUILD_STATICLIB", "-DGFC_BUILD_STATICLIB") for f in flags
        ):
            flags = list(flags) + ["/DGFC_BUILD_STATICLIB"]
        pch, pch_stub, pch_obj = (
            workdir / "unit.pch",
            workdir / "_pch_stub.cpp",
            workdir / "_pch.obj",
        )
        pch_stub.write_text(text[: hm.end()] + "\n", encoding="utf-8")
        pch_cmd = (
            [
                cl,
                "/nologo",
                "/c",
                "/Yc",
                "/Fp" + str(pch),
                "/Fo" + str(pch_obj),
                "/I" + str(Path(src).resolve().parent),
            ]
            + flags
            + [str(pch_stub)]
        )
        code, out = run_cl(pch_cmd, env, pch_stub.name, (pch, pch_obj), "cl.exe /Yc")
        if code != 0:
            return code, out, obj, asm
        pch_args = ["/Yu", "/Fp" + str(pch)]
    cmd = (
        [cl, "/nologo", "/c"]
        + pch_args
        + ["/FAs", "/Fa" + str(asm), "/Fo" + str(obj)]
        + flags
        + [str(src)]
    )
    code, out = run_cl(cmd, env, Path(src).name, (obj, asm))
    if code != 0 and pch_info is not None:
        out += "\n(project PCH: %s)" % pch_info["pch_path"]
    return code, out, obj, asm


def listing_procs(asm, src):
    """[(symbol, demangled, first source line in src)] from the /FAs listing."""
    procs, cur, curfile = [], None, None
    main = Path(src).resolve().as_posix().lower()
    # a unity unit (daodb.unity_expand): lines of its fragments count at their place in the expanded text
    _, origin, frag = daodb.unity_expand(src)
    flat = {}
    if frag:
        for i, (f, n) in enumerate(origin):
            flat[(f.as_posix().lower(), n)] = i + 1
    for line in Path(asm).read_text(errors="replace").splitlines():
        m = re.match(
            r"^(\S+)\s+PROC(?:\s+NEAR)?\s*(?:;\s*(.*?))?(?:, COMDAT)?\s*$", line
        )
        if m:
            cur = [m.group(1), (m.group(2) or "").strip(), None]
            procs.append(cur)
            continue
        m = re.match(r"^; File (.*)$", line)
        if m:
            curfile = Path(m.group(1).strip()).as_posix().lower()
            continue
        m = re.match(r"^; (\d+)\s*:", line) or re.match(r"^; Line (\d+)", line)
        if (
            m
            and cur is not None
            and cur[2] is None
            and (curfile is None or curfile == main or (curfile, int(m.group(1))) in flat)
        ):
            cur[2] = flat.get((curfile or main, int(m.group(1))), int(m.group(1)))
    return procs


def map_annotations(src, procs):
    lines = daodb.unity_expand(src)[0]
    annots = [
        (i + 1, int(m.group(1), 16), m.group(2).strip())
        for i, line in enumerate(lines)
        for m in [ANNOT.search(line)]
        if m
    ]
    out, errors = [], []

    def squash(s):
        return re.sub(r"\s+|\bclass |\bstruct ", "", s)

    for k, (line, addr, written) in enumerate(annots):
        named, sig = daodb.annotation_params(written)
        if named:
            # `// FUNCTION: 0x... std::vector<Foo>::erase`: a function defined elsewhere (a template member in a
            # header, instantiated by this file), found among the compiled functions by its name
            # compared without template arguments (the compiler spells out defaults: std::allocator<Foo>, ...),
            # then narrowed to those mentioning every type named in the annotation's arguments, then by the template
            # arguments where both names spell them (daodb.template_args_agree): those that agree if any; else those
            # it cannot tell (a shorthand annotation: stdext::_Hash<GUI::AtlasEntry>); never one with other arguments
            # (ECDynArray<Achievement> is not ECDynArray<Achievement *>). Parameters written after the name
            # (`Class::Name(const wchar_t *)`, daodb.annotation_params) pick among overloads: the listing names a
            # procedure without them, so they are compared with its decorated name's (daodb.symbol_params)
            want = squash(named)
            params = want[want.index("(") :] if "(" in want else None
            base = daodb.strip_templates(want.split("(")[0])
            words = set(re.findall(r"[A-Za-z_]\w*", want.split("(")[0])) - set(
                re.findall(r"[A-Za-z_]\w*", base)
            )
            cands = [
                p
                for p in procs
                if not p[0].startswith("__")
                and (
                    daodb.strip_templates(squash(p[1]).split("(")[0]) == base
                    or daodb.strip_templates(squash(p[1]).split("(")[0]).endswith(
                        "::" + base
                    )
                )
                and words <= set(re.findall(r"[A-Za-z_]\w*", squash(p[1])))
                and (
                    params is None
                    or squash(p[1]).endswith(params)
                    or params in squash(p[1])
                )
            ]
            targs = [daodb.template_args_agree(named, p[1]) for p in cands]
            other_targs = [p for p, v in zip(cands, targs, strict=True) if v is False]
            cands = [p for p, v in zip(cands, targs, strict=True) if v is True] or [
                p for p, v in zip(cands, targs, strict=True) if v is None
            ]
            if sig is not None and cands:
                by_sig = [p for p in cands if daodb.symbol_params(p[0]) == sig]
                if not by_sig:
                    errors.append(
                        "0x%08x (line %d): no compiled %s takes %s; compiled with: %s (write the parameters as "
                        "the compiler spells them, typedefs resolved)"
                        % (
                            addr,
                            line,
                            named,
                            sig,
                            "; ".join(
                                sorted(
                                    {daodb.symbol_params(p[0]) or "?" for p in cands}
                                )
                            ),
                        )
                    )
                    continue
                cands = by_sig
            if not cands and re.fullmatch(r"[A-Za-z_]\w*", want):
                # an `extern "C"` function: the listing has no comment for it and its symbol is the undecorated `_name`
                cands = [
                    p for p in procs if p[0] == "_" + want and p[1] in ("", "COMDAT")
                ]
            if len(cands) == 1:
                out.append((addr, cands[0]))
            elif not cands and other_targs:
                errors.append(
                    "0x%08x (line %d): no compiled function is named %s; compiled only with other template "
                    "arguments: %s"
                    % (
                        addr,
                        line,
                        named,
                        "; ".join(
                            sorted({p[1].split("(")[0] for p in other_targs})[:8]
                        ),
                    )
                )
            elif not cands:
                near = sorted(
                    {
                        p[1].split("(")[0]
                        for p in procs
                        if want.split("::")[-1] in squash(p[1])
                    }
                )[:8]
                errors.append(
                    "0x%08x (line %d): no compiled function is named %s%s"
                    % (
                        addr,
                        line,
                        named,
                        ("; compiled with that last name: " + "; ".join(near))
                        if near
                        else " (instantiate it: e.g. `template class std::vector<Foo>;`)",
                    )
                )
            else:
                out.append(
                    (addr, ("overloads", cands))
                )  # settled by their bytes once the object is read
            continue
        nxt = annots[k + 1][0] if k + 1 < len(annots) else 1 << 30
        cands = [
            p
            for p in procs
            if p[2] is not None and line < p[2] < nxt and not p[0].startswith("__")
        ]
        if not cands:
            errors.append(
                "0x%08x (line %d): no compiled function found after the annotation (inlined away? not defined?)"
                % (addr, line)
            )
            continue
        out.append((addr, min(cands, key=lambda p: p[2])))
    return out, errors


class Checker:
    def __init__(self, coff, pe, annotated, bound):
        self.coff, self.pe = coff, pe
        self.fixed = dict(bound)  # symbol -> address, from build/symbols.json
        self.annot = {sym: addr for addr, (sym, _, _) in annotated}
        self.learned = {}  # symbol -> address, learned this run
        self.learned_where = {}
        self.learned_by = {}  # symbol -> labels of the functions referencing it
        self.unit_statics = set()  # learned symbols that are statics of this unit (no scope in the object)
        self.static_at = {}  # address -> the static data object of this unit learned there (one address, one static)
        self.thunk_alternative = {}  # all uses so far called this same thunk
        self.section_offsets = {}  # SECREL symbol offsets in the linked output section
        self.problems = []  # (symbol, message)
        self.aux_done = set()
        self.warnings = []

    def call_through_thunk(self, sym, observed):
        """Return the symbol's actual entry if this call uses a one-instruction linker thunk."""
        if "weak_default" in sym:
            sym = self.coff.symbols[sym["weak_default"]]
        name = sym["name"]
        known = self.annot.get(name, self.fixed.get(name, self.learned.get(name)))
        if not sym["type"] & 0x20 or self.pe.section_of(observed) != ".text":
            return None
        if known == observed:
            return None  # in particular, preserve an explicit binding to the thunk
        try:
            jump = self.pe.read(observed, 5)
        except ValueError:
            return None
        if jump[0] != 0xE9:
            return None
        dest = (observed + 5 + struct.unpack_from("<i", jump, 1)[0]) & 0xFFFFFFFF
        if self.pe.section_of(dest) != ".text" or dest == observed:
            return None
        if known is not None:
            if dest != known:
                return None
        elif daodb.names_agree(name, dest) is not True:
            return (
                None  # an unknown or folded name alone cannot establish the destination
            )
        facts = daodb.facts(observed)
        if facts and [(int(lo, 16), int(hi, 16)) for lo, hi in facts["ranges"]] == [
            (observed, observed + 4)
        ]:
            return dest
        return None

    def static_variable(self, sym):
        """A named static variable of this unit (a file-scope `static`, a function's local static: writable data).
        It is bound by its own evidence, like a global, not by its offset from another symbol of its section: VC8
        lays out a unit's .bss and .data in an order of its own, not definition order, that depends on the unit's
        other names (the same four key text maps lie in different orders in different units of the exe), so while
        names are still placeholders our order differs from the original's although every reference reaches the
        right object. Its evidence: its own annotated dynamic initializer or atexit destructor
        (bind_own_statics), else its references. What each reference reaches is still checked: one static, one
        address; one address, one static (static_at: a variable is never folded); the address library's name.
        Read-only statics (EH tables, which the linker folds when identical), labels and section symbols stay bound
        by their section (target_of)."""
        return (
            sym["section"] > 0
            and sym["storage"] == 3
            and not sym["name"].startswith(("$", "."))
            and self.coff.sections[sym["section"]]["flags"] & 0x80000020 == 0x80000000
        )

    def bind_own_statics(self, annotated):
        """Bind each static variable whose dynamic initializer or atexit destructor is annotated to the address the
        exe's function at that annotation uses for it (the object it constructs or destroys), before any other
        reference is compared: a use that names another static then fails at the use, not at the initializer.
        A disagreement between the two is reported when they are compared."""
        for addr, (fn, _dem, _line) in annotated:
            if not fn.startswith(("??__E", "??__F")):
                continue
            key = fn[5:].split("@@")[0]
            for name, target in reloc_targets(self.coff, self.pe, fn, addr):
                # ?x@N@@3HA (a static in a namespace) or _x (VC8 names a file-scope static like a C symbol)
                own = name[1:].split("@@")[0] if name.startswith("?") else name[1:]
                s = self.coff.defined(name)
                if own != key or s is None or not self.static_variable(s) or name in self.learned:
                    continue
                self.learned[name] = target
                self.learned_where[name] = fn
                self.unit_statics.add(name)
                self.static_at.setdefault(target, name)

    def target_of(self, sym, addend, observed, where, thunk=None):
        """The address your relocation means. observed: what the original holds there."""
        if (
            "weak_default" in sym
        ):  # e.g. ??_E (vector deleting dtor) defaulting to ??_G when no delete[] is seen
            sym = self.coff.symbols[sym["weak_default"]]
        name = sym["name"]
        if name in self.annot:
            return self.annot[name] + addend
        if name in self.fixed:
            return self.fixed[name] + addend
        if (
            sym["section"] > 0
            and (
                LITERAL.match(name)
                or self.coff.sections[sym["section"]]["name"].startswith(
                    (".data", ".rdata")
                )
            )
            and name.startswith(("$SG", "??_C@", "__real@", "__xmm@"))
        ):
            return self.literal(sym, addend, observed)
        own_object = self.static_variable(sym)
        # section-local label (jump table, $LN) or section symbol: relative to the function containing it
        if (
            sym["section"] > 0
            and not own_object
            and (name.startswith("$") or sym["storage"] == 3)
        ):
            owner = self.section_owner(sym["section"])
            if owner is not None:
                base_sym, base_addr = owner
                return base_addr + sym["value"] - base_sym["value"] + addend
        # learn it
        guess = (observed - addend) & 0xFFFFFFFF
        prev = self.learned.get(name)
        # If every previous use called one thunk, a subsequent address-taken use
        # can pin the symbol to that thunk. A direct call or data reference pins
        # it permanently. Two distinct thunks can share only their destination.
        alternate = self.thunk_alternative.get(name)
        if (
            prev is None
            and thunk is not None
            and daodb.names_agree(name, thunk) is not False
        ):
            self.thunk_alternative[name] = thunk
        elif alternate is not None and alternate != thunk:
            del self.thunk_alternative[name]
            if guess == alternate:
                self.learned[name] = prev = guess
        if prev is not None and prev != guess and own_object:
            self.problems.append(
                (
                    name,
                    "%s: your static %s is two objects of the original (0x%08x, at %s, and 0x%08x, here): one of "
                    "the two references names the wrong object"
                    % (
                        where,
                        daodb.demangle(name) or name,
                        prev,
                        self.learned_where.get(name, "?"),
                        guess,
                    ),
                )
            )
        elif prev is not None and prev != guess:
            pure = 0x008E17D6 in (prev, guess)
            self.problems.append(
                (
                    name,
                    "%s: your %s fills two places that hold different functions in the original "
                    "(0x%08x, at %s, and 0x%08x, here). Usually a vftable: the derived class overrides "
                    "this virtual, so declare the override in that class too%s."
                    % (
                        where,
                        daodb.demangle(name) or name,
                        prev,
                        self.learned_where.get(name, "?"),
                        guess,
                        "; the base class version is pure virtual (_purecall 0x008E17D6): declare it `= 0` there"
                        if pure
                        else "",
                    ),
                )
            )
        self.learned_by.setdefault(name, set()).add(
            where.rsplit("+0x", 1)[0]
        )  # every function that uses it
        if name not in self.learned:
            self.learned_where[name] = where
        self.learned.setdefault(name, guess)
        if sym["storage"] == 3 and sym["section"] > 0:
            self.unit_statics.add(name)
        if own_object:
            other = self.static_at.setdefault(guess, name)
            if other != name:
                self.problems.append(
                    (
                        name,
                        "%s: your statics %s and %s are one object of the original (0x%08x): one of them is "
                        "referenced where the original uses the other"
                        % (
                            where,
                            daodb.demangle(other) or other,
                            daodb.demangle(name) or name,
                            guess,
                        ),
                    )
                )
        agree = self.name_agrees(name, guess)
        if agree is False:
            t = daodb.table().get(guess, {})
            want = t.get("name") or ""
            hint = ""
            if "<" in want:
                hint = " -- declare it under that qualified name; the part in <> is a template: e.g. namespace std { template<class K, class V> struct map { V& operator[](const K&); }; }"
            elif want:
                hint = (
                    " -- the address is right; rename your declaration to %s (namespace::class::member)"
                    % want
                )
            self.problems.append(
                (
                    name,
                    "%s: your %s is at the address of %r (0x%08x); names differ%s"
                    % (where, daodb.demangle(name) or name, want, guess, hint),
                )
            )
        if sym["section"] > 0:
            self.aux(sym["section"], sym, guess)
        return guess + addend

    def name_agrees(self, name, address):
        """daodb.names_agree, except for a static of this unit: it carries no scope in the object, and the library may
        qualify it by the function or class that uses it (Renderer::FrameBufferEffects::Startup::s_smartObject); its
        own name is what can be compared. The reference check and the learned-reference listing both use this."""
        agree = daodb.names_agree(name, address)
        if agree is False and name in self.unit_statics:
            want = (daodb.table().get(address, {}).get("name") or "").split("::")[-1]
            own = (daodb.demangle(name) or name).split("::")[-1].lstrip("_")
            if want and want == own:
                agree = True
        return agree

    def section_owner(self, index):
        for s in self.coff.section_symbols(index):
            a = self.annot.get(s["name"]) or self.learned.get(s["name"])
            if a is not None:
                return s, a
        return None

    def literal(self, sym, addend, observed):
        name = sym["name"]
        if name.startswith(("__real@", "__xmm@")):
            data = bytes.fromhex(name.split("@", 1)[1])[::-1]
        else:
            sec = self.coff.sections[sym["section"]]["data"]
            pos = sym["value"]
            if name.startswith("??_C@_1"):
                end = next(
                    (
                        i
                        for i in range(pos, len(sec) - 1, 2)
                        if sec[i : i + 2] == b"\0\0"
                    ),
                    -1,
                )
                data = sec[pos : end + 2] if end >= 0 else sec[pos:]
            else:
                end = sec.find(b"\0", pos)
                data = sec[pos : end + 1] if end >= 0 else sec[pos:]
        start = observed - addend
        try:
            ok = bool(data) and self.pe.read(start, len(data)) == data
        except ValueError:
            ok = False
        if not ok:
            self.problems.append(
                (
                    name,
                    "literal %r is not what the original holds at 0x%08x"
                    % (data[:40], start),
                )
            )
        return observed if ok else (observed ^ 0xFFFFFFFF)

    def aux(self, index, sym, address):
        """Compare another section of the object (EH funclet, handler stub) at the address it was learned at."""
        is_code = self.coff.sections[index]["flags"] & 0x20
        if (index, sym["value"]) in self.aux_done or not (
            is_code or sym["name"].startswith("??_7")
        ):  # code, vftables
            return
        self.aux_done.add((index, sym["value"]))
        data = self.coff.sections[index]["data"]
        # One section can hold several pieces (an EH section: unwind funclets, then the handler stub), and the
        # linker does not keep them together: compare only this symbol's piece, from it to the next function symbol
        # (ignoring internal $LN labels whose type has no 0x20 function bit).
        nxt = [
            x["value"]
            for x in self.coff.section_symbols(index)
            if x["value"] > sym["value"] and (x["type"] & 0x20)
        ]
        start, end = sym["value"], (min(nxt) if nxt else len(data))
        if sym["name"].startswith("??_7"):
            start, end = (
                0,
                len(data),
            )  # a vftable's section starts with its RTTI locator pointer
        piece = data[start:end]
        base = address - (sym["value"] - start)
        # Code that belongs to the function (its EH handler stub, unwind funclets, catch blocks) and the vftables
        # it stores must match. Other functions your file emits out of line (an inline helper, a stand-in
        # template's member, a deleting destructor) are other functions of the game: checked when those are
        # decompiled, reported here as a warning only.
        own = sym["name"].startswith(
            ("__ehhandler$", "__unwindfunclet$", "__catch$", "$", "??_7")
        )
        before = len(self.problems)
        try:
            rep = self.compare(index, base, piece, "aux " + sym["name"], start=start)
        except ValueError:
            if own:
                self.problems.append(
                    (
                        sym["name"],
                        "%s: the original has no code at 0x%08x (a misaligned reference: fix the instruction differences first, or a helper you meant to inline was not inlined)"
                        % (sym["name"], base),
                    )
                )
            return
        if not own:
            if rep["diffs"] or rep["errors"] or len(self.problems) > before:
                self.warnings.append(
                    "%s (0x%08x), emitted by your file, is not the original's: fine if your stand-in only "
                    "declares what this function needs"
                    % (daodb.demangle(sym["name"]) or sym["name"], base)
                )
            del self.problems[before:]
            return
        if rep["diffs"] or rep["errors"]:
            self.problems.append(
                (
                    sym["name"],
                    "compiler-generated code %s at 0x%08x differs (%d bytes)"
                    % (sym["name"], base, len(rep["diffs"])),
                )
            )

    def compare(self, index, address, compiled, label, start=0):
        """compiled = the section's bytes from offset start; relocations outside that piece are not this piece's."""
        size = len(compiled)
        original = self.pe.read(address, size)
        patched = bytearray(compiled)
        errors, mask, relocs = [], set(), {}
        call_sites = None
        is_code = self.coff.sections[index]["flags"] & 0x20
        here = [
            (o - start, i, k)
            for o, i, k in self.coff.sections[index]["relocs"]
            if start <= o < start + size
        ]
        fields = {o + k for o, _, _ in here for k in range(4)}
        for off, symidx, kind in here:
            sym = self.coff.symbols[symidx]
            where = "%s+0x%x" % (label, off)
            if off + 4 > size:
                errors.append("%s: truncated relocation" % where)
                continue
            before = [
                i for i in range(max(0, off - 2), off) if i not in fields
            ]  # opcode bytes, not another reference
            if is_code and any(compiled[i] != original[i] for i in before):
                # not aligned with the original here: nothing to resolve against; the bytes count as differing
                relocs[off] = (sym["name"], None, None)
                continue
            if kind == REL32:
                (add,) = struct.unpack_from("<i", compiled, off)
                (disp,) = struct.unpack_from("<i", original, off)
                observed = (address + off + 4 + disp) & 0xFFFFFFFF
                dest = None
                if (
                    is_code
                    and add == 0
                    and off > 0
                    and compiled[off - 1] == original[off - 1] == 0xE8
                ):
                    dest = self.call_through_thunk(sym, observed)
                if dest is not None:
                    # A .text section may contain embedded data. Confirm E8
                    # starts an instruction before allowing the per-site alias.
                    if call_sites is None:
                        listing = (daodb.facts(address) or {}).get("disassembly", "")
                        call_sites = {
                            int(m[1], 16)
                            for m in re.finditer(
                                r"(?im)^([0-9a-f]+):\s+call\b", listing
                            )
                        }
                    if address + off - 1 not in call_sites:
                        dest = None
                if dest is None:
                    want = self.target_of(sym, add, observed, where)
                else:
                    # Learn/check the actual function (including its aux code), but retain
                    # the original displacement at this call site only.
                    want = self.target_of(sym, 0, dest, where, thunk=observed)
                    if want == dest:
                        want = observed
                struct.pack_into(
                    "<i",
                    patched,
                    off,
                    ((want - (address + off + 4)) + 2**31) % 2**32 - 2**31,
                )
            elif kind in (DIR32, DIR32NB):
                (add,) = struct.unpack_from("<I", compiled, off)
                (observed,) = struct.unpack_from("<I", original, off)
                if kind == DIR32NB:
                    observed = (observed + self.pe.base) & 0xFFFFFFFF
                want = self.target_of(sym, add, observed, where)
                struct.pack_into(
                    "<I",
                    patched,
                    off,
                    (want - (self.pe.base if kind == DIR32NB else 0)) & 0xFFFFFFFF,
                )
            elif kind == SECREL:
                (add,) = struct.unpack_from("<I", compiled, off)
                (observed,) = struct.unpack_from("<I", original, off)
                # COFF stores the field addend. The linker supplies the symbol's section-relative offset
                # (e.g. a TLS object's position after _tls_start). All uses must agree on that offset.
                base = self.section_offsets.setdefault(
                    symidx, (observed - add) & 0xFFFFFFFF
                )
                want = (base + add) & 0xFFFFFFFF
                struct.pack_into("<I", patched, off, want)
            else:
                errors.append("%s: relocation kind %d not handled" % (where, kind))
                continue
            relocs[off] = (sym["name"], want, observed)
            if (want & 0xFFFFFFFF) != (observed & 0xFFFFFFFF):
                errors.append(
                    "%s: %s resolves to 0x%08x, the original has 0x%08x"
                    % (
                        where,
                        daodb.demangle(sym["name"]) or sym["name"],
                        want & 0xFFFFFFFF,
                        observed & 0xFFFFFFFF,
                    )
                )
            mask.update(range(off, off + 4))
        diffs = [i for i in range(size) if i not in mask and compiled[i] != original[i]]
        return dict(
            original=original,
            patched=bytes(patched),
            relocs=relocs,
            diffs=diffs,
            errors=errors,
        )


def reloc_targets(coff, pe, sym, address):
    """[(symbol, address)]: what each code reference of the compiled function sym (relocation to another section)
    reaches in the original at address, addend removed; references whose opcode bytes differ are skipped (not aligned
    with the original there), as are literals (compared by their bytes)."""
    d = coff.defined(sym)
    if d is None:
        return []
    sec = coff.sections[d["section"]]
    nxt = [
        x["value"]
        for x in coff.section_symbols(d["section"])
        if x["value"] > d["value"] and x["type"] & 0x20
    ]
    start, end = d["value"], min(nxt) if nxt else len(sec["data"])
    compiled = sec["data"][start:end]
    try:
        original = pe.read(address, len(compiled))
    except ValueError:
        return []
    here = [(o - start, i, k) for o, i, k in sec["relocs"] if start <= o < end]
    fields = {o + j for o, _, _ in here for j in range(4)}
    out = []
    for off, idx, kind in here:
        s = coff.symbols[idx]
        if "weak_default" in s:
            s = coff.symbols[s["weak_default"]]
        name = s["name"]
        if (
            off + 4 > len(compiled)
            or s["section"] == d["section"]
            or name.startswith(("$", "??_C@", "__real@", "__xmm@"))
            or any(
                compiled[i] != original[i]
                for i in range(max(0, off - 2), off)
                if i not in fields
            )
        ):
            continue
        if kind == REL32:
            (add,) = struct.unpack_from("<i", compiled, off)
            (disp,) = struct.unpack_from("<i", original, off)
            observed = address + off + 4 + disp
        elif kind in (DIR32, DIR32NB):
            (add,) = struct.unpack_from("<I", compiled, off)
            (observed,) = struct.unpack_from("<I", original, off)
            if kind == DIR32NB:
                observed += pe.base
        else:
            continue
        out.append((name, (observed - add) & 0xFFFFFFFF))
    return out


def reloc_agreement(coff, pe, sym, address, expected):
    """+4 for each reference of sym (reloc_targets) that reaches what it should in the original, -4 for each that
    reaches something else: expected(symbol) where known (a single-jump thunk to it counts), else the address library's
    name at the target (daodb.names_agree); a reference neither can tell counts 0. Ranks overloads (_run_check)."""
    score = 0
    for name, target in reloc_targets(coff, pe, sym, address):
        want = expected(name)
        if want is not None:
            ok = target == want
            if not ok:
                try:
                    jump = pe.read(target, 5)
                    ok = (
                        jump[0] == 0xE9
                        and (target + 5 + struct.unpack_from("<i", jump, 1)[0])
                        & 0xFFFFFFFF
                        == want
                    )
                except ValueError:
                    pass
        else:
            ok = daodb.names_agree(name, target)
        score += 4 if ok is True else -4 if ok is False else 0
    return score


def trailing_switch_end(pe, addr, end, branches, ranges=None):
    """Recognize a bounds-checked MSVC jump through the table immediately after the body."""
    table = (end + 3) & ~3
    switches = [b for b in branches if b["kind"] == "switch"]
    if len(switches) != 1:
        return None  # several dispatches can describe a larger or shared table
    site = int(switches[0]["address"], 16)
    if not addr <= site <= end - 7:
        return None
    dispatch = pe.read(site, 7)
    # jmp [index*4 + disp32], with no base register
    if (
        dispatch[:2] != b"\xff\x24"
        or dispatch[2] & 0xC7 != 0x85
        or dispatch[2] == 0xA5
        or struct.unpack_from("<I", dispatch, 3)[0] != table
    ):
        return None
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    instructions = list(md.disasm_lite(pe.read(addr, end - addr), addr))
    positions = {row[0]: i for i, row in enumerate(instructions)}
    pos = positions.get(site, 0)
    if pos < 2 or instructions[pos - 1][2] != "ja":
        return None
    if ranges is not None:
        # Decoding the contiguous image also decodes alignment bytes. Neither
        # the default jump nor a table entry may use those bytes as a case.
        positions = {
            va: index
            for va, index in positions.items()
            if any(lo <= va < hi for lo, hi in ranges)
        }
        if site not in positions or int(instructions[pos - 1][3], 0) not in positions:
            return None
    guard = instructions[pos - 2]
    if guard[2] == "mov" and "[" in guard[3].split(",")[0] and pos >= 3:
        guard = instructions[
            pos - 3
        ]  # an intervening store preserves the index and flags
    index = ("eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi")[
        (dispatch[2] >> 3) & 7
    ]
    bound = re.fullmatch(index + r", (0x[0-9a-f]+|[0-9]+)", guard[3])
    if guard[2] != "cmp" or not bound:
        return None
    count = int(bound[1], 0) + 1
    try:
        entries = pe.read(table, count * 4)
    except ValueError:
        return None
    if all(target in positions for (target,) in struct.iter_unpack("<I", entries)):
        return table + len(entries)
    return None


def aligned_range_end(pe, addr, ranges, branches=()):
    """Join blocks separated by VC8 loop padding only up to a known function boundary."""
    if len(ranges) < 2 or ranges[0][0] != addr or ranges[0][1] <= addr:
        return None
    # VC8 emits a NOP, MOV EDI,EDI or identity LEA, optionally preceded by
    # a seven-byte LEA ESP,[ESP].
    short = (b"\x90", b"\x8b\xff", b"\x8d\x49\0", b"\x8d\x64\x24\0", b"\x8d\x9b\0\0\0\0")
    wide = b"\x8d\xa4\x24\0\0\0\0"
    end = ranges[0][1]
    try:
        for lo, hi in ranges[1:]:
            gap = lo - end
            if not 0 < gap < 16 or lo % 16 or hi <= lo:
                return None
            pad = pe.read(end, gap)
            # VC8 also jumps over its NOPs before a loop. Require the short
            # jump to skip exactly the padding and a back edge to this header.
            if gap > 2 and pad[:2] == bytes((0xEB, gap - 2)):
                if not any(
                    b["kind"] == "conditional"
                    and lo <= int(b["address"], 16) < hi
                    and b["ins"].lower().endswith(" 0x%08x" % lo)
                    for b in branches
                ):
                    return None
                pad = pad[2:]
            if pad != wide and pad.removeprefix(wide) not in short:
                return None
            end = hi

        # A switch table can follow the last block. Check the dispatch, all
        # targets and the padding before the table, then bound the entire span.
        table_end = trailing_switch_end(pe, addr, end, branches, ranges)
        if table_end is not None:
            gap = (-end) & 3
            if gap and pe.read(end, gap) not in short:
                return None
            end = table_end

        # Require only INT3 fill up to the next aligned, independently named function.
        boundary = (end + 15) & ~15
        table = daodb.table()
        if table.get(boundary, {}).get("kind") != "function":
            return None
        if any(pos in table for pos in range(addr + 1, boundary)):
            return None
        if boundary > end and pe.read(end, boundary - end) != b"\xcc" * (boundary - end):
            return None
    except ValueError:
        return None
    return end


def comparison_extent(pe, addr):
    """Return (first Ghidra range size, verified contiguous comparison size)."""
    facts = daodb.facts(addr) or {}
    ranges = [(int(lo, 16), int(hi, 16) + 1) for lo, hi in facts.get("ranges", [])]
    end = next((hi for lo, hi in ranges if lo == addr), None)
    if end is None:
        return None, None
    size = end - addr
    # Ghidra stops at a call it considers noreturn, omitting the caller's
    # stack adjustment before a separately recorded epilogue.
    for lo, hi in ranges:
        gap = lo - end
        if (
            len(ranges) == 2
            and gap in (3, 6)
            and size >= 5
            and pe.read(end - 5, 1) == b"\xe8"
            and re.search(
                r"(?im)^%08x:\s+call\b" % (end - 5), facts.get("disassembly", "")
            )
        ):
            if pe.read(end, 2) == (b"\x83\xc4" if gap == 3 else b"\x81\xc4"):
                return size, hi - addr
    if len(ranges) != 1:
        aligned_end = aligned_range_end(pe, addr, ranges, facts.get("branches", []))
        return size, aligned_end - addr if aligned_end is not None else size
    table_end = trailing_switch_end(pe, addr, end, facts.get("branches", []))
    if table_end is not None:
        return size, table_end - addr
    if any(c.get("address") == "0x%08X" % end for c in facts.get("callees", [])):
        handler_end = adjacent_finally_end(pe, addr, end)
        if handler_end is not None:
            return size, handler_end - addr
    return size, size


def adjacent_finally_end(pe, addr, end):
    """Bound an adjacent callee using the linked SEH4 scope table and its own function record."""
    # VC8 prologue: push frame size; push scope table; call _SEH_prolog4.
    head = pe.read(addr, min(end - addr, 12))
    if len(head) != 12 or head[0] != 0x6A or head[2] != 0x68 or head[7] != 0xE8:
        return None
    prolog = addr + 12 + struct.unpack_from("<i", head, 8)[0]
    if daodb.table().get(prolog, {}).get("name") != "_SEH_prolog4":
        return None
    (scope,) = struct.unpack_from("<I", head, 3)
    try:
        record = pe.read(scope + 16, 12)
    except ValueError:
        return None
    # First __finally record: enclosing scope -2, null filter, handler pointer.
    if record != struct.pack("<iII", -2, 0, end):
        return None
    pieces = (daodb.facts(end) or {}).get("ranges", [])
    if len(pieces) == 1 and int(pieces[0][0], 16) == end:
        return int(pieces[0][1], 16) + 1
    return None


def disasm(code, address, relocs=None):
    import capstone

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for ins in md.disasm(code, address):
        text = ("%s %s" % (ins.mnemonic, ins.op_str)).strip()
        out.append((ins.address - address, ins.size, text))
    end = sum(i[1] for i in out)
    if end < len(code):
        out.append((end, len(code) - end, "(%d bytes not decoded)" % (len(code) - end)))
    return out


def symbolize(text, names):
    def sub(m):
        v = int(m.group(0), 16)
        n = names.get(v)
        return "%s<%s>" % (m.group(0), n) if n else m.group(0)

    return re.sub(r"0x[0-9a-f]{6,8}", sub, text)


def show_diff(address, original, patched, limit, names, relocs=None):
    a = disasm(original, address)
    b = disasm(patched, address)
    if relocs:  # your side: a reference not verified against the original is shown by your symbol's name
        bad = {
            off: name
            for off, (name, want, observed) in relocs.items()
            if want is None or (want & 0xFFFFFFFF) != (observed & 0xFFFFFFFF)
        }
        nb = []
        for off, n, text in b:
            hit = [nm for o, nm in bad.items() if off <= o < off + n]
            display = (
                re.sub(
                    r"(?:0x[0-9a-f]+|[0-9]+)(?!.*(?:0x[0-9a-f]+|[0-9]+))",
                    "<%s>" % (daodb.demangle(hit[0]) or hit[0])[:40],
                    text,
                )
                if hit
                else text
            )
            nb.append((off, n, display))
        b = nb
    ta = [x[2] for x in a]
    tb = [x[2] for x in b]
    sm = difflib.SequenceMatcher(None, ta, tb, autojunk=False)
    rows, ndiff = [], 0
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            rows.extend(("  ", a[i1 + k], b[j1 + k]) for k in range(i2 - i1))
        else:
            for k in range(max(i2 - i1, j2 - j1)):
                rows.append(
                    (
                        "XX",
                        a[i1 + k] if i1 + k < i2 else None,
                        b[j1 + k] if j1 + k < j2 else None,
                    )
                )
                ndiff += 1
    # every differing row with 3 rows of context; '...' where equal rows are skipped
    keep = set()
    for n, r in enumerate(rows):
        if r[0] != "  ":
            keep.update(range(max(0, n - 3), min(len(rows), n + 4)))
    if limit >= len(rows):
        keep = set(range(len(rows)))
    lines, last, shown = [], -1, 0
    for n in sorted(keep):
        if shown >= limit:
            lines.append("   ... more differences (--full shows the whole function)")
            break
        if n != last + 1:
            lines.append("   ... %d equal rows" % (n - last - 1))
        mark, x, y = rows[n]
        left = "+%04x %-44s" % (x[0], symbolize(x[2], names)[:44]) if x else " " * 50
        right = "+%04x %s" % (y[0], symbolize(y[2], names)) if y else ""
        lines.append("%s %s | %s" % (mark, left, right))
        last, shown = n, shown + 1
    if last < len(rows) - 1 and shown < limit:
        lines.append("   ... %d equal rows" % (len(rows) - 1 - last))
    return ndiff, lines


def track_best(src, results):
    """An agent's own best so far: when this check of scratch/<addr>/candidate.cpp scores lower than any before it,
    the candidate is copied to best.cpp next to it; when it scores higher, say so, so a worse idea is undone rather
    than built on. tools/accept.py --giveup files best.cpp when it is the better of the two."""
    sc = sum(r["score"] for r in results)
    rec = src.with_name("best.json")
    try:
        best = json.loads(rec.read_text())["score"]
    except (OSError, ValueError, KeyError):
        best = None
    if best is None or sc < best:
        try:
            src.with_name("best.cpp").write_bytes(src.read_bytes())
            rec.write_text(json.dumps(dict(score=sc)))
        except OSError:
            return
        if best is not None:
            print(
                "  best so far (was %d): saved as %s"
                % (best, src.with_name("best.cpp").name)
            )
    elif sc > best:
        print(
            "  worse than your best so far (score %d, in best.cpp next to your candidate): undo this change, or "
            "go back to best.cpp, before trying the next idea" % best
        )


def score(rep):
    return len(rep["diffs"]) + 4 * len(rep["errors"])


def compiler_environment(workdir, repo=None):
    env = os.environ.copy()
    env.update(
        INCLUDE=";".join(str(p) for p in pch_build.include_dirs(MSVC, repo or daodb.REPO)),
        LIB=";".join(str(p) for p in [MSVC / "VC" / "LIB", MSVC / "SDK" / "Lib"]),
        PATH=str(MSVC / "VC" / "Bin") + os.pathsep + env.get("PATH", ""),
        # cl's own temporary files go next to the unit (inside the project, which Defender skips), not to %TMP%
        TMP=str(workdir),
        TEMP=str(workdir),
    )
    return env


DEBUG_BUCKETS_PATH = daodb.REPO / "dev" / "debug-info-buckets.tsv"
_DEBUG_BUCKETS_CACHE = {}
_MAIN_TEXT_LO = 0x00401000
_MAIN_TEXT_HI = 0x00A6E9A0
_DEBUG_FLAG_RX = re.compile(r"(?:^|\s)/Z[7iId](?:\s|$)")


def _load_debug_info_buckets():
    """Load BioWare's 2-bucket (/Z7 vs no-/Z7) rules from dev/debug-info-buckets.tsv."""
    cached = _DEBUG_BUCKETS_CACHE.get("data")
    if cached is not None:
        return cached
    ranges, files = [], {}
    if DEBUG_BUCKETS_PATH.is_file():
        for raw in DEBUG_BUCKETS_PATH.read_text(
            encoding="utf-8", errors="replace"
        ).splitlines():
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            parts = line.split("\t")
            if len(parts) < 5 or parts[0] == "kind":
                continue
            kind, bucket, col2, col3, fl = parts[:5]
            fl = "" if fl in ("", "-") else fl.strip()
            if kind == "range":
                ranges.append((int(col2, 16), int(col3, 16), bucket.strip(), fl))
            elif kind == "file":
                files[col2.replace("\\", "/").strip()] = (bucket.strip(), fl)
    data = (ranges, files)
    _DEBUG_BUCKETS_CACHE["data"] = data
    return data


def debug_info_bucket(src, text=None):
    """Return (bucket, extra_flags) for a translation unit from dev/debug-info-buckets.tsv.

    Bucket B ('/Z7') matches BioWare projects compiled with debug info; Bucket A ('')
    matches projects compiled without debug info.
    """
    ranges, files = _load_debug_info_buckets()
    if not ranges and not files:
        return "A", ""
    p = Path(src).resolve()
    try:
        rel = p.relative_to(daodb.REPO.resolve()).as_posix()
    except ValueError:
        rel = None
    if rel and rel in files:
        return files[rel]
    if text is None:
        text = chr(10).join(daodb.unity_expand(p)[0])
    addrs = sorted(
        {
            int(m.group(1), 16)
            for m in ANNOT.finditer(text)
            if _MAIN_TEXT_LO <= int(m.group(1), 16) < _MAIN_TEXT_HI
        }
    )
    if not addrs:
        return "A", ""

    def range_hit(va):
        for lo, hi, bucket, fl in ranges:
            if lo <= va < hi:
                return bucket, fl
        return "A", ""

    b_hits = [(va, fl) for va in addrs for b, fl in (range_hit(va),) if b == "B"]
    n_b = len(b_hits)
    n_a = len(addrs) - n_b
    if n_b > n_a or (n_b == n_a and n_b > 0 and range_hit(addrs[0])[0] == "B"):
        return "B", b_hits[0][1] or "/Z7"
    return "A", ""


def source_flags(src):
    p = Path(src)
    text = p.read_text(encoding="utf-8", errors="replace")
    match = re.search(
        r"^\s*//\s*FLAGS:\s*(/[^\r\n]+?)\s*$",
        text,
        re.M,
    )
    flags = match[1] if match else DEFAULT_FLAGS
    _bucket, dbg = debug_info_bucket(p, text)
    if dbg and not _DEBUG_FLAG_RX.search(flags):
        flags = flags + " " + dbg
    return flags


def main(*, record_attempt=False):
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("source")
    ap.add_argument(
        "--flags", default=DEFAULT_FLAGS, help="compiler options (default: %(default)s)"
    )
    ap.add_argument(
        "--full", action="store_true", help="print the whole aligned listing"
    )
    ap.add_argument("--json", action="store_true")
    ap.add_argument(
        "--bind",
        action="store_true",
        help="on MATCH, add learned symbols to build/symbols.json",
    )
    ap.add_argument("--keep", help="folder to keep unit.obj and unit.asm in")
    args = ap.parse_args()
    src = Path(args.source).resolve()
    if daodb.unity_owner(src) is not None:  # a fragment is checked as part of its unit
        src = daodb.unity_owner(src)
    pe = Pe(daodb.EXE)
    # compile inside the repository (build/out/tmp), not %TEMP%: the repository is excluded from the virus scanner,
    # and the scanner reading every unit.obj/unit.asm cost an eighth of the CPU with 128 agents (2026-11-19)
    tmp_root = daodb.check_work(daodb.REPO / "build" / "out" / "tmp")
    tmp_root.mkdir(parents=True, exist_ok=True)
    work = (
        Path(args.keep)
        if args.keep
        else Path(tempfile.mkdtemp(prefix="daocheck", dir=str(tmp_root)))
    )
    work.mkdir(parents=True, exist_ok=True)
    try:
        return _run_check(args, src, pe, work, record_attempt=record_attempt)
    finally:
        if not args.keep:
            shutil.rmtree(work, ignore_errors=True)


def _run_check(args, src, pe, work, *, record_attempt=False):
    flags = args.flags
    # a file may carry its own flags (`// FLAGS: /O1 ...`) and/or belong to BioWare's /Z7 debug-info bucket
    # (dev/debug-info-buckets.tsv): source_flags() combines both consistently for CLI and build_objs.py
    if flags == DEFAULT_FLAGS:
        flags = source_flags(src)
        if flags != DEFAULT_FLAGS and not args.json:
            print("  (flags from the file: %s)" % flags)
    code, out, obj, asm = compile_unit(src, flags.split(), work)
    if code != 0:
        print("COMPILE ERROR\n" + out)
        return 2
    warns = [line for line in out.splitlines() if "warning" in line]
    if warns and not args.json:
        print(
            "compiler warnings (C4129 = an unrecognised escape: a backslash in a string must be doubled):"
        )
        for w in warns[:10]:
            print("  " + w.split(": ", 1)[-1])
    procs = listing_procs(asm, src)
    annotated, errors = map_annotations(src, procs)
    for e in errors:
        print("NOT FOUND " + e)
    # NONMATCHING functions (tools/nonmatching.py): the registry is read only for a file that has a marker
    nm_marks, nm_problems = nonmatching.markers(
        chr(10).join(daodb.unity_expand(src)[0]), ANNOT
    )
    nm_rows = nonmatching.registry()[0] if nm_marks else {}
    if nm_problems and not args.json:
        for p in nm_problems:
            print("  warning: NONMATCHING " + p)
    coff = Coff(obj)
    extents = {addr: comparison_extent(pe, addr) for addr, _ in annotated}

    def closeness(addr, q):
        d = coff.defined(q[0])
        if d is None:
            return -1
        sec = coff.sections[d["section"]]["data"]
        body = sec[d["value"] :]
        # bytes past Ghidra's extent count too: Ghidra cuts some functions short (a long overload must
        # not lose to a short one only because the extent is short; 0x00973C70)
        size = extents[addr][1] or len(body)
        orig = pe.read(addr, len(body))
        return (
            sum(x == y for x, y in zip(body, orig, strict=False))
            - abs(len(body) - size)
            + reloc_agreement(coff, pe, q[0], addr, expected)
            + {None: 0, addr: 4}.get(expected(q[0]), -4)  # the unit's own calls to it
        )

    bound = json.loads(SYMBOLS.read_text()) if SYMBOLS.exists() else {}
    bound = {k: int(v, 16) for k, v in bound.items()}
    # what the unit's other references say: the annotated functions bound by name alone, build/symbols.json, and the
    # targets the exe holds at those functions' own references (a symbol every one of them sees at one address)
    # (read only when the unit has overloads to rank)
    settled = [(a, p) for a, p in annotated if not (p and p[0] == "overloads")]
    seen = {}
    for a, p in settled if len(settled) < len(annotated) else ():
        for name, target in reloc_targets(coff, pe, p[0], a):
            seen.setdefault(name, set()).add(target)
    known = {n: next(iter(v)) for n, v in seen.items() if len(v) == 1}
    known.update(bound)
    known.update({p[0]: a for a, p in settled})
    expected = known.get

    # several compiled functions carry the annotated name (overloads): the address says which one is meant, so
    # take the one whose bytes and references are closest to the original's (two overloads can compile to the same
    # bytes and differ only in what they call: GASEnvironment::CreateString 0x0092FD10 calls the wide
    # CreateStringNode, the const char * one the narrow). Annotations that share one overload set get
    # different overloads (one-to-one, best total closeness): two constructors annotated with the same name must
    # not both be checked against the same compiled one (0x0094F3D0 / 0x0094F470).
    groups = {}
    for k, (_addr, p) in enumerate(annotated):
        if isinstance(p, tuple) and p and p[0] == "overloads":
            groups.setdefault(tuple(sorted(q[0] for q in p[1])), []).append(k)
    for ks in groups.values():
        cands = annotated[ks[0]][1][1]
        scores = {
            (k, i): closeness(annotated[k][0], q)
            for k in ks
            for i, q in enumerate(cands)
        }
        if 1 < len(ks) <= len(cands) <= 7:
            import itertools

            best_perm = max(
                itertools.permutations(range(len(cands)), len(ks)),
                key=lambda perm: sum(
                    scores[(k, i)] for k, i in zip(ks, perm, strict=True)
                ),
            )
            picks = dict(zip(ks, best_perm, strict=True))
        else:
            picks = {
                k: max(range(len(cands)), key=lambda i: scores[(k, i)]) for k in ks
            }
        for k in ks:
            addr = annotated[k][0]
            best = cands[picks[k]]
            annotated[k] = (addr, best)
            if not args.json:
                print(
                    "  0x%08x: %d compiled functions are named so; checking the closest (%s)"
                    % (addr, len(cands), best[0])
                )
    ck = Checker(coff, pe, annotated, bound)
    ck.bind_own_statics(annotated)
    names = {a: t["name"] for a, t in daodb.table().items() if t["name"]}
    results, allok, all_problems = [], not errors, []
    passed = allok  # allok: every function matches; passed: every function matches or is NONMATCHING (the exit code)
    for addr, (sym, dem, _line) in annotated:
        s = coff.defined(sym)
        sec = coff.sections[s["section"]]
        compiled = sec["data"][s["value"] :]
        nxt = [
            x["value"]
            for x in coff.section_symbols(s["section"])
            if x["value"] > s["value"] and x["type"] & 0x20
        ]
        if nxt:
            compiled = compiled[: min(nxt) - s["value"]]
        first_size, size = extents[addr]
        rep = ck.compare(s["section"], addr, compiled, sym, start=s["value"])
        mine = [p for p in ck.problems]
        all_problems.extend(mine)
        ck.problems.clear()
        if size is not None and size != len(compiled):
            end = addr + len(compiled)
            try:
                ends_clean = pe.read(end, 1)[0] in (0xCC, 0x90) or end in daodb.table()
            except ValueError:
                ends_clean = end in daodb.table()
            if (
                first_size == size
                and len(compiled) > size
                and not rep["diffs"]
                and ends_clean
            ):
                # every byte matches over a longer span than Ghidra's extent, and the original ends there too:
                # Ghidra cut the function short (it does at calls it takes for no-return), not the candidate
                if not args.json:
                    print(
                        "  note: Ghidra says %d bytes, but all %d of yours match and the original ends there"
                        % (size, len(compiled))
                    )
            else:
                rep["errors"].append(
                    "size: yours is %d bytes, the original %d" % (len(compiled), size)
                )
        rep["errors"] += [m for _, m in mine]
        ok = not rep["diffs"] and not rep["errors"]
        mark, equiv = nm_marks.get(addr), False
        if mark and not ok:
            if addr in nm_rows:
                equiv = True
            else:
                rep["errors"].append(
                    "NONMATCHING marker (line %d) but 0x%08X has no row in %s: add its row (AGENTS.md) "
                    "or match the function"
                    % (mark[0], addr, nonmatching.registry_path().name)
                )
        allok &= ok
        passed &= ok or equiv
        sc = score(rep)
        results.append(
            dict(
                address="0x%08x" % addr,
                symbol=sym,
                name=dem,
                match=ok,
                score=sc,
                size=len(compiled),
                original_size=size,
                errors=rep["errors"],
                byte_diffs=len(rep["diffs"]),
            )
        )
        if equiv:
            results[-1]["nonmatching"] = True
            results[-1]["nonmatching_state"] = nonmatching.drift(
                nm_rows[addr], len(rep["diffs"])
            )[0]
        if args.json:
            continue
        if equiv:
            print(
                "EQUIVALENT 0x%08x (%d bytes differ, NONMATCHING) %s"
                % (addr, len(rep["diffs"]), dem or sym)
            )
            state, reg = results[-1]["nonmatching_state"], int(nm_rows[addr]["diff_bytes"])
            print(
                "  registered %d bytes, current %d%s"
                % (reg, len(rep["diffs"]), " -> " + state if state else "")
            )
            if mark[1] != len(rep["diffs"]):
                print(
                    "  note: the marker says %d bytes differ, now %d: recheck the equivalence, then update the marker "
                    "and its row" % (mark[1], len(rep["diffs"]))
                )
            refs = [e for e in rep["errors"] if not e.startswith("size:")]
            if refs:
                print(
                    "  note: %d reference problems%s"
                    % (len(refs), "" if args.full else " (--full shows them)")
                )
            if args.full:
                for e in rep["errors"]:
                    print("  ! " + e)
                n = max(size or 0, len(compiled))
                nd, lines = show_diff(
                    addr, pe.read(addr, n), rep["patched"], 100000, names, rep["relocs"]
                )
                print("  original (left) vs yours (right); XX marks rows that differ:")
                for ln in lines:
                    print("  " + ln)
            continue
        print(
            "%s 0x%08x %s  (%d bytes%s)"
            % (
                "MATCH  " if ok else "DIFFERS",
                addr,
                dem or sym,
                len(compiled),
                "" if size is None or size == len(compiled) else ", original %d" % size,
            )
        )
        if ok and mark:
            print(
                "  note: marked NONMATCHING but it matches: remove the marker and its row in %s"
                % nonmatching.registry_path().name
            )
        if not ok:
            first = min(rep["diffs"]) if rep["diffs"] else None
            print(
                "  score %d (0 = match): %d bytes differ%s, %d reference problems"
                % (
                    sc,
                    len(rep["diffs"]),
                    " (first at +0x%x)" % first if first is not None else "",
                    len(rep["errors"]),
                )
            )
            if rep["diffs"] and rep["errors"]:
                print(
                    "  (reference problems after the first differing instruction are usually side effects: fix the listing first)"
                )
            if rep["diffs"]:
                try:
                    import packet_extras  # the 2026-11-20 experiment: group B gets the likely causes

                    if packet_extras.ab3_group(addr) == "B":
                        for cause in packet_extras.diagnose(
                            pe.read(addr, size or len(compiled)), rep["patched"], addr
                        ):
                            print("  likely cause: " + cause)
                except Exception:
                    pass
            for e in rep["errors"][: 8 if rep["diffs"] else 20]:
                print("  ! " + e)
            n = max(size or 0, len(compiled))
            orig_full = pe.read(addr, n)
            mine_full = rep["patched"] + (b"" if len(compiled) >= n else b"")
            nd, lines = show_diff(
                addr,
                orig_full,
                mine_full,
                100000 if args.full else 120,
                names,
                rep["relocs"],
            )
            print("  original (left) vs yours (right); XX marks rows that differ:")
            for ln in lines:
                print("  " + ln)
    if (record_attempt or not args.json) and results and src.name == "candidate.cpp":
        track_best(src, results)
    if ck.warnings and not args.json:
        for w in sorted(set(ck.warnings)):
            print("  warning: " + w)
    if args.json:
        skip = ("$", "__ehhandler$", "__unwindfunclet$", "__catch$", "??_R")
        if results and all(r["match"] for r in results):
            # every reference was verified against the original: what each symbol resolved to is proven too
            for r in results:
                r["learned"] = {
                    k: "0x%08x" % v
                    for k, v in ck.learned.items()
                    if not k.startswith(skip)
                }
        else:
            # a partly matching file: a matched (or byte-identical) function's own references are verified by its bytes; a symbol counts
            # only when no function that references it disagreed about its address (problems name the symbol)
            disputed = {p[0] for p in all_problems if isinstance(p, tuple)}
            for r in results:
                # bytes identical: every reference's address is proven by them, even where a name check failed
                # (a stand-in's name at the right address); the link binds by address
                # a registered NONMATCHING function with no reference problems: its calls and globals were checked
                # equal to the original's (dev/nonmatching.tsv equivalence), so its references bind the same way
                equiv_refs = r.get("nonmatching") and not [
                    e for e in r["errors"] if not e.startswith("size:")
                ]
                if r["match"] or r.get("byte_diffs") == 0 or equiv_refs:
                    r["learned"] = {
                        k: "0x%08x" % v
                        for k, v in ck.learned.items()
                        if not k.startswith(skip)
                        and k not in disputed
                        and r["symbol"] in ck.learned_by.get(k, ())
                    }
        print(json.dumps(results, indent=1))
    elif ck.learned and all(r["byte_diffs"] == 0 for r in results):
        print(
            "references learned from the original (name check: ok / unnamed / WRONG):"
        )
        for k, v in sorted(ck.learned.items(), key=lambda kv: kv[1]):
            ag = ck.name_agrees(k, v)
            print(
                "  0x%08x %-8s %s  [%s]"
                % (
                    v,
                    {True: "ok", None: "unnamed", False: "WRONG"}[ag],
                    daodb.demangle(k) or k,
                    daodb.table().get(v, {}).get("name", ""),
                )
            )
    if allok and args.bind and ck.learned:
        cur = json.loads(SYMBOLS.read_text()) if SYMBOLS.exists() else {}
        for k, v in ck.learned.items():
            # a static is this unit's own object: other units' statics of the same name are other objects
            if k not in ck.unit_statics and not k.startswith(
                ("$", "__ehhandler$", "__unwindfunclet$", "__catch$")
            ):
                cur.setdefault(k, "0x%08x" % v)
        SYMBOLS.parent.mkdir(exist_ok=True)
        SYMBOLS.write_text(json.dumps(dict(sorted(cur.items())), indent=1) + "\n")
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main())
