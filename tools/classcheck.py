"""Verify annotated machine code, COFF vftables, MSVC x86 RTTI and object size."""
import argparse
import csv
import json
import re
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

import daocheck
import daodb
import hierarchy
from classview import split_owner
from coff import Coff, DIR32, REL32, Pe

ROOT = daodb.REPO


def result(status, **details):
    return dict(status=status, **details)


class ObjectPointer:
    """An address inside a COFF section. Follow only actual absolute relocations."""
    def __init__(self, obj, section, offset):
        self.obj = obj
        self.section = obj.sections[section]
        self.offset = offset

    def words(self, off, count):
        return struct.unpack_from("<" + "I" * count, self.section["data"], self.offset + off)

    def target(self, off):
        pos = self.offset + off
        refs = [i for o, i, kind in self.section["relocs"] if o == pos and kind == DIR32]
        if len(refs) != 1:
            raise ValueError(f"expected one DIR32 relocation at section offset {pos:#x}")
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
        return struct.unpack("<" + "I" * count, self.pe.read(self.address + off, 4 * count))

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
            lb, rb = la.ptr(4*i), ra.ptr(4*i)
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
            if kind != REL32 or not 0 <= delta <= row["size"] - 4:
                continue
            target = obj.symbols[i]["name"]
            add, = struct.unpack_from("<i", sec["data"], off)
            disp, = struct.unpack("<i", pe.read(addr + delta, 4))
            bound[target].add((addr + delta + 4 + disp - add) & 0xffffffff)
    return bound


def normalized(name):
    return name.replace(chr(96), "").replace("'", "").split("(")[0]


def folded_destructors(obj, bound, names):
    """Index identical deleting-destructor COMDATs, including every relocation target."""
    groups = defaultdict(list)
    for s in obj.symbols.values():
        if not s["name"].startswith(("??_G", "??_E")) or s["section"] <= 0 or s["value"]:
            continue
        sec = obj.sections[s["section"]]
        if not sec["flags"] & 0x1000 or not sec["flags"] & 0x20:
            continue
        relocs = tuple((off, kind, obj.symbols[i]["name"]) for off, i, kind in sec["relocs"])
        # Local labels of different COMDATs can carry the same spelling.
        if any(obj.symbols[i]["storage"] != 2 for _, i, _ in sec["relocs"]):
            continue
        groups[sec["data"], relocs].append(s["name"])
    aliases = {}
    for group in groups.values():
        resolved = {s: bound.get(s) or names.get(normalized(daodb.demangle(s) or s), set()) for s in group}
        targets = set().union(*resolved.values())
        if len(targets) == 1:
            for name in group:
                if not resolved[name]:
                    aliases[name] = (next(iter(targets)), next(s for s in group if resolved[s]))
    return aliases


def check_slots(ptr, table, pe, bound, names, aliases):
    size = len(ptr.section["data"]) - ptr.offset
    same(size, len(table["slots"]) * 4, "vftable size in bytes")
    folded = {}
    for i, slot in enumerate(table["slots"]):
        same(slot["slot"], i, "store slot index")
        sym, add = ptr.target(i * 4)
        name = sym["name"]
        targets = bound.get(name) or names.get(normalized(daodb.demangle(name) or name), set())
        if not targets and name in aliases:
            address, twin = aliases[name]
            targets = {address}
            folded[name] = twin
        if len(targets) != 1:
            raise ValueError(f"slot {i}: no unique independent address for {name}")
        address = int(table["address"], 16) + i * 4
        actual, = struct.unpack("<I", pe.read(address, 4))
        same(int(slot["function"], 16), actual, f"stored slot {i} vs image")
        same(f"0x{next(iter(targets)) + add:08X}", f"0x{actual:08X}", f"slot {i} {name}")
    return folded


def tables(obj, pe, classes, selected, rows):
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
    for s in obj.symbols.values():
        if s["section"] <= 0 or not s["name"].startswith("??_7"):
            continue
        ptr = ObjectPointer(obj, s["section"], s["value"])
        item = dict(symbol=s["name"])
        try:
            col = ptr.ptr(-4)
            key = col.ptr(12).typename(), col.words(4, 1)[0]
            opts = known[key]
            if len(opts) > 1:
                opts = [x for x in opts if x[0] in bound.get(s["name"], set())]
            if len(opts) != 1:
                raise ValueError(f"cannot identify executable vftable for {key}")
            va, table, orig = opts[0]
            if va in seen:
                raise ValueError(f"duplicate object vftable for {va:#x}")
            seen.add(va)
            item["address"] = table["address"]
        except (ValueError, struct.error) as exc:
            for checks in (vt, rt):
                checks.append(result("fail", **item, error=str(exc)))
            continue
        try:
            folded = check_slots(ptr, table, pe, bound, names, aliases)
            vt.append(result("pass", **item, slots=len(table["slots"]), folded=folded))
        except (ValueError, struct.error) as exc:
            vt.append(result("fail", **item, error=str(exc)))
        try:
            rt.append(result("pass", **item, descriptors=check_rtti(col, orig)))
        except (ValueError, struct.error) as exc:
            rt.append(result("fail", **item, error=str(exc)))
    for va in sorted(expected - seen):
        for checks in (vt, rt):
            checks.append(result("fail", address=hex(va), error="expected table was not emitted or identified"))

    def summary(checks):
        if not checks:
            return result("n/a", reason="no executable or emitted vftable for this class")
        return result("pass" if all(x["status"] == "pass" for x in checks) else "fail", tables=checks)
    return summary(vt), summary(rt)


def allocation_sizes(cls, pe):
    """Recognize a literal-size allocation whose returned pointer reaches this constructor."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    from capstone.x86 import X86_OP_IMM, X86_OP_REG

    table = daodb.table()
    news = {a for a, t in table.items() if t["name"] in ("operator_new", "operator new")}
    short = cls.rsplit("::", 1)[-1].split("<")[0]
    ctors = {a for a, t in table.items() if t["name"].split("(")[0] == f"{cls}::{short}"}
    callers = {int(c["address"], 16) for a in ctors for c in (daodb.facts(a) or {}).get("callers", [])}
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    found = {}
    for a in callers:
        size = daodb.extent(a)
        if not size:
            continue
        ins = list(md.disasm(pe.read(a, size), a))
        targets = {op.imm for x in ins if x.mnemonic.startswith("j") for op in x.operands if op.type == X86_OP_IMM}
        for i, x in enumerate(ins[1:], 1):
            if (x.mnemonic != "call" or x.operands[0].type != X86_OP_IMM or x.operands[0].imm not in news
                    or ins[i-1].mnemonic != "push" or ins[i-1].operands[0].type != X86_OP_IMM):
                continue
            n = ins[i-1].operands[0].imm
            aliases = {"eax"}
            for y in ins[i+1:i+33]:
                if y.address in targets or y.mnemonic in ("jmp", "ret"):
                    break
                if y.mnemonic == "call":
                    if y.operands[0].type == X86_OP_IMM and y.operands[0].imm in ctors and "ecx" in aliases:
                        found[f"operator new at {x.address:#x} -> constructor at {y.address:#x}"] = n
                    break
                copy = (y.mnemonic == "mov" and all(op.type == X86_OP_REG and op.size == 4 for op in y.operands)
                        and y.reg_name(y.operands[1].reg) in aliases)
                for reg in y.regs_access()[1]:
                    name = y.reg_name(reg)
                    if re.fullmatch("[abcd][lhx]", name):
                        name = "e" + name[0] + "x"
                    elif name in ("di", "si", "bp", "sp"):
                        name = "e" + name
                    aliases.discard(name)
                if copy:
                    aliases.add(y.reg_name(y.operands[0].reg))
                if not aliases:
                    break
    return found


def size_evidence(cls, pe):
    strong = {f"structs.csv: {r['evidence']}": int(r["size"], 0)
              for r in daodb.structs().get(cls, []) if r["field"] == "sizeof"}
    strong.update(allocation_sizes(cls, pe))
    with (ROOT / "dev/proven-class-sizes.tsv").open(encoding="utf-8") as f:
        row = next((r for r in csv.DictReader(f, delimiter="\t") if r["class"] == cls), None)
    if strong:
        return strong, row
    if row and not row["other_sizes"]:
        return {"proven-class-sizes.tsv": int(row["sizeof"])}, row
    return {}, row


def size_probe(src, selected, pe, work):
    lines = [f'#include "{src.as_posix()}"']
    entries = {}
    for i, cls in enumerate(selected):
        evidence, observations = size_evidence(cls, pe)
        entries[cls] = dict(evidence=evidence, observations=observations)
        lines.append(f'extern "C" unsigned dao_class_probe_{i}[] = {{sizeof({cls}), __is_polymorphic({cls})}};')
    probe = work / "size.cpp"
    probe.write_text("\n".join(lines) + "\n", encoding="utf-8")
    rc, log, obj, _ = daocheck.compile_unit(probe, daocheck.DEFAULT_FLAGS.split(), work)
    if rc:
        return result("fail", diagnostic=log, classes=entries), []
    obj = Coff(obj)
    missing = []
    for i, (cls, item) in enumerate(entries.items()):
        sym = obj.defined(f"_dao_class_probe_{i}")
        actual, poly = ObjectPointer(obj, sym["section"], sym["value"]).words(0, 2)
        sizes = set(item["evidence"].values())
        status = "pass" if sizes == {actual} else "fail"
        if not sizes and not item["observations"]:
            status = "n/a"
        if poly and not selected[cls]["vftables"]:
            missing.append(cls)
        item.update(actual=actual, status=status)
    statuses = {v["status"] for v in entries.values()}
    return result("fail" if "fail" in statuses else "pass" if "pass" in statuses else "n/a", classes=entries), missing


def verify(source, cls=None, classes=None):
    src = Path(source).resolve()
    annotations = [int(a, 16) for a, _ in daocheck.ANNOT.findall(src.read_text(encoding="utf-8"))]
    if not annotations:
        raise ValueError("source contains no FUNCTION annotations")
    owners = {hierarchy.owner(a) for a in annotations}
    if cls is None:
        if len(owners) == 1:
            cls = next(iter(owners))
        else:
            families = {daodb.strip_templates(n) for n in owners}
            if len(families) != 1:
                raise ValueError("annotations belong to multiple classes")
            cls = next(iter(families))
    if classes is None:
        classes = json.loads(hierarchy.OUT.read_text(encoding="utf-8")) if hierarchy.OUT.exists() else hierarchy.build()
    selected = hierarchy.select(classes, cls)
    if not owners <= selected.keys():
        raise ValueError(f"annotations outside the requested class {cls}: {owners - selected.keys()}")
    report = dict(class_name=cls, verified=False)
    for k in ("vftables", "rtti", "size"):
        report[k] = result("blocked", reason="no compiled object")
    temp = ROOT / "build/consolidate"
    temp.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=temp) as tmp:
        work = Path(tmp)
        run = subprocess.run([sys.executable, "-B", str(ROOT / "tools/daocheck.py"), str(src), "--json",
                              "--keep", str(work)], capture_output=True, text=True, errors="replace")
        compiled = run.returncode != 2 and (work / "unit.obj").exists()
        report["compile"] = result("pass" if compiled else "fail")
        log = (run.stdout + run.stderr).strip()
        start = re.search(r"(?m)^\[", run.stdout)
        rows = json.loads(run.stdout[start.start():]) if start else []
        # Learned references are shared by every result. Keep the per-function report compact.
        for row in rows:
            row.pop("learned", None)
        found = [int(r["address"], 16) for r in rows]
        ok = run.returncode == 0 and Counter(found) == Counter(annotations) and len(set(found)) == len(found)
        ok = ok and len({r["symbol"] for r in rows}) == len(rows)
        owner_errors = []
        for row in rows:
            owner = split_owner(row["name"])[0]
            expected = hierarchy.owner(int(row["address"], 16))
            if daodb.strip_templates(owner) != daodb.strip_templates(expected):
                owner_errors.append(f"{row['address']}: {row['symbol']} belongs to {owner}, expected {expected}")
        ok = ok and not owner_errors
        report["functions"] = result("pass" if ok else "fail" if compiled else "blocked",
                                     total=len(annotations), matched=sum(r["match"] for r in rows),
                                     owner_errors=owner_errors, results=rows)
        if not start or start.start():
            report["diagnostic"] = log if not start else run.stdout[:start.start()].strip()
        if compiled:
            obj, pe = Coff(work / "unit.obj"), Pe(daodb.EXE)
            report["vftables"], report["rtti"] = tables(obj, pe, classes, selected, rows)
            report["size"], missing = size_probe(src, selected, pe, work)
            if missing:
                for k in ("vftables", "rtti"):
                    report[k].update(status="fail", missing_executable_records=missing)
    report["verified"] = all(report[k]["status"] in ("pass", "n/a")
                             for k in ("compile", "functions", "vftables", "rtti", "size"))
    return report


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("source", type=Path)
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()
    try:
        report = verify(args.source)
    except (OSError, ValueError, KeyError, struct.error) as exc:
        report = dict(verified=False, diagnostic=str(exc))
    if args.json:
        print(json.dumps(report, indent=2))
    else:
        for k, v in report.items():
            if k != "functions":
                print(k, v)
            else:
                print(f"functions {v['status']} ({v['matched']}/{v['total']})")
                for row in v["results"]:
                    if not row["match"]:
                        print(row["address"], row["errors"], "byte differences", row["byte_diffs"])
    return 0 if report["verified"] else 1


if __name__ == "__main__":
    raise SystemExit(main())

