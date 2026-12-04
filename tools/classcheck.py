"""Verify annotated machine code, COFF vftables, MSVC x86 RTTI and object size."""

import argparse
import json
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

import alloc_index
import class_size
import class_generated
import daocheck
import daodb
import hierarchy
from classview import split_owner
from coff import Coff, DIR32, REL32, Pe

ROOT = daodb.REPO


def result(status, **details):
    return dict(status=status, **details)


def table_summary(items, description):
    counts = Counter(item["status"] for item in items)
    status = (
        "fail" if counts["fail"] else "unverified" if counts["unverified"] else "pass"
    )
    reason = ", ".join(f"{n} {s}" for s, n in counts.items())
    return result(status, reason=f"{description}: {reason}", tables=items)


class ObjectPointer:
    """An address inside a COFF section. Follow only actual absolute relocations."""

    def __init__(self, obj, section, offset):
        self.obj = obj
        self.section = obj.sections[section]
        self.offset = offset

    def words(self, off, count):
        return struct.unpack_from(
            "<" + "I" * count, self.section["data"], self.offset + off
        )

    def target(self, off):
        pos = self.offset + off
        refs = [
            i for o, i, kind in self.section["relocs"] if o == pos and kind == DIR32
        ]
        if len(refs) != 1:
            raise ValueError(
                f"expected one DIR32 relocation at section offset {pos:#x}"
            )
        sym = self.obj.symbols[refs[0]]
        if "weak_default" in sym:
            sym = self.obj.symbols[sym["weak_default"]]
        return sym, self.words(off, 1)[0]

    def ptr(self, off):
        sym, add = self.target(off)
        if sym["section"] <= 0:
            raise ValueError(f"undefined RTTI descriptor {sym['name']}")
        return ObjectPointer(self.obj, sym["section"], sym["value"] + add)

    def typename(self):
        start = self.offset + 8
        end = self.section["data"].index(b"\0", start)
        return self.section["data"][start:end].decode("ascii")


class ImagePointer:
    def __init__(self, pe, address):
        self.pe = pe
        self.address = address

    def words(self, off, count):
        return struct.unpack(
            "<" + "I" * count, self.pe.read(self.address + off, 4 * count)
        )

    def ptr(self, off):
        return ImagePointer(self.pe, self.words(off, 1)[0])

    def typename(self):
        data = bytearray()
        while len(data) < 8192:
            chunk = self.pe.read(self.address + 8 + len(data), 16)
            if b"\0" in chunk:
                return (data + chunk.split(b"\0")[0]).decode("ascii")
            data.extend(chunk)
        raise ValueError("unterminated RTTI type name")


def same(a, b, label):
    if a != b:
        raise ValueError(f"{label}: object {a!r}, exe {b!r}")


def check_rtti(obj, exe):
    """Walk COL -> CHD -> base array -> BCD. HASPCHD adds a possibly cyclic CHD edge."""
    seen = set()
    count = 0

    def compare_chd(left, right):
        nonlocal count
        key = left.section["index"], left.offset, right.address
        if key in seen:
            return
        seen.add(key)
        header = left.words(0, 3)
        same(header, right.words(0, 3), "hierarchy signature, attributes, base count")
        if not 0 < header[2] <= 4096:
            raise ValueError(f"invalid RTTI base count {header[2]}")
        la, ra = left.ptr(12), right.ptr(12)
        for i in range(header[2]):
            lb, rb = la.ptr(4 * i), ra.ptr(4 * i)
            name = lb.ptr(0).typename()
            same(name, rb.ptr(0).typename(), f"base descriptor {i}")
            # numContainedBases, PMD (mdisp, pdisp, vdisp), BCD attributes
            fields = lb.words(4, 5)
            same(fields, rb.words(4, 5), f"{name} descendants, offsets and attributes")
            count += 1
            if fields[-1] & 0x40:
                compare_chd(lb.ptr(24), rb.ptr(24))

    same(obj.words(0, 3), exe.words(0, 3), "locator signature, offset and cdOffset")
    same(obj.ptr(12).typename(), exe.ptr(12).typename(), "complete object type")
    compare_chd(obj.ptr(16), exe.ptr(16))
    return count


def bindings(obj, pe, rows):
    """A slot cannot independently prove its own target. Learn only from matched code."""
    bound = defaultdict(set)
    if daocheck.SYMBOLS.exists():
        for name, value in json.loads(daocheck.SYMBOLS.read_text()).items():
            bound[name].add(int(value, 16))
    for row in rows:
        if not row["match"]:
            continue
        addr = int(row["address"], 16)
        bound[row["symbol"]].add(addr)
        sym = obj.defined(row["symbol"])
        sec = obj.sections[sym["section"]]
        for off, i, kind in sec["relocs"]:
            delta = off - sym["value"]
            if not 0 <= delta <= row["size"] - 4:
                continue
            target = obj.symbols[i]["name"]
            if kind != REL32 and not (kind == DIR32 and target.startswith("??_7")):
                continue
            (add,) = struct.unpack_from("<i", sec["data"], off)
            (value,) = struct.unpack("<i", pe.read(addr + delta, 4))
            if kind == REL32:
                value += addr + delta + 4
            bound[target].add((value - add) & 0xFFFFFFFF)
    return bound


def normalized(name):
    return name.replace(chr(96), "").replace("'", "").split("(")[0]


def folded_destructors(obj, bound, names):
    """Index identical deleting-destructor COMDATs, including every relocation target."""
    groups = defaultdict(list)
    for s in obj.symbols.values():
        if (
            not s["name"].startswith(("??_G", "??_E"))
            or s["section"] <= 0
            or s["value"]
        ):
            continue
        sec = obj.sections[s["section"]]
        if not sec["flags"] & 0x1000 or not sec["flags"] & 0x20:
            continue
        relocs = tuple(
            (off, kind, obj.symbols[i]["name"]) for off, i, kind in sec["relocs"]
        )
        # Local labels of different COMDATs can carry the same spelling.
        if any(obj.symbols[i]["storage"] != 2 for _, i, _ in sec["relocs"]):
            continue
        groups[sec["data"], relocs].append(s["name"])
    aliases = {}
    for group in groups.values():
        resolved = {
            s: bound.get(s) or names.get(normalized(daodb.demangle(s) or s), set())
            for s in group
        }
        targets = set().union(*resolved.values())
        if len(targets) == 1:
            for name in group:
                if not resolved[name]:
                    aliases[name] = (
                        next(iter(targets)),
                        next(s for s in group if resolved[s]),
                    )
    return aliases


def check_slots(ptr, table, pe, bound, names, aliases):
    size = len(ptr.section["data"]) - ptr.offset
    same(size, len(table["slots"]) * 4, "vftable size in bytes")
    folded, details = {}, []
    for i, slot in enumerate(table["slots"]):
        same(slot["slot"], i, "store slot index")
        sym, add = ptr.target(i * 4)
        name = sym["name"]
        targets = bound.get(name) or names.get(
            normalized(daodb.demangle(name) or name), set()
        )
        if not targets and name in aliases:
            address, twin = aliases[name]
            targets = {address}
            folded[name] = twin
        address = int(table["address"], 16) + i * 4
        (actual,) = struct.unpack("<I", pe.read(address, 4))
        same(int(slot["function"], 16), actual, f"stored slot {i} vs image")
        fields = dict(slot=i, symbol=name, executable=f"0x{actual:08X}")
        expected_name = daodb.table().get(actual, {}).get("name") or ""
        owner = split_owner(daodb.demangle(name) or "")[0]
        if len(targets) == 1:
            target = next(iter(targets)) + add
            if target == actual:
                details.append(
                    result("pass", **fields, reason="independent address matches")
                )
            else:
                details.append(
                    result(
                        "fail", **fields, reason=f"symbol resolves to 0x{target:08X}"
                    )
                )
        elif (
            owner
            and owner == split_owner(expected_name)[0]
            and daodb.names_agree(name, actual) is False
        ):
            # A different member of this owner contradicts an unshared named target.
            # A different owner can be an inherited or folded implementation.
            details.append(
                result(
                    "fail",
                    **fields,
                    reason=f"symbol contradicts executable name {expected_name}",
                )
            )
        else:
            details.append(
                result(
                    "unverified",
                    **fields,
                    reason="no unique independent address for symbol",
                )
            )
    failures = sum(slot["status"] == "fail" for slot in details)
    unverified = sum(slot["status"] == "unverified" for slot in details)
    return result(
        "fail" if failures else "pass",
        slots=len(details),
        folded=folded,
        slot_checks=details,
        reason=f"slot count matches, {failures} contradictions, {unverified} unverified",
    )


def image_hits(pe, pattern, sections):
    """Aligned VAs in file-backed PE data, without assuming file offsets equal RVAs."""
    for name, rva, _, length, raw in pe.sections:
        if name not in sections:
            continue
        pos = raw
        while (pos := pe.data.find(pattern, pos, raw + length)) >= 0:
            va = pe.base + rva + pos - raw
            if va % 4 == 0:
                yield va
            pos += 1


def image_slots(pe, va):
    """VC8 stores consecutive code pointers after the locator pointer in .rdata."""
    slots = []
    while pe.section_of(va + 4 * len(slots)) == ".rdata":
        (target,) = struct.unpack("<I", pe.read(va + 4 * len(slots), 4))
        if pe.section_of(target) != ".text":
            break
        slots.append(dict(slot=len(slots), function=f"0x{target:08X}"))
    return slots


def image_tables(pe, typename):
    """Find x86 COLs by the full TypeDescriptor spelling, including template arguments."""
    tables = []
    for name in image_hits(pe, typename.encode("ascii") + b"\0", (".data", ".rdata")):
        td = name - 8
        for ref in image_hits(pe, struct.pack("<I", td), (".rdata",)):
            col = ImagePointer(pe, ref - 12)
            # Base class descriptors also point at the type. A complete object's
            # hierarchy starts with its own descriptor and its locator precedes a table.
            try:
                if (
                    col.words(0, 1) != (0,)
                    or col.ptr(16).ptr(12).ptr(0).ptr(0).address != td
                ):
                    continue
            except (ValueError, struct.error):
                continue
            for prefix in image_hits(pe, struct.pack("<I", col.address), (".rdata",)):
                va = prefix + 4
                slots = image_slots(pe, va)
                if slots:
                    table = dict(
                        address=f"0x{va:08X}", slots=slots, source="executable RTTI"
                    )
                    tables.append((va, table, col))
    return tables


def tables(obj, pe, classes, selected, rows, unindexed):
    bound = bindings(obj, pe, rows)
    names = defaultdict(set)
    for a, row in daodb.table().items():
        if row["kind"] == "function":
            names[normalized(row["name"])].add(a)
    expected = {int(t["address"], 16) for v in selected.values() for t in v["vftables"]}
    aliases = folded_destructors(obj, bound, names)
    # RTTI spelling preserves full template arguments, unlike the checker's small demangler.
    known = defaultdict(list)
    for entry in classes.values():
        for t in entry["vftables"]:
            va = int(t["address"], 16)
            try:
                col = ImagePointer(pe, va).ptr(-4)
                known[col.ptr(12).typename(), col.words(4, 1)[0]].append((va, t, col))
            except (ValueError, struct.error):
                continue  # a table without a readable locator cannot pass as an expected table
    vt, rt, seen = [], [], set()
    exe_bases, without_locator = set(), []
    indexed_types = {name for name, offset in known}
    discovered = {}
    for cls, (name, polymorphic) in unindexed.items():
        discovered[name] = image_tables(pe, name)
        expected.update(va for va, _, _ in discovered[name])
        if polymorphic and not discovered[name]:
            for checks in (vt, rt):
                checks.append(
                    result(
                        "fail",
                        class_name=cls,
                        reason=f"no executable vftable for polymorphic {name}",
                    )
                )
    for s in obj.symbols.values():
        if s["section"] <= 0 or not s["name"].startswith("??_7"):
            continue
        ptr = ObjectPointer(obj, s["section"], s["value"])
        item = dict(symbol=s["name"])
        if s["value"] < 4:
            # no RTTI locator in front of the table: the unit is built without RTTI (a // FLAGS: ... /GR- unit, e.g.
            # third-party FESL); the table cannot be located in the exe by name, so it is left unverified, not failed
            for checks in (vt, rt):
                checks.append(
                    result(
                        "unverified",
                        **item,
                        reason="no RTTI locator before the vftable (unit built /GR-)",
                    )
                )
            continue
        try:
            col = ptr.ptr(-4)
            key = col.ptr(12).typename(), col.words(4, 1)[0]
            opts = known[key]
            if not opts:
                if key[0] not in discovered:
                    discovered[key[0]] = image_tables(pe, key[0])
                candidates = discovered[key[0]]
                if (
                    not candidates
                    and key[0] not in indexed_types
                    and not bound.get(s["name"])
                ):
                    without_locator.append((item, key))
                    continue
                opts = [
                    entry for entry in candidates if entry[2].words(4, 1)[0] == key[1]
                ]
            if len(opts) > 1:
                opts = [x for x in opts if x[0] in bound.get(s["name"], set())]
            if len(opts) != 1:
                raise ValueError(f"cannot identify executable vftable for {key}")
            va, table, orig = opts[0]
            witnesses = bound.get(s["name"])
            if witnesses and witnesses != {va}:
                raise ValueError(
                    f"locator identifies {va:#x}, independent references give {sorted(map(hex, witnesses))}"
                )
            if va in seen:
                raise ValueError(f"duplicate object vftable for {va:#x}")
            seen.add(va)
            item["address"] = table["address"]
            if table.get("source"):
                item["source"] = table["source"]
        except (ValueError, struct.error) as exc:
            for checks in (vt, rt):
                checks.append(result("fail", **item, reason=str(exc)))
            continue
        try:
            if table.get("slots_known") is False:
                table = dict(table, slots=image_slots(pe, va))
            vt.append(dict(item, **check_slots(ptr, table, pe, bound, names, aliases)))
        except (ValueError, struct.error) as exc:
            vt.append(result("fail", **item, reason=str(exc)))
        try:
            count = check_rtti(col, orig)
            if va in expected:
                chd = orig.ptr(16)
                array = chd.ptr(12)
                exe_bases.update(
                    array.ptr(4 * i).ptr(0).typename()
                    for i in range(1, chd.words(8, 1)[0])
                )
            rt.append(
                result(
                    "pass",
                    **item,
                    descriptors=count,
                    reason="locator and base descriptors match",
                )
            )
        except (ValueError, struct.error) as exc:
            rt.append(result("fail", **item, reason=str(exc)))
    # The linker can discard a base's standalone table while retaining its type
    # descriptor in the derived hierarchy. Require that independent base evidence.
    for item, (name, offset) in without_locator:
        status = "unverified" if name in exe_bases else "fail"
        reason = f"no standalone executable vftable found for {name} at offset {offset}"
        if name in exe_bases:
            reason += " (base type confirmed in the selected class's executable RTTI)"
        for checks in (vt, rt):
            checks.append(result(status, **item, reason=reason))
    for va in sorted(expected - seen):
        for checks in (vt, rt):
            checks.append(
                result(
                    "fail",
                    address=hex(va),
                    reason="expected table was not emitted or identified",
                )
            )

    if not vt:
        return (
            result(
                "unverified", reason="no executable or emitted vftable for this class"
            ),
            result("unverified", reason="no vftable locator to compare"),
        )
    return table_summary(vt, "vftables"), table_summary(rt, "RTTI")


@lru_cache(maxsize=1)
def function_names():
    names = defaultdict(list)
    for address, row in daodb.table().items():
        if row["kind"] == "function":
            name = row["name"]
            head = name.split("(")[0]
            if head in ("operator_new", "operator new") and name != head:
                continue  # Only the address library's plain allocator has the one-size ABI.
            names[head].append(address)
    return names


def allocation_sizes(cls, pe):
    """The literal-size allocations whose returned pointer reaches this class's constructor, from alloc_index (the one
    allocation finder: it also finds those classcheck's earlier per-caller scan missed; 175 of 1281 classes)."""
    names = function_names()
    short = cls.rsplit("::", 1)[-1].split("<")[0]
    # an allocation that ends with another class's vftable is a derived object built on this constructor
    final, table = alloc_index.final_vftables(), daodb.table()
    own = {f"{cls}::vftable", f"{cls}::`vftable'"}
    out = {
        f"operator new at {call:#x} -> constructor at {ctor:#x}": size
        for call, size, ctor in alloc_index.constructor_allocations(
            names.get(f"{cls}::{short}", [])
        )
        if call not in final or (table.get(final[call]) or {}).get("name") in own
    }
    # and those that end with the class's own vftable (an inlined constructor)
    for vt in [a for a, r in vftables_named().items() if r in own]:
        for call, size, _ctor in alloc_index.allocations(vt):
            if not any(k.startswith(f"operator new at {call:#x} ") for k in out):
                out[f"operator new at {call:#x} -> vftable {vt:#x}"] = size
    return out


@lru_cache(1)
def vftables_named():
    """{address: name} of the address library's vftables."""
    return {
        a: r["name"]
        for a, r in daodb.table().items()
        if r["kind"] == "data"
        and (r["name"] or "").endswith(("::vftable", "::`vftable'"))
    }


def size_evidence(cls, pe, classes=None):
    evidence = {
        f"structs.csv ({r['size']}): {r['evidence']}": int(r["size"], 0)
        for r in daodb.structs().get(cls, [])
        if r["field"] == "sizeof"
    }
    evidence.update(allocation_sizes(cls, pe))
    if not hasattr(pe, "iterator_sizes"):
        pe.iterator_sizes = class_size.iterator_sizes(pe)
    evidence.update(pe.iterator_sizes.get(cls, {}))
    if not hasattr(pe, "matched_files"):
        pe.matched_files = {
            int(r["address"], 16): r
            for entry in (classes or {}).values()
            for r in entry.get("matched", [])
        }
    evidence.update(class_size.container_sizes(cls, pe, pe.matched_files))
    evidence.update(class_size.declared_strides(cls, pe))
    evidence.update(class_size.placement_sizes(cls, pe, function_names()))
    evidence.update(
        class_size.inlined_placement(
            cls, pe, (classes or {}).get(cls, {}), function_names(), pe.matched_files
        )
    )
    evidence.update(class_size.contained_sizes(cls, classes or {}, pe))
    return evidence


def size_probe(src, selected, pe, work, classes=None, rows=()):
    definitions = class_size.definitions(src, rows)
    lines = [f'#include "{src.as_posix()}"']
    entries = {}
    for i, cls in enumerate(selected):
        entries[cls] = dict(evidence=size_evidence(cls, pe, classes))
        lines.append(
            f'extern "C" unsigned dao_class_probe_{i}[] = {{sizeof({cls}), __is_polymorphic({cls})}};'
        )
        if not selected[cls]["vftables"]:
            # The hierarchy index can omit a table. Ask VC8 for the exact type descriptor.
            lines.append(f'extern "C" const void* dao_class_type_{i} = &typeid({cls});')
    probe = work / "size.cpp"
    probe.write_text("\n".join(lines) + "\n", encoding="utf-8")
    flags = re.search(
        r"^\s*//\s*FLAGS:\s*(/[^\r\n]+?)\s*$", src.read_text(encoding="utf-8"), re.M
    )
    rc, log, obj, _ = daocheck.compile_unit(
        probe, (flags[1] if flags else daocheck.DEFAULT_FLAGS).split(), work
    )
    evidence = {cls: item["evidence"] for cls, item in entries.items()}
    if rc:
        return result(
            "fail",
            reason="sizeof probe did not compile",
            diagnostic=log,
            classes=entries,
            evidence=evidence,
        ), {}
    obj = Coff(obj)
    unindexed = {}
    for i, (cls, item) in enumerate(entries.items()):
        sym = obj.defined(f"_dao_class_probe_{i}")
        actual, poly = ObjectPointer(obj, sym["section"], sym["value"]).words(0, 2)
        item["evidence"].update(
            class_size.matched_operations(cls, pe, definitions, actual)
        )
        sizes = set(item["evidence"].values())
        if not sizes:
            status, reason = "unverified", "no exact class-size evidence"
        elif sizes == {actual}:
            status, reason = "pass", f"sizeof {actual} agrees with the evidence"
        else:
            status, reason = (
                "fail",
                f"sizeof {actual} disagrees with size evidence {sorted(sizes)}",
            )
        if not selected[cls]["vftables"]:
            type_sym = obj.defined(f"_dao_class_type_{i}")
            try:
                name = (
                    ObjectPointer(obj, type_sym["section"], type_sym["value"])
                    .ptr(0)
                    .typename()
                )
            except ValueError:
                name = None  # the type descriptor's name is not readable in this object (cls-0204 Fesl::Allocator, 11:20)
            if name:
                unindexed[cls] = (name, bool(poly))
            else:
                item["type_name"] = (
                    "unreadable: its vftables and RTTI cannot be looked up in the exe by name (left unverified)"
                )
        item.update(actual=actual, status=status, reason=reason)
    statuses = {v["status"] for v in entries.values()}
    status = (
        "fail"
        if "fail" in statuses
        else "unverified"
        if "unverified" in statuses
        else "pass"
    )
    return result(
        status,
        classes=entries,
        evidence=evidence,
        reason=", ".join(f"{k}: {v['reason']}" for k, v in entries.items()),
    ), unindexed


def verify(source, cls=None, classes=None, *, pe=None, caller_refs=None):
    src = Path(source).resolve()
    entries = daocheck.ANNOT.findall(src.read_text(encoding="utf-8"))
    annotations = [int(a, 16) for a, _ in entries]
    # A named compiler helper can be emitted by an inherited vftable in this unit.
    # Its address can belong to the base (or a folded twin) in the executable.
    supplemental = {
        int(a, 16)
        for a, selector in entries
        if selector.startswith("[thunk]:") or class_generated.generated_name(selector)
    }
    if not annotations:
        raise ValueError("source contains no FUNCTION annotations")
    owners = {
        hierarchy.owner(a) for a in (set(annotations) - supplemental or annotations)
    }
    # an address the address library has not named has no owner yet: unknown, not another class (its bytes are still
    # compared like every annotation's); listed in the report
    unowned = sorted("0x%08X" % a for a in annotations if not hierarchy.owner(a))
    owners.discard("")
    owners.discard(None)
    if not owners and cls is None:
        raise ValueError("no annotation has a known owner class: pass --class-name")
    if cls is None:
        if len(owners) == 1:
            cls = next(iter(owners))
        else:
            families = {daodb.strip_templates(n) for n in owners}
            if len(families) != 1:
                raise ValueError("annotations belong to multiple classes")
            cls = next(iter(families))
    if classes is None:
        classes = (
            json.loads(hierarchy.OUT.read_text(encoding="utf-8"))
            if hierarchy.OUT.exists()
            else hierarchy.build()
        )
    selected = hierarchy.select(classes, cls)
    if not owners <= selected.keys():
        raise ValueError(
            f"annotations outside the requested class {cls}: {owners - selected.keys()}"
        )
    report = dict(class_name=cls, verified=False, unowned=unowned)
    for k in ("vftables", "rtti", "size", "generated"):
        report[k] = result("unverified", reason="no compiled object")
    temp = daodb.check_work(ROOT / "build/consolidate")
    temp.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=temp) as tmp:
        work = Path(tmp)
        run = subprocess.run(
            [
                sys.executable,
                "-B",
                str(ROOT / "tools/daocheck.py"),
                str(src),
                "--json",
                "--keep",
                str(work),
            ],
            capture_output=True,
            text=True,
            errors="replace",
            check=False,
        )
        compiled = run.returncode != 2 and (work / "unit.obj").exists()
        report["compile"] = result(
            "pass" if compiled else "fail",
            reason="compiled object produced"
            if compiled
            else "compilation failed (see diagnostic)",
        )
        log = (run.stdout + run.stderr).strip()
        start = re.search(r"(?m)^\[", run.stdout)
        rows = json.loads(run.stdout[start.start() :]) if start else []
        # Learned references are shared by every result. Keep the per-function report compact.
        for row in rows:
            row.pop("learned", None)
        found = [int(r["address"], 16) for r in rows]
        ok = (
            run.returncode == 0
            and Counter(found) == Counter(annotations)
            and len(set(found)) == len(found)
        )
        ok = ok and len({r["symbol"] for r in rows}) == len(rows)
        owner_errors = []
        for row in rows:
            owner = split_owner(row["name"].removeprefix("[thunk]:"))[0]
            expected = hierarchy.owner(int(row["address"], 16))
            if not expected and daodb.strip_templates(owner) == daodb.strip_templates(
                cls
            ):
                continue  # unnamed in the library (no owner): a member of this class is accepted; its bytes are still compared
            if int(row["address"], 16) not in supplemental and daodb.strip_templates(
                owner
            ) != daodb.strip_templates(expected):
                owner_errors.append(
                    f"{row['address']}: {row['symbol']} belongs to {owner}, expected {expected}"
                )
        ok = ok and not owner_errors
        reason = (
            "all annotated functions match"
            if ok
            else "no compiled object"
            if not compiled
            else "function comparison, annotation mapping or ownership failed"
        )
        report["functions"] = result(
            "pass" if ok else "fail" if compiled else "unverified",
            reason=reason,
            total=len(annotations),
            matched=sum(r["match"] for r in rows),
            owner_errors=owner_errors,
            results=rows,
        )
        if not start or start.start():
            report["diagnostic"] = (
                log if not start else run.stdout[: start.start()].strip()
            )
        if compiled:
            obj = Coff(work / "unit.obj")
            pe = pe or Pe(daodb.EXE)
            procs = daocheck.listing_procs(work / "unit.asm", src)
            report["size"], unindexed = size_probe(
                src, selected, pe, work, classes, rows
            )
            report["vftables"], report["rtti"] = tables(
                obj, pe, classes, selected, rows, unindexed
            )
            # Supplemental annotations must not serve as independent proof of themselves.
            roots = [r for r in rows if int(r["address"], 16) not in supplemental]
            generated = class_generated.inspect(
                obj,
                pe,
                selected,
                roots,
                procs,
                report["vftables"],
                report["rtti"],
                caller_refs,
            )
            report["generated"] = generated
            proven = {
                (int(r["address"], 16), r["symbol"])
                for r in generated["results"]
                if r["status"] == "pass"
            }
            for row in rows:
                address = int(row["address"], 16)
                if address in supplemental and (address, row["symbol"]) not in proven:
                    # Preserve same-owner named annotations already verified by daocheck.
                    expected = hierarchy.owner(address)
                    owner = split_owner(row["name"].removeprefix("[thunk]:"))[0]
                    if expected not in selected or daodb.strip_templates(
                        owner
                    ) != daodb.strip_templates(expected):
                        owner_errors.append(
                            f"{row['address']}: no independent generated-function witness in {cls}"
                        )
                        report["functions"].update(
                            status="fail",
                            reason="generated annotation ownership failed",
                        )
    report["verified"] = report["compile"]["status"] == report["functions"][
        "status"
    ] == "pass" and all(
        report[k]["status"] in ("pass", "unverified")
        for k in ("vftables", "rtti", "size")
    )
    report.update(byte_similarity(report, source))
    return report


def byte_similarity(report, source):
    """How much of the class's machine code is the game's, byte for byte: bytes_total is the original size of every
    annotated function in the source, bytes_differing what does not match (all of it when the class does not
    compile), similarity = 100 * (total - differing) / total. The one progress measure (the user, 2026-11-23)."""
    import re

    results = {
        int(str(r["address"]), 16): r
        for r in report["functions"].get("results") or []
        if str(r.get("address", "")).lower().startswith("0x")
    }
    text = Path(source).read_text(encoding="utf-8", errors="replace")
    annotated = [
        int(a, 16) for a in re.findall(r"//\s*FUNCTION:\s*(0x[0-9A-Fa-f]+)", text)
    ]
    total = differing = 0
    for a in dict.fromkeys(annotated):
        r = results.get(a)
        size = (r or {}).get("original_size") or daodb.extent(a) or 0
        total += size
        if report["compile"]["status"] == "fail" or not r:
            differing += size
        elif not r.get("match"):
            differing += min(size, r.get("byte_diffs") or size)
    return {
        "bytes_total": total,
        "bytes_differing": differing,
        "similarity": round(100.0 * (total - differing) / total, 2) if total else 0.0,
    }


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("source", type=Path)
    ap.add_argument("--json", action="store_true")
    ap.add_argument(
        "--class-name", help="check this qualified class or primary template family"
    )
    args = ap.parse_args()
    try:
        report = verify(args.source, args.class_name)
    except (OSError, ValueError, KeyError, struct.error) as exc:
        report = dict(verified=False, diagnostic=str(exc))
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        for k, v in report.items():
            if k == "generated":
                print("generated", v["status"], v.get("counts", {}))
                for row in v.get("results", []):
                    print(
                        " ",
                        row.get("address", "?"),
                        row.get("symbol", row["kind"]),
                        row["status"],
                        row.get("reason") or ", ".join(row.get("errors", [])),
                    )
            elif k != "functions":
                print(k, v)
            else:
                print(
                    f"functions {v['status']} ({v['matched']}/{v['total']}): {v['reason']}"
                )
                for row in v["results"]:
                    if not row["match"]:
                        print(
                            row["address"],
                            row["errors"],
                            "byte differences",
                            row["byte_diffs"],
                        )
    return 0 if report["verified"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
