"""Verify VC8-generated code emitted alongside a class's annotated methods."""

from collections import Counter, defaultdict, deque
from functools import lru_cache
import ctypes
import json
import re
import struct

import daocheck
import daodb
from classview import split_owner
from coff import DIR32, REL32

EH_CODE = ("__ehhandler$", "__unwindfunclet$", "__catch$", "__finally$", "__except$")
EH_TABLE = (
    "__ehfuncinfo$",
    "__unwindtable$",
    "__tryblocktable$",
    "__catchsym$",
    "__catchable",
)
SPECIAL = (
    "??_G",
    "??_E",
    "??_D",
    "??_F",
    "??_H",
    "??_I",
    "??_L",
    "??_M",
    "??__E",
    "??__F",
)


def hexva(a):
    return f"0x{a:08X}"


def key(name):
    return "".join(name.replace("`", "").replace("'", "").split())


def generated_name(name):
    return any(
        s in name
        for s in (
            "deleting destructor",
            "`adjustor{",
            "`vtordisp{",
            "vbase destructor",
            "constructor closure",
            "constructor iterator",
            "destructor iterator",
            "dynamic initializer",
            "dynamic atexit destructor",
        )
    ) or name.startswith(("??_F", "??_G", "??_E"))


@lru_cache(maxsize=1)
def library():
    names, owners = defaultdict(set), defaultdict(dict)
    for addr, row in daodb.table().items():
        if row["kind"] != "function":
            continue
        name = row["name"]
        if name:
            names[key(name)].add(addr)
        if generated_name(name):
            owner = (
                split_owner(name)[0]
                or daodb.subsystems().get(row["id"], ("", "", ""))[1]
            )
            owners[owner][addr] = name
    return names, owners


@lru_cache(maxsize=4096)
def signature(symbol):
    # VC8's assembly listing omits parameters and the adjustment on a thunk.
    # Ask the Windows undecorator for those details. A missing spelling proves nothing.
    if not hasattr(ctypes, "windll"):
        return ""
    buf = ctypes.create_string_buffer(8192)
    flags = 0x82D2  # omit MS keywords, access, member type and class/struct prefixes
    if not ctypes.windll.dbghelp.UnDecorateSymbolName(
        symbol.encode("ascii"), buf, len(buf), flags
    ):
        return ""
    return buf.value.decode("ascii", errors="replace")


def kind(sym, display):
    # The caller restricts candidates to code sections. The usual $S1 in .bss
    # is guard storage, verified only as a reference from its enclosing method.
    if re.search(r"(?:^|\?)\$S\d+(?:@|$)", sym):
        return "static-init guard"
    if display.startswith("[thunk]:"):
        return "vtordisp thunk" if "vtordisp" in signature(sym) else "adjustor thunk"
    if sym.startswith(EH_CODE):
        return sym.split("$", 1)[0].lstrip("_")
    if sym.startswith(SPECIAL):
        return {
            "??_G": "scalar deleting destructor",
            "??_E": "vector deleting destructor",
            "??_D": "vbase destructor",
            "??_F": "constructor closure",
            "??_H": "vector constructor iterator",
            "??_I": "vector destructor iterator",
            "??_L": "EH vector constructor iterator",
            "??_M": "EH vector destructor iterator",
            "??__E": "dynamic initializer",
            "??__F": "dynamic atexit destructor",
        }.get(sym[:5] if sym.startswith("??__") else sym[:4])
    if sym.startswith(("??0", "??4")):
        owner = split_owner(display)[0]
        sig = signature(sym)
        param = re.search(r"\(([^()]*)\)$", sig)
        if (
            param
            and owner
            and key(param[1]) in (key(owner) + "const&", key(owner) + "&")
        ):
            return (
                "copy constructor" if sym.startswith("??0") else "assignment operator"
            )
        if param and param[1] == "void" and sym.startswith("??0"):
            return "default constructor"
    if sym.startswith("??1"):
        return "destructor"
    return None


def library_addresses(sym, dem, category, names):
    if category in ("adjustor thunk", "vtordisp thunk"):
        suffix = re.search(r"(`(?:adjustor|vtordisp)\{[^}]+\}')", signature(sym))
        if not suffix:
            return set()
        dem = dem.removeprefix("[thunk]:") + suffix[1]
        # A weak vector entry can thunk to the scalar entry for this exact adjustment.
        return names.get(key(dem), set()) | names.get(
            key(dem.replace("vector deleting", "scalar deleting")), set()
        )
    if category == "copy constructor":
        owner, _ = split_owner(dem)
        return names.get(key(dem + "(const " + owner + "&)"), set()) | names.get(
            key(signature(sym)), set()
        )
    if category == "default constructor":
        return names.get(key(dem + "()"), set())
    if category in ("assignment operator", "destructor") or sym.startswith(SPECIAL):
        return names.get(key(dem), set()) | names.get(key(sym), set())
    return set()


def piece(obj, sym):
    """An EH section can contain several separately linked functions or table records."""
    sec = obj.sections[sym["section"]]
    start = sym["value"]
    end = min(
        (
            s["value"]
            for s in obj.section_symbols(sym["section"])
            if s["value"] > start
            and (
                s["type"] & 0x20
                or sec["name"].startswith(".xdata")
                and s["name"].startswith("__")
            )
        ),
        default=len(sec["data"]),
    )
    return sec["data"][start:end]


def references(obj, sym, address, data, pe):
    """Decode only actual COFF references inside this verified piece."""
    sec = obj.sections[sym["section"]]
    for off, i, reloc in sec["relocs"]:
        delta = off - sym["value"]
        if reloc not in (DIR32, REL32) or not 0 <= delta <= len(data) - 4:
            continue
        target = obj.symbols[i]
        if "weak_default" in target:
            target = obj.symbols[target["weak_default"]]
        (add,) = struct.unpack_from("<i", data, delta)
        (value,) = struct.unpack("<I", pe.read(address + delta, 4))
        value += address + delta + 4 if reloc == REL32 else 0
        yield delta, target, (value - add) & 0xFFFFFFFF


def data_matches(obj, sym, address, data, pe):
    """Validate an MSVC EH record before following its pointers to another record or code."""
    if pe.section_of(address) != ".rdata" or not data:
        return False
    image = bytearray(pe.read(address, len(data)))
    for off, _, reloc in obj.sections[sym["section"]]["relocs"]:
        delta = off - sym["value"]
        if 0 <= delta < len(data):
            if reloc != DIR32 or delta + 4 > len(data):
                return False
            image[delta : delta + 4] = data[delta : delta + 4]
    return image == data


def compare(obj, pe, sym, address, fixed, data=None):
    name = sym["name"]
    if data is None:
        data = piece(obj, sym)
    ck = daocheck.Checker(obj, pe, [(address, (name, "", None))], fixed)
    rep = ck.compare(sym["section"], address, data, name, start=sym["value"])
    _, size = daocheck.comparison_extent(pe, address)
    errors = rep["errors"] + [m for _, m in ck.problems]
    facts = daodb.facts(address) or {}
    if size is None:
        errors.append("No independent executable extent")
    elif size != len(data):
        errors.append(f"Executable {size} bytes, object {len(data)} bytes")
    elif any(
        int(lo, 16) < address or int(hi, 16) >= address + size
        for lo, hi in facts.get("ranges", [])
    ):
        errors.append("Executable has additional ranges outside the compared body")
    if not data:
        errors.append("Empty emitted body")
    if any(want is None for _, want, _ in rep["relocs"].values()):
        errors.append("COFF relocation is not aligned with the executable instruction")
    if any(
        k not in (DIR32, REL32)
        for off, _, k in obj.sections[sym["section"]]["relocs"]
        if sym["value"] <= off < sym["value"] + len(data)
    ):
        errors.append("Unsupported code relocation")
    match = not errors and rep["patched"] == rep["original"]
    row = dict(
        status="pass" if match else "fail",
        size=len(data),
        original_size=size,
        relocations=len(rep["relocs"]),
        errors=errors,
    )
    if not match:
        _, row["diff"] = daocheck.show_diff(
            address,
            pe.read(address, size or len(data)),
            rep["patched"],
            18,
            {},
            rep["relocs"],
        )
        row["diff"] = [
            line.replace(" (--full shows the whole function)", "")
            for line in row["diff"]
        ]
    return row


def fix_hint(kind, missing=False):
    if "thunk" in kind or "adjustor" in kind or "vtordisp" in kind:
        return "Review the secondary base offset, base order and virtual override at this slot."
    if "deleting destructor" in kind:
        if missing:
            return "Check the virtual destructor declaration and whether this translation unit emits its vftable."
        return "Review the destructor and class-specific operator delete against the differing instructions."
    if kind in (
        "copy constructor",
        "assignment operator",
        "default constructor",
        "destructor",
    ):
        return "Review the inline special member and the types and declaration order of copied members."
    if kind in ("ehhandler", "unwindfunclet", "catch", "finally", "except"):
        return "Review the parent method’s cleanup objects and their destruction order."
    if any(
        s in kind
        for s in (
            "atexit",
            "static init",
            "static-init",
            "static initialization",
            "dynamic initializer",
        )
    ):
        return "Check which translation unit defines the static object and whether its initializer or destructor is visible there."
    return ""


def inspect(obj, pe, selected, rows, procs, vftables, rtti, caller_refs=None):
    display = {name: dem for name, dem, _ in procs}
    names, owners = library()
    expected = {a: n for cls in selected for a, n in owners.get(cls, {}).items()}
    # Symbol indices, unlike section-local label spellings, are unique inside this object.
    candidates = defaultdict(lambda: defaultdict(set))
    bindings = defaultdict(set)
    external = defaultdict(dict)
    if daocheck.SYMBOLS.exists():
        for name, a in json.loads(daocheck.SYMBOLS.read_bytes()).items():
            bindings[name].add(int(a, 16))
    work = deque()
    done = set()
    roots = set()
    edges = defaultdict(set)
    validated = set()
    results = []
    annotated = {r["symbol"] for r in rows}
    types = {}
    embedded = {}
    for i, sym in obj.symbols.items():
        if sym["section"] <= 0 or not obj.sections[sym["section"]]["flags"] & 0x20:
            continue
        name = sym["name"]
        dem = display.get(name, "")
        category = kind(name, dem)
        if (
            category
            in (
                "default constructor",
                "copy constructor",
                "assignment operator",
                "destructor",
            )
            and name in annotated
        ):
            continue  # An annotated source definition is already in the ordinary functions section.
        if not category:
            continue
        types[i] = category
        if sym["storage"] == 2:
            for addr in bindings.get(name, ()):
                candidates[i][addr].add("bound symbol")
                roots.add((i, addr))
            if caller_refs and name in caller_refs:
                addr, site = caller_refs[name]
                candidates[i][addr].add(site)
                roots.add((i, addr))
        if split_owner(dem.removeprefix("[thunk]:"))[0] in selected:
            addrs = library_addresses(name, dem, category, names)
            if len(addrs) == 1:
                (addr,) = addrs
                candidates[i][addr].add("unique address-library name")
                roots.add((i, addr))

    def witness(sym, addr, via, parent=None):
        # Retain a cross-unit witness only for an external decorated code symbol.
        # Labels such as __ehhandler$ and $S1 are private to the translation unit.
        name = sym["name"]
        if (
            parent is None
            and sym["storage"] == 2
            and pe.section_of(addr) == ".text"
            and (
                name.startswith(SPECIAL + ("??0", "??1", "??4"))
                or re.search(r"@@(?:W|\$[0-5])", name)
            )
        ):
            external[name].setdefault(hexva(addr), via)
        if sym["section"] <= 0:
            return
        i = sym["index"]
        if i in types and pe.section_of(addr) == ".text":
            candidates[i][addr].add(via)
        elif sym["name"].startswith(EH_TABLE) and obj.sections[sym["section"]][
            "name"
        ].startswith(".xdata"):
            work.append((sym, addr, "metadata"))
        else:
            return
        if parent is None:
            roots.add((i, addr))
        else:
            edges[parent].add((i, addr))

    def follow(sym, addr, data, parent=None):
        for off, target, dest in references(obj, sym, addr, data, pe):
            witness(target, dest, f"{sym['name']} at {hexva(addr)}+0x{off:X}", parent)
            if parent is None and target["storage"] == 2:
                bindings[target["name"]].add(dest)

    # Verified callers are roots even when their target is an address-taken EH handler or atexit stub.
    for r in rows:
        if r["match"]:
            sym = obj.defined(r["symbol"])
            addr = int(r["address"], 16)
            bindings[r["symbol"]].add(addr)
            witness(sym, addr, "matched annotation")
            follow(
                sym,
                addr,
                obj.sections[sym["section"]]["data"][
                    sym["value"] : sym["value"] + r["size"]
                ],
            )
            # VC8 can put a catch entry inside the already matched procedure. Its
            # next COFF symbol need not be its end. Both the PE extent and the
            # complete matching enclosing interval must establish the subrange.
            for child in obj.section_symbols(sym["section"]):
                delta = child["value"] - sym["value"]
                if not 0 < delta < r["size"] or not child["name"].startswith(EH_CODE):
                    continue
                entry = addr + delta
                length = daodb.extent(entry)
                if length and delta + length <= r["size"]:
                    start = child["value"]
                    embedded[child["index"], entry] = obj.sections[sym["section"]][
                        "data"
                    ][start : start + length]
                    witness(
                        child,
                        entry,
                        f"inside {r['symbol']} at {hexva(addr)}+0x{delta:X}",
                    )

    good_rtti = {t["address"] for t in rtti.get("tables", []) if t["status"] == "pass"}
    for table in vftables.get("tables", []):
        if table["status"] != "pass" or table["address"] not in good_rtti:
            continue
        for slot in table["slot_checks"]:
            bindings[slot["symbol"]].add(int(slot["executable"], 16))
            sym = obj.defined(slot["symbol"])
            if sym is None:
                syms = obj.by_name.get(slot["symbol"], [])
                sym = syms[0] if len(syms) == 1 else None
            if sym:
                witness(
                    sym,
                    int(slot["executable"], 16),
                    f"{table['address']} slot {slot['slot']}",
                )

    # Resolve independently observed body addresses before checking references between helpers.
    for i, addresses in candidates.items():
        sym = obj.symbols[i]
        bindings[sym["name"]].update(addresses)
    while True:
        if not work:
            work.extend(
                (obj.symbols[i], addr, "code")
                for i, addresses in candidates.items()
                for addr in addresses
                if (i, addr) not in done
            )
            if not work:
                break
        sym, addr, role = work.popleft()
        i, name = sym["index"], sym["name"]
        if (i, addr) in done:
            continue
        done.add((i, addr))
        data = embedded.get((i, addr))
        if data is None:
            data = piece(obj, sym)
        try:
            if role == "metadata":
                if data_matches(obj, sym, addr, data, pe):
                    validated.add((i, addr))
                    follow(sym, addr, data, (i, addr))
            else:
                fixed = {
                    n: next(iter(values))
                    for n, values in bindings.items()
                    if len(values) == 1
                }
                row = compare(obj, pe, sym, addr, fixed, data)
                if row["status"] == "pass" and len(candidates[i]) == 1:
                    validated.add((i, addr))
                    follow(sym, addr, data, (i, addr))
                results.append(
                    dict(
                        row,
                        symbol=name,
                        address=hexva(addr),
                        kind=types[i],
                        annotated=name in annotated,
                        selector=display.get(name, ""),
                        index=i,
                    )
                )
        except (ValueError, struct.error) as exc:
            if role == "code":
                results.append(
                    dict(
                        status="fail",
                        address=hexva(addr),
                        symbol=name,
                        kind=types[i],
                        index=i,
                        errors=[str(exc)],
                    )
                )

    for r in results:
        i = r["index"]
        addr = int(r["address"], 16)
        r["evidence"] = sorted(candidates[i][addr])
        others = bindings.get(r["symbol"], set()) | set(candidates[i])
        if len(others) > 1:
            r.update(
                status="unverified",
                reason="Conflicting addresses for this symbol: "
                + ", ".join(map(hexva, sorted(others))),
            )
            validated.discard((i, addr))
        if r["status"] == "pass":
            sym = obj.symbols[i]
            data = obj.sections[sym["section"]]["data"][
                sym["value"] : sym["value"] + r["size"]
            ]
            for _, target, dest in references(obj, sym, addr, data, pe):
                known = bindings.get(target["name"], set()) | set(
                    candidates.get(target["index"], {})
                )
                if known and known != {dest}:
                    r.update(
                        status="unverified",
                        reason="Conflicting relocation target " + target["name"],
                    )
                    validated.discard((i, addr))
                    break
    reachable = set(roots)
    pending = list(roots)
    while pending:
        parent = pending.pop()
        if parent in validated:
            children = edges[parent] - reachable
            pending.extend(children)
            reachable.update(children)
    for r in results:
        addr = int(r["address"], 16)
        if (r.pop("index"), addr) not in reachable and r["status"] == "pass":
            r.update(
                status="unverified", reason="The parent reference could not be verified"
            )
        if r["status"] != "pass":
            r["class_review"] = fix_hint(r["kind"])
            if "deleting destructor" in r["kind"]:
                for line in r.get("diff", []):
                    original, _, compiled = line.partition(" | ")
                    call = re.search(r"\+([0-9a-f]+) call <[^>]*::~", compiled)
                    if call and "XX" in original:
                        r["class_review"] = (
                            f"VC8 calls the destructor at +0x{int(call[1], 16):X}. "
                            "Review whether the inline destructor definition and its base or member cleanup are visible in this file."
                        )
                        break
        expected.pop(addr, None)
    for addr, name in expected.items():
        results.append(
            dict(
                address=hexva(addr),
                status="unverified",
                kind=name,
                reason="No identified emitted body",
                class_review=fix_hint(name, missing=True),
            )
        )
    for i, category in types.items():
        if i not in candidates:
            name = obj.symbols[i]["name"]
            results.append(
                dict(
                    status="unverified",
                    symbol=name,
                    kind=category,
                    reason="No executable address established for emitted helper",
                )
            )
    counts = Counter(r["status"] for r in results)
    return dict(
        status="fail"
        if counts["fail"]
        else "unverified"
        if counts["unverified"] or not results
        else "pass",
        counts=dict(counts),
        results=results,
        caller_references=dict(external),
    )
