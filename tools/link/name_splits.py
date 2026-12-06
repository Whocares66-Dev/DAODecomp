"""Name consistency across the whole program: one exe address, one name.

daocheck compares each function with address fields set aside and binds every reference to the exe address the
original holds there (its learned bindings); the measuring link then renames each bound reference to __dao_<address>.
Two different declarations of one thing therefore both pass there: a global declared with different types or names in
two files, a call to a wrongly named function, a stand-in struct or table cast. In a real link they are two symbols:
two copies of a variable, or a call to another function. This check finds them in the measuring link's own bindings.

For every exe address our objects reference or define, the distinct decorated names used for it (each object's learned
bindings and the measuring link's bindings for its references, and the annotated definitions) are collected:

  several names     more than one name for one address, unless the evidence says the exe holds one thing under several
                    names:
                    - code the linker folded (/OPT:ICF): every name is the address library's name there or one of
                      the functions folds.csv lists for it (template arguments aside: instances of one template), or
                      the library names the code Stub::, or the exe's vftables put it in several slots, or every
                      name is an instance of one template with a body of ours, or our definitions of every name
                      are identical as the linker compares them (Bodies). Never two
                      declarations of one function (the same qualified name, different parameter or return types);
                    - pooled read-only constants (/GF string literals ??_C@, __real@, __xmm@, $SG, identical
                      vbtables ??_8), read-only COMDAT constants our objects define identically under /OPT:ICF
                      (e.g. non-RTTI vftables), and a function's exception tables (their function's address is checked);
                    - writable data (.data, .bss, .tls) is never legitimate under two names.
  undefined name    a name bound to the address that no object of ours and no library defines, while another name for
                    the same address is defined: in a real link the reference reaches the exe's copy, not ours.
  several addresses a writable variable's name bound to more than one exe address: one variable of ours stands for
                    several of the exe's (a per-unit static in the original, or a template static of the wrong type).

Two more checks on the bindings themselves (a reference can be bound to one wrong address without any split):

  unproven_refs     the names our objects reference that no object or library defines (the custom exe resolves them to
                    exe addresses), bound without proof: by the address library's name only, a parameter-shape guess
                    or a placeholder name (FUN_/DAT_<address>). Proven = learned from the relocation of a function
                    daocheck matched, in any object.
  type_mismatches   bindings wrong by construction: a function name bound to data, a data name bound to code, or a
                    function whose declaration pops another number of argument bytes than the exe function's `ret N`
                    (stdcall @N, __thiscall/__stdcall parameter bytes, cdecl 0; unknown when a class is passed by value).

Output: build/link/plain/name_splits.json ({'count', 'by_kind', 'rows', 'unproven_refs', 'type_mismatches'}), written
by tools/link/measure_link.py. `python tools/link/name_splits.py --check` compares the three counts with
dev/name-splits-baseline.json (exit 1 when one grew); `--update` lowers the baseline to the current counts (refused
when one grew, unless --force); `--tsv FILE` writes the splits to FILE, the unproven references to <stem>.unproven.tsv
and the type mismatches to <stem>.types.tsv.
"""

import argparse
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
import daodb  # noqa: E402

BASELINE = ROOT / "dev" / "name-splits-baseline.json"
OUTPUT = ROOT / "build" / "link" / "plain" / "name_splits.json"
EXCEPTIONS = ROOT / "dev" / "name-splits-exceptions.tsv"
POOLED = re.compile(r"\?\?_C@|\?\?_8|__real@|__xmm@|\$SG")
EH = re.compile(
    r"_{0,2}(?:ehfuncinfo|unwindtable|tryblocktable|catchsym|ehhandler|unwindfunclet|catch)\$"
)
WRITABLE = (".data", ".tls", ".bss")
IMAGE_SCN_LNK_COMDAT = 0x1000
IMAGE_SCN_MEM_WRITE = 0x80000000
IMAGE_SYM_CLASS_WEAK_EXTERNAL = 105


def qualified(sym):
    """The qualified name with template arguments, without parameters or return type: two decorated names with the
    same qualified name are two declarations of one function or variable."""
    if sym.startswith("?"):
        import linklib as L

        return L.undecorate(sym) or sym
    return sym


def _key(name):
    return daodb.strip_templates(daodb._norm(name)).split("::")[-2:]


def collect(learned, binds, defined_annotated, external):
    """{address: {name: set of files}} and {name: set of addresses}.
    learned: {src: {name: '0x..'}} (daocheck's bindings, kept only for the object's external names: a static symbol is
    per unit); binds: {src: {name: '0x..'}} (the measuring link's bindings of the object's references);
    defined_annotated: {src: {name: '0x..'}} (annotated functions and bound globals the object defines);
    external: {src: set of the object's external names}."""
    uses = defaultdict(lambda: defaultdict(set))
    for table, own in ((learned, True), (binds, False), (defined_annotated, False)):
        for src, b in table.items():
            ext = external.get(src, ())
            for name, addr in b.items():
                if own and name not in ext:
                    continue
                uses[int(addr, 16)][name].add(src)
    return uses


class Bodies:
    """Our definitions of code and read-only COMDAT data, compared as /OPT:ICF compares them: the same bytes, and
    relocations at the same places reaching the same targets (resolving COFF weak externals to their default symbol
    when no regular definition exists, and following transitive/cyclic COMDAT equivalence via icf_alike). For code,
    two targets also agree when they are a label at one offset in the function, the function's own exception tables,
    or names bound to a common exe address (by the object's bindings or any object's); two names not both bound agree
    when they differ only in template arguments (instances that fold in turn). A function no object defines whose
    import library defines it with its __imp_ pointer is the linker's import thunk, `jmp dword ptr [__imp_<name>]`
    (ff 25 + a DIR32 to the pointer): a function of ours that only tail-calls the import has the same body
    (Fesl::GlobalCriticalSection::GetTickCount, 0x0041E870, is the exe's only copy of the _GetTickCount@0 thunk)."""

    def __init__(self, objdir, defining, bindings, addresses, libsyms=frozenset()):
        """defining: {name: [src defining it]}; bindings: {src: {name: '0x..'}} (every binding the object has);
        addresses: {name: set of exe addresses} over all objects; libsyms: every name the linked libraries define."""
        self.objdir, self.defining, self.bindings, self.addresses, self.libsyms = (
            objdir,
            defining,
            bindings,
            addresses,
            libsyms,
        )
        self.coffs, self.memo, self.comdat_memo = {}, {}, {}

    def coff(self, src):
        if src not in self.coffs:
            from coff import Coff

            try:
                self.coffs[src] = Coff(self.objdir / (src + ".obj"))
            except (OSError, ValueError):
                self.coffs[src] = None
        return self.coffs[src]

    def _resolve_weak(self, c, t):
        """Follow COFF IMAGE_SYM_CLASS_WEAK_EXTERNAL (storage 105) to its TagIndex default symbol when no regular
        definition of the weak name exists in our objects."""
        seen = set()
        while (
            t["storage"] == IMAGE_SYM_CLASS_WEAK_EXTERNAL
            and "weak_default" in t
            and t["name"] not in self.defining
            and t["index"] not in seen
        ):
            seen.add(t["index"])
            wd = c.symbols.get(t["weak_default"])
            if wd is None:
                break
            t = wd
        return t

    def comdat_body(self, name):
        """((flags & 0x00F000E0, value), full_section_bytes, [(offset, type, target)]) for a defined read-only COMDAT
        section, or None. Compares the whole section from offset 0 so RTTI vftables (value == 4, ??_R4 at offset 0)
        never falsely fold."""
        if name in self.comdat_memo:
            return self.comdat_memo[name]
        out = None
        for src in self.defining.get(name, ())[:1]:
            c = self.coff(src)
            s = c and c.defined(name)
            if not s:
                continue
            sec = c.sections[s["section"]]
            fl = sec["flags"]
            if not (fl & IMAGE_SCN_LNK_COMDAT) or (fl & IMAGE_SCN_MEM_WRITE):
                continue
            rel = []
            for off, index, typ in sec["relocs"]:
                t = self._resolve_weak(c, c.symbols[index])
                if t["section"] == sec["index"] and t["storage"] in (3, 6):
                    target = ("label", t["value"])
                elif t["storage"] in (2, IMAGE_SYM_CLASS_WEAK_EXTERNAL):
                    target = ("name", t["name"])
                elif t["storage"] == 3 and t["section"] > 0:
                    tsec = c.sections[t["section"]]
                    tfl = tsec["flags"]
                    if (
                        (tfl & IMAGE_SCN_LNK_COMDAT)
                        and not (tfl & IMAGE_SCN_MEM_WRITE)
                        and not tsec["relocs"]
                    ):
                        target = ("rodata", tfl & 0x00F000E0, t["value"], tsec["data"])
                    else:
                        target = ("own", src, t["section"], t["value"])
                else:
                    target = ("own", src, t["index"])
                rel.append((off, typ, target))
            rel.sort(key=lambda r: (r[0], r[1]))
            out = ((fl & 0x00F000E0, s["value"]), sec["data"], rel)
        self.comdat_memo[name] = out
        return out

    def icf_alike(self, na, nb):
        """True iff na and nb are defined read-only COMDATs that link.exe /OPT:ICF folds together (co-inductive
        bisimulation over full COMDAT bytes and relocations, safe on cycles such as non-RTTI ??_7 <-> ??_G)."""
        if na == nb:
            return True
        seen = set()
        stack = [(na, nb)]
        while stack:
            x, y = stack.pop()
            if x == y:
                continue
            pair = (x, y) if x < y else (y, x)
            if pair in seen:
                continue
            seen.add(pair)
            bx = self.comdat_body(x)
            by = self.comdat_body(y)
            if bx is None or by is None:
                return False
            if bx[0] != by[0] or bx[1] != by[1] or len(bx[2]) != len(by[2]):
                return False
            for (o1, t1, r1), (o2, t2, r2) in zip(bx[2], by[2], strict=True):
                if o1 != o2 or t1 != t2:
                    return False
                if r1 == r2:
                    continue
                if r1[0] == "name" and r2[0] == "name":
                    stack.append((r1[1], r2[1]))
                else:
                    return False
        return True

    def body(self, name):
        """(bytes, [(offset, type, target)]) of the first object's definition, or None."""
        if name in self.memo:
            return self.memo[name]
        out = None
        imp = "__imp_" + name
        if not self.defining.get(name) and name in self.libsyms and imp in self.libsyms:
            out = (bytes.fromhex("ff2500000000"), [(2, 6, ("name", imp, frozenset(self.addresses.get(imp, ()))))])
        for src in self.defining.get(name, ())[:1]:
            c = self.coff(src)
            s = c and c.defined(name)
            if not s:
                continue
            sec = c.sections[s["section"]]
            lo = s["value"]
            later = [
                x["value"]
                for x in c.section_symbols(sec["index"])
                if x["type"] == 0x20 and x["value"] > lo
            ]
            hi = min(later) if later else len(sec["data"])
            bind = self.bindings.get(src, {})
            rel = []
            for off, index, typ in sec["relocs"]:
                if not lo <= off < hi:
                    continue
                t = self._resolve_weak(c, c.symbols[index])
                n = t["name"]
                if t["section"] == sec["index"] and t["storage"] in (3, 6):
                    target = ("label", t["value"] - lo)
                elif EH.match(n):
                    target = ("eh", EH.match(n).group(0))
                elif t["storage"] == 3 and t["section"] > 0:
                    target = ("data", c.sections[t["section"]]["data"])
                else:
                    at = set(self.addresses.get(n, ()))
                    if n in bind:
                        at.add(int(bind[n], 16))
                    target = ("name", n, frozenset(at))
                rel.append((off - lo, typ, target))
            out = (sec["data"][lo:hi], rel)
        self.memo[name] = out
        return out

    @staticmethod
    def agree(x, y):
        if x == y:
            return True
        if x[0] != "name" or y[0] != "name":
            return False
        if x[2] and y[2]:
            return bool(x[2] & y[2])
        return daodb.strip_templates(qualified(x[1])) == daodb.strip_templates(
            qualified(y[1])
        )

    def alike(self, a, b):
        if a is None or b is None or a[0] != b[0] or len(a[1]) != len(b[1]):
            return False
        return all(
            o1 == o2
            and t1 == t2
            and (
                self.agree(x, y)
                or (x[0] == "name" and y[0] == "name" and self.icf_alike(x[1], y[1]))
            )
            for (o1, t1, x), (o2, t2, y) in zip(a[1], b[1], strict=True)
        )

    def odd(self, names):
        """The names whose definition differs from the largest set of mutually identical ones (or has none)."""
        classes = []
        for n in names:
            b = self.body(n)
            if b is None:
                continue
            for c in classes:
                if self.icf_alike(c[1][0], n) or self.alike(c[0], b):
                    c[1].append(n)
                    break
            else:
                classes.append((b, [n]))
        best = max((c[1] for c in classes), key=len, default=[])
        return [n for n in names if n not in best]

    def icf_odd(self, names):
        """The names not in the largest set of strictly /OPT:ICF-identical read-only COMDATs (or not a read-only
        COMDAT)."""
        classes = []
        for n in names:
            if self.comdat_body(n) is None:
                continue
            for c in classes:
                if self.icf_alike(c[0], n):
                    c[1].append(n)
                    break
            else:
                classes.append((n, [n]))
        best = max((c[1] for c in classes), key=len, default=[])
        return [n for n in names if n not in best]


def code_fold(addr, names, bodies, defined=frozenset()):
    """None when the names are one exe function folded under several names by evidence, else why not. Two decorations
    of one qualified name are two declarations of one function unless every one of them is defined (distinct
    overloads, each with its body: then the fold evidence decides)."""
    row = daodb.table().get(addr) or {}
    if row.get("name") == "_purecall":
        own = sorted(n for n in names if n not in ("__purecall", "_purecall"))
        if not own:
            return None
        return (
            "declared with a body where the exe's table has _purecall (declare it = 0): %s"
            % " ".join(own)
        )
    same = Counter(qualified(n) for n in names)
    dup = [q for q, k in same.items() if k > 1]
    if dup and not all(n in defined for n in names if qualified(n) in dup):
        return "two declarations of %s" % dup[0]
    if (row.get("name") or "").startswith("Stub::"):
        return None
    if addr in daodb._multi_slot():
        return None
    if row.get("name"):
        # the address library's name, and the other functions folded there (folds.csv): each name must be one of
        # them (template arguments aside: instances of one template the linker folded)
        keys = [_key(t) for t in [row["name"]] + daodb.folds().get(row.get("id"), [])]
        odd = [n for n in names if _key(daodb.demangle(n) or n) not in keys]
        if not odd:
            return None
        if len(keys) > 1:
            if bodies is not None and not bodies.icf_odd(sorted(names)):
                return None
            return "not a folded name (folds.csv): %s" % ", ".join(sorted(odd))
    if (
        all(n in defined for n in names)
        and len({daodb.strip_templates(qualified(n)) for n in names}) == 1
    ):
        return None  # instances of one template, each with its body: the linker folds them (or keeps each, both right)
    if bodies is None:
        return "no evidence of a fold"
    odd = bodies.odd(sorted(names))
    if not odd:
        return None
    return "no evidence of a fold: %s" % (
        "; ".join(
            "%s %s" % (n, "differs" if bodies.body(n) else "not defined") for n in odd
        )
    )


def const_fold(names, bodies):
    """None when every name is a distinct qualified name defined as a read-only COMDAT that link.exe /OPT:ICF folds
    identically (e.g. non-RTTI vftables), else 'several names for one constant'."""
    if len({qualified(n) for n in names}) < len(names):
        return "several names for one constant"
    if bodies is not None and not bodies.icf_odd(sorted(names)):
        return None
    return "several names for one constant"


def check(uses, defined, section_of, bodies=None):
    """The rows: one per address with several names or an undefined name, one per writable name at several addresses.
    defined: every name an object of ours or a linked library defines; bodies: a Bodies (our code compared as the
    linker's identical-code folding compares it), or None."""
    rows = []
    by_name = defaultdict(set)
    for addr, names in uses.items():
        for n in names:
            by_name[n].add(addr)
    for addr in sorted(uses):
        names = uses[addr]
        if len(names) < 2:
            continue
        sec = section_of(addr)
        kind = (
            "code"
            if sec == ".text"
            else "writable data"
            if sec in WRITABLE
            else "const data"
        )
        problems = []
        plain = [n for n in names if not EH.match(n)]
        if kind == "writable data":
            problems.append("several names for one variable")
        elif len(plain) > 1 and not all(POOLED.match(n) for n in plain):
            why = (
                code_fold(addr, plain, bodies, defined)
                if kind == "code"
                else const_fold(plain, bodies)
            )
            if why:
                problems.append(why)
        undefined = sorted(n for n in names if n not in defined)
        if undefined and len(undefined) < len(names):
            problems.append("undefined: %s" % " ".join(undefined))
        if problems:
            rows.append(
                dict(
                    address="0x%08X" % addr,
                    kind=kind,
                    section=sec,
                    problems=problems,
                    exe_name=(daodb.table().get(addr) or {}).get("name") or "",
                    names={n: sorted(f) for n, f in sorted(names.items())},
                    defined=sorted(n for n in names if n in defined),
                )
            )
    for name, addrs in sorted(by_name.items()):
        if len(addrs) < 2 or POOLED.match(name) or EH.match(name):
            continue
        if all(section_of(a) in WRITABLE for a in addrs):
            files = set()
            for a in addrs:
                files |= uses[a][name]
            rows.append(
                dict(
                    address=" ".join("0x%08X" % a for a in sorted(addrs)),
                    kind="writable data",
                    section=section_of(min(addrs)),
                    problems=["one name at %d addresses" % len(addrs)],
                    exe_name=" | ".join(
                        (daodb.table().get(a) or {}).get("name") or "?"
                        for a in sorted(addrs)
                    ),
                    names={name: sorted(files)},
                    defined=[name] if name in defined else [],
                )
            )
    return rows


def summarize(rows):
    """{'count', 'by_kind'}: by_kind counts rows per kind and per problem class."""
    by = Counter()
    for r in rows:
        by[r["kind"]] += 1
        for p in r["problems"]:
            cls = (
                "undefined name"
                if p.startswith("undefined")
                else "several addresses"
                if p.startswith("one name")
                else "several names"
            )
            by["%s: %s" % (r["kind"], cls)] += 1
    return dict(count=len(rows), by_kind=dict(sorted(by.items())))


def analyze(
    srcs,
    defined_by_src,
    refs_by_src,
    learned,
    binds,
    annotated,
    libsyms,
    section_of,
    objdir,
):
    """(rows, uses, defined) for one set of plain objects (objdir/<src>.obj): defined_by_src / refs_by_src are each
    object's external definitions and references, learned / binds / annotated as in collect()."""
    external = {s: defined_by_src[s] | refs_by_src[s] for s in srcs}
    uses = collect(learned, binds, annotated, external)
    defining = defaultdict(list)
    for s in srcs:
        for n in defined_by_src[s]:
            defining[n].append(s)
    bindings = {
        s: dict(learned.get(s, {}), **binds.get(s, {}), **annotated.get(s, {}))
        for s in srcs
    }
    addresses = defaultdict(set)
    for addr, names in uses.items():
        for n in names:
            addresses[n].add(addr)
    defined = set(defining) | libsyms
    return (
        check(uses, defined, section_of, Bodies(objdir, defining, bindings, addresses, libsyms)),
        uses,
        defined,
    )


# How the measuring link bound a reference (measure_link.prepare's bind_sources): 'learned' is proven by the
# relocation of a function daocheck matched; the alias table's kinds are not.
HOW = {
    "alias: library name": "address-library name only",
    "alias: overload by parameters": "guessed by shape (parameters)",
    "alias: placeholder": "placeholder name (FUN_/DAT_<address>)",
}


def vftable_proof(candidates, learned, objdir):
    """{name: exe address} for names the exe's own data proves: a pointer in a vftable or other initialized data of
    ours that the object's matched code binds to an exe address (daocheck learned it), where the exe holds that
    address at the same offset. candidates: {src: {name: bound exe address}}."""
    from coff import Coff, Pe, DIR32

    exe, out = None, {}
    for src, want in candidates.items():
        tables = {n: int(a, 16) for n, a in learned.get(src, {}).items()}
        if not tables:
            continue
        try:
            c = Coff(objdir / (src + ".obj"))
        except (OSError, ValueError):
            continue
        for n, base in tables.items():
            sym = c.defined(n)
            if not sym or c.sections[sym["section"]]["flags"] & 0x20:
                continue  # data only: a vftable, a table of pointers
            sec = c.sections[sym["section"]]
            for off, index, typ in sec["relocs"]:
                target = c.symbols[index]["name"]
                if typ != DIR32 or target not in want or off < sym["value"]:
                    continue
                exe = exe or Pe(daodb.EXE)
                try:
                    held = int.from_bytes(
                        exe.read(base + off - sym["value"], 4), "little"
                    )
                except ValueError:
                    continue
                if held == want[target]:
                    out[target] = held
    return out


def unproven(bind_sources, binds, defined, learned=None, objdir=None):
    """The references to names no object or library defines (the custom exe resolves them to exe addresses), by how
    they were bound. A name is proven when any object's matched code proves it, or when it fills a slot of a vftable
    or other data of ours whose exe counterpart (bound by matched code) holds that address in the slot. Rows only for
    the unproven ones."""
    how, where = defaultdict(set), defaultdict(lambda: defaultdict(set))
    for src, b in binds.items():
        for n, addr in b.items():
            if n in defined:
                continue
            h = bind_sources.get(src, {}).get(n, "learned")
            how[n].add(h)
            where[n][int(addr, 16)].add(src)
    if learned is not None and objdir is not None:
        candidates = defaultdict(dict)
        for n, hs in how.items():
            if "learned" not in hs and len(where[n]) == 1:
                addr = next(iter(where[n]))
                for src in where[n][addr]:
                    candidates[src][n] = addr
        for n in vftable_proof(candidates, learned, objdir):
            how[n].add("vftable")
    counts, rows = Counter(), []
    unbound = {
        n
        for b in bind_sources.values()
        for n, h in b.items()
        if h == "unbound" and n not in defined
    }
    if unbound:
        counts["unbound (no address; not counted)"] = len(unbound - set(how))
    for n in sorted(how):
        if "learned" in how[n]:
            h = "proven"
        elif "vftable" in how[n]:
            h = "proven by the exe data (a vftable or table slot)"
        else:
            h = HOW.get(min(how[n]), min(how[n]))
        counts[h] += 1
        if not h.startswith("proven"):
            rows.append(
                dict(
                    name=n,
                    how=h,
                    address=" ".join("0x%08X" % a for a in sorted(where[n])),
                    exe_name=" | ".join(
                        (daodb.table().get(a) or {}).get("name") or ""
                        for a in sorted(where[n])
                    ),
                    files=sorted(set().union(*where[n].values())),
                )
            )
    return dict(count=len(rows), by_how=dict(sorted(counts.items())), rows=rows)


DATA_CODES = (
    "_7",
    "_8",
    "_R",
    "_C",
    "_B",
)  # ??_7 vftable, ??_8 vbtable, ??_R RTTI, ??_C string, ??_B guard
LOCAL_SCOPE_RX = re.compile(r"@\?(?:\d|[A-P]+@)\?\?")
STD_VBASE_CLASSES = frozenset(
    {
        "std::basic_istream",
        "std::basic_ostream",
        "std::basic_iostream",
        "std::basic_ifstream",
        "std::basic_ofstream",
        "std::basic_fstream",
        "std::basic_istringstream",
        "std::basic_ostringstream",
        "std::basic_stringstream",
        "std::istrstream",
        "std::ostrstream",
        "std::strstream",
    }
)


def symbol_kind(sym):
    """'code', 'data' or None (a C name without decoration: either), read off the decoration."""
    if sym.startswith("__imp_"):
        return "data"  # an import address table entry
    if re.match(r"\?[^?@]+@\?(?:\d|[A-P]+@)\?\?", sym):
        return "data"  # a function's local static: ?name@?1??function...@4<type> or ?name@?BL@??function...
    if sym.startswith("?"):
        if sym.startswith("??") and sym[2:4] in DATA_CODES:
            return "data"
        if LOCAL_SCOPE_RX.search(sym):
            import linklib as L

            full = L.undecorate(sym, 0) or ""
            prefix = full.split("`", 1)[0]
            if re.search(r"\b__(?:cdecl|thiscall|stdcall|fastcall)\b", prefix):
                return "code"
            return "data" if full else None
        if sym.startswith("??"):
            return "code"
        try:
            _, i = daodb._names(sym, 1, [])
        except (ValueError, IndexError):
            return None
        c = sym[i : i + 1]
        return "data" if c.isdigit() else "code" if c.isalpha() or c == "$" else None
    if re.fullmatch(r"[_@][^@]+@\d+", sym):
        return "code"
    return None


def _split_params(text):
    out, depth, cur = [], 0, ""
    for ch in text:
        if ch in "<(":
            depth += 1
        elif ch in ">)":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


SCALAR4 = {
    "char",
    "short",
    "int",
    "long",
    "bool",
    "float",
    "wchar_t",
    "__wchar_t",
    "short int",
    "long int",
}
SCALAR8 = {"double", "__int64", "long double"}


def _param_bytes(p):
    t = p
    while re.search(r"<[^<>]*>", t):
        t = re.sub(
            r"<[^<>]*>", "", t
        )  # template arguments say nothing of the parameter's own size
    t = re.sub(r"\b(?:const|volatile|signed|unsigned)\b", "", t).strip()
    if "::*" in t:
        return None  # a member pointer: 4, 8 or 12 bytes by the class's inheritance
    if (
        t.endswith(("*", "&"))
        or re.search(r"\*\s*\)\s*\(", t)
        or re.search(r"\*\s*(?:__ptr64)?$", t)
    ):
        return 4
    if t.startswith("enum "):
        return 4
    t = " ".join(t.split())
    if t in SCALAR4 or t == "":  # '' : plain 'unsigned'
        return 4
    if t in SCALAR8:
        return 8
    return None  # a class, struct or union by value: its size is not known here


CONV = {"A": "cdecl", "E": "thiscall", "G": "stdcall", "I": "fastcall"}


def decoration(sym):
    """(function kind, convention) read off a C++ decorated function name: kind 'member', 'static' or 'free'; None
    for what is not read here (a function template ??$, a thunk with an adjustor, data)."""
    if not sym.startswith("?") or sym.startswith("??$"):
        return None
    if LOCAL_SCOPE_RX.search(sym):
        # A member of a function-local class (?1??Func... or ?BL@??Func...): read its own outer declaration before
        # the enclosing function's backtick-quoted signature so we never confuse the enclosing function's convention.
        import linklib as L

        full = L.undecorate(sym, 0) or ""
        prefix = full.split("`", 1)[0]
        m = re.search(r"\b__(cdecl|thiscall|stdcall|fastcall)\b", prefix)
        if not m:
            return None
        kind = (
            "static"
            if re.search(r"\bstatic\b", prefix)
            else (
                "member"
                if re.search(r"\b(?:public|protected|private):", prefix)
                else "free"
            )
        )
        return kind, m.group(1)
    i = 1
    if sym.startswith("??"):
        i = 4 if sym[2] == "_" else 3
    try:
        _, i = daodb._names(sym, i, [])
    except (ValueError, IndexError):
        return None
    c = sym[i : i + 1]
    if c in ("Y", "Z"):
        kind, at = "free", i + 1
    elif c in ("C", "D", "K", "L", "S", "T"):
        kind, at = "static", i + 1
    elif c in ("A", "B", "E", "F", "I", "J", "M", "N", "Q", "R", "U", "V"):
        kind, at = "member", i + 2  # after the this qualifier (A, B, ...)
    else:
        return None
    conv = CONV.get(sym[at : at + 1])
    return (kind, conv) if conv else None


def expected_ret(sym, vbase_classes=frozenset()):
    """The `ret N` the callee of this declaration ends with: (set of acceptable N, convention), or None when unknown
    (a by-value class parameter, a member pointer, a function returning a function pointer, fastcall, or not code).
    vbase_classes: classes with virtual bases (a vbtable ??_8 of theirs exists), whose constructors take a hidden
    most-derived flag."""
    m = re.fullmatch(r"_[^@?]+@(\d+)", sym)
    if m:
        return {int(m.group(1))}, "stdcall"
    dec = decoration(sym)
    if dec is None or dec[1] == "fastcall":
        return None
    kind, conv = dec
    import linklib as L

    full = L.undecorate(sym, 0)
    if not full:
        return None
    tail = re.sub(r"(?:\s*(?:const|volatile|throw\([^()]*\)))+\s*$", "", full)
    if not tail.endswith(")") or re.search(r"\)\s*\([^()]*\)$", tail):
        return (
            None  # no parameter list read, or a function returning a function pointer
        )
    depth = 0
    for i in range(len(tail) - 1, -1, -1):
        if tail[i] == ")":
            depth += 1
        elif tail[i] == "(":
            depth -= 1
            if depth == 0:
                break
    else:
        return None
    params = _split_params(tail[i + 1 : -1])
    if "..." in params:
        return {0}, "cdecl (varargs)"
    if conv == "cdecl":
        return {0}, "cdecl"
    params = [] if params in ([], ["void"]) else params
    sizes = [_param_bytes(x) for x in params]
    if None in sizes:
        return None
    n = sum(sizes)
    if conv == "thiscall" and kind != "member":
        n -= (
            sizes[0] if sizes else 0
        )  # a free or static function declared __thiscall: its first argument is in ecx
    elif conv == "stdcall" and kind == "member":
        n += 4  # this, pushed
    out = {n}
    head = re.sub(
        r"^(?:(?:public|protected|private):\s*)?(?:(?:static|virtual)\s+)*",
        "",
        full[:i],
    ).strip()
    conv_at = head.find("__" + conv)
    ret_type = head[:conv_at].strip() if conv_at >= 0 else ""
    ret_plain = re.sub(r"\b(?:const|volatile)\b", "", ret_type).strip()
    if (
        re.match(r"(?:class|struct|union)\s", ret_plain)
        and not ret_plain.endswith(("*", "&"))
    ) or re.search(
        r"::operator (?:const\s+|volatile\s+)*(?:class|struct|union) [^*&]*$", head
    ):
        out.add(
            n + 4
        )  # a class returned by value may come through a hidden pointer argument
    if sym.startswith("??0"):
        cls = daodb.strip_templates(
            head[conv_at + len(conv) + 2 :].strip() if conv_at >= 0 else ""
        ).rsplit("::", 1)[0]
        if cls in vbase_classes:
            out.add(n + 4)  # the hidden most-derived flag of a class with virtual bases
    return out, conv


_RET = re.compile(
    r"^\s*[0-9a-fA-F]+:\s+RET(?:N)?(?:\s+(0x[0-9a-fA-F]+|\d+))?\s*$", re.M
)


def exe_rets(addr):
    """The set of N in the exe function's `ret N` instructions (0 for a bare ret), or None (no facts, no ret)."""
    f = daodb.facts(addr)
    if not f or not f.get("disassembly"):
        return None
    rets = {
        int(m.group(1), 0) if m.group(1) else 0 for m in _RET.finditer(f["disassembly"])
    }
    return rets or None


def vbase_classes(names):
    """The classes (templates: without arguments) with a vbtable (??_8) among names (plus the standard C++ iostream
    classes that virtually inherit std::basic_ios): their constructors take the hidden most-derived flag."""
    import linklib as L

    out = set(STD_VBASE_CLASSES)
    for n in names:
        if n.startswith("??_8"):
            u = L.undecorate(n, 0) or ""
            m = re.match(r"(?:const\s+)?(.*)::`vbtable'", u)
            if m:
                out.add(
                    daodb.strip_templates(m.group(1).strip())
                )  # every instance of a template alike
    return out


def type_mismatches(uses, section_of, extra_names=()):
    """Bindings wrong by construction: a function name bound to data, a data name bound to code, or a function whose
    declaration pops another number of argument bytes than the exe's function at the address (`ret N`)."""
    rows, counts = [], Counter()
    vb = vbase_classes({n for names in uses.values() for n in names} | set(extra_names))
    for addr in sorted(uses):
        sec = section_of(addr)
        for n, files in sorted(uses[addr].items()):
            if POOLED.match(n) or EH.match(n):
                continue
            kind = symbol_kind(n)
            why = None
            if kind == "code" and sec != ".text":
                why = "function name bound to data (%s)" % sec
            elif kind == "data" and sec == ".text":
                why = "data name bound to code"
            elif kind == "code":
                exp = expected_ret(n, vb)
                rets = exp and exe_rets(addr)
                if rets and len(rets) == 1 and not rets & exp[0]:
                    why = "%s declaration pops %s bytes, the exe function ret %d" % (
                        exp[1],
                        "/".join(str(x) for x in sorted(exp[0])),
                        next(iter(rets)),
                    )
            if why:
                counts[
                    why.split(" (")[0]
                    if "bound" in why
                    else "argument bytes differ (ret N)"
                ] += 1
                rows.append(
                    dict(
                        address="0x%08X" % addr,
                        name=n,
                        why=why,
                        exe_name=(daodb.table().get(addr) or {}).get("name") or "",
                        files=sorted(files),
                    )
                )
    return dict(count=len(rows), by_kind=dict(sorted(counts.items())), rows=rows)


def exceptions():
    """The reviewed exceptions (dev/name-splits-exceptions.tsv: address, name, kind, reason, evidence): rows whose cause
    cannot be fixed in our source (e.g. a vendor SDK header revision that differs from the exe's). They are left out of
    the gated counts and listed separately; the list itself may only shrink (gate())."""
    if not EXCEPTIONS.exists():
        return []
    import csv

    with open(EXCEPTIONS, encoding="utf-8", newline="") as f:
        return [
            r
            for r in csv.DictReader(f, delimiter="	")
            if (r.get("address") or "").strip()
        ]


def apply_exceptions(cur):
    """Moves the rows the exception list names (address and decorated name) out of cur's counted rows into
    cur['excepted']; idempotent."""
    if "excepted" in cur:
        return cur
    listed = exceptions()
    keys = {(int(r["address"], 16), r["name"].strip()) for r in listed}

    def hit(addrs, names):
        return any((int(a, 16), n) in keys for a in addrs for n in names)

    excepted = []
    keep = []
    for r in cur["rows"]:
        (
            excepted.append(
                dict(kind="name split", address=r["address"], names=sorted(r["names"]))
            )
            if hit(r["address"].split(), r["names"])
            else keep.append(r)
        )
    if len(keep) != len(cur["rows"]):
        cur.update(summarize(keep))
        cur["rows"] = keep
    for key, label in (
        ("unproven_refs", "unproven ref"),
        ("type_mismatches", "type mismatch"),
    ):
        block, keep = cur[key], []
        for r in block["rows"]:
            (
                excepted.append(
                    dict(kind=label, address=r["address"], names=[r["name"]])
                )
                if hit(r["address"].split(), [r["name"]])
                else keep.append(r)
            )
        block["count"] -= len(block["rows"]) - len(keep)
        block["rows"] = keep
    cur["excepted"] = excepted
    cur["exceptions_listed"] = len(listed)
    return cur


def run(ctx, section_of, outdir, partial=False):
    """The measuring link's checks (tools/link/measure_link.py prepare's ctx). Writes outdir/name_splits.json; returns
    it."""
    syms, srcs = ctx["syms"], ctx["srcs"]
    rows, uses, defined = analyze(
        srcs,
        {s: syms[s].defined for s in srcs},
        {s: syms[s].refs for s in srcs},
        ctx["learned"],
        ctx["binds_by_src"],
        ctx["annotated_by_src"],
        ctx["libsyms"],
        section_of,
        ctx["objdir"],
    )
    out = summarize(rows)
    out["partial"] = partial
    out["rows"] = rows
    out["unproven_refs"] = unproven(
        ctx.get("bind_sources", {}),
        ctx["binds_by_src"],
        defined,
        ctx["learned"],
        ctx["objdir"],
    )
    out["type_mismatches"] = type_mismatches(uses, section_of, extra_names=defined)
    apply_exceptions(out)
    (outdir / "name_splits.json").write_text(
        json.dumps(out, indent=0), encoding="utf-8"
    )
    return out


def line(cur):
    """The summary line's counts."""
    return "name_splits %d, unproven_refs %d, type_mismatches %d%s" % (
        cur["count"],
        cur["unproven_refs"]["count"],
        cur["type_mismatches"]["count"],
        " (excepted by dev/name-splits-exceptions.tsv: %d)" % len(cur["excepted"])
        if cur.get("excepted")
        else "",
    )


def write_tsv(cur, path):
    """The splits to path; the unproven references and the type mismatches beside it (<stem>.unproven.tsv,
    <stem>.types.tsv)."""
    path = Path(path)
    with open(path, "w", encoding="utf-8", newline="") as f:
        f.write("address\tkind\tproblem\texe_name\tname\tdefined\tfiles\n")
        for r in cur["rows"]:
            for n, files in r["names"].items():
                f.write(
                    "%s\t%s\t%s\t%s\t%s\t%s\t%s\n"
                    % (
                        r["address"],
                        r["kind"],
                        "; ".join(r["problems"]),
                        r["exe_name"],
                        n,
                        "yes" if n in r["defined"] else "no",
                        " ".join(files),
                    )
                )
    with open(
        path.with_suffix(".unproven.tsv"), "w", encoding="utf-8", newline=""
    ) as f:
        f.write("name\thow\taddress\texe_name\tfiles\n")
        for r in cur["unproven_refs"]["rows"]:
            f.write(
                "%s\t%s\t%s\t%s\t%s\n"
                % (
                    r["name"],
                    r["how"],
                    r["address"],
                    r["exe_name"],
                    " ".join(r["files"]),
                )
            )
    with open(path.with_suffix(".types.tsv"), "w", encoding="utf-8", newline="") as f:
        f.write("address\tname\twhy\texe_name\tfiles\n")
        for r in cur["type_mismatches"]["rows"]:
            f.write(
                "%s\t%s\t%s\t%s\t%s\n"
                % (
                    r["address"],
                    r["name"],
                    r["why"],
                    r["exe_name"],
                    " ".join(r["files"]),
                )
            )


def fake_overloads(path=OUTPUT):
    """{file: [decorated names]}: the 'two declarations' splits (one exe function, two decorated names of one qualified
    name), each charged to the files of the names fewer files use (the declaration the original did not have). None
    when there is no complete name_splits.json."""
    if not path.exists():
        return None
    cur = json.loads(path.read_text(encoding="utf-8"))
    if cur.get("partial"):
        return None
    out = defaultdict(list)
    for r in cur["rows"]:
        if not any(p.startswith("two declarations of ") for p in r.get("problems", ())):
            continue
        groups = defaultdict(list)
        for n in r["names"]:
            groups[qualified(n)].append(n)
        for names in groups.values():
            if len(names) < 2:
                continue
            names.sort(key=lambda n: (-len(r["names"][n]), n))
            for n in names[1:]:
                for f in r["names"][n]:
                    out[f].append(n)
    return dict(out)


METRICS = (
    ("name splits", lambda c: c["count"], "count"),
    ("unproven refs", lambda c: c["unproven_refs"]["count"], "unproven_refs"),
    ("type mismatches", lambda c: c["type_mismatches"]["count"], "type_mismatches"),
)


def gate(path=OUTPUT):
    """(ok, message): the current counts against the committed baseline (each may only go down). ok None when there is
    no current count."""
    if not path.exists():
        return None, "no %s: run tools/link/measure_link.py plain" % path.relative_to(
            ROOT
        )
    cur = json.loads(path.read_text(encoding="utf-8"))
    if cur.get("partial"):
        return None, "name_splits.json is from a partial link (--only)"
    if "unproven_refs" in cur:
        apply_exceptions(cur)
    if "unproven_refs" not in cur:
        return (
            None,
            "name_splits.json predates the binding checks: run tools/link/measure_link.py plain",
        )
    if not BASELINE.exists():
        return False, "no baseline %s" % BASELINE.relative_to(ROOT)
    base = json.loads(BASELINE.read_text(encoding="utf-8"))
    worse, parts = [], []
    for label, get, key in METRICS:
        b = base.get(key)
        parts.append("%s %d (baseline %s)" % (label, get(cur), b))
        if b is None or get(cur) > b:
            worse.append(label)
    listed, allowed = len(exceptions()), base.get("exceptions", 0)
    parts.append("exceptions listed %d (baseline %d)" % (listed, allowed))
    if listed > allowed:
        worse.append("the exception list (it may only shrink)")
    msg = ", ".join(parts)
    if worse:
        return (
            False,
            msg
            + ": grew: %s (build/link/plain/name_splits.json lists them)"
            % ", ".join(worse),
        )
    return True, msg


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--check",
        action="store_true",
        help="compare with the baseline; exit 1 when a count grew",
    )
    ap.add_argument(
        "--update", action="store_true", help="set the baseline to the current counts"
    )
    ap.add_argument(
        "--force", action="store_true", help="with --update: also when a count grew"
    )
    ap.add_argument(
        "--tsv",
        help="write the splits to this file (and <stem>.unproven.tsv, <stem>.types.tsv)",
    )
    a = ap.parse_args()
    if not OUTPUT.exists():
        raise SystemExit("no %s: run tools/link/measure_link.py plain" % OUTPUT)
    cur = apply_exceptions(json.loads(OUTPUT.read_text(encoding="utf-8")))
    print(line(cur))
    for r in cur["excepted"]:
        print("  excepted %s %s %s" % (r["kind"], r["address"], " ".join(r["names"])))
    print("  splits %s" % json.dumps(cur["by_kind"]))
    print("  unproven %s" % json.dumps(cur["unproven_refs"]["by_how"]))
    print("  types %s" % json.dumps(cur["type_mismatches"]["by_kind"]))
    if a.tsv:
        write_tsv(cur, a.tsv)
    ok, msg = gate()
    if a.update:
        if cur.get("partial"):
            raise SystemExit("refused: a partial link (--only)")
        if ok is False and BASELINE.exists() and not a.force:
            raise SystemExit("refused: %s" % msg)
        BASELINE.write_text(
            json.dumps(
                dict(
                    count=cur["count"],
                    by_kind=cur["by_kind"],
                    unproven_refs=cur["unproven_refs"]["count"],
                    unproven_by_how=cur["unproven_refs"]["by_how"],
                    type_mismatches=cur["type_mismatches"]["count"],
                    type_mismatches_by_kind=cur["type_mismatches"]["by_kind"],
                    exceptions=len(exceptions()),
                ),
                indent=1,
            )
            + "\n",
            encoding="utf-8",
        )
        print("baseline written: %s" % line(cur))
        return
    if a.check:
        print(msg)
        sys.exit(0 if ok is True else 1)


if __name__ == "__main__":
    main()
