"""VC8 SP1 .text emission order of one unit: ours (the object), the model's prediction, and the exe's (GOG).

The model (dev/compiler_tips.md, "Function emission order inside an object"; each rule proven on minimal units,
see --self-test):

  passes    c2 walks c1's list in passes; a function is emitted when every function it references (calls and address
            references from its section, its EH funclets and its static local data, counted BEFORE inlining: read
            from an /Od /Ob0 compile) is emitted already, counting ones emitted earlier in the same pass; otherwise
            it waits for the next pass. References that close a cycle are ignored: the back edges of a depth-first
            walk started from the list's functions in reverse order, following each function's references in code
            order. Hence object = [pass-1 functions, pass-1 tail][pass-2 functions, pass-2 tail]...
  c1 list   - every function with a body at its definition (in-class bodies at their class), in translation-unit
              order (cl /E positions), except functions from the precompiled part (project PCH or before
              `#pragma hdrstop`): those join the tail;
            - an implicitly generated special member right after the first function that needs it; a local class's
              members right after their function; a static's atexit destructor (.text$yd) right after its function;
              a deleting destructor of a class with a user-declared destructor right after the first function that
              references the vftable (an in-class virtual destructor just before it), with an implicit one in the tail;
            - the tail: template instances (and generated members of class templates) and precompiled inline
              functions, in the order the unoptimised compile lists them. Full explicit specialisations, members of
              an explicitly specialised class and in-class bodies of non-template classes are ordinary functions;
              explicit instantiation definitions and hidden friends of class templates are instances.
  vftables  in-class virtual bodies and implicit virtual destructors are emitted right after the first EMITTED
            function that references their vftable (declaration order); a deleting destructor never before its vftable.
            A virtual destructor defined `inline` out of class is bundled too (after the in-class bodies, with its
            deleting destructor); bodies defined in the precompiled part are never bundled: they join the tail. Library classes explicitly
            specialised in a header (std::numeric_limits<float>) keep their members in place, as ordinary functions.
  deleting  the scalar deleting destructor of a class without a vftable is listed right after its first user, which
            waits a pass for it.
            (Only where the class's destructor is not defined in the unit.)
  helpers   `vector constructor/destructor iterator' with no emitted user come out among the first header bodies.

usage:
  python tools/emit_order.py src/Core/Foo.cpp            ours vs model vs GOG, per function, plus suggestions
  python tools/emit_order.py src/Core/Foo.cpp --brief    summary only
  python tools/emit_order.py --validate [--sample N] [--seed S] [--jobs J] [files...]
                                                         model accuracy (predicted == actual order) over units
  python tools/emit_order.py --validate --json OUT ...   also write the per-unit rows
  python tools/emit_order.py --self-test                 the model on built-in minimal units (each rule above)

Units are compiled the project's way (tools/daocheck.py compile_unit and source_flags: flags, // FLAGS:, debug
bucket, precompiled header) into build/emit_order/; the exe's addresses come from the unit's annotations through
build/link/plain/manifest.json (run tools/link/build_objs.py --set plain first; without it there is no exe column).
Every compile runs at below-normal priority.
"""

import argparse
import hashlib
import json
import os
import random
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import daocheck  # noqa: E402
import pch_build  # noqa: E402
from coff import Coff  # noqa: E402

OUT = ROOT / "build" / "emit_order"
NO_WINDOW_LOW = 0x08000000 | 0x00004000
PROC_RE = re.compile(r"^(\S+)\s+PROC(?:\s+NEAR)?\s*(?:;\s*(.*?))?\s*$")
FILE_RE = re.compile(r"^; File (.*\S)\s*$")
LINE_RE = re.compile(r"^; (\d+)\s+:")
PPLINE_RE = re.compile(rb'^#line (\d+)(?: "(.*)")?')
ANNOT_RE = re.compile(r"//\s*FUNCTION:\s*(?:DAO\s+)?(0x[0-9a-fA-F]+)")
GENERATED = (
    "`scalar deleting destructor'",
    "`vector deleting destructor'",
    "`vbase destructor'",
    "`dynamic initializer for",
    "`dynamic atexit destructor for",
    "`default constructor closure'",
    "`copy constructor closure'",
    "[thunk]",
    "`vcall'",
)
DELETING = ("`scalar deleting destructor'", "`vector deleting destructor'")


def norm_path(p):
    return os.path.normcase(os.path.normpath(p.replace("\\\\", "\\").strip().strip('"')))


# ---------------------------------------------------------------- compile and read


def unit_dir(src):
    rel = Path(src).resolve().relative_to(ROOT).as_posix()
    return OUT / hashlib.sha1(rel.encode()).hexdigest()[:12]


def call_graph_flags(flags):
    """The unit's flags with optimisation and inlining off: the object then shows every call c2 sees before it
    inlines (an inlined callee still has to be compiled first), and lists c1's generated functions and template
    instances in c1's own order (without optimisation c2 emits in list order)."""
    return [f for f in flags if not f.startswith("/O")] + ["/Od", "/Ob0"]


def compile_unit(src, flags=None, sub=""):
    """(obj, asm, flags) of the unit compiled the project's way, in its own folder under build/emit_order."""
    work = unit_dir(src) / sub if sub else unit_dir(src)
    work.mkdir(parents=True, exist_ok=True)
    flags = flags or daocheck.source_flags(src).split()
    rc, out, obj, asm = daocheck.compile_unit(Path(src).resolve(), flags, work)
    if rc:
        raise RuntimeError("compile failed: %s\n%s" % (src, out[-2000:]))
    return obj, asm, flags


def preprocess_lines(src, flags, wanted):
    """{(file, line): translation-unit ordinal} for the wanted (file, line) pairs, from cl /E's #line markers."""
    work = unit_dir(src)
    text = Path(src).read_text(encoding="utf-8", errors="replace")
    tool = daocheck.unit_toolchain(text)
    env = daocheck.compiler_environment(work)
    if tool != daocheck.MSVC:
        env["PATH"] = str(tool / "VC" / "Bin") + os.pathsep + env["PATH"]
    keep = [f for f in flags if f.startswith(("/D", "-D", "/U", "/I", "/E", "/G", "/M", "/O", "/Z"))]
    keep = [f for f in keep if f not in ("/Z7", "/Zi")]
    cmd = [str(tool / "VC" / "Bin" / "cl.exe"), "/nologo", "/E", "/I" + str(Path(src).resolve().parent)]
    cmd += keep + ["/DGFC_BUILD_STATICLIB"] if "ThirdParty_Scaleform" not in str(src) else keep
    cmd += [str(Path(src).resolve())]
    p = subprocess.run(
        cmd, env=env, capture_output=True, stdin=subprocess.DEVNULL, creationflags=NO_WINDOW_LOW, check=False
    )
    want_by_file = {}
    for f, ln in wanted:
        want_by_file.setdefault(f, set()).add(ln)
    main = norm_path(str(Path(src).resolve()))
    pch_line = precompiled_line(text)
    pos, pch_end = {}, 0
    cur, line, n = None, 0, 0
    for raw in p.stdout.split(b"\n"):
        n += 1
        if raw.startswith(b"#line"):
            m = PPLINE_RE.match(raw)
            if m:
                line = int(m.group(1))
                if m.group(2) is not None:
                    cur = norm_path(m.group(2).decode("utf-8", "replace"))
                if not pch_end and pch_line and cur == main and line > pch_line:
                    pch_end = n  # back in the main file after its precompiled include
                continue
        if not pch_end and pch_line and cur == main and line > pch_line:
            pch_end = n
        if cur in want_by_file and line in want_by_file[cur] and (cur, line) not in pos:
            pos[(cur, line)] = n
        line += 1
    pos["pch_end"] = pch_end
    return pos


def precompiled_line(text):
    """The main file's line that ends its precompiled part (the project PCH include or `#pragma hdrstop`), or 0."""
    m = daocheck.HDRSTOP.search(text)
    if m:
        return text.count("\n", 0, m.start()) + 1
    m = re.search(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', text, re.M)
    if m and pch_build.PCH_INCLUDE_RE.match(m.group(1)):
        return text.count("\n", 0, m.start()) + 1
    return 0


def read_listing(asm):
    """[(symbol, demangled, file, first source line)] in listing order."""
    procs, cur, curfile = [], None, None
    for line in Path(asm).read_text(errors="replace").splitlines():
        m = PROC_RE.match(line)
        if m and not line.startswith("EXTRN"):
            dem = (m.group(2) or "").replace(", COMDAT", "").strip()
            cur = [m.group(1), dem or m.group(1), None, None]
            procs.append(cur)
            continue
        m = FILE_RE.match(line)
        if m:
            curfile = norm_path(m.group(1))
            continue
        m = LINE_RE.match(line)
        if m and cur is not None and cur[3] is None:
            cur[2], cur[3] = curfile, int(m.group(1))
        if line.endswith(" ENDP") or "\tENDP" in line:
            cur = None
    return procs


def resolve(c, y):
    """The defining symbol of a relocation target: weak externals (a `??_E` slot aliasing `??_G`) followed, and
    an undefined entry bound to the same object's definition of that name."""
    if y and "weak_default" in y:
        y = c.symbols.get(y["weak_default"])
    if y and y["section"] <= 0:
        d = c.defined(y["name"])
        if d is not None:
            y = d
    return y


class Unit:
    """The functions of one object in emission order, their references and vftables."""

    def __init__(self, obj, asm, graph_obj=None):
        c = Coff(obj)
        listing = {p[0]: p for p in read_listing(asm)} if asm else {}
        secfn = {}
        for s in c.sections[1:]:
            if not s["flags"] & 0x20:
                continue
            syms = [y for y in c.section_symbols(s["index"]) if y["type"] == 0x20 and y["value"] == 0]
            if syms:
                secfn[s["index"]] = syms[0]["name"]
        self.funcs = []  # main .text functions in emission order
        self.aux = []  # .text$yc/.text$yd functions: generated after their user, which waits for them
        self.c1_order = []  # the same unit's functions without optimisation (c1's list for non-source items)
        self.refs = {}  # function -> [functions it references, in code order]
        self.vfts = {}  # function -> [vftable symbols it references]
        self.dem, self.where, self.size = {}, {}, {}
        parent = {}
        for s in c.sections[1:]:
            name = secfn.get(s["index"])
            if name is None:
                continue
            refs, vfts = [], []
            for _off, si, _t in s["relocs"]:
                y = resolve(c, c.symbols.get(si))
                if not y:
                    continue
                if y["name"].startswith("??_7") and y["name"] not in vfts:
                    vfts.append(y["name"])
                if y["section"] in secfn and y["section"] != s["index"]:
                    t = secfn[y["section"]]
                    if t not in refs:
                        refs.append(t)
            lp = listing.get(name)
            self.dem[name] = lp[1] if lp else name
            self.where[name] = (lp[2], lp[3]) if lp and lp[3] else None
            self.size[name] = len(s["data"])
            if s["name"] == ".text":
                self.funcs.append(name)
                self.refs[name] = refs
                self.vfts[name] = vfts
            elif s["name"].startswith(".text$y"):  # a dynamic initializer / atexit destructor c1 makes
                self.aux.append(name)
                self.refs[name] = refs
                self.vfts[name] = []
            else:  # .text$x funclets and handlers belong to their function
                parent[name] = refs
        main = set(self.funcs) | set(self.aux)
        # a funclet's references count for the function that owns it (its handler names the function's frame)
        for f in self.funcs:
            extra = []
            for r in self.refs[f]:
                if r in parent:
                    extra += [x for x in parent[r] if x in main and x != f]
            self.refs[f] = [r for r in self.refs[f] if r in main] + [
                x for x in extra if x not in self.refs[f]
            ]
        # a function's static local data (`?x@?1??f@@...`) is compiled with it: what it points to counts too
        core = {f[1:]: f for f in self.funcs if f.startswith("?")}
        for s in c.sections[1:]:
            if s["flags"] & 0x20 or not s["relocs"]:
                continue
            owners = set()
            for y in c.section_symbols(s["index"]):
                m = re.match(r"\?[^?@]+@\?\d+\?\?(.*)$", y["name"])
                if m:
                    owners.update(f for k, f in core.items() if m.group(1).startswith(k))
            for f in owners:
                for _off, si, _t in s["relocs"]:
                    y = resolve(c, c.symbols.get(si))
                    if y and y["section"] in secfn and secfn[y["section"]] in main:
                        t = secfn[y["section"]]
                        if t != f and t not in self.refs[f]:
                            self.refs[f].append(t)
        if graph_obj is not None:
            # references before inlining (an inlined callee still has to be compiled first)
            g = Unit(graph_obj, None)
            self.c1_order = g.funcs
            for f in self.funcs + self.aux:
                if f in g.refs:
                    self.refs[f] = [r for r in g.refs[f] if r in main] + [
                        r for r in self.refs[f] if r not in g.refs[f]
                    ]
        # vftable contents: slot order
        self.vft_members = {}
        for s in c.sections[1:]:
            names = [y["name"] for y in c.section_symbols(s["index"]) if y["name"].startswith("??_7")]
            if not names or s["flags"] & 0x20:
                continue
            slots = sorted(s["relocs"])
            mem = []
            for _off, si, _t in slots:
                y = c.symbols.get(si)
                y = resolve(c, y)
                if y and y["section"] in secfn and secfn[y["section"]] in main:
                    mem.append(secfn[y["section"]])
            for n in names:
                self.vft_members[n] = mem


# ---------------------------------------------------------------- classification


def strip_args(dem):
    """The qualified name without the parameter list."""
    depth = 0
    for i, ch in enumerate(dem):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "(" and depth == 0:
            return dem[:i]
    return dem


def scope_parts(qual):
    parts, depth, cur = [], 0, ""
    i = 0
    while i < len(qual):
        ch = qual[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        if depth == 0 and qual.startswith("::", i):
            parts.append(cur)
            cur = ""
            i += 2
            continue
        cur += ch
        i += 1
    parts.append(cur)
    return parts


class Sources:
    """Cached source lines for classification."""

    def __init__(self):
        self.cache = {}

    def lines(self, path):
        if path not in self.cache:
            try:
                self.cache[path] = Path(path).read_text(encoding="utf-8", errors="replace").splitlines()
            except OSError:
                self.cache[path] = []
        return self.cache[path]

    def in_explicit_specialisation(self, where, cls):
        """True when a member defined in-class at `where` belongs to `template <> class cls<args>` (an explicitly
        specialised class: its members are ordinary functions in place, not instances)."""
        if not where or not where[0]:
            return False
        ls = self.lines(where[0])
        want = re.sub(r"\s+", "", cls)
        for i in range(min(where[1], len(ls)) - 1, max(-1, where[1] - 600), -1):
            m = re.match(r"\s*template\s*<\s*>\s*(?:class|struct)\s+(?:\w+\s+)*?([\w:]+\s*<.*)", ls[i])
            if m and re.sub(r"\s+", "", m.group(1)).startswith(want):
                return True
        return False

    def text_before(self, where, n=4):
        if not where or not where[0]:
            return ""
        ls = self.lines(where[0])
        i = where[1] - 1
        return "\n".join(ls[max(0, i - n) : i + 1])


def classify(unit, srcs):
    """{function: kind}: 'fn' ordinary, 'gen' generated special member, 'del' deleting dtor, 'thunk', 'inst' template
    instance (in-class member: 'inst_in'), 'vin' inline virtual of a non-template class (bundled with its vftable)."""
    vft_of = {}
    for v, mem in unit.vft_members.items():
        for m in mem:
            vft_of.setdefault(m, v)
    for v, mem in unit.vft_members.items():  # a virtual destructor sits behind its deleting destructor's slot
        for m in mem:
            if any(g in unit.dem[m] for g in DELETING):
                for r in unit.refs[m]:
                    if "::~" in strip_args(unit.dem[r]):
                        vft_of.setdefault(r, v)
    kinds = {}
    for f in unit.funcs:
        dem = unit.dem[f]
        qual = strip_args(dem)
        parts = scope_parts(qual)
        where = unit.where[f]
        before = srcs.text_before(where)
        here = srcs.lines(where[0])[where[1] - 1] if where and srcs.lines(where[0]) else ""
        templated = any("<" in p for p in parts) and not qual.startswith("operator<")
        if any(g in dem for g in DELETING):
            kinds[f] = "del"
        elif any(g in dem for g in GENERATED):
            kinds[f] = "thunk"
        elif where is None:
            kinds[f] = "gen"  # implicitly defined special member (no source lines)
        else:
            name = parts[-1].split("<")[0]
            # defined inside its class: no `Class::name(` on the definition's first lines
            in_class = len(parts) >= 2 and not re.search(
                r"::\s*" + re.escape(name).replace("\~", "~\s*") + r"\s*(<[^(]*>)?\s*\(", before + here
            )
            # `inline Class::~Class()` defined out of class: still an inline body, bundled with its vftable
            inline_def = re.search(
                r"(?:inline|__inline|__forceinline)\s[^;{}]*::\s*" + re.escape(name).replace("\\~", "~\\s*") + r"\s*\(",
                before + here,
            )
            spec_class = (
                templated and in_class and len(parts) >= 2 and srcs.in_explicit_specialisation(where, parts[-2])
            )
            if templated and not spec_class and not re.search(r"template\s*<\s*>", before):
                kinds[f] = "inst_in" if in_class else "inst"
            elif f in vft_of and in_class:
                kinds[f] = "vdt" if name.startswith("~") else "vin"
            elif f in vft_of and inline_def:
                kinds[f] = "vdi" if name.startswith("~") else "vin"
            else:
                kinds[f] = "fn"
    return kinds, vft_of


# ---------------------------------------------------------------- the model


def back_edges(order, refs):
    """References that close a cycle: DFS back edges, roots in reverse list order, references in code order."""
    pos = set(order)
    state, back = {}, set()
    for root in reversed(order):
        if root in state:
            continue
        stack = [(root, iter([r for r in refs.get(root, ()) if r in pos]))]
        state[root] = 1
        while stack:
            v, it = stack[-1]
            for c in it:
                if state.get(c) == 1:
                    back.add((v, c))
                elif c not in state:
                    state[c] = 1
                    stack.append((c, iter([r for r in refs.get(c, ()) if r in pos])))
                    break
            else:
                state[v] = 2
                stack.pop()
    return back


def simulate(order, refs, bundles=None, vft_refs=None, needs_vft=None):
    """Emission order and pass of each function: passes over `order`; bundles[vft] are inserted after the first
    emitted function referencing vft; needs_vft[f] = vftable that must be emitted before f."""
    bundles = bundles or {}
    vft_refs = vft_refs or {}
    needs_vft = needs_vft or {}
    allf = list(order) + [m for b in bundles.values() for m in b if m not in order]
    back = back_edges(allf, refs)
    deps = {
        f: [c for c in refs.get(f, ()) if c != f and (f, c) not in back and c in set(allf)] for f in allf
    }
    done, out, passno = set(), [], {}
    vdone = set()
    left = list(order)
    p = 0
    while left:
        p += 1
        nxt = []
        i = 0
        progressed = False
        while i < len(left):
            f = left[i]
            i += 1
            if f in done:
                continue
            nv = needs_vft.get(f)
            if all(d in done for d in deps[f]) and (nv is None or nv in vdone):
                done.add(f)
                out.append(f)
                passno[f] = p
                progressed = True
                ins = []
                for v in vft_refs.get(f, ()):
                    if v in vdone:
                        continue
                    vdone.add(v)
                    ins += [m for m in bundles.get(v, ()) if m not in done and m not in ins]
                left[i:i] = ins
            else:
                nxt.append(f)
        if not progressed:  # cannot happen with back edges removed; keep going rather than loop forever
            f = nxt.pop(0)
            done.add(f)
            out.append(f)
            passno[f] = p
        left = nxt
    return out, passno, deps


def build_list(unit, kinds, vft_of, pos, what=None):
    """The c1 list (see the module doc) and the vftable bundles."""
    big = 1 << 40
    first_ref = {}
    for f in unit.funcs:
        for r in unit.refs[f]:
            first_ref.setdefault(r, []).append(f)
    tu = {}
    for f in unit.funcs:
        w = unit.where[f]
        tu[f] = pos.get(w) if w else None
    # bundles: inline virtuals and inline/implicit virtual destructors, declaration order, implicit dtor last
    bundles = {}
    for f in unit.funcs:
        if kinds[f] == "vin" or (kinds[f] == "gen" and f in vft_of and "~" in strip_args(unit.dem[f])):
            bundles.setdefault(vft_of[f], []).append(f)
        elif kinds[f] == "vdi":  # inline destructor defined out of class: with its deleting destructor, last
            bundles.setdefault(vft_of[f], []).append(f)
            for g in unit.funcs:
                if kinds[g] == "del" and f in unit.refs[g] and g not in bundles[vft_of[f]]:
                    bundles[vft_of[f]].append(g)
    pch_end = pos.get("pch_end") or 0
    for v in list(bundles):  # bodies defined in the precompiled part are not bundled: they join the tail
        keep = []
        for m in bundles[v]:
            if kinds[m] in ("vin", "vdi") and tu[m] is not None and tu[m] < pch_end:
                kinds[m] = "pch"
            else:
                keep.append(m)
        for m in keep:
            if kinds[m] == "del" and any(kinds[r] == "pch" for r in unit.refs[m]):
                kinds[m] = "pch"
        bundles[v] = [m for m in keep if kinds[m] != "pch"]
    for v in bundles:
        bundles[v].sort(key=lambda f: (tu[f] is None, tu[f] or 0))
    bundled = {m for b in bundles.values() for m in b}
    vft_refs = {f: unit.vfts[f] for f in unit.funcs}
    key = {}
    # ordinary functions by translation-unit position
    for f in unit.funcs:
        if f in bundled:
            continue
        if kinds[f] == "fn" and tu[f] is not None and tu[f] < pch_end:
            kinds[f] = "pch"  # defined in the precompiled part: c1 brings it in where it is first needed
        elif kinds[f] == "fn" and tu[f] is not None:
            key[f] = (0, tu[f], 0, 0)
    srcpos = lambda f: key[f][1] if f in key else None  # noqa: E731

    def first_user_pos(f):
        ps = [srcpos(u) for u in first_ref.get(f, ()) if srcpos(u) is not None]
        return min(ps) if ps else None

    # generated special members: right after their first user
    needs_vft = {}
    for f in unit.funcs:
        if f in bundled or f in key:
            continue
        k = kinds[f]
        if k == "gen" or k == "thunk":
            p = first_user_pos(f)
            m = re.match(r"`(.*?)'::`\d+'::", unit.dem[f])
            if m:  # a member of a local class: generated right after its function, which waits for it
                owner = [u for u in unit.funcs if strip_args(unit.dem[u]) == m.group(1) and srcpos(u) is not None]
                if owner:
                    p = srcpos(owner[0])
                    if f not in unit.refs[owner[0]]:
                        unit.refs[owner[0]].append(f)
            if p is None and f in vft_of:
                users = [u for u in unit.funcs if vft_of[f] in unit.vfts[u] and srcpos(u) is not None]
                p = min((srcpos(u) for u in users), default=None)
            key[f] = (0, p, 1, 0) if p is not None else (1, big, 0, 0)
            if p is None and re.match(r"`vector (?:constructor|destructor) iterator'$", unit.dem[f]):
                # the array helper of an inline function nobody emitted: it comes out among the first header bodies
                key[f] = (-1, 0, 0, 0)
        elif k == "del":
            v = vft_of.get(f)
            needs_vft[f] = v
            dtor_implicit = any(kinds.get(r) == "gen" for r in unit.refs[f])
            users = [u for u in unit.funcs if v and v in unit.vfts[u] and srcpos(u) is not None]
            p = min((srcpos(u) for u in users), default=None)
            key[f] = (0, p, 2, 0) if (p is not None and not dtor_implicit) else (1, big, 0, 0)
            if v is None and not any("::~" in strip_args(unit.dem[r]) for r in unit.refs[f]):  # no vftable (`delete p` of a class with a destructor): listed right after its first user
                us = [srcpos(u) for u in first_ref.get(f, ()) if srcpos(u) is not None]
                if us:
                    key[f] = (0, min(us), 1, 0)  # right after it; the user waits a pass
            for r in unit.refs[f]:  # an in-class virtual destructor is generated with it, just before it
                if kinds.get(r) == "vdt" and r not in key:
                    key[r] = key[f][:2] + (1.5, 0)
    od = {f: i for i, f in enumerate(unit.c1_order)}
    if od:
        # c1's own order for generated functions and instances (the unoptimised object): a generated function
        # right after the ordinary function that precedes it there, instances at the end in that order
        last_fn = None
        anchor = {}
        for f in unit.c1_order:
            if f in key and kinds.get(f) == "fn":
                last_fn = f
            else:
                anchor[f] = last_fn
        for f in unit.funcs:
            if f in bundled or f not in od:
                continue
            templated = any("<" in p for p in scope_parts(strip_args(unit.dem[f]))[:-1])
            if kinds[f] in ("gen", "thunk", "del") and templated:
                kinds[f] = "inst_gen"  # a generated member of a class template instance: made with the instances
                key[f] = (2, od[f], 0, 0)
                needs_vft.pop(f, None)
                continue
            if f in key:
                continue
            if kinds[f] in ("inst", "inst_in", "pch"):
                key[f] = (2, od[f], 0, 0)
            elif kinds[f] in ("gen", "thunk") and anchor.get(f) is not None:
                key[f] = (0, key[anchor[f]][1], 1, od[f])
    # template instances: in-class members first, then the rest, by first use; class members grouped by class
    cls_first = {}

    def cls(f):
        parts = scope_parts(strip_args(unit.dem[f]))
        return "::".join(parts[:-1]) if len(parts) > 1 else None

    insts = [f for f in unit.funcs if f not in key and f not in bundled]
    for _round in range(4):  # instances used only by instances: after their user
        for f in insts:
            us = [key[u] for u in first_ref.get(f, ()) if u in key]
            if not us:
                continue
            k = min(us)
            k = k[1] if k[0] == 0 else big + k[1]
            c = cls(f) if kinds[f] in ("inst", "inst_in") else None
            g = c or f
            if g not in cls_first or k < cls_first[g]:
                cls_first[g] = k
        for f in insts:
            c = cls(f) if kinds[f] in ("inst", "inst_in") else None
            g = c or f
            if g in cls_first:
                grp = 2 if kinds[f] == "inst_in" else 3
                key[f] = (grp, cls_first[g], tu[f] or 0, 0)
    for f in unit.funcs:
        if f not in key and f not in bundled:
            key[f] = (4, tu[f] or 0, 0, 0)
    for a in unit.aux:  # right after the function that registers it
        users = [u for u in unit.funcs if a in unit.refs.get(u, ()) and u in key]
        if users:
            u = min(users, key=lambda u: key[u])
            key[a] = key[u][:2] + (key[u][2] + 0.25, key[u][3])
    for w in what or ():
        if w[0] == "nopch":  # the unit's headers compiled in the unit: their inline bodies at their definitions
            for f in unit.funcs:
                if kinds[f] == "pch" and tu[f] is not None:
                    key[f] = (0, tu[f], 0, 0)
        elif w[0] == "before" and w[1] in key and w[2] in key:  # define w[1] just before w[2]
            key[w[1]] = key[w[2]][:2] + (key[w[2]][2] - 0.5, 0)
    actual_index = {f: i for i, f in enumerate(unit.funcs)}
    order = sorted(key, key=lambda f: key[f] + (actual_index.get(f, 0),))
    return order, bundles, vft_refs, needs_vft


def predict(unit, pos, srcs, what=None, classified=None):
    kinds, vft_of = classified or classify(unit, srcs)
    kinds = dict(kinds)
    order, bundles, vft_refs, needs_vft = build_list(unit, kinds, vft_of, pos, what)
    out, passno, deps = simulate(order, unit.refs, bundles, vft_refs, needs_vft)
    aux = set(unit.aux)
    out = [f for f in out if f not in aux]
    return dict(order=order, predicted=out, passno=passno, deps=deps, kinds=kinds, classified=(kinds, vft_of))


def lis_len(seq):
    import bisect

    tails = []
    for x in seq:
        i = bisect.bisect_left(tails, x)
        if i == len(tails):
            tails.append(x)
        else:
            tails[i] = x
    return len(tails)


def agreement(actual, predicted):
    idx = {f: i for i, f in enumerate(actual)}
    seq = [idx[f] for f in predicted if f in idx]
    return len(seq) - lis_len(seq)


# ---------------------------------------------------------------- GOG side


def manifest_addresses():
    """{symbol: exe address} for every annotated function of the plain build."""
    p = ROOT / "build" / "link" / "plain" / "manifest.json"
    if not p.is_file():
        return {}
    m = json.loads(p.read_text(encoding="utf-8"))
    out = {}
    for row in m.values():
        for r in row.get("results") or []:
            if r.get("symbol") and r.get("address", "?") != "?":
                out.setdefault(r["symbol"], int(r["address"], 16))
    return out


def unit_addresses(src, unit, addr_of_sym):
    """{function: exe address} for this object's functions that the exe holds inside this unit's range."""
    text = Path(src).read_text(encoding="utf-8", errors="replace")
    own = sorted({int(a, 16) for a in ANNOT_RE.findall(text)})
    got = {f: addr_of_sym[f] for f in unit.funcs if f in addr_of_sym}
    if not own:
        return got
    lo, hi = own[0], own[-1]
    return {f: a for f, a in got.items() if lo - 0x100 <= a <= hi + 0x100}


def gog_oob(order, gog):
    """Functions out of the exe's order in `order` (len - longest increasing run of exe addresses)."""
    seq = [gog[f] for f in order if f in gog]
    return len(seq) - lis_len(seq)


# ---------------------------------------------------------------- report


def analyse(src, addr_of_sym=None, what=False):
    obj, asm, flags = compile_unit(src)
    gobj, _gasm, _ = compile_unit(src, call_graph_flags(flags), "od")
    unit = Unit(obj, asm, gobj)
    srcs = Sources()
    wanted = {unit.where[f] for f in unit.funcs if unit.where[f]}
    pos = preprocess_lines(src, flags, wanted)
    pr = predict(unit, pos, srcs)
    res = dict(
        src=Path(src).resolve().relative_to(ROOT).as_posix(),
        n=len(unit.funcs),
        actual=unit.funcs,
        predicted=pr["predicted"],
        exact=pr["predicted"] == unit.funcs,
        misplaced=agreement(unit.funcs, pr["predicted"]),
        passes=max(pr["passno"].values(), default=0),
        unit=unit,
        model=pr,
    )
    if addr_of_sym is not None:
        res["gog"] = unit_addresses(src, unit, addr_of_sym)
        if what:
            res["what_if"] = what_if(res, pos, srcs)
    return res


def short(unit, f, width=60):
    d = unit.dem[f]
    d = re.sub(r"\(.*", "", d) if len(d) > width else d
    return d[:width]


def candidate_edits(res):
    """Source edits the model can evaluate, for the functions whose pass is above what the exe's order allows."""
    unit, pr, gog = res["unit"], res["model"], res.get("gog") or {}
    kinds = pr["kinds"]
    listpos = {f: i for i, f in enumerate(pr["order"])}
    cands = []
    if any(k == "pch" for k in kinds.values()):
        cands.append(("nopch",))
    for f in unit.funcs:
        if f not in gog or pr["passno"].get(f, 1) <= 1:
            continue
        for d in pr["deps"].get(f, ()):
            if listpos.get(d, 0) > listpos.get(f, 0) and pr["passno"].get(d, 0) >= pr["passno"][f] - 1:
                cands.append(("before", d, f))
    seen, out = set(), []
    for c in cands:
        if c not in seen:
            seen.add(c)
            out.append(c)
    return out


def describe(unit, kinds, w):
    if w[0] == "nopch":
        return "compile the unit's headers in the unit (no project PCH, or include them after it)"
    d, f = w[1], w[2]
    k = kinds.get(d, "?")
    how = {
        "fn": "define it before",
        "pch": "take its header out of the PCH (its inline body then precedes)",
        "inst": "an ordinary function (explicit specialisation / non-template helper) defined before",
        "inst_in": "an ordinary function (explicit specialisation / non-template helper) defined before",
        "inst_gen": "generated earlier (its class's members needed before)",
        "gen": "generated earlier (a function before it needs it)",
        "del": "its vftable emitted earlier",
    }.get(k, "earlier than")
    return "%s [%s]: %s %s" % (strip_args(unit.dem[d]), k, how, strip_args(unit.dem[f]))


def what_if(res, pos, srcs, limit=12):
    """Each candidate edit alone, then the best ones together: predicted exe-order OOB of the object."""
    unit, pr, gog = res["unit"], res["model"], res.get("gog") or {}
    if len(gog) < 2:
        return None
    base = gog_oob(pr["predicted"], gog)
    rows = []
    for w in candidate_edits(res):
        p = predict(unit, pos, srcs, [w], pr["classified"])
        rows.append((gog_oob(p["predicted"], gog) - base, w))
    rows.sort(key=lambda r: (r[0], str(r[1])))
    # greedy rounds: an edit that does nothing alone can still finish what another started
    pool = [w for _d, w in rows[:40]]
    chosen, cur = [], base
    while pool:
        best = None
        for w in pool:
            o = gog_oob(predict(unit, pos, srcs, chosen + [w], pr["classified"])["predicted"], gog)
            if o < cur and (best is None or o < best[0]):
                best = (o, w)
        if best is None:
            break
        cur = best[0]
        chosen.append(best[1])
        pool.remove(best[1])
    return dict(base=base, single=rows[:limit], chosen=chosen, combined=cur)


def print_unit(res, brief=False):
    unit = res["unit"]
    pr = res["model"]
    gog = res.get("gog") or {}
    print(
        "%s: %d functions, %d passes (model); prediction %s (%d misplaced)"
        % (res["src"], res["n"], res["passes"], "EXACT" if res["exact"] else "differs", res["misplaced"])
    )
    if gog:
        ours = [f for f in unit.funcs if f in gog]
        gseq = [gog[f] for f in ours]
        oob = len(gseq) - lis_len(gseq)
        print("  exe addresses for %d of them; our order vs exe: %d out of order" % (len(ours), oob))
    if brief:
        return
    pidx = {f: i for i, f in enumerate(res["predicted"])}
    print("  %-4s %-4s %-4s %-10s %-7s %s" % ("ours", "pred", "pass", "exe", "kind", "function"))
    for i, f in enumerate(unit.funcs):
        print(
            "  %4d %4d %4d %-10s %-7s %s"
            % (
                i,
                pidx.get(f, -1),
                pr["passno"].get(f, 0),
                ("0x%08X" % gog[f]) if f in gog else "",
                pr["kinds"].get(f, ""),
                short(unit, f, 90),
            )
        )
    wi = res.get("what_if")
    if wi:
        kinds = pr["kinds"]
        print("  exe order: actual %d out of order, model %d; candidate edits (model, alone):" % (
            gog_oob(unit.funcs, gog), wi["base"]))
        for delta, w in wi["single"]:
            print("   %+4d  %s" % (delta, describe(unit, kinds, w)))
        print("  together (greedy): %d -> %d out of order with:" % (wi["base"], wi["combined"]))
        for w in wi["chosen"]:
            print("         %s" % describe(unit, kinds, w))


def validate(files, jobs, json_out=None):
    addr = manifest_addresses()

    def one(src):
        try:
            r = analyse(src, addr)
            gog = r["gog"]
            ann_act = [f for f in r["actual"] if f in gog]
            ann_pred = [f for f in r["predicted"] if f in gog]
            return dict(
                src=r["src"],
                n=r["n"],
                exact=r["exact"],
                misplaced=r["misplaced"],
                passes=r["passes"],
                ann=len(ann_act),
                ann_misplaced=agreement(ann_act, ann_pred),
                ann_exact=ann_act == ann_pred,
            )
        except Exception as e:  # noqa: BLE001
            return dict(src=str(src), error=str(e)[:300])

    rows = []
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        for r in ex.map(one, files):
            rows.append(r)
            if "error" in r:
                print("  ERROR %s: %s" % (r["src"], r["error"].splitlines()[0]), flush=True)
            else:
                print(
                    "  %-55s %4d fns %3d passes  %-14s annotated %3d: %s"
                    % (
                        r["src"],
                        r["n"],
                        r["passes"],
                        "EXACT" if r["exact"] else "%d misplaced" % r["misplaced"],
                        r["ann"],
                        "EXACT" if r["ann_exact"] else "%d misplaced" % r["ann_misplaced"],
                    ),
                    flush=True,
                )
    ok = [r for r in rows if "error" not in r]
    fn = sum(r["n"] for r in ok)
    mis = sum(r["misplaced"] for r in ok)
    print(
        "units %d (errors %d): exact %d (%.1f%%); functions %d, misplaced %d -> %.2f%% placed as predicted"
        % (
            len(ok),
            len(rows) - len(ok),
            sum(r["exact"] for r in ok),
            100.0 * sum(r["exact"] for r in ok) / max(1, len(ok)),
            fn,
            mis,
            100.0 * (fn - mis) / max(1, fn),
        )
    )
    an = sum(r["ann"] for r in ok)
    amis = sum(r["ann_misplaced"] for r in ok)
    print(
        "annotated functions only: units exact %d of %d (%.1f%%); functions %d, misplaced %d -> %.2f%% placed as "
        "predicted"
        % (
            sum(r["ann_exact"] for r in ok),
            len(ok),
            100.0 * sum(r["ann_exact"] for r in ok) / max(1, len(ok)),
            an,
            amis,
            100.0 * (an - amis) / max(1, an),
        )
    )
    if json_out:
        Path(json_out).write_text(json.dumps(rows, indent=1), encoding="utf-8")
    return rows


SELF_TESTS = {
    # passes: c3 waits for b2 (defined later), e5 for c3
    "passes.cpp": "void ext(int);\nvoid b2();\nvoid a1() { ext(1); }\nvoid c3() { b2(); ext(3); }\n"
    "void b2() { ext(2); }\nvoid d4() { a1(); ext(4); }\nvoid e5() { c3(); ext(5); }\nvoid f6() { ext(6); }\n",
    # members of an explicitly specialised library class (numeric_limits<float>) are ordinary functions in place
    "speclass.cpp": "#include <limits>\nextern void use(float);\nvoid f1() { use(1.0f); }\n"
    "void f2() { use(std::numeric_limits<float>::infinity()); }\nvoid f3() { use(2.0f); }\n",
    # a virtual destructor defined `inline` out of class is bundled with its vftable like an in-class body
    "inlinevdt.cpp": "extern void use(int);\nstruct T { virtual inline ~T(); virtual int a(); T(); int x; };\n"
    "inline T::~T() {}\nvoid m0() { use(1); }\nT::T() { x = 3; use(2); }\nint T::a() { return x; }\n",
    # `delete p` of a class without a vftable: its deleting destructor is listed right after the first user, which waits
    "delnovft.cpp": "extern void use(int);\nstruct G { G(); ~G(); int x; };\nvoid m0() { use(0); }\n"
    "void p(G *g) { delete g; use(5); }\nvoid m1() { use(1); }\nvoid m2() { use(4); }\n",
    # the inline destructor and its deleting destructor follow the in-class virtual bodies in the vftable bundle,
    # after the first EMITTED user (T::T() waits for late(), so T::T(int) is the user)
    "inlinevdt2.cpp": "extern void use(int);\nvoid late();\n"
    "struct T { virtual ~T(); virtual int a(); virtual int b() { use(7); return 1; } T(); T(int); int x; };\n"
    "inline T::~T() {}\nvoid m0() { use(1); }\nT::T() { x = 3; late(); }\nvoid m1() { use(2); }\n"
    "T::T(int) { x = 4; use(5); }\nint T::a() { return x; }\nvoid late() { use(9); }\n",
    # cycles: the later caller decides which member of the cycle goes first
    "cycle.cpp": "void ext(int);\nvoid a(int);\nvoid b(int);\nvoid a(int n) { if (n) b(n - 1); ext(1); }\n"
    "void b(int n) { if (n) a(n - 1); ext(2); }\nvoid u(int n) { a(3); ext(5); }\n",
    # implicit special members after their first user; inlined callees still count
    "implicit.cpp": "void ext(int);\nstruct S { S(); S(const S &); ~S(); S &operator=(const S &); int v; };\n"
    "struct P { S a, b; int x; };\nvoid m0() { ext(100); }\nvoid f(P *p, P *q) { *p = *q; }\n"
    "void m1() { ext(101); }\nvoid h() { P x; ext(x.x); }\nvoid m2() { ext(102); }\n",
    # vftable bodies follow the first emitted user of the vftable
    "vtable.cpp": "void ext(int);\nvoid l();\nstruct V { V(); V(int); virtual ~V(); int x;\n"
    "  virtual void v2() { ext(x + 40); ext(41); } virtual void v3() { ext(x + 50); ext(51); } };\n"
    "void m0() { ext(100); }\nV::V() { x = 3; l(); }\nvoid m1() { ext(101); }\nV::V(int) { x = 4; ext(2); }\n"
    "void l() { ext(55); }\nV::~V() { ext(77); }\nvoid m3() { ext(103); }\n",
    # templates: instances last, in c1's queue order
    "templates.cpp": "void ext(int);\n#define BIG(v) ext(v); ext(v + 1); ext(v + 2); ext(v + 3); ext(v + 4); ext(v + 5); ext(v + 6);\n"
    "template <class T> struct C { int v; void ia() { ib(); BIG(v) } void ib() { ic(); BIG(v + 1) }\n"
    "  void ic() { BIG(v + 2) } void id() { BIG(v + 3) } void oa(); void ob(); };\n"
    "template <class T> void C<T>::oa() { ia(); id(); ob(); ext(9); }\n"
    "template <class T> void C<T>::ob() { ic(); ext(8); }\n"
    "template <class T> void ft(T n) { C<T> c; c.v = n; c.oa(); }\n"
    "template <class T> void fu(T n) { C<T> c; c.v = n; c.id(); }\n"
    "template <> void ft<long>(long n) { ext((int)n); }\n"
    "void m0() { ext(100); }\nvoid a() { ft<int>(1); }\nvoid m1() { ext(101); }\nvoid b() { fu<int>(1); }\n"
    "void m2() { ext(102); }\n",
    # precompiled part: its inline bodies go to the end and their callers wait
    "pch.cpp": '#include "pch_test.h"\n#pragma hdrstop\nvoid m0() { ext(100); }\nvoid f1() { hsmall(1); }\n'
    "void m1() { ext(101); }\nvoid f2(HS *h) { ext(h->get()); }\nvoid m2() { ext(102); }\n",
    "pch_test.h": "void ext(int);\ninline void hsmall(int n) { ext(n + 1); }\nstruct HS { int v; int get() const { return v + 3; } };\n",
}


def self_test():
    """Compile the minimal units above and check that the model predicts each object's order exactly."""
    d = OUT / "selftest"
    d.mkdir(parents=True, exist_ok=True)
    for name, text in SELF_TESTS.items():
        (d / name).write_text(text, encoding="utf-8")
    bad = 0
    for name in SELF_TESTS:
        if not name.endswith(".cpp"):
            continue
        r = analyse(d / name)
        ok = r["exact"]
        bad += not ok
        print("  %-14s %2d functions, %d passes: %s" % (name, r["n"], r["passes"], "EXACT" if ok else "DIFFERS"))
        if not ok:
            print("    actual   ", [r["unit"].dem[f] for f in r["actual"]])
            print("    predicted", [r["unit"].dem[f] for f in r["predicted"]])
    print("self-test: %s" % ("ok" if not bad else "%d failed" % bad))
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*")
    ap.add_argument("--validate", action="store_true")
    ap.add_argument("--sample", type=int, default=0)
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--brief", action="store_true")
    ap.add_argument("--json")
    ap.add_argument("--self-test", action="store_true", help="check the model on built-in minimal units")
    args = ap.parse_args()
    if args.self_test:
        sys.exit(1 if self_test() else 0)
    files = [Path(f) for f in args.files]
    if args.validate:
        if not files:
            files = sorted((ROOT / "src").rglob("*.cpp"))
        if args.sample:
            files = random.Random(args.seed).sample(files, min(args.sample, len(files)))
        validate(files, args.jobs, args.json)
        return
    if not files:
        ap.error("name a unit, or --validate")
    addr = manifest_addresses()
    for f in files:
        print_unit(analyse(f, addr, what=not args.brief), args.brief)


if __name__ == "__main__":
    main()
