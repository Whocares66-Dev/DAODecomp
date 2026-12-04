"""Generate VC8 class declarations and independently probe them against DAO evidence.

python tools/header_gen.py Renderer::FrameBufferFilter
python tools/header_gen.py --tests
python tools/header_gen.py --survey --out build/headergen/census
python tools/header_gen.py --compare [--classes all | ClassA ClassB]
"""

import argparse
import difflib
import hashlib
import json
import os
import re
import sys
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import asdict, dataclass, field, replace
from functools import lru_cache
from pathlib import Path
from tempfile import TemporaryDirectory

sys.dont_write_bytecode = True
sys.path.insert(
    0,
    str(
        next(
            p
            for p in Path(__file__).resolve().parents
            if (p / "tools/daodb.py").exists()
        )
        / "tools"
    ),
)
import class_size  # noqa: E402
import classcheck  # noqa: E402
import classdb  # noqa: E402
import header_spans  # noqa: E402
import classhdr  # noqa: E402
import classview  # noqa: E402
import daocheck  # noqa: E402
import daodb  # noqa: E402
import packet  # noqa: E402
from coff import Coff, Pe  # noqa: E402
from consolidate_class import STD_HEADER, wrap  # noqa: E402

ROOT = daodb.REPO
TESTS = (
    "ECBase::ECDynArray",
    "Vector4f",
    "Quaternion",
    "GraphicsStructures::ObjectNode",
    "Gff4::Template",
    "SmartData::Attribute",
    "Multithreading::SynchSafePointerListBase",
    "Renderer::FrameBufferFilter",
    "CCCreature",
    "CCObject",
)
ID = r"[A-Za-z_]\w*"
QUAL = ID + r"(?:::" + ID + ")*"
TOKEN = re.compile(QUAL)
SCALAR = {
    **classhdr.SCALAR,
    "unsigned": 4,
    "signed": 4,
    "unsigned __int64": 8,
    "__m128": 16,
}
STANDARD = dict(
    STD_HEADER, hash_map="hash_map", hash_set="hash_set", type_info="typeinfo"
)
TEMPLATE_ATTR = "SmartData::Attribute"
INT_ATTR = (
    TEMPLATE_ATTR
    + "<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>"
)
GENERIC = {"ECBase::ECDynArray", TEMPLATE_ATTR}
WORDS = set(
    "const volatile signed unsigned void char short long int float double bool wchar_t __int64 __m128 size_t T".split()
)
LINE = re.compile(r"^([\da-fA-F]{8}): (\w+)(?: (.*))?$", re.M)
MEM = re.compile(
    r"(?:(byte|word|dword|qword|xmmword) ptr )?\[(e\w\w)(?: \+ (0x[\da-f]+|\d+))?\]"
)
WIDTH = {"byte": 1, "word": 2, "dword": 4, "qword": 8, "xmmword": 16}
REG = re.compile(r"e(?:ax|cx|dx|bx|si|di|bp|sp)$")


def arguments(text):
    parts, start, depth = [], 0, 0
    for i, ch in enumerate(text):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        elif ch == "," and not depth:
            parts.append(text[start:i].strip())
            start = i + 1
    return [*parts, text[start:].strip()] if text.strip() else []


def cpp(text):
    return re.sub(r">(?=>)", "> ", text)


def family(name):
    return name.split("<", 1)[0]


def relpath(name):
    base = family(name)
    if not re.fullmatch(QUAL, base):
        raise ValueError("unspellable C++ qualified name")
    if not name.endswith(">") and "<" in name:
        raise ValueError("nested member of a template needs its enclosing declaration")
    return Path(*base.split("::")).with_suffix(".h")


def write(path, content):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(content.rstrip() + "\n", encoding="utf-8")


@dataclass(frozen=True)
class Field:
    off: int
    width: int
    typ: str
    name: str
    origin: str
    why: str
    rank: int


@dataclass
class Model:
    name: str
    path: str = ""
    size: int = 0
    size_source: dict = field(default_factory=dict)
    current: list = field(default_factory=list)
    decisions: list = field(default_factory=list)
    instances: dict = field(default_factory=dict)
    inline: list = field(default_factory=list)
    dependencies: set = field(default_factory=set)
    fields: list = field(default_factory=list)
    aliases: dict = field(default_factory=dict)
    opaque: list = field(default_factory=list)
    gaps: list = field(default_factory=list)
    notes: list = field(default_factory=list)
    slots: list = field(default_factory=list)
    accesses: list = field(default_factory=list)
    bases: list = field(default_factory=list)
    text: str = ""
    extent: int = 0
    alignment: int = 1
    virtual_api: dict = field(default_factory=dict)
    error: str = ""
    probe_type: str = ""
    inherited_checks: list = field(default_factory=list)


def choose(candidates, start, limit):
    """Reject whole overlapping ranges. Never silently truncate an aggregate at sizeof."""
    result, rejected = [], []
    levels = defaultdict(list)
    for f in candidates:
        if f.off < start or f.width <= 0 or (limit and f.off + f.width > limit):
            rejected.append((f, "outside own member region"))
        else:
            levels[f.rank].append(f)

    def overlaps(a, b):
        return a.off < b.off + b.width and b.off < a.off + a.width

    reserved = []
    for rank in sorted(levels, reverse=True):
        distinct = {}
        for f in sorted(levels[rank], key=lambda x: (x.off, x.name, x.typ, x.why)):
            if any(overlaps(f, g) for g in reserved):
                rejected.append((f, "covered by stronger or contradictory evidence"))
            else:
                distinct.setdefault((f.off, f.width, f.typ), f)
        group = list(distinct.values())
        for f in group:
            if any(g != f and overlaps(f, g) for g in group):
                rejected.append((f, "equally supported conflicting interpretations"))
            else:
                result.append(f)
        reserved.extend(group)
    return sorted(result, key=lambda x: x.off), rejected


def evidence_accesses(facts, ctor, names, tables):
    """Track entry this, constant subobject addresses and pointer loads within a basic block.

    A raw load, zero comparison or immediate store establishes a width only. Floating
    instructions and calls on an adjusted this have more specific interpretations.
    """
    code = (
        facts.get("disassembly", "")
        .lower()
        .replace("\r", "")
        .replace("float ptr", "dword ptr")
        .replace("double ptr", "qword ptr")
    )
    lines = [(int(at, 16), op, args.strip()) for at, op, args in LINE.findall(code)]
    if not lines:
        return
    starts = {lines[0][0]}
    for i, (_, op, arg) in enumerate(lines):
        if op.startswith(("j", "ret", "loop")):
            if re.fullmatch(r"0x[\da-f]+", arg):
                starts.add(int(arg, 16))
            if i + 1 < len(lines):
                starts.add(lines[i + 1][0])
    blocks = {}
    for row in lines:
        if row[0] in starts:
            block = blocks[row[0]] = []
        block.append(row)
    first = lines[0][0]
    incoming = {first: ({"ecx": facts.get("this_offset", 0)}, {})}
    after = dict(zip(blocks, list(blocks)[1:], strict=False))
    queue = [first]
    observations = {}
    while queue:
        start = queue.pop()
        aliases, loaded = [values.copy() for values in incoming[start]]
        block = blocks[start]
        observations[start] = list(
            scan_block(block, ctor, names, tables, aliases, loaded)
        )
        _, op, arg = block[-1]
        targets = [] if op in ("ret", "jmp", "int3") else [after.get(start)]
        if op.startswith(("j", "loop")) and re.fullmatch(r"0x[\da-f]+", arg):
            targets.append(int(arg, 16))
        for target in targets:
            if target not in blocks:
                continue
            state = (aliases, loaded)
            if target in incoming:
                state = tuple(
                    {k: v for k, v in a.items() if b.get(k) == v}
                    for a, b in zip(incoming[target], state, strict=True)
                )
            if state != incoming.get(target):
                incoming[target] = state
                queue.append(target)
    for items in observations.values():
        yield from items


SIGNED_CONDITIONS = {"l", "le", "g", "ge", "s", "ns"}
UNSIGNED_CONDITIONS = {"b", "be", "a", "ae", "c", "nc"}


class Why(str):
    """An access's instruction text; `.sign` is True/False when the instructions that use the value show it signed or
    unsigned (a conditional jump, set or move on a compare of it, a divide, a 32-bit integer load), else None."""

    sign = None


def condition_sign(op):
    for prefix in ("j", "set", "cmov"):
        if op.startswith(prefix):
            cond = op[len(prefix) :]
            return (
                True
                if cond in SIGNED_CONDITIONS
                else False
                if cond in UNSIGNED_CONDITIONS
                else None
            )


def value_sign(block, i, op, args, width):
    """Whether the value the access at block[i] reads is used as signed (True), unsigned (False) or neither (None)"""
    if op in ("fild", "fist", "fistp", "fisttp"):
        return True if width in (2, 4) else None
    if op in ("movsx", "movsxd"):
        return True
    if op == "movzx":
        return False
    dest = args.partition(", ")[0]
    if op in ("cmp", "test") and MEM.search(dest):
        return condition_sign(block[i + 1][1]) if i + 1 < len(block) else None
    if (
        op == "mov"
        and width == 4
        and REG.fullmatch(dest)
        and MEM.search(args.partition(", ")[2])
    ):
        for k in range(i + 1, min(i + 9, len(block))):
            _, op2, args2 = block[k]
            first = args2.partition(", ")[0]
            if op2 in ("cmp", "test") and first == dest:
                for _, op3, _ in block[k + 1 : k + 3]:
                    sign = condition_sign(op3)
                    if sign is not None:
                        return sign
                return None
            if op2 in ("idiv", "sar") and first == dest:
                return True
            if op2 in ("div", "shr") and first == dest:
                return False
            if op2 == "call" or (first == dest and op2 not in ("cmp", "test", "push")):
                break
    return None


def scan_block(block, ctor, names, tables, aliases, loaded):
    for index, (site, op, args) in enumerate(block):
        dest, _, src = args.partition(", ")
        matches = list(MEM.finditer(args))
        for m in matches:
            reg = m[2]
            if reg in loaded and op != "lea":
                yield loaded[reg], 4, "", "dereferenced pointer", site
            if reg not in aliases or op == "lea":
                continue
            offset = aliases[reg] + int(m[3] or "0", 0)
            width = WIDTH.get(m[1], 0)
            if not width:
                continue
            typ = ""
            reason = Why(op + " " + args)
            reason.sign = value_sign(block, index, op, args, width)
            if op in (
                "fld",
                "fst",
                "fstp",
                "fmul",
                "fadd",
                "fsub",
                "fdiv",
                "fcomp",
                "fcom",
                "addss",
                "subss",
                "mulss",
                "divss",
                "movss",
                "addsd",
                "subsd",
                "mulsd",
                "divsd",
            ):
                typ = {4: "float", 8: "double"}.get(width, "")
            if (
                ctor
                and op == "mov"
                and m.group() == dest
                and re.fullmatch(r"0x[\da-f]+", src)
            ):
                vt = tables.get(int(src, 16))
                if vt and vt[1] == 0:
                    yield offset, 0, vt[0], "constructor vftable store", site
            yield offset, width, typ, reason, site
        if (
            op in ("jmp", "call")
            and "ecx" in loaded
            and re.fullmatch(r"0x[\da-f]+", dest)
        ):
            owner, method = classview.split_owner(names.get(int(dest, 16), ""))
            if (
                owner
                and owner != "Stub"
                and not daodb.foldable(int(dest, 16))
                and (
                    "__thiscall" in (packet.signature(int(dest, 16))[0] or "")
                    or packet.convention(int(dest, 16)) == "__thiscall"
                )
            ):
                yield (
                    loaded["ecx"],
                    4,
                    owner + "*",
                    "this of " + names[int(dest, 16)],
                    site,
                )
        if op == "call":
            if ctor and "ecx" in aliases and re.fullmatch(r"0x[\da-f]+", dest):
                owner, method = classview.split_owner(names.get(int(dest, 16), ""))
                if owner and method == family(owner).split("::")[-1]:
                    yield (
                        aliases["ecx"],
                        0,
                        owner,
                        "subobject constructor " + dest,
                        site,
                    )
            for reg in ("eax", "ecx", "edx"):
                aliases.pop(reg, None)
                loaded.pop(reg, None)
        elif op.startswith("j") or op.startswith("ret") or op.startswith("loop"):
            continue
        elif op in ("mov", "lea") and REG.fullmatch(dest):
            m = MEM.fullmatch(src)
            off = aliases.get(src) if op == "mov" else None
            ptr = loaded.get(src) if op == "mov" else None
            if m and m[2] in aliases:
                adjusted = aliases[m[2]] + int(m[3] or "0", 0)
                if op == "lea":
                    off = adjusted
                elif m[1] == "dword":
                    ptr = adjusted
            aliases.pop(dest, None)
            loaded.pop(dest, None)
            if off is not None:
                aliases[dest] = off
            if ptr is not None:
                loaded[dest] = ptr
        elif (
            op in ("add", "sub")
            and dest in aliases
            and re.fullmatch(r"0x[\da-f]+|\d+", src)
        ):
            aliases[dest] += (1 if op == "add" else -1) * int(src, 0)
        elif op in ("push", "cmp", "test", "nop") or op.startswith("f"):
            continue
        elif op in (
            "cdq",
            "mul",
            "imul",
            "div",
            "idiv",
            "xchg",
            "rep",
            "popad",
            "leave",
        ):
            aliases.clear()
            loaded.clear()
        else:
            # Include partial-register writes (AL, AH, AX etc.).
            reg = (
                dest
                if REG.fullmatch(dest)
                else next(
                    (
                        r
                        for r in (*aliases, *loaded)
                        if dest in (r[1:], r[1] + "h", r[1] + "l")
                    ),
                    "",
                )
            )
            aliases.pop(reg, None)
            loaded.pop(reg, None)


class Evidence:
    def __init__(self, out, source_root=ROOT):
        self.out = out
        self.template_heads = {}
        self.pe = Pe(daodb.EXE)
        self.records = {}
        self.tables = {}
        self.slot_names = defaultdict(set)
        self.base_bounds = defaultdict(dict)
        for path in sorted(daodb.VTABLES.glob("*.json")):
            v = json.loads(path.read_bytes())["value"]
            name = v["class"]
            self.records[name] = v
            bases = sorted(
                (b["offset"], b["class"])
                for b in v["bases"]
                if b["direct"] and not b.get("virtual") and isinstance(b["offset"], int)
            )
            for (lo, base), (hi, following) in zip(bases, bases[1:], strict=False):
                if hi > lo:
                    self.base_bounds[base][
                        f"{name} RTTI: {base} +{lo:#x}, {following} +{hi:#x}"
                    ] = hi - lo
            for t in v["vftables"]:
                self.tables[int(t["address"], 16)] = (name, t["offset"])
                for s in t["slots"]:
                    n = s.get("name") or ""
                    if "::" in n and not n.startswith("Stub::") and chr(96) not in n:
                        self.slot_names[s["declared"], s["slot"]].add(
                            (classview.split_owner(n)[1], int(s["function"], 16))
                        )
        self.names = {}
        self.methods = defaultdict(list)
        self.rtti = set(self.records)
        for a, row in daodb.table().items():
            n = row["name"]
            if row["kind"] == "function":
                self.names[a] = n
                owner, method = classview.split_owner(n)
                self.methods[owner].append((a, method))
            elif n.endswith("::typeinfo") and self.pe.read(a + 8, 4) in (
                b".?AV",
                b".?AU",
            ):
                self.rtti.add(n[:-10])
        self.structs = daodb.structs()
        self.headers = defaultdict(list)
        for p in sorted((source_root / "include").rglob("*.h")):
            s = p.read_text(encoding="utf-8", errors="replace")
            for name, lo, hi in header_spans.class_spans(s):
                rel = p.relative_to(source_root / "include").as_posix()
                head = re.search(r"template\s*<([^<>{};]+)>\s*$", s[:lo])
                if head:
                    self.template_heads[name, rel] = head.group().strip()
                self.headers[name].append(
                    (p.relative_to(source_root / "include").as_posix(), s[lo:hi])
                )
        self.known = (
            self.rtti | self.structs.keys() | self.headers.keys() | self.methods.keys()
        )
        self.known |= GENERIC
        self.short = defaultdict(set)
        for name in self.known:
            if re.fullmatch(QUAL, name):
                self.short[name.split("::")[-1]].add(name)
        self.strides = class_size.iterator_sizes(self.pe)
        self.models = {}
        self.owners = defaultdict(list)
        for owner in self.methods.keys() | self.rtti:
            self.owners[family(owner)].append(owner)
        self.validated = set()
        self._sizes_cache = {}
        self._array_bounds_cache = None

    def sizes(self, name):
        if name in self._sizes_cache:
            return self._sizes_cache[name]
        exact = classcheck.allocation_sizes(name, self.pe)
        # a class without a vftable allocated larger than its proven sizeof (structs.csv) is an enclosing object
        # built on its constructor (LocString's 0x28 inside CCArea::ReadAreaFields' 0x2C entries)
        proven = {
            int(r["size"], 0)
            for r in self.structs.get(name, [])
            if r["field"] == "sizeof"
        }
        if len(proven) == 1 and name not in self.rtti:
            limit = next(iter(proven))
            exact = {
                k: v
                for k, v in exact.items()
                if v <= limit or "-> constructor" not in k
            }
        exact.update(self.strides.get(name, {}))
        for addr, label, method in class_size.container_methods().get(name, ()):
            code = class_size.body(self.pe, addr)
            if method in ("size", "GetCount", "resize", "operator[]"):
                proof = class_size.vector_count(code)
            elif method == "_Ufill":
                proof = class_size.scaled_return(code)
            else:
                proof = class_size.range_stride(code, name, method)
            if proof:
                exact[f"{label} element stride at {proof[0]:#x}"] = proof[1]
        self._sizes_cache[name] = exact
        return exact

    def resolve(self, token, owner):
        if "::" in token:
            return token
        ns = family(owner).split("::")[:-1]
        for n in range(len(ns), 0, -1):
            scoped = "::".join([*ns[:n], token])
            if scoped in self.known:
                return scoped
        if token in self.known:
            return token
        opts = self.short.get(token, set())
        return next(iter(opts)) if len(opts) == 1 else token

    def type_width(self, typ, hint=0):
        plain = typ.removeprefix("const ").strip()
        arr = re.fullmatch(r"(.+?)\[(\d+)\]", plain)
        if arr:
            return int(arr[2]) * self.type_width(arr[1].strip())
        if plain.endswith(("*", "&")):
            return 4
        if plain in SCALAR:
            return SCALAR[plain]
        if plain in self.known:
            exact = set(self.sizes(plain).values())
            if len(exact) == 1:
                return next(iter(exact))
        return hint

    def clean_type(self, text, owner):
        if re.search(
            r"[?{}();=]|(?:^|::)(?:_My\w*|_Tree|_Vector_val)\b|\b(?:pad|unk)\w*,", text
        ):
            return ""
        if not re.fullmatch(r"[\w: <>,*&\[\]]+", text) or (
            "," in text and "<" not in text
        ):
            return ""
        text = classview.fixtype(text)

        def replace(m):
            word = classhdr.TYPEMAP.get(m[0], m[0])
            if word in WORDS or word.startswith(("std::", "stdext::")) or " " in word:
                return word
            return self.resolve(word, owner)

        return TOKEN.sub(replace, text).strip()

    def facts_for(self, name, model):
        out = []
        for addr, method in self.methods.get(name, []):
            facts = daodb.facts(addr) or {}
            decl = (facts.get("decompile") or "").split("{", 1)[0]
            sig = packet.signature(addr)[0] or decl
            if (
                "__thiscall" not in sig
                or chr(96) in method
                or "thunk" in method.lower()
            ):
                continue
            offsets = {
                t["offset"]
                for t in self.records.get(name, {}).get("vftables", [])
                if any(int(s["function"], 16) == addr for s in t["slots"])
            }
            if len(offsets) > 1:
                continue
            facts = dict(facts, this_offset=next(iter(offsets), 0))
            ctor = method == family(name).split("::")[-1]
            for off, width, typ, why, pc in evidence_accesses(
                facts, ctor, self.names, self.tables
            ):
                if not 0 <= off <= 0x100000:
                    continue
                source = "ctor" if ctor else "access"
                model.accesses.append(
                    (off, width, typ, source, hex(pc), why, hex(addr), name)
                )
                if typ and typ != name and not ("?" in typ or "_vftable" in typ):
                    out.append(
                        Field(
                            off,
                            self.type_width(typ, width),
                            typ,
                            "",
                            source,
                            f"{pc:#010x} {why}",
                            85 if not width else 55,
                        )
                    )
        return out

    def vftable(self, name):
        """the class's primary (offset 0) vftable record from its RTTI, or None"""
        for t in self.records.get(name, {}).get("vftables", []):
            if t["offset"] == 0 and t.get("slots"):
                return t

    def slot_functions(self, name):
        """the function addresses in the slots of the class's primary vftable, in slot order (None without one)"""
        t = self.vftable(name)
        return (
            [
                int(s["function"], 16)
                for s in sorted(t["slots"], key=lambda s: s["slot"])
            ]
            if t
            else None
        )

    def constructors(self, name):
        """the addresses the library names as the class's constructors"""
        return [
            a
            for a, method in self.methods.get(name, [])
            if method == family(name).split("::")[-1]
        ]

    def rtti_hierarchy(self, name):
        """the class and every base its RTTI lists"""
        return {name} | {
            b["class"] for b in self.records.get(name, {}).get("bases", [])
        }

    def providers(self, name):
        choices = self.headers.get(name, [])
        dedicated = name.replace("::", "/") + ".h"
        return [c for c in choices if c[0] == dedicated] or choices

    def template(self, name):
        heads = [
            self.template_heads[name, path]
            for path, _ in self.providers(name)
            if (name, path) in self.template_heads
        ]
        if not heads:
            return ""
        arities = Counter(
            len(arguments(n[len(name) + 1 : -1]))
            for n in self.owners[name]
            if n.startswith(name + "<") and n.endswith(">") and "?" not in n
        )
        return max(
            heads, key=lambda h: arities[len(arguments(h[h.find("<") + 1 : -1]))]
        )

    def current_layout(self, name, path, block, instance):
        """VC8 supplies offsets AND widths. Neither value ever enters the evidence pool."""
        flags = daocheck.DEFAULT_FLAGS.split()
        short = name.split("::")[-1]
        with TemporaryDirectory(dir=self.out / "work") as tmp:
            work = Path(tmp)
            src = work / "current.cpp"
            hdr = f"#include <{path}>\n#include <stddef.h>\ntypedef {cpp(instance)} Subject;\n"
            write(src, hdr + "unsigned subject_size = sizeof(Subject);")
            rc, log, _, _ = daocheck.compile_unit(
                src, flags + ["/d1reportSingleClassLayout" + short], work
            )
            log = re.sub(
                r"[A-Za-z]:[\\/][^\n]*?\(\d+\) : warning C\d+:[^\n]*\n", "", log
            )  # warnings spliced into the dump
            layout = re.search(
                r"^(?:class|struct) (?:[^\n\t]*::)?(?:\?\$)?"
                + re.escape(short)
                + r"(?:[@<][^\n\t]*)?\tsize\((\d+)\):\n\t\+---\n(.*?)^\t\+---",
                log,
                re.S | re.M,
            )
            row = dict(
                header=path,
                type=instance,
                fields=[],
                size=None,
                error=diagnostic(log) if rc else "",
                declarations=members(block),
            )
            if not layout:
                if not row["error"]:
                    row["error"] = "No VC8 layout record for this spelling"
                return row
            row["size"] = int(layout[1])
            fields = re.findall(
                r"^ *(\d+)\t\| (?!\|)(?:[^\n|]*? )?(" + ID + r")$", layout[2], re.M
            )

            def widths(items):
                if not items:
                    return
                expr = ", ".join(f"sizeof(((Subject*)0)->{key})" for _, key in items)
                write(src, hdr + 'extern "C" unsigned values[] = {' + expr + "};")
                rc, _, obj, _ = daocheck.compile_unit(src, flags, work)
                if rc:
                    if len(items) > 1:
                        mid = len(items) // 2
                        widths(items[:mid])
                        widths(items[mid:])
                    else:
                        off, key = items[0]
                        row["fields"].append(
                            dict(
                                off=int(off),
                                width=None,
                                name=key,
                                declaration="width unavailable",
                            )
                        )
                    return
                co = Coff(obj)
                sym = co.defined("_values")
                raw = co.sections[sym["section"]]["data"][sym["value"] :]
                for i, (off, key) in enumerate(items):
                    row["fields"].append(
                        dict(
                            off=int(off),
                            width=int.from_bytes(raw[4 * i : 4 * i + 4], "little"),
                            name=key,
                            declaration=next(
                                (
                                    x
                                    for x in row["declarations"]
                                    if "(" not in x
                                    and re.search(r"\b" + key + r"\b", x)
                                ),
                                "",
                            ),
                        )
                    )

            widths(fields)
            return row

    def csv_fields(self, model):
        byoff = defaultdict(list)
        for event in model.accesses:
            byoff[event[0]].append(event)
        for row in self.structs.get(model.name + "<T>", []) + self.structs.get(
            model.name, []
        ):
            evidence = row["evidence"]
            sites = {int(a, 16) for a in re.findall(r"0x[0-9a-fA-F]{6,8}\b", evidence)}
            if row["field"] == "sizeof":
                continue
            off, width = int(row["offset"], 0), int(row["size"], 0)
            typ = self.clean_type(row["type"], model.name)
            hits = [
                v
                for v in byoff[off]
                if int(v[4], 16) in sites or int(v[6], 16) in sites
            ]
            # Rows referring only to a project match provide no independent type interpretation.
            direct = [v for v in hits if v[2] == typ and v[1] == width]
            checked = direct
            if not checked and model.name == "ECBase::ECDynArray" and typ == "T*":
                checked = [
                    v
                    for v in hits
                    if v[1] == 4
                    and (
                        (off in (4, 8) and self.array_bounds())
                        or (off == 12 and self.pointer_difference(0x006F1340, off))
                    )
                ]
            if not checked and typ in (
                "int",
                "unsigned int",
                "unsigned short",
                "unsigned char",
                "bool",
            ):
                for v in hits:
                    op = v[5].split(" ")[0]
                    if (
                        v[1] == width
                        and int(v[4], 16) in sites
                        and (
                            op in ("add", "sub", "inc", "dec", "movsx", "movzx")
                            or typ == "bool"
                            and re.search(r"^mov byte ptr .*, 0x[01]$", v[5])
                        )
                    ):
                        checked.append(v)
            if checked and typ:
                why = f"{checked[0][4]} {checked[0][5]} | {evidence}"
                yield Field(off, width, typ, row["field"], "structs.csv", why, 75)
            else:
                model.notes.append(
                    f"Unconfirmed CSV {row['field']} +0x{off:X} {row['type']} ({width} bytes): {evidence}"
                )

    def array_bounds(self):
        if self._array_bounds_cache is None:
            ops = [x[1:] for x in class_size.body(self.pe, 0x00474F20)]
            self._array_bounds_cache = (
                "mov",
                "edx, dword ptr [ecx + 4]",
            ) in ops and ops[-3:] == [
                ("mov", "eax, dword ptr [ecx + 8]"),
                ("sub", "eax, edx"),
                ("ret", ""),
            ]
        return self._array_bounds_cache

    def array_extent(self):
        # Each instruction computes an address in the same CCArea. The first
        # three live arrays bound their predecessor; the constructor touches +0xC.
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32

        md = Cs(CS_ARCH_X86, CS_MODE_32)
        for site, off in ((0x687CF9, 0x338), (0x687CA5, 0x348), (0x687CCD, 0x358)):
            row = next(md.disasm_lite(self.pe.read(site, 12), site))
            if row[2:] != ("lea", f"ecx, [ebx + {off:#x}]"):
                return 0
        return (
            16
            if ("mov", "dword ptr [esi + 0xc], eax")
            in [r[1:] for r in class_size.body(self.pe, 0x5E3D00)]
            else 0
        )

    def pointer_difference(self, addr, off):
        code = class_size.body(self.pe, addr)
        return any(
            op == "mov"
            and args.endswith(f"ptr [esi + {off:#x}]")
            and i + 1 < len(code)
            and code[i + 1][1:] == ("sub", "eax, edx")
            for i, (_, op, args) in enumerate(code)
        )

    def policy_overlap(self, name):
        places = [
            (b, v["bases"])
            for v in self.records.values()
            for b in v["bases"]
            if b["direct"] and family(b["class"]) == name
        ]
        return any(
            any(
                other["direct"]
                and family(other["class"]) == "SmartData::InternalStorage"
                and other["offset"] == b["offset"]
                for other in bases
            )
            for b, bases in places
        )

    def internal_storage(self):
        for arg, ctor, width in (("int", 0x403510, 4), ("bool", 0x478190, 1)):
            typ = INT_ATTR.replace("<int,", "<" + arg + ",")
            bases = self.records.get(typ, {}).get("bases", [])
            if not any(
                b["class"] == "SmartData::InternalStorage<" + arg + ">"
                and b["offset"] == 12
                for b in bases
            ):
                return False
            events = evidence_accesses(
                daodb.facts(ctor) or {}, True, self.names, self.tables
            )
            if not any(
                off == 12 and n == width and why.startswith("mov ")
                for off, n, _, why, _ in events
            ):
                return False
        return True

    def member_witnesses(self, m):
        # A shared vector constructor cannot identify the element type. The
        # named default element and the indexed virtual dispatch can.
        if m.name == "Renderer::FrameBufferFilter":
            code = class_size.body(self.pe, 0x45F550)
            ops = {r[1:] for r in code}
            default = daodb.table().get(0xC1EEB4, {}).get("name", "")
            if (
                ("mov", "eax, 0xc1eeb4") in ops
                and ("mov", "ecx, dword ptr [eax + esi*4]") in ops
                and ("mov", "ecx, dword ptr [edi + 0x28]") in ops
                and "FrameBufferInstruction" in default
            ):
                yield Field(
                    0x24,
                    16,
                    "std::vector<Renderer::FrameBufferInstruction*>",
                    "instructions",
                    "access",
                    "0x460474 vector ctor; 0x45f556 begin; 0x45f57b indexed pointer; 0x45f58d "
                    + default,
                    90,
                )
            for off in (4, 5):
                checks = [v for v in m.accesses if v[0] == off and v[1] == 1]
                if any(
                    v[5].startswith("cmp ") and v[5].endswith(", 0x0") for v in checks
                ) and any(v[5].endswith(", 0x1") for v in checks):
                    hit = next(v for v in checks if v[5].endswith(", 0x1"))
                    yield Field(
                        off,
                        1,
                        "bool",
                        "",
                        "ctor",
                        hit[4] + " " + hit[5] + "; tested against zero",
                        80,
                    )
        for off, w, typ, origin, site, why, _addr, _owner in m.accesses:
            if (
                w
                or typ not in ("std::wstring", "std::string")
                or "constructor" not in why
            ):
                continue
            target = int(why.split()[-1], 16)
            events = evidence_accesses(
                daodb.facts(target) or {}, False, self.names, self.tables
            )
            lower = max((o + n for o, n, *_ in events), default=0)
            if lower and any(v[0] == off + lower for v in m.accesses):
                yield Field(
                    off,
                    lower,
                    typ,
                    "",
                    origin,
                    f"{site} {why}; final ctor access and next object bound {lower} bytes",
                    86,
                )
        if m.name == "GraphicsStructures::ObjectNode":
            code = class_size.body(self.pe, 0x55F060)
            ops = {r[1:] for r in code}
            if (
                ("mov", "dword ptr [ecx + 0x170], esi") in ops
                and ("lea", "ecx, [esi + 0x10]") in ops
                and "ObjectNode" in daodb.table().get(0xC319A8, {}).get("name", "")
            ):
                yield Field(
                    0x10,
                    16,
                    "std::vector<GraphicsStructures::ObjectNode*>",
                    "children",
                    "access",
                    "0x55f068 child appended, 0x55f074 reciprocal parent, 0x55e127 typed default",
                    95,
                )
                yield Field(
                    0x170,
                    4,
                    m.name + "*",
                    "parent",
                    "access",
                    "0x55f074 child argument receives this",
                    90,
                )
        if m.name == "Gff4::Template":
            ctor = class_size.body(self.pe, 0x4860C0)
            if [(op, arg) for _, op, arg in ctor[-5:-3]] == [
                ("mov", "eax, dword ptr [esp + 8]"),
                ("mov", "dword ptr [esi], eax"),
            ]:
                yield Field(
                    0,
                    4,
                    "unsigned int",
                    "templateId",
                    "ctor",
                    "0x4860d9 id argument -> 0x4860dd [this]",
                    85,
                )
            code = class_size.body(self.pe, 0x4DC150)
            if any(
                site == 0x4DC1B3 and arg == "dword ptr [edi + 4], eax"
                for site, op, arg in code
            ):
                yield Field(
                    4,
                    4,
                    "int",
                    "fieldCount",
                    "access",
                    "0x4dc1a1 pointer difference, signed divide by 12, store at 0x4dc1b3",
                    80,
                )

    def model(self, name, detailed=False):
        if name in self.models:
            return self.models[name]
        m = self.models[name] = Model(name, relpath(name).as_posix())
        head = self.template(name)
        instances = sorted(
            n for n in self.owners[name] if n.startswith(name + "<") and n.endswith(">")
        )
        if (
            name
            in (
                "SmartData::InternalStorage",
                "SmartData::NoMemberLookup",
                "SmartData::NamedMemberLookup",
            )
            and not head
        ):
            # RTTI has concrete unary policy bases even without a dedicated current header.
            head = "template<class T>"
        if instances and not head:
            m.error = "Template parameter declaration unavailable"
            return m
        concrete = (
            INT_ATTR
            if name == TEMPLATE_ATTR
            else (
                next((n for n in instances if n in self.records and "?" not in n), name)
                if head
                else name
            )
        )
        owners = instances if head else [name]
        m.probe_type = name + "<int>" if head else name
        if head:
            if name == TEMPLATE_ATTR:
                m.probe_type = INT_ATTR
            elif head.count(","):
                m.probe_type = next((n for n in instances if "?" not in n), "")
        candidates = []
        for owner in owners:
            observed = self.facts_for(owner, m)
            if not head or owner == concrete or name == "ECBase::ECDynArray":
                candidates.extend(observed)
            exact = self.sizes(owner)
            if head:
                m.instances[owner] = dict(sizes=exact, accesses=[])
            elif exact:
                m.size_source.update(exact)
        if head and name not in (TEMPLATE_ATTR, "ECBase::ECDynArray"):
            # A field observed for one T cannot establish all specializations.
            owners_at = defaultdict(set)
            for off, width, typ, _, _, _, _, owner in m.accesses:
                owners_at[off, width, typ].add(owner)
            candidates = [
                f for f in candidates if len(owners_at[f.off, f.width, f.typ]) >= 2
            ]
        for v in m.accesses:
            if v[-1] in m.instances:
                m.instances[v[-1]]["accesses"].append(v[:6])
        if name == TEMPLATE_ATTR:
            m.size_source.update(self.sizes(concrete))
        elif head and len(owners) == 1:
            m.size_source.update(self.sizes(owners[0]))
        candidates.extend(self.csv_fields(m))
        if name == "ECBase::ECDynArray" and self.array_extent():
            m.size_source[
                "CCArea array offsets 0x687cf9, 0x687ca5, 0x687ccd; last ctor store 0x5e3d33"
            ] = 16
            candidates = [f for f in candidates if f.origin == "structs.csv"]
            m.notes.append(
                "Only the shared array bounds are promoted across element types. GetCount at 0x5fead0 accesses an enclosing object at +0xB8."
            )
        if name == TEMPLATE_ATTR:
            # The value at +0xC belongs to the InternalStorage<T> base.
            m.notes.append(
                "InternalStorage<int> begins at +0xC in RTTI; constructor 0x40351E writes its value. No duplicate derived field."
            )
        candidates = [
            f
            for f in candidates
            if not (
                f.typ.startswith(("std::vector<", "ECBase::ECDynArray<"))
                and f.origin == "ctor"
            )
        ]
        candidates.extend(self.member_witnesses(m))
        candidates = [
            f
            for f in candidates
            if not re.search(r"\b(?:Elem\d+|Stub|_My\w+|_Tree|_Vector_val)\b", f.typ)
        ]

        if name == "SmartData::InternalStorage" and self.internal_storage():
            candidates.append(
                Field(
                    0,
                    4,
                    "T",
                    "value",
                    "ctor",
                    "0x40351e stores int and 0x47819e stores bool at corresponding RTTI base +0",
                    95,
                )
            )

        exact = set(m.size_source.values())
        if len(exact) == 1:
            m.size = next(iter(exact))
        elif exact:
            m.notes.append("Conflicting size witnesses: " + str(m.size_source))
        record = self.records.get(concrete, {})
        m.bases = [b for b in record.get("bases", []) if b["direct"]]
        if any(b.get("offset") is None for b in m.bases):
            m.error = "RTTI uses a virtual base whose displacement requires a vbtable"
            return m
        m.slots = record.get("vftables", [])
        start = 4 if any(t["offset"] == 0 for t in m.slots) else 0
        # Inherited bytes are owned by their base. Recover the boundary only from
        # an independently sized base, or its own observed minimum extent.
        for base in m.bases:
            bn = base["class"]
            if (
                not re.fullmatch(QUAL, bn)
                or bn in ("std", name)
                or bn.startswith(("std::", "stdext::"))
            ):
                start = max(start, base["offset"])
                continue
            bm = self.model(bn)
            boundary = bm.size or bm.extent
            align = max(bm.alignment, 4 if bm.slots else 1)
            boundary = (boundary + align - 1) // align * align
            start = max(start, base["offset"] + boundary)
            m.virtual_api.update(bm.virtual_api)
        m.inherited_checks = [(b["class"], b["offset"]) for b in m.bases]
        # A primary/secondary vptr stored during construction can belong to a base.
        reserved = {b["offset"] for b in record.get("bases", [])} | {
            t["offset"] for t in m.slots
        }
        candidates = [
            f
            for f in candidates
            if not (
                f.off in reserved
                and f.origin == "ctor"
                and ("vftable store" in f.why or "subobject constructor" in f.why)
            )
        ]
        for f in candidates[:]:
            if not f.width and f.typ in self.known:
                sz = set(self.sizes(f.typ).values())
                if len(sz) == 1:
                    candidates.append(replace(f, width=next(iter(sz))))
        m.fields, rejected = choose(candidates, start, m.size)
        m.notes.extend(
            f"Ambiguous +0x{f.off:X} {f.typ}: {f.why}"
            for f, why in rejected
            if why.startswith("equally supported")
        )
        if detailed or self.providers(name):
            for path, block in self.providers(name):
                if detailed or name in TESTS or path == m.path:
                    m.current.append(
                        self.current_layout(name, path, block, m.probe_type)
                    )
        old = [x for c in m.current for x in c["fields"]]
        fields, used = [], set()
        for f in m.fields:
            matches = [
                o
                for o in old
                if (o["off"], o["width"]) == (f.off, f.width)
                and not o["name"].startswith("pad")
                and o["name"] not in used
            ]
            new = next(
                (o["name"] for o in matches if o["name"] == f.name),
                matches[0]["name"] if matches else f.name or f"field_0x{f.off:X}",
            )
            if new in used or not re.fullmatch(ID, new):
                new = f"field_0x{f.off:X}"
            if f.typ in SCALAR or f.typ.endswith("*"):
                alternatives = sorted(
                    {
                        o["name"]
                        for o in matches
                        if o["name"] != new
                        and not any(
                            g.off != f.off and g.name == o["name"] for g in m.fields
                        )
                    }
                )
                if alternatives:
                    m.aliases[new] = alternatives
                    used.update(alternatives)
                    m.decisions.extend(
                        f"Kept alias {a} for {new} +0x{f.off:X}" for a in alternatives
                    )
            used.add(new)
            m.decisions.append(
                f"{'Kept' if matches else 'New'} {new} +0x{f.off:X}, {f.width} bytes"
            )
            fields.append(replace(f, name=new))
        m.fields = fields
        own_events = [
            v for v in m.accesses if not head or concrete == name or v[-1] == concrete
        ]
        last = max(
            [start]
            + [f.off + f.width for f in fields]
            + [
                v[0] + v[1]
                for v in own_events
                if v[1] and (not m.size or v[0] + v[1] <= m.size)
            ]
        )
        if name == TEMPLATE_ATTR:
            start = max(start, 16)
            m.fields = []
            fields = m.fields
        if any(
            v[0] % 16 == 0 and v[1] == 16 and v[5].startswith(("movaps ", "movdqa "))
            for v in own_events
        ):
            m.alignment = 16
        bounds = self.base_bounds.get(name, {})
        lower = (last + m.alignment - 1) // m.alignment * m.alignment
        if not m.size and lower and bounds and min(bounds.values()) == lower:
            where = next(k for k, v in bounds.items() if v == lower)
            m.size_source[
                f"Occupied extent {last:#x}, alignment {m.alignment}; upper bound from {where}"
            ] = lower
            m.size = lower
        m.extent = m.size or last
        cursor = start
        for f in fields:
            if f.off > cursor:
                m.gaps.append((cursor, f.off - cursor))
            cursor = f.off + f.width
        if m.extent > cursor:
            m.gaps.append((cursor, m.extent - cursor))
        # A measured current name can survive on opaque storage if a real operand
        # independently covers exactly that range. It supplies no type information.
        raw = {(v[0], v[1]): v for v in own_events if v[1] and "ptr [" in v[5]}
        opaque = []
        for f in old:
            k = f["off"], f["width"]
            if k in raw and f["name"] not in used and not f["name"].startswith("pad"):
                if any(a <= k[0] and k[0] + k[1] <= a + w for a, w in m.gaps):
                    v = raw[k]
                    opaque.append(
                        Field(
                            *k, "unsigned char", f["name"], v[3], v[4] + " " + v[5], 1
                        )
                    )
        m.opaque, _ = choose(opaque, start, m.size)
        for f in m.opaque:
            for idx, (off, width) in enumerate(m.gaps):
                if off <= f.off and f.off + f.width <= off + width:
                    m.gaps[idx : idx + 1] = [
                        (a, w)
                        for a, w in (
                            (off, f.off - off),
                            (f.off + f.width, off + width - f.off - f.width),
                        )
                        if w
                    ]
                    m.decisions.append(
                        f"Kept {f.name} on untyped storage +0x{f.off:X} ({f.width} bytes); {f.why}"
                    )
                    break
        m.text = self.render(m, head, concrete)
        if (
            name in ("SmartData::NoMemberLookup", "SmartData::NamedMemberLookup")
            and self.internal_storage()
            and self.policy_overlap(name)
        ):
            m.notes.append(
                "Empty-base representation: RTTI places this policy at the same offset as InternalStorage<T>."
            )
        elif not m.extent and not m.slots and not m.bases and not m.size:
            m.text = "#pragma once\n" + wrap(
                name.split("::")[:-1],
                (head + "\n" if head else "") + "class " + name.split("::")[-1] + ";",
            )
            m.notes.append(
                "Only an incomplete declaration is supported; no complete object layout was witnessed."
            )
            m.notes.extend(
                "Inline omitted: "
                + item.partition("{")[0].strip()
                + " | enclosing layout unproven"
                for item in m.inline
            )
            m.inline = []

        return m

    def render(self, m, head, concrete):
        parts = m.name.split("::")
        short = parts[-1]
        includes = set()
        forwards = set()
        lines = []

        def dependency(typ, complete):
            for word in TOKEN.findall(typ):
                if head and re.search(
                    r"\b(?:class|typename)\s+" + re.escape(word) + r"\b", head
                ):
                    continue
                if word.startswith(("std::", "stdext::")):
                    header = STANDARD.get(word.split("::")[1])
                    if header:
                        includes.add(header)
                elif word == "__m128":
                    includes.add("xmmintrin.h")
                elif word not in WORDS and word != m.name:
                    full = self.resolve(word, m.name)
                    if full.startswith(("std::", "stdext::")):
                        h = STANDARD.get(full.split("::")[1])
                        if h:
                            includes.add(h)
                        continue
                    if (
                        word not in self.known
                        and word[0].isupper()
                        and re.search(r"\b" + re.escape(word) + r"\s*[*&]", typ)
                    ):
                        forwards.add(full)
                    if full not in self.known or not re.fullmatch(QUAL, full):
                        continue
                    if (
                        (complete and not re.search(re.escape(word) + r"\s*\*", typ))
                        or word + "<" in typ
                        or self.template(full)
                    ):
                        if full != m.name:
                            m.dependencies.add(full)
                            includes.add(relpath(full).as_posix())
                    else:
                        forwards.add(full)

        bases = []
        for b in m.bases:
            typ = b["class"]
            if m.name == TEMPLATE_ATTR:
                typ = typ.replace("<int>", "<T>")
                typ = {
                    "SmartData::NoMemberLookup<T>": "L<T>",
                    "SmartData::InternalStorage<T>": "S<T>",
                    "SmartData::ObserverNotification": "N",
                }.get(typ, typ)
            elif head and concrete.endswith(">"):
                values = arguments(concrete[concrete.index("<") + 1 : -1])
                params = [
                    x.split()[-1] for x in arguments(head[head.index("<") + 1 : -1])
                ]
                for value, param in zip(values, params, strict=False):
                    typ = re.sub(
                        r"(?<=[<,])" + re.escape(value) + r"(?=[>,])", param, typ
                    )
            dependency(typ, True)
            bases.append(
                ("virtual " if b.get("virtual") else "") + "public " + cpp(typ)
            )
        if m.name == TEMPLATE_ATTR:
            head = "template<class T, template<class> class L, template<class> class S, class N>"
            m.dependencies.update(
                (
                    "SmartData::NoMemberLookup",
                    "SmartData::InternalStorage",
                    "SmartData::ObserverNotification",
                )
            )
            m.notes.append(
                "Lookup and storage policies are template parameters: RTTI names their direct bases with <int>."
            )
        decls = {}
        virtuals = set()
        inherited = m.virtual_api.copy()

        def add_method(addr, method, virt=False):
            if "deleting destructor" in method:
                method = "~" + short
            if not re.fullmatch(r"~?" + ID, method):
                return
            sig = packet.signature(addr)[0]
            if method == "~" + short:
                body = method + "();"
            else:
                if not sig:
                    # Accept only a concrete declaration in the function facts, never an undefined return.
                    pre = (
                        (daodb.facts(addr) or {}).get("decompile", "").split("{", 1)[0]
                    )
                    tail = re.search(
                        r"(?:^|\n)\s*([\w: *&]+?)\s+(__thiscall|__cdecl|__stdcall)\s+"
                        r"[\w:<>.,~\s*]+?::"
                        + re.escape(method)
                        + r"\s*\(([^()]*)\)\s*$",
                        pre,
                    )
                    if tail and "undefined" not in tail[0]:
                        sig = f"{tail[1].strip()} {tail[2]} f({tail[3]})"
                match = re.fullmatch(
                    r"(.+?)\s*(__thiscall|__cdecl|__stdcall|__fastcall)\s+.+?\((.*)\)",
                    sig or "",
                )
                if not match:
                    m.notes.append(f"Signature unresolved at {addr:#010x} {method}")
                    return
                ret, conv, params = match.groups()
                ps = arguments(params)
                if conv == "__thiscall" and ps and re.search(r"\bthis\b", ps[0]):
                    ps.pop(0)
                if any(
                    re.search(
                        r"[?;{}]|\b(?:Elem\d+|Stub|_My\w+|_Tree|_Vector_val)\b", p
                    )
                    for p in [ret, *ps]
                ):
                    m.notes.append(f"Unspellable signature at {addr:#010x}: {sig}")
                    return
                ps = [classview.fixtype(p) for p in ps if p != "void"]
                ret = classview.fixtype(ret)
                for typ in [ret, *ps]:
                    dependency(typ, False)
                body = (
                    ("" if method == short else ret + " ")
                    + method
                    + "("
                    + ", ".join(ps)
                    + ");"
                )
                if conv != "__thiscall" and method != short and not virt:
                    body = "static " + body.replace(
                        method + "(", conv + " " + method + "(", 1
                    )
            if virt:
                virtuals.add(addr)
            key = (
                method,
                tuple(
                    re.sub(r"\s+", "", re.sub(r"(?<=[*&\s])\b\w+$", "", x).strip())
                    for x in arguments(body.partition("(")[2].partition(")")[0])
                ),
            )
            if method == "Set" and m.name == TEMPLATE_ATTR and concrete == INT_ATTR:
                body = body.replace("int value", "T value")
            signature = key[0] + "(" + ",".join(key[1]) + ")"
            if method not in (short, "~" + short) and signature in inherited:
                base_return = inherited[signature]
                own_return = body.split(method + "(", 1)[0].strip()
                if own_return.replace(" ", "") != base_return.replace(" ", ""):
                    m.notes.append(
                        f"Conflicting override {method} at {addr:#x}: {own_return} vs inherited {base_return}. Inherited declaration used."
                    )
                    body = base_return + " " + body[body.index(method + "(") :]
            if virt and method != "~" + short:
                m.virtual_api[signature] = body.split(method + "(", 1)[0].strip()
            if key not in decls:
                decls[key] = ("virtual " if virt else "") + cpp(body)

        for table in m.slots:
            for s in table["slots"]:
                addr = int(s["function"], 16)
                own, method = classview.split_owner(s.get("name") or "")
                if own == concrete or s.get("declared") == concrete:
                    if own in ("Stub", "") or own != concrete:
                        opts = self.slot_names.get((s["declared"], s["slot"]), set())
                        if len({n for n, _ in opts}) == 1:
                            method, addr = sorted(opts)[0]
                        else:
                            m.notes.append(
                                f"Unresolved slot {s['slot']} at {s['function']} in {table['address']}"
                            )
                            continue
                    add_method(addr, method, True)
        for addr, method in self.methods.get(concrete, []):
            if addr not in virtuals and re.fullmatch(r"~?" + ID, method):
                add_method(addr, method)
        if head and concrete == m.name:
            # A known signature in one specialization is not necessarily the API
            # of the primary template. Share ordinary overloads with independent
            # witnesses in multiple element types. Retain constructors, destructors
            # and unresolved overloads in the specialization ledgers.
            groups = defaultdict(dict)
            field_names = {f.name for f in [*m.fields, *m.opaque]}
            for instance, info in m.instances.items():
                info["methods"] = []
                for addr, method in self.methods.get(instance, []):
                    sig = packet.signature(addr)[0]
                    if not sig:
                        continue
                    info["methods"].append(
                        dict(address=hex(addr), name=method, signature=sig)
                    )
                    parsed = re.fullmatch(
                        r"(.+?)\s*(__thiscall|__cdecl|__stdcall)\s+.+?\((.*)\)", sig
                    )
                    if (
                        parsed
                        and re.fullmatch(ID, method)
                        and method != short
                        and method not in field_names
                    ):
                        types = [
                            re.sub(r"(?<=[*&\s])\b\w+$", "", x).replace(" ", "")
                            for x in arguments(parsed[3])
                        ]
                        groups[
                            method, parsed[1].replace(" ", ""), parsed[2], tuple(types)
                        ][instance] = addr
            for (method, _, _, _), witnesses in groups.items():
                if len(witnesses) >= 2:
                    add_method(min(witnesses.values()), method)
        old = self.providers(m.name)
        current = next(
            (
                block
                for path, block in old
                if self.template_heads.get((m.name, path), "") == head
            ),
            old[0][1] if old else "",
        )
        support = []
        items = members(current)
        for _path, block in old:
            if block == current:
                continue
            for item in members(block):
                if "{" in item and "(" in item.partition("{")[0] and item not in items:
                    items.append(item)
        for item in items:
            if item.startswith("static ") and not any(
                re.search(r"\b" + re.escape(item.rstrip(";").split()[-1]) + r"\b", body)
                for body in members(current)
                if "{" in body
            ):
                continue
            if item.startswith("static ") and "(" not in item and item.endswith(";"):
                support.append(item)
            if "{" not in item or "(" not in item.split("{", 1)[0] or "#" in item:
                continue
            if re.search(r"\bDAO_|\b_My\w+|\b__if_(?:not_)?exists", item):
                m.notes.append(
                    "Inline requires private header machinery: " + item.split("{", 1)[0]
                )
                continue
            if item not in m.inline:
                m.inline.append(item)
        if any("_invalid_parameter_noinfo" in x for x in m.inline):
            includes.add("xutility")
        for item in m.inline:
            method = method_name(item)
            # Keep the body verbatim. A declaration of the same overload in the
            # class would be a second declaration and VC8 rejects it.
            for key in list(decls):
                if method == key[0] and len(key[1]) == len(
                    arguments(item.partition("(")[2].partition(")")[0])
                ):
                    decls.pop(key)
            for token in classhdr.idents(item.split("{")[0]):
                dependency(token, False)
        lines.extend(decls.values())
        lines.extend(support)
        lines.extend(m.inline)
        boundaries = {f.off: f.origin for f in [*m.fields, *m.opaque]}
        if m.size:
            boundaries[m.size] = "size"
        entries = [
            (
                off,
                f"unsigned char pad_0x{off:X}[{width}]; // +0x{off:X} {boundaries.get(off + width, 'access')} bound, unexplained",
            )
            for off, width in m.gaps
        ]
        entries.extend(
            (
                f.off,
                f"unsigned char {f.name}[{f.width}]; // +0x{f.off:X} {f.origin}, type unexplained",
            )
            for f in m.opaque
        )
        for f in m.fields:
            dependency(f.typ, not f.typ.endswith(("*", "&")) and f.typ not in SCALAR)
            declaration = f"{cpp(f.typ)} {f.name};"
            if f.name in m.aliases:
                declaration = (
                    "union { "
                    + " ".join(
                        f"{cpp(f.typ)} {n};" for n in [f.name, *m.aliases[f.name]]
                    )
                    + " };"
                )
            entries.append((f.off, f"{declaration} // +0x{f.off:X} {f.origin}"))
        lines.extend(line for _, line in sorted(entries))
        intro = (
            (head + "\n" if head else "")
            + "class "
            + ("__declspec(align(16)) " if m.alignment == 16 else "")
            + short
            + (" : " + ", ".join(bases) if bases else "")
        )
        body = wrap(
            parts[:-1],
            intro
            + " {\npublic:\n"
            + "\n".join("    " + line for line in lines)
            + "\n};",
        )
        return (
            "#pragma once\n"
            + "".join(f"#include <{h}>\n" for h in sorted(includes))
            + "".join(
                wrap(n.split("::")[:-1], "class " + n.split("::")[-1] + ";") + "\n"
                for n in sorted(forwards - m.dependencies)
                if n not in (m.name, *parts[:-1])
            )
            + body
        )

    def generate(self, name, detailed=False):
        todo = [name]
        seen = set()
        while todo:
            n = todo.pop()
            if n.startswith(("std::", "stdext::")):
                raise ValueError("Standard-library declarations belong to VC8 headers")
            if n in seen:
                continue
            seen.add(n)
            m = self.model(n, detailed and n == name)
            if m.error:
                continue
            if (
                not (self.out / m.path).is_file()
                or (self.out / m.path).read_text(encoding="utf8").rstrip()
                != m.text.rstrip()
            ):
                write(self.out / m.path, m.text)
            base_families = {family(b["class"]) for b in m.bases}
            todo.extend(
                dep
                for dep in m.dependencies
                if dep in base_families
                or not (ROOT / "include" / relpath(dep)).is_file()
            )
        # Validate against the exact dependency headers just written. Templates must
        # instantiate their bodies; merely taking sizeof does not compile them.
        for n in sorted(seen, key=lambda k: k == name):
            m = self.models[n]
            if m.inline and n not in self.validated and not m.error:
                self.check_inline(m)
                self.validated.add(n)
        return self.models[name]

    def check_inline(self, m):
        path = self.out / m.path
        source = m.text
        with TemporaryDirectory(dir=self.out / "work") as tmp:
            work = Path(tmp)
            unit = work / "bodies.cpp"
            pre = probe_preamble(self, m, m.probe_type)
            if "<" in m.probe_type:
                pre += "template class " + cpp(m.probe_type) + ";\n"
            write(unit, pre)

            def check(content):
                write(path, content)
                rc, log, _, _ = daocheck.compile_unit(
                    unit, daocheck.DEFAULT_FLAGS.split(), work, self.out
                )
                return rc, diagnostic(log)

            try:
                rc, reason = check(source)
                if not rc:
                    m.decisions.extend(
                        "Inline compiled unchanged: " + x.partition("{")[0].strip()
                        for x in m.inline
                    )
                    return
                # Retry without unrelated template argument problems using declarations
                # in the header itself. Only remove a body when its removal isolates a failure.
                stripped = source
                for item in m.inline:
                    stripped = stripped.replace("    " + item + "\n", "", 1)
                rc, bare = check(stripped)
                if rc:
                    m.notes.append(
                        "Inline validation blocked by the enclosing declaration: "
                        + bare
                    )
                    return
                kept = []
                pending = list(m.inline)
                reasons = {}
                while pending:
                    count = len(kept)
                    for item in list(pending):
                        trial = source
                        for other in pending:
                            if other != item:
                                trial = trial.replace("    " + other + "\n", "", 1)
                        rc, error = check(trial)
                        if rc:
                            reasons[item] = error
                        else:
                            kept.append(item)
                            pending.remove(item)
                    if count == len(kept):
                        break
                for item in pending:
                    source = source.replace("    " + item + "\n", "", 1)
                    m.notes.append(
                        "Inline omitted: "
                        + item.partition("{")[0].strip()
                        + " | "
                        + reasons[item]
                    )
                m.inline = kept
                m.decisions.extend(
                    "Inline compiled unchanged: " + x.partition("{")[0].strip()
                    for x in kept
                )
                m.text = source
            finally:
                write(path, m.text)


_EXE_TMP = []


@lru_cache(None)
def exe_evidence():
    """The class facts of the exe and the library alone (no headers read): what header_gate, fill_headers,
    member_witness, alloc_sites and exe_class ask. The comparison's own Evidence, so they see what the proof sees."""
    tmp = TemporaryDirectory(prefix="exe_evidence")
    _EXE_TMP.append(tmp)  # lives as long as the process
    return Evidence(Path(tmp.name), Path(tmp.name))


def probe_preamble(e, m, typ):
    prefix = f"#include <{m.path}>\n#include <stddef.h>\n"
    if "<" in typ:
        for token in sorted(set(TOKEN.findall(typ[typ.index("<") + 1 :]))):
            if token in WORDS or token == m.name:
                continue
            if token.startswith(("std::", "stdext::")):
                header = STANDARD.get(token.split("::")[1])
                if header:
                    prefix += f"#include <{header}>\n"
            elif token in e.known and re.fullmatch(QUAL, token):
                header = relpath(token)
                if (e.out / header).exists() or (ROOT / "include" / header).exists():
                    prefix += f"#include <{header.as_posix()}>\n"
                elif token not in e.owners or not e.template(token):
                    prefix += (
                        wrap(
                            token.split("::")[:-1],
                            "class " + token.split("::")[-1] + ";",
                        )
                        + "\n"
                    )
    return prefix


def method_name(item):
    m = re.search(r"(operator\s*(?:\[\]|[^ (]+)|~?\w+)\s*\(", item)
    return m[1] if m else ""


def members(block):
    """Top-level declarations; matched braces preserve the original inline text."""
    if "{" not in block:
        return []
    start = block.index("{") + 1
    depth = 0
    out = []
    masked = classdb.strip(block)
    for i in range(start, len(masked)):
        ch = masked[i]
        if ch == "{":
            depth += 1
        elif ch == "}":
            if depth == 0:
                break
            depth -= 1
        if depth == 0 and (
            ch == ";" or ch == "}" and "(" in masked[start:i].split("{")[0]
        ):
            raw = block[start : i + 1]
            prefix = re.match(
                r"(?:\s|//[^\n]*\n|/\*.*?\*/|(?:public|private|protected)\s*:)*",
                raw,
                re.S,
            )
            item = raw[prefix.end() :].strip()
            if item and item != ";":
                out.append(item)
            start = i + 1
    return out


def diagnostic(log):
    return "\n".join(
        line.replace(str(ROOT), "repo")
        for line in log.splitlines()
        if re.search(r"(?:fatal )?error [A-Z]+\d+", line)
    )[:4000]


def probe(e, m, typ=None, details=False):
    typ = typ or m.probe_type
    if m.error or not typ:
        return dict(
            compiled=False, error=m.error or "No concrete probe type", size_match=False
        )
    short = m.name.split("::")[-1]
    key = re.sub(r"[^A-Za-z0-9_-]", "_", typ)[:90]
    key += "-" + hashlib.sha256(typ.encode()).hexdigest()[:10]
    path = e.out / "probes" / (key + ".cpp")
    prefix = probe_preamble(e, m, typ)
    src = (
        prefix
        + f'typedef {cpp(typ)} Subject;\nextern "C" unsigned headergen_size = sizeof(Subject);\n'
    )
    proof = ""
    if m.name == "ECBase::ECDynArray" and typ == "ECBase::ECDynArray<int>":
        proof += "template class ECBase::ECDynArray<int>;\n"
    size = m.size if typ == m.probe_type else 0
    sizes = set(m.instances.get(typ, {}).get("sizes", {}).values())
    if len(sizes) == 1:
        size = next(iter(sizes))
    if size:
        proof += f"typedef char check_size[sizeof(Subject) == 0x{size:X} ? 1 : -1];\n"
    for f in [
        *m.fields,
        *m.opaque,
        *(
            replace(fld, name=a)
            for fld in m.fields
            for a in m.aliases.get(fld.name, ())
        ),
    ]:
        proof += (
            f"typedef char check_{f.name}[offsetof(Subject, {f.name}) == 0x{f.off:X} && "
            f"sizeof(((Subject*)0)->{f.name}) == {f.width if f.typ != 'T' else 'sizeof(' + arguments(typ.split('<', 1)[1][:-1])[0] + ')'} ? 1 : -1];\n"
        )
    checks_inherited = 0
    if (
        m.name == TEMPLATE_ATTR
        and typ in m.instances
        and ",SmartData::InternalStorage," in typ
    ):
        for off, width, _, origin, pc, op in m.instances[typ]["accesses"]:
            if off == 12 and width and origin == "ctor" and op.startswith("mov "):
                proof += f"typedef char check_value[offsetof(Subject, value) == 12 ? 1 : -1]; // {pc}\n"
                checks_inherited = 1
                break
    with TemporaryDirectory(dir=e.out / "work") as tmp:
        work = Path(tmp)
        write(path, src + proof)
        flags = daocheck.DEFAULT_FLAGS.split()
        rc, log, obj, _ = daocheck.compile_unit(path, flags, work, e.out)
        result = dict(
            compiled=not rc,
            proof=not rc,
            size=size,
            size_match=bool(size and not rc),
            offsets=len(m.fields)
            + len(m.opaque)
            + sum(map(len, m.aliases.values()))
            + checks_inherited
            if not rc
            else 0,
            error=diagnostic(log),
            probe=path.relative_to(e.out).as_posix(),
        )
        if rc and proof:
            simple = work / "include_only.cpp"
            write(simple, src)
            rc2, _, _, _ = daocheck.compile_unit(simple, flags, work, e.out)
            result["compiled"] = not rc2
        if result["compiled"]:
            obj_data = Coff(obj)
            sym = obj_data.defined("_headergen_size")
            if sym:
                data = obj_data.sections[sym["section"]]["data"]
                result["measured_size"] = int.from_bytes(
                    data[sym["value"] : sym["value"] + 4], "little"
                )
                result["size_match"] = bool(size and result["measured_size"] == size)
        if details and m.slots and not rc:
            # An out-of-line constructor definition forces table emission, including for abstract types.
            # Use an existing constructor signature if it has no initializer requirements.
            ctor = next(
                (
                    x
                    for x in members(m.text[m.text.rfind("class " + short + " ") :])
                    if re.match(re.escape(short) + r"\s*\(", x) and x.endswith(";")
                ),
                None,
            )
            extra = (
                typ + "::" + ctor.rstrip(";") + " {}"
                if ctor and "<" not in typ
                else "void* operator new(unsigned int, void*);\nvoid build_subject(void* p) { new(p) Subject; }"
            )
            if re.search(r"virtual\s+~" + re.escape(short) + r"\s*\(\s*\)\s*;", m.text):
                extra = (
                    ("template<> " if "<" in typ else "")
                    + cpp(typ)
                    + "::~"
                    + short
                    + "() { extern void observe(void*); observe(this); }"
                )
            vsrc = path.with_name(path.stem + "-vftable.cpp")
            write(vsrc, src + proof + extra)
            rc, vlog, obj, _ = daocheck.compile_unit(vsrc, flags, work, e.out)
            if rc:
                result["vftable"] = dict(status="unverified", reason=diagnostic(vlog))
            else:
                record = e.records.get(typ, {})
                vt, rt = classcheck.tables(
                    Coff(obj), e.pe, {typ: record}, {typ: record}, [], {}
                )
                expected = {int(t["address"], 16) for t in m.slots}

                def subject_tables(summary):
                    selected = [
                        t
                        for t in summary.get("tables", [])
                        if int(t.get("address", "0"), 16) in expected
                    ]
                    states = [
                        s["status"] for t in selected for s in t.get("slot_checks", [])
                    ]
                    states.extend(t["status"] for t in selected)
                    status = (
                        "fail"
                        if "fail" in states or len(selected) != len(expected)
                        else ("unverified" if "unverified" in states else "pass")
                    )
                    return dict(status=status, tables=selected)

                result.update(vftable=subject_tables(vt), rtti=subject_tables(rt))
        return result


def compare(m):
    result = []
    for entry in m.current:
        path = entry["header"]
        result.append(
            f"{path}: VC8 sizeof({entry['type']}) = {entry['size']}; executable size = {m.size or 'unproven'}"
        )
        fields = [*m.fields, *m.opaque]
        names = {n: f for f in fields for n in [f.name, *m.aliases.get(f.name, [])]}
        for old in entry["fields"]:
            name = old["name"]
            src = old["declaration"] or "(declaration unavailable)"
            f = names.get(name)
            if f:
                dest = f.typ + (
                    "[" + str(f.width) + "] (type unexplained)" if f in m.opaque else ""
                )
                diff = f"{dest} +0x{f.off:X} ({f.width} bytes) [{f.why}]"
            else:
                new = next(
                    (
                        f
                        for f in fields
                        if (f.off, f.width) == (old["off"], old["width"])
                    ),
                    None,
                )
                diff = (
                    "renamed to " + new.name + " [" + new.why + "]"
                    if new
                    else "removed; see inherited layout, retained fields and unexplained ranges"
                )
            result.append(
                f"{path}: {src} at +0x{old['off']:X} ({old['width']} bytes) -> {diff}"
            )
        old_names = {x["name"] for x in entry["fields"]}
        result.extend(
            f"{path}: new {f.typ} {f.name} at +0x{f.off:X} [{f.why}]"
            for f in fields
            if f.name not in old_names
        )
        old_methods = [
            s
            for s in entry["declarations"]
            if "(" in s and re.search(r"\bvirtual\b", s.split("{")[0])
        ]
        new_methods = [
            x.strip() for x in m.text.splitlines() if x.strip().startswith("virtual ")
        ]
        result.append(
            f"{path}: old explicit virtual declarations in source order: "
            + " | ".join(old_methods)
        )
        result.append(
            "Generated explicit virtual declarations in source order: "
            + " | ".join(new_methods)
        )
        for table in m.slots:
            for slot in table["slots"]:
                owner, method = classview.split_owner(slot.get("name") or "")
                if (
                    owner == m.name
                    and method
                    and not any(
                        method_name(s) == method
                        or "deleting destructor" in method
                        and "~" in s
                        for s in new_methods
                    )
                ):
                    result.append(
                        f"Slot {slot['slot']} of {table['address']} -> {slot['function']} {slot['name']} has no explicit generated override"
                    )
    return result


def original_definitions(m):
    for path in dict.fromkeys(c["header"] for c in m.current):
        content = (ROOT / "include" / path).read_text(encoding="utf8", errors="replace")
        for name, lo, hi in header_spans.class_spans(content):
            if name == m.name:
                yield path, content[lo:hi]


def snapshot(out, m, result):
    data = asdict(m)
    data["dependencies"] = sorted(m.dependencies)
    data.pop("text")
    data["probe"] = result
    data["comparison"] = compare(m)
    path = out / m.path
    if path.exists() and not m.error:
        data["header_sha256"] = hashlib.sha256(path.read_bytes()).hexdigest()
    diffs = []
    for path, block in original_definitions(m):
        diffs.extend(
            difflib.unified_diff(
                block.splitlines(),
                m.text.splitlines(),
                fromfile=path,
                tofile=m.path,
                lineterm="",
            )
        )
    if diffs:
        write(out / "reports" / (m.name.replace("::", "_") + ".diff"), "\n".join(diffs))

    write(
        out / "reports" / (m.name.replace("::", "_") + ".json"),
        json.dumps(data, indent=1),
    )


def run():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("name", nargs="?")
    ap.add_argument("--out", type=Path)
    ap.add_argument(
        "--compare",
        action="store_true",
        help="compare current VC8 declarations with executable witnesses",
    )
    ap.add_argument(
        "--classes",
        nargs="+",
        metavar="CLASS",
        help="all, or class names separated by spaces or commas",
    )
    ap.add_argument("--tests", action="store_true")
    ap.add_argument("--survey", action="store_true")
    ap.add_argument("--jobs", type=int)
    args = ap.parse_args()
    if args.compare:
        if args.name or args.survey or args.tests:
            ap.error("--compare is a separate mode")
        root = (ROOT / "build/headergen/compare").resolve()
        out = args.out.resolve() if args.out else root
        if not out.is_relative_to(root):
            ap.error("--compare output must be under build/headergen/compare")
        jobs = 8 if args.jobs is None else args.jobs
        if not 1 <= jobs <= 64:
            ap.error(
                "--compare requires 1 through 64 jobs (each unit compiles in its own folder, /Z7: no shared PDB)"
            )
        selected = {s for value in args.classes or ["all"] for s in arguments(value)}
        if "all" in selected and len(selected) > 1:
            ap.error("use all or individual class names")
        from header_compare import run_compare

        try:
            return run_compare(out, None if selected == {"all"} else selected, jobs)
        except ValueError as exc:
            ap.error(str(exc))
    if args.classes:
        ap.error("--classes requires --compare")
    args.out = args.out or ROOT / "build/headergen"
    args.jobs = 4 if args.jobs is None else args.jobs
    if not (args.name or args.tests or args.survey):
        ap.error("supply a class, --tests or --survey")
    out = args.out.resolve()
    (out / "work").mkdir(parents=True, exist_ok=True)
    os.environ["DAO_CHECK_WORK"] = str(out / "work")
    e = Evidence(out)
    requested = TESTS if args.tests else [args.name] if args.name else []
    for name in requested:
        if family(name) not in e.known and family(name) not in e.owners:
            ap.error("Class is absent from the evidence and header indexes: " + name)
        e.generate(family(name), True)
    for name in requested:
        m = e.models[family(name)]
        result = probe(e, m, name if "<" in name else None, True)
        if args.tests and m.instances:
            for instance, info in m.instances.items():
                if "?" in instance:
                    info["probe"] = dict(
                        compiled=False, error="Unidentified template argument"
                    )
                else:
                    info["probe"] = probe(e, m, instance)
        snapshot(out, m, result)
        print(
            name,
            "probe passed" if result.get("proof") else "probe failed",
            result.get("error", "")[:200],
            flush=True,
        )
        if args.name and not args.tests and not args.survey and not result.get("proof"):
            return 1
    if args.survey:
        survey(e, args.jobs)


def survey(e, jobs):
    prepared = []
    rows = {}
    for typ in sorted(e.rtti):
        name = family(typ)
        try:
            relpath(typ)
            if name.startswith(("std::", "stdext::")):
                header = STANDARD.get(name.split("::", 1)[1])
                if not header:
                    raise ValueError(
                        "VC8 implementation type without a public header mapping"
                    )
                m = Model(name, relpath(name).as_posix(), probe_type=typ)
                write(e.out / m.path, "#pragma once\n#include <" + header + ">")
                prepared.append((typ, m))
                continue
            if any(
                "::".join(name.split("::")[:i]) in e.rtti
                for i in range(1, len(name.split("::")))
            ):
                raise ValueError("Nested class requires its enclosing class definition")
            m = e.generate(name)
            if m.error:
                raise ValueError(m.error)
            prepared.append((typ, m))
        except (ValueError, OSError, UnicodeError) as ex:
            rows[typ] = dict(compiled=False, error=str(ex))

    def check(pair):
        typ, m = pair
        result = probe(e, m, typ)
        return typ, dict(
            result,
            header=m.path,
            fields=len(m.fields),
            padding_ranges=len(m.gaps),
            opaque_ranges=len(m.opaque),
            opaque_bytes=sum(f.width for f in m.opaque),
            field_bytes=sum(f.width for f in m.fields),
            padding_bytes=sum(w for _, w in m.gaps),
        )

    with ThreadPoolExecutor(max_workers=jobs) as pool:
        rows.update(pool.map(check, prepared))
    for name, m in e.models.items():
        # One evidence ledger per family; coverage rows retain the concrete probe outcomes.
        if not m.error and m.path:
            write(
                e.out / "evidence" / Path(m.path).with_suffix(".json"),
                json.dumps(
                    dict(
                        name=name,
                        size=m.size,
                        size_witnesses=m.size_source,
                        bases=m.bases,
                        slots=m.slots,
                        fields=[asdict(f) for f in m.fields],
                        opaque=[asdict(f) for f in m.opaque],
                        gaps=m.gaps,
                        aliases=m.aliases,
                        instances=m.instances,
                        decisions=m.decisions,
                        notes=m.notes,
                    ),
                    indent=1,
                ),
            )
    complete_size_census(e, rows)
    write(e.out / "survey.json", json.dumps(rows, indent=1))
    summary = coverage_summary(rows)
    write(e.out / "coverage.json", json.dumps(summary, indent=2))
    print(json.dumps(summary, indent=2), flush=True)


def coverage_summary(rows):
    """Count concrete probes separately from unique primary-template headers."""
    headers = {}
    for row in rows.values():
        if row.get("header"):
            headers.setdefault(row["header"], row)
    return dict(
        rtti_classes=len(rows),
        compiled=sum(bool(r["compiled"]) for r in rows.values()),
        proven_sizes=sum(bool(r.get("size")) for r in rows.values()),
        size_matches=sum(bool(r.get("size_match")) for r in rows.values()),
        emitted_headers=len(headers),
        typed_fields=sum(r.get("fields", 0) for r in headers.values()),
        padding_ranges=sum(r.get("padding_ranges", 0) for r in headers.values()),
        padding_bytes=sum(r.get("padding_bytes", 0) for r in headers.values()),
        unexplained_named_ranges=sum(
            r.get("opaque_ranges", 0) for r in headers.values()
        ),
        unexplained_named_bytes=sum(r.get("opaque_bytes", 0) for r in headers.values()),
    )


def complete_size_census(e, rows):
    for name, row in rows.items():
        if row.get("size"):
            continue
        witnesses = e.sizes(name)
        sizes = set(witnesses.values())
        if len(sizes) == 1:
            row["size"] = next(iter(sizes))
            row["size_witnesses"] = witnesses
            row["size_match"] = row.get("measured_size") == row["size"]


if __name__ == "__main__":
    sys.exit(run())
