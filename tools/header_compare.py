"""Compare executable witnesses with the current compiler's measurements."""

from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from functools import lru_cache, partial
import json
import hashlib
from datetime import datetime, timezone
import os
from pathlib import Path
import re
from tempfile import TemporaryDirectory
import time

import class_size
import classview
import daodb
import header_measure
from header_cv import normalized
from header_gen import ROOT, SCALAR, WORDS, Evidence, Model, arguments, family
from header_measure import analyze, declaration_fragments


def fact(kind, key, value, evidence, reason="", **extra):
    return dict(
        kind=kind, key=key, value=value, evidence=evidence, reason=reason, **extra
    )


@lru_cache(None)
def folded(addr):
    return daodb.foldable(addr)


@lru_cache(None)
def dynarray_fields(e):
    model = Model("ECBase::ECDynArray")
    for owner in e.owners[model.name]:
        e.facts_for(owner, model)
    return [f for f in e.csv_fields(model) if f.typ == "T*"]


def exe_facts(e, name, identities):
    model = Model(name)
    interpreted = e.facts_for(name, model)
    csv = list(e.csv_fields(model))
    if family(name) == "ECBase::ECDynArray":
        csv.extend(dynarray_fields(e))
    special = list(e.member_witnesses(model))
    sizes = dict(e.sizes(name))
    if family(name) == "ECBase::ECDynArray" and e.array_extent():
        sizes[
            "CCArea +0x338/+0x348/+0x358 at 0x687cf9/0x687ca5/0x687ccd; ctor store 0x5e3d33"
        ] = 16
    accesses = model.accesses
    if (
        name in ("SmartData::InternalStorage<int>", "SmartData::InternalStorage<bool>")
        and e.internal_storage()
    ):
        from header_gen import Field

        boolean = name.endswith("<bool>")
        special.append(
            Field(
                0,
                1 if boolean else 4,
                "bool" if boolean else "int",
                "value",
                "ctor",
                ("0x47819e byte" if boolean else "0x40351e dword")
                + " ctor store at RTTI base +0xc",
                95,
            )
        )
    bounds = e.base_bounds.get(name, {})
    if bounds and accesses:
        last = (
            max(off + w for off, w, *_ in accesses if w)
            if any(a[1] for a in accesses)
            else 0
        )
        align = (
            16
            if any(
                a[0] % 16 == 0
                and a[1] == 16
                and a[5].startswith(("movaps ", "movdqa "))
                for a in accesses
            )
            else 1
        )
        if last and (last + align - 1) // align * align == min(bounds.values()):
            edge = next(a for a in accesses if a[0] + a[1] == last)
            bound = min(bounds, key=bounds.get)
            sizes[f"{edge[4]} {edge[5]}; extent {last}, alignment {align}; {bound}"] = (
                min(bounds.values())
            )
    facts = []
    if name in identities:
        facts.append(fact("class identity", "", name, identities[name]))
    if not facts and name in e.records and e.records[name].get("vftables"):
        facts.append(
            fact(
                "class identity",
                "",
                name,
                [t["address"] + " RTTI vftable" for t in e.records[name]["vftables"]],
            )
        )
    if sizes:
        values = sorted(set(sizes.values()))
        facts.append(
            fact(
                "size",
                "",
                values[0] if len(values) == 1 else values,
                sizes,
                "Independent size witnesses disagree" if len(values) > 1 else "",
            )
        )
    strides = {site: v for site, v in sizes.items() if "stride" in site}
    if strides:
        stride_values = sorted(set(strides.values()))
        facts.append(
            fact(
                "element stride",
                "complete object",
                stride_values[0] if len(stride_values) == 1 else stride_values,
                strides,
                "Conflicting element strides" if len(stride_values) > 1 else "",
            )
        )
    record = e.records.get(name, {})
    tables = record.get("vftables", [])
    for b in record.get("bases", []):
        if b.get("direct"):
            ref = [t["address"] for t in tables]
            facts.append(
                fact(
                    "base offset",
                    b["class"],
                    b["offset"],
                    {"RTTI vftables": ref, "base": b},
                    "Virtual displacement requires a vbtable"
                    if b.get("virtual")
                    else "",
                )
            )
    for t in tables:
        off, addr = t["offset"], int(t["address"], 16)
        facts.append(
            fact("vftable slots", str(off), len(t["slots"]), {"vftable": t["address"]})
        )
        for s in t["slots"]:
            at = addr + 4 * s["slot"]
            target = int.from_bytes(e.pe.read(at, 4), "little")
            label = e.names.get(target)
            reason = ""
            if target != int(s["function"], 16):
                reason = "Image pointer disagrees with census"
            elif folded(target) or not label or label.startswith(("Stub::", "FUN_")):
                reason = "Folded or unnamed target has no unique source method"
            facts.append(
                fact(
                    "vftable slot",
                    f"{off}:{s['slot']}",
                    label or hex(target),
                    dict(
                        vftable=t["address"],
                        address=hex(at),
                        target=hex(target),
                        name=label,
                    ),
                    reason,
                )
            )
    byoff = defaultdict(list)
    for a in accesses:
        if a[1] and a[0] not in {t["offset"] for t in tables}:
            byoff[a[0]].append(a)
    strong = defaultdict(list)
    for f in [*csv, *special]:
        strong[f.off].append(f)
    # Bounds/ctor witnesses are at subobject starts, unlike accesses to their first scalar.
    for f in interpreted:
        if (
            f.rank >= 85
            and f.width
            and not f.why.endswith("vftable store")
            and f.off not in {b["offset"] for b in record.get("bases", [])}
            and not f.typ.startswith(("std::vector<", "ECBase::ECDynArray<"))
        ):
            strong[f.off].append(f)
    for off in sorted(byoff.keys() | strong.keys()):
        events = byoff[off]
        proved = strong[off]
        names = sorted(
            {f.name for f in proved if f.name and "proven by DAODecomp" not in f.why}
        )
        wit = sorted(
            {f.why for f in proved}
            | {f"{a[4]} {a[5]} (function {a[6]})" for a in events}
        )
        widths = sorted({f.width for f in proved} if proved else {a[1] for a in events})
        if not widths:
            continue
        types = {f.typ for f in proved} or {a[2] for a in events if a[2]}
        sites = {a[4] for a in events}
        scalar_conflict = bool(
            proved
            and all(
                f.typ.endswith("*")
                or f.typ
                in (
                    "int",
                    "unsigned int",
                    "unsigned short",
                    "unsigned char",
                    "bool",
                    "float",
                    "double",
                )
                for f in proved
            )
            and any(a[1] not in widths for a in events)
        )
        weak = (
            "Conflicting widths at the same displacement"
            if len(widths) > 1 or scalar_conflict
            else "Conflicting field interpretations"
            if len(types) > 1
            else "A single operand does not establish a field boundary"
            if not proved and len(sites) < 2
            else ""
        )
        if (
            not weak
            and len(sites) == 1
            and proved
            and all(f.origin == "structs.csv" for f in proved)
            and all(f.typ != "T*" for f in proved)
            and not any(a[2] for a in events)
        ):
            weak = "One scalar instruction corroborates the displacement but cannot establish the declared field"
        if family(name) == "ECBase::ECDynArray" and off >= 16:
            weak = "Access exceeds the independently bounded array subobject"
        extra = dict(offset=off, names=names)
        facts.append(fact("field offset", str(off), off, wit, weak, **extra))
        facts.append(
            fact(
                "field width",
                str(off),
                widths[0] if len(widths) == 1 else widths,
                wit,
                weak,
                typed=bool(types),
                **extra,
            )
        )
        known_types = {f.typ for f in proved} or {a[2] for a in events if a[2]}
        if len(known_types) == 1 and not weak:
            typ = next(iter(known_types))
            if typ in ("float", "double", "bool") or typ.endswith("*"):
                facts.append(
                    fact("field type", str(off), typ, wit, offset=off, names=names)
                )
        signs = {
            "signed" if a[5].sign else "unsigned"
            for a in events
            if getattr(a[5], "sign", None) is not None
        }
        signed_rows = {
            f.typ
            for f in csv
            if f.typ
            in (
                "int",
                "unsigned int",
                "unsigned short",
                "unsigned char",
                "short",
                "signed char",
            )
        }
        if signs:
            sign = next(iter(signs)) if len(signs) == 1 else sorted(signs)
            matches = len(signs) == 1 and any(
                ("unsigned" if t.startswith("unsigned ") else "signed") == sign
                for t in signed_rows
            )
            reason = weak or (
                "Mixed sign and zero extension"
                if len(signs) > 1
                else ""
                if matches
                else "Extension shows the use of the value; declared signedness is unconfirmed"
            )
            facts.append(fact("field signedness", str(off), sign, wit, reason, **extra))
    if name == "Gff4::Template":
        code = class_size.body(e.pe, 0x4DC150)
        ops = {at: (op, args) for at, op, args in code}
        i = next((i for i, row in enumerate(code) if row[0] == 0x4DC1A1), None)
        if i is not None and all(
            ops.get(at) == inst
            for at, inst in (
                (0x4DC17D, ("lea", "esi, [edi + 0x10]")),
                (0x4DC18C, ("mov", "eax, dword ptr [esi + 4]")),
                (0x4DC19E, ("mov", "ecx, dword ptr [esi + 8]")),
                (0x4DC1A1, ("sub", "ecx, eax")),
            )
        ):
            stride = class_size.count_divisor(code, i + 1, "ecx")
            if stride:
                facts.append(
                    fact(
                        "element stride",
                        "16",
                        stride,
                        [
                            f"{at:#x} {op} {args}"
                            for at, op, args in code
                            if at == 0x4DC17D or 0x4DC18C <= at <= 0x4DC1B3
                        ],
                        offset=16,
                        names=[],
                    )
                )
    facts.extend(
        fact(
            "element stride",
            str(f.off),
            4,
            [f.why],
            offset=f.off,
            names=[f.name],
        )
        for f in special
        if f.typ.startswith("std::vector<") and f.typ.endswith("*>")
    )
    return facts


def census(e, selected):
    identities = defaultdict(list)
    for addr, row in daodb.table().items():
        name = row["name"]
        if name.endswith("::typeinfo") and name[:-10] in e.rtti:
            if e.pe.read(addr + 8, 4) in (b".?AV", b".?AU"):
                identities[name[:-10]].append(f"{addr:#x} RTTI type descriptor")
    names = (
        e.rtti
        | e.structs.keys()
        | e.methods.keys()
        | e.strides.keys()
        | class_size.container_methods().keys()
    )
    if e.owners.get("ECBase::ECDynArray"):
        names.add("ECBase::ECDynArray")
    spellings = {canonical(v) for v in selected} if selected else set()

    def accept(n):
        return selected is None or canonical(n) in spellings or family(n) in spellings

    result = {}
    namespaces = {"std", "stdext", "Stub", "?"}
    for name in sorted(
        n
        for n in names
        if n
        and accept(n)
        and (
            n in e.rtti
            or n not in namespaces
            and n not in WORDS
            and n not in SCALAR
            and not n.endswith(("*", "&"))
        )
    ):
        fs = exe_facts(e, name, identities)
        if not fs and name in e.methods:
            for addr, method in e.methods[name]:
                if (
                    method == family(name).rsplit("::", 1)[-1]
                    or "__thiscall"
                    in ((daodb.facts(addr) or {}).get("decompile") or "").partition(
                        "{"
                    )[0]
                ):
                    fs.append(
                        fact(
                            "class identity", "", name, [f"{addr:#x} {name}::{method}"]
                        )
                    )
                    break
        if fs or name in e.rtti or name in e.structs:
            result[name] = fs
    return result


class Measurements:
    def __init__(self):
        self.layouts = defaultdict(dict)
        self.sites = defaultdict(set)
        self.impact = defaultdict(set)
        self.attempts = Counter()
        self.sources = {}
        self.examples = {}
        self.errors = defaultdict(set)

    def add(self, result, mode):
        unit = result["unit"]
        self.attempts[mode] += 1
        if mode == "unit":
            self.sources[unit] = result["error"]
            for dep in result["deps"]:
                self.impact[dep].add(unit)
        for n, p, line in result["definitions"]:
            self.sites[n].add((p, line))
            if result["error"]:
                self.errors[p, line].add(result["error"])
            else:
                self.examples.setdefault((n, p, line), (unit, result.get("fragment")))
        for layout in result["layouts"]:
            n = normalized(layout["name"])
            site = layout["file"], layout["line"]
            if mode == "header probe" and any(
                (v["file"], v["line"]) == site for v in self.layouts[n].values()
            ):
                continue
            key = json.dumps(layout, sort_keys=True, separators=(",", ":"))
            if key not in self.layouts[n]:
                self.layouts[n][key] = dict(layout, unit=unit, mode=mode)

    def dependents(self, path):
        return len(self.impact.get(path, ())) if path else 0


def collect(e, facts, selected, jobs, work, repo=ROOT):
    wanted = {header_measure.declaration_name(n) for n in facts}
    if selected:
        wanted.update(family(n) for n in selected)
    measured = Measurements()
    paths = sorted(
        p.relative_to(repo).as_posix() for p in (repo / "src").rglob("*.cpp")
    )
    # A subset run may name the units that can see the selected classes (DAO_COMPARE_UNITS: a file of src paths);
    # the other units can't contain those declarations, so compiling them only costs time.
    only = os.environ.get("DAO_COMPARE_UNITS")
    if only and selected:
        keep = {
            line.strip().replace("\\", "/")
            for line in open(only, encoding="utf-8")
            if line.strip()
        }
        paths = [p for p in paths if p in keep]
    # The unit pass in worker processes: each unit's CodeView and layout parsing is Python work, and threads in one
    # interpreter serialise it on the GIL (28 compile jobs kept the CPU at 21-43%). DAO_COMPARE_THREADS=1 keeps threads.
    if os.environ.get("DAO_COMPARE_THREADS") or jobs == 1:
        unit_pool = ThreadPoolExecutor(max_workers=jobs)
    else:
        unit_pool = ProcessPoolExecutor(max_workers=jobs)
    with unit_pool as upool:
        for r in upool.map(
            partial(analyze, wanted=wanted, work_root=work, repo=repo),
            paths,
            chunksize=8,
        ):
            measured.add(r, "unit")
    with ThreadPoolExecutor(max_workers=jobs) as pool:

        def check(unit):
            return analyze(unit, wanted, work, repo=repo)

        print(
            f"VC8 checked {len(paths)} source units; probing declarations in failed units",
            flush=True,
        )

        def fragments():
            for unit, error in measured.sources.items():
                if error and any(
                    unit in measured.impact.get(p, ()) for p in subject_paths
                ):
                    for fragment in declaration_fragments(unit, wanted, repo):
                        yield unit, fragment

        subject_paths = {p for sites in measured.sites.values() for p, _ in sites}

        def check_fragment(pair):
            r = analyze(pair[0], wanted, work, fragment=pair[1], repo=repo)
            r["fragment"] = pair[1]
            return r

        for r in pool.map(check_fragment, fragments()):
            measured.add(r, "declaration prefix")
        print(
            f"Checked {measured.attempts['declaration prefix']:,} declaration sections",
            flush=True,
        )
        # Only probe headers standalone where the real-unit pass left an uncovered definition.
        seen = {
            (header_measure.declaration_name(n), v["file"], v["line"])
            for n, vs in measured.layouts.items()
            for v in vs.values()
        }
        headers = []
        for p in header_measure.project_headers(repo):
            source = p.read_text(encoding="utf8", errors="replace")
            rel = p.relative_to(repo).as_posix()
            if any(
                name in wanted
                and (name, rel, source.count("\n", 0, lo) + 1) not in seen
                for name, lo, _ in header_measure.header_spans.class_spans(
                    source, header_measure.OPEN
                )
            ):
                headers.append(rel)
        for r in pool.map(check, headers):
            measured.add(r, "header probe")
        # Force uninstantiated concrete types in a context that actually supplied the primary.
        # One ill-spelled or ill-formed specialization must not suppress the remaining batch.
        instances = defaultdict(list)
        for name in facts:
            if "<" in name and name.endswith(">") and "?" not in name:
                instances[family(name)].append(name)
        missing = defaultdict(set)
        for n, names in instances.items():
            for p, line in sorted(measured.sites[n]):
                ctx = measured.examples.get((n, p, line))
                if not ctx:
                    continue
                if p.endswith(".cpp") and (n, p, line) in seen:
                    continue
                # Do not instantiate a template in a TU which declares a non-template copy.
                source = (
                    (repo / p).read_text(encoding="utf8", errors="replace").splitlines()
                )
                head = "\n".join(source[max(0, line - 12) : line])
                if not re.search(
                    r"template\s*<[^;{}]*>\s*(?:class|struct)\s+(?:__declspec\([^)]*\)\s*)?"
                    + re.escape(n.rsplit("::", 1)[-1])
                    + r"\b",
                    head,
                ):
                    continue
                probes = names
                if p.endswith(".cpp"):
                    # A source-local primary with no natural instantiation gets one
                    # observed concrete probe. Prefer arguments requiring no declaration.
                    def complexity(typ):
                        args = typ[typ.index("<") + 1 :]
                        return (
                            len(set(re.findall(r"[A-Za-z_]\w*", args)) - WORDS),
                            len(args),
                            typ,
                        )

                    probes = [min(probes, key=complexity)]
                for name in probes:
                    if not any(
                        v["file"] == p and v["line"] == line
                        for v in measured.layouts[normalized(name)].values()
                    ):
                        missing[ctx].add(name)

        def supplement(task):
            (unit, fragment), names = task

            def measure(batch):
                targets = {header_measure.declaration_name(n) for n in batch}
                r = analyze(
                    unit, targets, work, force=batch, fragment=fragment, repo=repo
                )
                if r.get("force_failed") and len(batch) > 1:
                    mid = len(batch) // 2
                    yield from measure(batch[:mid])
                    yield from measure(batch[mid:])
                else:
                    yield r

            return list(measure(sorted(names)))

        # Avoid a quadratic sequence of failing specializations with missing parameter types:
        # VC8 __if_exists guards unavailable argument names at the point of instantiation.
        print(
            f"Checking concrete specializations in {len(missing):,} contexts",
            flush=True,
        )
        for results in pool.map(supplement, missing.items()):
            for r in results:
                measured.add(r, "instantiation probe")
    return measured


def signedness(typ, unsigned_char=False):
    typ = re.sub(r"\b(?:const|volatile) ", "", typ)
    if typ == "char":
        return "unsigned" if unsigned_char else "signed"
    if typ.startswith("unsigned ") or typ == "wchar_t":
        return (
            "unsigned"
            if typ
            in {
                "unsigned char",
                "unsigned short",
                "unsigned int",
                "unsigned long",
                "unsigned __int64",
                "wchar_t",
            }
            else None
        )
    if typ in {"signed char", "short", "int", "long", "__int64"}:
        return "signed"
    return None


@lru_cache(65536)
def canonical(name):
    """Only elide documented VC8 default template arguments, retaining custom allocators."""
    name = normalized(name)
    if "<" not in name or not name.endswith(">"):
        return name
    head, args = name.split("<", 1)
    args = [canonical(v) for v in arguments(args[:-1])]
    if (
        head in {"std::vector", "std::list", "std::deque"}
        and len(args) == 2
        and args[1] == f"std::allocator<{args[0]}>"
    ):
        args.pop()
    return head + "<" + ",".join(args) + ">"


def bounded_facts(facts):
    """An occupied extent is independently useful even when exact sizeof is unknown."""
    exact = next(
        (f["value"] for f in facts if f["kind"] == "size" and not f["reason"]), None
    )
    end, witness = 0, None
    offsets = {
        f["offset"] for f in facts if f["kind"] == "field offset" and not f["reason"]
    }
    for f in facts:
        if (
            f["kind"] == "field width"
            and f["offset"] in offsets
            and not f["reason"]
            and isinstance(f["value"], int)
        ):
            edge = f["offset"] + f["value"]
            if edge > end:
                end, witness = edge, f["evidence"]
    for f in facts:
        if (
            exact is not None
            and "offset" in f
            and not f["reason"]
            and (
                f["offset"] >= exact
                or f["kind"] == "field width"
                and f["offset"] + f["value"] > exact
            )
        ):
            yield dict(
                f, reason="Access extends outside the independently sized object"
            )
        else:
            yield f
    if end and exact is None:
        yield fact("minimum size", "occupied extent", end, witness)


def header_facts(layout):
    """Key measurements by the fact they can answer. Keep aliases and inherited subobjects."""
    yield "class identity", "", layout["name"], {}
    yield "size", "", layout["size"], {}
    for base in layout["bases"]:
        yield "base offset", canonical(base["name"] or "?"), base["offset"], base
    for table in layout.get("tables") or []:
        off = str(table["offset"])
        yield "vftable slots", off, len(table["slots"]), {}
        for slot, method in table["slots"].items():
            loc = table.get("lines", {}).get(slot)
            yield (
                "vftable slot",
                f"{off}:{slot}",
                method,
                dict(zip(("file", "line"), loc or (), strict=False)),
            )
    for member in [*layout["fields"], *layout.get("inherited", [])]:
        key = member["name"]
        yield "field offset", key, member["offset"], member
        yield "field width", key, member["width"], member
        yield "field type", key, member["type"], member
        sign = signedness(member["type"], layout.get("unsigned_char", False))
        if sign:
            yield "field signedness", key, sign, member
        if member["stride"] and (
            "[" in member["type"] or member["type"].startswith("std::vector<")
        ):
            yield "element stride", key, member["stride"], member


def compare_declaration(e, name, fs, layout, impact, unavailable=""):
    header = list(header_facts(layout)) if "size" in layout else []
    if "size" in layout and any(
        f["key"] == "complete object" and f["kind"] == "element stride" for f in fs
    ):
        header.append(("element stride", "complete object", layout["size"], {}))
    by_kind = defaultdict(list)
    for i, (kind, key, value, member) in enumerate(header):
        by_kind[kind].append((i, key, value, member))
    if "size" in layout and any(f["kind"] == "minimum size" for f in fs):
        item = ("minimum size", "occupied extent", layout["size"], {})
        by_kind["minimum size"].append((len(header), *item[1:]))
        header.append(item)
    used = set()

    def row(kind, key, exe, witness, value, meta, verdict, reason):
        file = meta.get("file", layout.get("file"))
        return {
            "class": name,
            "kind": kind,
            "subject": key,
            "exe_value": exe,
            "evidence": witness,
            "header_value": value,
            "header_type": meta.get("type"),
            "member": meta.get("name"),
            "header": file,
            "line": meta.get("line", layout.get("line")),
            "declaration_file": layout.get("file"),
            "declaration_line": layout.get("line"),
            "unit": layout.get("unit"),
            "measurement": layout.get("mode"),
            "including_units": impact(file),
            "verdict": verdict,
            "reason": reason,
        }

    for f in fs:
        kind, exe, key = f["kind"], f["value"], f["key"]
        pool = by_kind[kind]
        if "offset" in f:
            offset = f["offset"]
            # Independent field names can establish a moved field. An unnamed operand
            # can establish storage at its displacement only, never a moved member.
            hits = [v for v in pool if v[1] in f["names"]]
            if not hits:
                hits = [
                    v
                    for v in pool
                    if v[3].get("offset") == offset
                    and not re.match(r"^(?:_?pad(?:ding)?)(?:\d|_|$)", v[1], re.I)
                ]
        else:
            hits = [
                v
                for v in pool
                if v[1] == (canonical(key) if kind == "base offset" else key)
            ]
        reason = f["reason"] or unavailable
        if not hits:
            if not reason and "size" in layout:
                if (
                    kind.startswith("vftable") and layout.get("tables") is None
                ) or not layout["complete"]:
                    reason = "VC8 layout record is incomplete for this fact"
                elif kind == "field signedness" and any(
                    m["offset"] == f["offset"] for m in layout["fields"]
                ):
                    reason = "Measured member has no comparable integer signedness"
            yield row(
                kind,
                key,
                exe,
                f["evidence"],
                None,
                {},
                "ambiguous" if reason else "exe-only",
                reason,
            )
            continue
        for i, _member, value, meta in hits:
            used.add(i)
            why = reason
            equal = value == exe
            if value is None:
                why = why or "VC8 does not supply a fixed value for this fact"
            elif kind == "minimum size":
                equal = value >= exe
            elif kind == "class identity":
                equal = canonical(value) == canonical(exe)
            elif kind == "vftable slot" and not why:
                owner, expected = classview.split_owner(exe)
                actual_owner, actual = classview.split_owner(value)
                if actual == "{dtor}" and "deleting destructor" in expected:
                    actual = expected
                # Layout listings strip namespaces. A name is actionable only when the slot
                # and target identity are unambiguous independently of the header.
                methods = [
                    (a, m)
                    for a, m in e.methods.get(owner, [])
                    if m in (expected, actual)
                ]
                equal = actual == expected and actual_owner in {
                    owner,
                    header_measure.short_type(owner),
                }
                if len(e.short.get(header_measure.short_type(owner), ())) > 1:
                    why = "VC8 listing omits a non-unique enclosing namespace"
                if not equal and not (
                    actual_owner == header_measure.short_type(owner)
                    and any(m == actual and not folded(a) for a, m in methods)
                ):
                    why = "VC8 target has no independent unique binding to this executable owner"
                if (
                    sum(m == expected for _, m in methods) != 1
                    or sum(m == actual for _, m in methods) > 1
                ):
                    why = "Overloaded or unresolved executable target"
            elif "offset" in f:
                if kind == "field type":
                    declared = re.sub(r"\b(?:const|volatile) ", "", value)
                    equal = (
                        declared.endswith("*")
                        if exe == "T*"
                        else canonical(declared) == canonical(exe)
                    )
                if kind == "field type" and not equal:
                    why = (
                        why
                        or "Executable use does not distinguish the declared field type"
                    )
                if len({v[2] for v in hits}) > 1:
                    why = why or "Multiple header members overlap this evidence"
                if kind == "field width" and not equal:
                    scalar = (
                        signedness(meta["type"])
                        or meta["type"] in {"bool", "char", "float", "double"}
                        or meta["type"].endswith("*")
                    )
                    if not f.get("typed") or (
                        not scalar and meta["name"] not in f["names"]
                    ):
                        why = (
                            why
                            or "Operand may access part of a member or several adjacent members"
                        )
            if (
                not equal
                and layout.get("mode") == "header probe"
                and impact(layout.get("file"))
            ):
                why = (
                    why
                    or "Standalone header mismatch lacks a successful including-unit measurement"
                )
            yield row(
                kind,
                key,
                exe,
                f["evidence"],
                value,
                meta,
                "ambiguous" if why else "agrees" if equal else "contradicts",
                why,
            )
    for i, (kind, key, value, meta) in enumerate(header):
        if i not in used and not meta.get("inherited"):
            yield row(kind, key, None, [], value, meta, "header-only", "")


def report_rows(e, facts, measured, selected=None):
    selected_names = {canonical(n) for n in selected or ()}

    def in_selection(n):
        return (
            selected is None
            or canonical(n) in selected_names
            or family(n) in selected_names
        )

    variants = defaultdict(list)
    for n, values in measured.layouts.items():
        variants[canonical(n)].extend(values.values())
    measured_sites = {
        (header_measure.declaration_name(v["name"]), v["file"], v["line"])
        for vs in variants.values()
        for v in vs
    }
    for name, raw_fs in sorted(facts.items()):
        fs = list(bounded_facts(raw_fs))
        layouts = variants.get(canonical(name), [])
        exact_sites = measured.sites.get(name, ())
        missing = sorted(
            (p, line)
            for p, line in exact_sites
            if (name, p, line) not in measured_sites
        )
        seen_rows = set()
        for layout in layouts:
            for r in compare_declaration(e, name, fs, layout, measured.dependents):
                # A different surrounding layout does not duplicate an identical fact at a declaration.
                key = (
                    r["declaration_file"],
                    r["declaration_line"],
                    r["header"],
                    r["line"],
                    r["kind"],
                    r["subject"],
                    r["member"],
                    str(r["header_value"]),
                    r["header_type"],
                    r["verdict"],
                    r["reason"],
                )
                if key not in seen_rows:
                    seen_rows.add(key)
                    yield r
        for p, line in missing:
            codes = sorted(
                {
                    code
                    for message in measured.errors.get((p, line), ())
                    for code in message.split(", ")
                }
            )
            why = (
                "VC8 could not measure this definition (" + ", ".join(codes) + ")"
                if codes
                else "No complete VC8 type record could be attributed to this definition"
            )
            yield from compare_declaration(
                e,
                name,
                fs or [fact("class identity", "", None, [], why)],
                dict(file=p, line=line),
                measured.dependents,
                why,
            )
        if not missing and not layouts:
            why = (
                "Template declaration exists; no VC8 measurement of this specialization"
                if name != family(name) and measured.sites.get(family(name))
                else ""
            )
            yield from compare_declaration(
                e,
                name,
                fs
                or [
                    fact(
                        "class identity",
                        "",
                        None,
                        [],
                        "Census entry lacks an independent class witness",
                    )
                ],
                {},
                measured.dependents,
                why,
            )
    # A family declaration may have no matching concrete spelling in the executable census.
    # Preserve each distinct source location and what VC8 actually instantiated there.
    known = {canonical(n) for n in facts}
    for n, vs in sorted(variants.items()):
        if n not in known and in_selection(n):
            for v in vs:
                yield from compare_declaration(e, v["name"], [], v, measured.dependents)
    for name, sites in sorted(measured.sites.items()):
        if name in facts or not in_selection(name):
            continue
        for p, line in sorted(sites):
            if (name, p, line) not in measured_sites:
                yield from compare_declaration(
                    e,
                    name,
                    [
                        fact(
                            "class identity",
                            "",
                            None,
                            [],
                            "Declaration found without a complete VC8 specialization or layout",
                        )
                    ],
                    dict(file=p, line=line),
                    measured.dependents,
                )


VERDICTS = ("contradicts", "agrees", "exe-only", "header-only", "ambiguous")


def cell(value):
    if isinstance(value, (dict, list)):
        value = json.dumps(value, ensure_ascii=True)
    return str(value).replace("|", r"\|").replace("\n", " ")


def write_reports(e, facts, measured, out, staging, started, jobs, selected=None):
    import heapq

    counts = defaultdict(Counter)
    classes, covered = Counter(), set()
    top = []
    digest = hashlib.sha256()
    ledger = staging / "contradictions.jsonl"
    with ledger.open("wb") as stream:
        for idx, r in enumerate(report_rows(e, facts, measured, selected)):
            data = (
                json.dumps(r, separators=(",", ":"), allow_nan=False) + "\n"
            ).encode()
            stream.write(data)
            digest.update(data)
            verdict = r["verdict"]
            counts[r["kind"]][verdict] += 1
            covered.add(r["class"])
            if verdict == "contradicts":
                classes[r["class"]] += 1
                rank = (r["including_units"], -idx, r)
                if len(top) < 20:
                    heapq.heappush(top, rank)
                elif rank[:2] > top[0][:2]:
                    heapq.heapreplace(top, rank)
    total = sum(counts.values(), Counter())
    measured_sites = {
        (v["file"], v["line"]) for vs in measured.layouts.values() for v in vs.values()
    }
    sites = {s for vs in measured.sites.values() for s in vs}
    elapsed = time.monotonic() - started
    lines = [
        "# Current declarations compared with DAOrigins.exe",
        "",
        f"**{total['contradicts']:,} contradictions** across {len(classes):,} classes. "
        f"The ledger contains {sum(total.values()):,} fact comparisons. "
        f"The run took **{elapsed:.1f} seconds** with up to {jobs} parallel VC8 compiles.",
        "",
        f"The selection covers {len(facts):,} census names, including {len(facts.keys() & e.rtti):,} RTTI classes. "
        f"VC8 supplied a complete type record at {len(measured_sites):,} of {len(sites):,} observed declaration sites. "
        f"The ledger includes concrete instantiations and header-only declarations ({len(covered):,} names in total).",
        "",
        f"The audit scanned {len(measured.sources):,} current source units. "
        f"{sum(bool(v) for v in measured.sources.values()):,} returned a compiler or preprocessing error. "
        f"The comparison also tried {measured.attempts['declaration prefix']:,} declaration sections, "
        f"{measured.attempts['header probe']:,} standalone headers and "
        f"{measured.attempts['instantiation probe']:,} specialization probes.",
        "",
        f"The input snapshot contains {measured.snapshot['files']:,} files from include and src, captured at "
        f"{measured.snapshot['utc']} UTC. Source-tree SHA-256 `{measured.snapshot['sha256']}`.",
        "",
        "Sizes, offsets and strides are in bytes. A virtual-slot subject gives the vptr displacement and the zero-based slot index.",
        "",
        "## Counts by fact kind and verdict",
        "",
        "| Fact kind | " + " | ".join(VERDICTS) + " | Total |",
        "|---|" + "---:|" * (len(VERDICTS) + 1),
    ]
    for kind, cs in [*sorted(counts.items()), ("**All facts**", total)]:
        lines.append(
            "| "
            + kind
            + " | "
            + " | ".join(f"{cs[v]:,}" for v in VERDICTS)
            + f" | {sum(cs.values()):,} |"
        )
    lines += [
        "",
        "## Classes with the most contradictions",
        "",
        "| Class | Contradictions |",
        "|---|---:|",
    ]
    for name, n in sorted(classes.items(), key=lambda x: (-x[1], x[0]))[:20]:
        lines.append(f"| {cell(name)} | {n:,} |")
    lines += [
        "",
        "## Highest-impact contradictions",
        "",
        "| Including units | Class and fact | Declaration | Executable | VC8 | Executable witness |",
        "|---:|---|---|---|---|---|",
    ]
    for _, __, r in sorted(top, reverse=True):
        ev = r["evidence"]
        if isinstance(ev, dict) and "target" in ev:
            witness = f"{ev['address']} points to {ev['target']}"
        elif isinstance(ev, dict) and "base" in ev:
            witness = "RTTI via " + ", ".join(ev["RTTI vftables"][:1])
        elif isinstance(ev, dict):
            witness = next(iter(ev.values())) if "vftable" in ev else next(iter(ev))
        else:
            witness = next(iter(ev), "")
            if r["kind"] == "element stride" and len(ev) > 1:
                witness += " through " + ev[-1]
        lines.append(
            "| "
            + " | ".join(
                map(
                    cell,
                    [
                        r["including_units"],
                        r["class"] + " / " + r["kind"] + " " + r["subject"],
                        f"{r['header']}:{r['line']}",
                        r["exe_value"],
                        r["header_value"],
                        witness,
                    ],
                )
            )
            + " |"
        )
    lines += [
        "",
        "## Evidence and measurement decisions",
        "",
        "- Exact sizes come from the generator’s allocation, stride and meeting-bound rules. A final access alone supplies only an extent. "
        "Where exact sizeof is unknown, independently occupied bytes supply a minimum-size comparison. Agreement there means sizeof satisfies the lower bound. RTTI supplies the direct bases. The vftable comparison reads each target pointer from its image address.",
        "- Typed constructor and instruction witnesses, corroborated field records and container arithmetic come from the generator. "
        "A lone untyped operand, competing widths or interpretations, and a possible partial aggregate access remain ambiguous. "
        "A sign- or zero-extension requires corroboration to establish a field’s signedness.",
        "- A corroborated member name can locate a displaced field. Otherwise the join uses the measured displacement. "
        "An operand inside opaque storage supplies evidence for the executable side. Unknown fields and padding in the header stay visible.",
        "- The scanner uses VC8 line controls after preprocessing with the unit flags. Directive-free source with no expansion requirements supplies its own source locations. "
        "CodeView records provide sizes, base displacements, field offsets and member types, including private fields. "
        "Element sizes come from the compiler’s element type. The ordered VC8 layout listing supplies primary and secondary vftables.",
        "- A folded, unnamed, overloaded or independently unresolved virtual target stays ambiguous. "
        "The ledger records the table, slot address and executable target even when source identity is unresolved.",
        "- Explicit specializations own only matching CodeView records. A same-named SDK or guarded definition with different data members cannot supply a project declaration's measurement.",
        "- Each file and declaration line is independent. The same location can have multiple compiled layouts. "
        "Identical layouts at that location share a representative unit. Inherited fields can answer an access in a derived class. "
        "Where the compiler names a member but its source line cannot be uniquely identified, the location is the class declaration.",
        "- A failed combined source is retried using its common prologue and declaration prefixes delimited by its original source markers. "
        "Uncovered headers receive an isolated VC8 probe. A standalone mismatch with existing includers stays ambiguous until a real unit corroborates it. The measurement column identifies these contexts. "
        "A declaration with no usable type record is reported as ambiguous. For a source-local primary without a natural instantiation, "
        "the probe prefers an executable specialization with built-in arguments. No layout is borrowed across specializations.",
        "- Both the include and src trees supply candidate headers. Fan-out counts distinct physical source units whose VC8 preprocessing entered the declaration file, including transitive and macro includes. "
        "A source-local declaration counts its own unit. The ranking breaks ties by ledger order. "
        "A preprocessing failure can leave the include trace incomplete.",
        "",
        f"Ledger SHA-256 `{digest.hexdigest()}`.",
    ]
    (staging / "SUMMARY.md").write_text("\n".join(lines) + "\n", encoding="utf8")
    for name in ("contradictions.jsonl", "SUMMARY.md"):
        os.replace(staging / name, out / name)
    print(
        f"{sum(total.values()):,} rows, {total['contradicts']:,} contradictions, {elapsed:.1f} seconds. {out}",
        flush=True,
    )


def snapshot_tree(repo):
    """Pin working-tree bytes, including untracked declarations, before running any probes."""

    def inventory():
        files = {}
        for directory in ("include", "src"):
            for p in (ROOT / directory).rglob("*"):
                if p.is_file():
                    st = p.stat()
                    files[p.relative_to(ROOT)] = st.st_mtime_ns, st.st_size
        return files

    initial = inventory()
    hashes = {}
    while True:
        for rel in sorted(initial):
            if rel in hashes and hashes[rel][0] == initial[rel]:
                continue
            try:
                data = (ROOT / rel).read_bytes()
            except FileNotFoundError:
                continue  # Reconcile a concurrent removal against the next inventory.
            target = repo / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
            hashes[rel] = initial[rel], hashlib.sha256(data).hexdigest()
        current = inventory()
        if initial == current:
            break
        for rel in initial.keys() - current.keys():
            (repo / rel).unlink(missing_ok=True)
            hashes.pop(rel, None)
        initial = current
    digest = hashlib.sha256()
    for rel in sorted(hashes):
        digest.update((rel.as_posix() + "\0" + hashes[rel][1] + "\n").encode())
    return dict(
        files=len(hashes),
        sha256=digest.hexdigest(),
        utc=datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M:%S"),
    )


def run_compare(out, selected, jobs):
    started = time.monotonic()
    out.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=out) as tmp:
        work = Path(tmp)
        os.environ["DAO_CHECK_WORK"] = str(work)
        repo = work / "tree"
        snapshot = snapshot_tree(repo)
        e = Evidence(work, repo)
        facts = census(e, selected)
        if selected and any(
            not any(canonical(n) == canonical(s) or family(n) == s for n in facts)
            for s in selected
        ):
            raise ValueError(
                "Unknown class in selection: "
                + ", ".join(
                    sorted(
                        s
                        for s in selected
                        if not any(
                            canonical(n) == canonical(s) or family(n) == s
                            for n in facts
                        )
                    )
                )
            )
        print(f"Comparing {len(facts):,} census classes", flush=True)
        measured = collect(e, facts, selected, jobs, work, repo)
        measured.snapshot = snapshot
        write_reports(e, facts, measured, out, work, started, jobs, selected)
