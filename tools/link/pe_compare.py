"""The PE structures around the code and data, the exe's against our linked image: headers and section
table, imports (DLLs, functions, order, IAT layout, by-name or by-ordinal, hints), exports, resources,
TLS, load config, debug directory and entry point. Differences carry their likely cause where one can
be read off the objects or the link.

Import causes:
  - an exe import nothing of ours imports: is its IAT slot or the exe's import thunk for it among the addresses our
    objects' matched code learned (build/exe/manifest-extract.json, from tools/link/code_coverage.py)? Then our code
    reaches it through a bound exe address and the link never pulls the import;
  - an import of ours the exe lacks: which of our objects reference __imp_<name> or the name (else a library member).

Outputs build/exe/pe_compare.json.
usage: python tools/link/pe_compare.py [--link-dir build/pure-exe] [--image DAOrigins] [--out build/exe] [--jobs 12]
"""

import argparse
import hashlib
import json
import re
import sys
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import linklib as L  # noqa: E402

daodb = L.daodb
FILE_FLAGS = {
    0x1: "RELOCS_STRIPPED",
    0x2: "EXECUTABLE",
    0x20: "LARGE_ADDRESS_AWARE",
    0x100: "32BIT",
    0x200: "DEBUG_STRIPPED",
}
OPTIONAL = (
    "MajorLinkerVersion",
    "MinorLinkerVersion",
    "ImageBase",
    "SectionAlignment",
    "FileAlignment",
    "MajorOperatingSystemVersion",
    "MinorOperatingSystemVersion",
    "MajorImageVersion",
    "MinorImageVersion",
    "MajorSubsystemVersion",
    "MinorSubsystemVersion",
    "Subsystem",
    "DllCharacteristics",
    "SizeOfStackReserve",
    "SizeOfStackCommit",
    "SizeOfHeapReserve",
    "SizeOfHeapCommit",
    "LoaderFlags",
)


def load(path):
    import pefile

    return pefile.PE(str(path))


def headers(exe, ours):
    def flags(v):
        return [n for b, n in FILE_FLAGS.items() if v & b]

    out = dict(
        file_characteristics=dict(
            exe=flags(exe.FILE_HEADER.Characteristics),
            ours=flags(ours.FILE_HEADER.Characteristics),
        )
    )
    out["optional_differs"] = {
        k: dict(
            exe=getattr(exe.OPTIONAL_HEADER, k), ours=getattr(ours.OPTIONAL_HEADER, k)
        )
        for k in OPTIONAL
        if getattr(exe.OPTIONAL_HEADER, k) != getattr(ours.OPTIONAL_HEADER, k)
    }

    def secs(pe):
        return [
            dict(
                name=s.Name.rstrip(b"\0").decode(),
                rva="0x%x" % s.VirtualAddress,
                vsize=s.Misc_VirtualSize,
                raw=s.SizeOfRawData,
                flags="0x%08x" % s.Characteristics,
            )
            for s in pe.sections
        ]

    def dirs(pe):
        return {
            d.name.replace("IMAGE_DIRECTORY_ENTRY_", ""): d.Size
            for d in pe.OPTIONAL_HEADER.DATA_DIRECTORY
            if d.VirtualAddress
        }

    out["sections"] = dict(exe=secs(exe), ours=secs(ours))
    out["directories"] = dict(exe=dirs(exe), ours=dirs(ours))
    return out


def imports_of(pe):
    out = []
    for e in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
        rows = [
            dict(
                name=None if i.import_by_ordinal else (i.name or b"").decode("latin-1"),
                ordinal=i.ordinal if i.import_by_ordinal else None,
                hint=i.hint,
                iat=i.address - pe.OPTIONAL_HEADER.ImageBase,
            )
            for i in e.imports
        ]
        out.append(
            dict(
                dll=e.dll.decode(),
                int_rva=e.struct.OriginalFirstThunk,
                iat_rva=e.struct.FirstThunk,
                timestamp=e.struct.TimeDateStamp,
                forwarder=e.struct.ForwarderChain,
                imports=rows,
            )
        )
    return out


def bare(name):
    """An import's undecorated C name: _Foo@8 -> Foo; C++ names as they are."""
    if name.startswith("?"):
        return name
    name = name[1:] if name.startswith("_") else name
    return re.sub(r"@\d+$", "", name)


def _refs_job(path):
    try:
        return L.object_symbols(path).refs
    except Exception:  # noqa: BLE001
        return set()


def referencing_objects(names, jobs):
    """{bare import name: [our objects referencing it]}, by __imp_ or thunk references."""
    obj_root = L.LINK / "plain" / "objs"
    objs = sorted(obj_root.rglob("*.obj"))
    out = defaultdict(list)
    with ProcessPoolExecutor(jobs) as ex:
        for p, refs in zip(objs, ex.map(_refs_job, objs, chunksize=32), strict=True):
            for r in refs:
                b = bare(r[6:] if r.startswith("__imp_") else r)
                if b in names:
                    out[b].append(str(p.relative_to(obj_root))[:-4])
    return out


def import_thunks(pe):
    """{IAT slot address: exe import thunk address}: the exe's `jmp dword ptr [slot]` stubs."""
    base = pe.OPTIONAL_HEADER.ImageBase
    text = next(s for s in pe.sections if s.Name.startswith(b".text"))
    data = text.get_data()
    out = {}
    for m in re.finditer(rb"\xff\x25(....)", data, re.S):
        slot = int.from_bytes(m.group(1), "little")
        out.setdefault(slot, base + text.VirtualAddress + m.start())
    return out


def imports(exe, ours, out_dir, jobs):
    xi, oi = imports_of(exe), imports_of(ours)
    xd, od = {d["dll"].lower(): d for d in xi}, {d["dll"].lower(): d for d in oi}
    res = dict(
        dll_order=dict(exe=[d["dll"] for d in xi], ours=[d["dll"] for d in oi]),
        iat_order=dict(
            exe=[d["dll"] for d in sorted(xi, key=lambda d: d["iat_rva"])],
            ours=[d["dll"] for d in sorted(oi, key=lambda d: d["iat_rva"])],
        ),
        iat_size=dict(
            exe=exe.OPTIONAL_HEADER.DATA_DIRECTORY[12].Size,
            ours=ours.OPTIONAL_HEADER.DATA_DIRECTORY[12].Size,
        ),
        dlls_missing=sorted(xd.keys() - od.keys()),
        dlls_extra=sorted(od.keys() - xd.keys()),
    )
    res["iat_dll_order_same"] = [
        d.lower() for d in res["iat_order"]["exe"] if d.lower() in od
    ] == [d.lower() for d in res["iat_order"]["ours"] if d.lower() in xd]
    learned = set()
    cache = out_dir / "manifest-extract.json"
    if cache.exists():
        for v in json.loads(cache.read_text(encoding="utf-8"))["learned"].values():
            learned.update(v)
    thunks = import_thunks(exe)
    base = exe.OPTIONAL_HEADER.ImageBase
    per_dll, missing_all, extra_all = {}, {}, {}
    for k in sorted(xd.keys() | od.keys()):
        x, o = xd.get(k), od.get(k)
        key = lambda r: r["name"] if r["name"] is not None else "#%d" % r["ordinal"]  # noqa: E731
        xs = [key(r) for r in x["imports"]] if x else []
        os_ = [key(r) for r in o["imports"]] if o else []
        common = [n for n in xs if n in set(os_)]
        oc = [n for n in os_ if n in set(xs)]
        same_pos = sum(1 for a, b in zip(common, oc, strict=False) if a == b)
        hints = []
        if x and o:
            oh = {key(r): r for r in o["imports"]}
            for r in x["imports"]:
                q = oh.get(key(r))
                if q and q["hint"] != r["hint"]:
                    hints.append((key(r), r["hint"], q["hint"]))
        byord = dict(
            exe=sum(
                1 for r in (x or {}).get("imports", []) if r["ordinal"] is not None
            ),
            ours=sum(
                1 for r in (o or {}).get("imports", []) if r["ordinal"] is not None
            ),
        )
        miss = [n for n in xs if n not in set(os_)]
        extra = [n for n in os_ if n not in set(xs)]
        missing_all.update({(k, n): x for n in miss})
        extra_all.update({(k, n): o for n in extra})
        per_dll[k] = dict(
            exe=len(xs),
            ours=len(os_),
            common=len(common),
            same_order_in_common=same_pos,
            missing=miss,
            extra=extra,
            hint_differs=len(hints),
            hint_samples=hints[:5],
            by_ordinal=byord,
        )
    # causes
    names = {
        bare(n) for _, n in list(missing_all) + list(extra_all) if not n.startswith("#")
    }
    refs = referencing_objects(names, jobs)
    missing_cause = {}
    for (k, n), x in missing_all.items():
        r = next(
            r
            for r in x["imports"]
            if (r["name"] if r["name"] is not None else "#%d" % r["ordinal"]) == n
        )
        slot = base + r["iat"]
        thunk = thunks.get(slot)
        if bare(n) in refs:
            why = "referenced by %s, but the link did not import it" % ", ".join(
                refs[bare(n)][:3]
            )
        elif slot in learned:
            why = "our code reads its IAT slot 0x%08x as a bound exe address" % slot
        elif thunk and thunk in learned:
            why = (
                "our code calls the exe import thunk 0x%08x as a bound exe address"
                % thunk
            )
        else:
            why = "no object of ours references it"
        missing_cause["%s!%s" % (k, n)] = why
    extra_cause = {
        "%s!%s" % (k, n): (refs.get(bare(n)) or ["a library member"])[:4]
        for (k, n) in extra_all
    }
    res.update(
        per_dll=per_dll,
        missing_cause=missing_cause,
        missing_by_cause=dict(
            Counter(
                re.sub(r"0x[0-9a-f]+|by \S+.*", "", v).strip()
                for v in missing_cause.values()
            )
        ),
        extra_referenced_by=extra_cause,
    )
    return res


def exports(exe, ours):
    def names(pe):
        e = getattr(pe, "DIRECTORY_ENTRY_EXPORT", None)
        if not e:
            return None, []
        return pe.get_string_at_rva(e.struct.Name).decode(), [
            (s.name or b"").decode() or "#%d" % s.ordinal for s in e.symbols
        ]

    xn, xs = names(exe)
    on, os_ = names(ours)
    return dict(
        module_name=dict(exe=xn, ours=on),
        count=dict(exe=len(xs), ours=len(os_)),
        missing=[n for n in xs if n not in set(os_)],
        extra=[n for n in os_ if n not in set(xs)],
        same_order=xs == [n for n in os_ if n in set(xs)],
    )


def resources(exe, ours):
    """Compare .rsrc resource trees (count, order, data hashes, section vsize)."""

    def _rname(entry):
        return entry.name.string.decode("latin-1") if entry.name else entry.id

    def one(pe):
        rsrc = getattr(pe, "DIRECTORY_ENTRY_RESOURCE", None)
        sec = next((s for s in pe.sections if s.Name.rstrip(b"\0") == b".rsrc"), None)
        if not rsrc:
            return None, sec.Misc_VirtualSize if sec else None
        rows = []
        for t in rsrc.entries:
            for n in t.directory.entries:
                for lang in n.directory.entries:
                    d = lang.data.struct
                    data = pe.get_data(d.OffsetToData, d.Size)
                    rows.append(
                        (
                            (_rname(t), _rname(n), lang.id),
                            d.Size,
                            hashlib.sha1(data).hexdigest(),
                        )
                    )
        return rows, sec.Misc_VirtualSize if sec else None

    xr, xsz = one(exe)
    or_, osz = one(ours)
    if not or_:
        return dict(
            count=dict(exe=len(xr or ()), ours=0),
            vsize=dict(exe=xsz, ours=osz),
            data_identical=0,
            order_same=False,
        )
    xm = {k: (sz, h) for k, sz, h in (xr or ())}
    om = {k: (sz, h) for k, sz, h in or_}
    return dict(
        count=dict(exe=len(xr or ()), ours=len(or_)),
        vsize=dict(exe=xsz, ours=osz),
        data_identical=sum(1 for k, v in xm.items() if om.get(k) == v),
        missing=[str(k) for k in xm if k not in om],
        extra=[str(k) for k in om if k not in xm],
        order_same=[k for k, _, _ in (xr or ())] == [k for k, _, _ in or_],
    )


def tls(exe, ours, mapfile):
    def one(pe):
        t = getattr(pe, "DIRECTORY_ENTRY_TLS", None)
        if not t:
            return None
        s = t.struct
        n = s.EndAddressOfRawData - s.StartAddressOfRawData
        data = pe.get_data(s.StartAddressOfRawData - pe.OPTIONAL_HEADER.ImageBase, n)
        cb = []
        a = s.AddressOfCallBacks
        while a:
            v = pe.get_dword_at_rva(a - pe.OPTIONAL_HEADER.ImageBase)
            if not v:
                break
            cb.append("0x%08x" % v)
            a += 4
        sec = next((x for x in pe.sections if x.Name.startswith(b".tls")), None)
        return dict(
            template_size=n,
            template_nonzero=sum(1 for b in data if b),
            zero_fill=s.SizeOfZeroFill,
            callbacks=cb,
            section_vsize=sec.Misc_VirtualSize if sec else None,
            index="0x%08x" % s.AddressOfIndex,
            characteristics=s.Characteristics,
        )

    map_text = Path(mapfile).read_text(errors="replace")
    m_sec = re.search(
        r"^\s*([0-9a-fA-F]{4}):[0-9a-fA-F]{8}\s+[0-9a-fA-F]{8}H\s+\.tls\b",
        map_text,
        re.M,
    )
    tls_sec = m_sec.group(1) if m_sec else "0004"
    ours_vars = [
        dict(name=m.group(2), offset=int(m.group(1), 16), obj=m.group(3))
        for m in re.finditer(
            r"^ %s:([0-9a-f]{8})\s+(\S+)\s+[0-9a-f]{8}\s+(?:\S\s+)*(\S+)$"
            % re.escape(tls_sec),
            map_text,
            re.M | re.I,
        )
    ]
    return dict(exe=one(exe), ours=one(ours), our_symbols=ours_vars)


def load_config(exe, ours):
    def one(pe):
        lc = getattr(pe, "DIRECTORY_ENTRY_LOAD_CONFIG", None)
        if not lc:
            return None
        s = lc.struct
        return {
            k: getattr(s, k)
            for k in (
                "Size",
                "TimeDateStamp",
                "GlobalFlagsClear",
                "GlobalFlagsSet",
                "CriticalSectionDefaultTimeout",
                "ProcessHeapFlags",
                "ProcessAffinityMask",
                "SecurityCookie",
                "SEHandlerTable",
                "SEHandlerCount",
            )
            if hasattr(s, k)
        }

    x, o = one(exe), one(ours)
    return dict(
        exe=x, ours=o, differs=sorted(k for k in (x or {}) if (o or {}).get(k) != x[k])
    )


def debug(exe, ours):
    def one(pe):
        out = []
        for d in getattr(pe, "DIRECTORY_ENTRY_DEBUG", []):
            row = dict(
                type=d.struct.Type,
                size=d.struct.SizeOfData,
                rva="0x%x" % d.struct.AddressOfRawData,
            )
            e = getattr(d, "entry", None)
            if e is not None and hasattr(e, "PdbFileName"):
                row.update(
                    cv=e.CvSignature.decode("latin-1"),
                    age=e.Age,
                    pdb=e.PdbFileName.rstrip(b"\0").decode("latin-1"),
                )
            out.append(row)
        return out

    return dict(exe=one(exe), ours=one(ours))


def entry(exe, ours, mapfile, out_dir):
    xa = exe.OPTIONAL_HEADER.AddressOfEntryPoint + exe.OPTIONAL_HEADER.ImageBase
    oa = ours.OPTIONAL_HEADER.AddressOfEntryPoint + ours.OPTIONAL_HEADER.ImageBase
    names = [n for n, a in L.read_map(mapfile)[0] if a == oa]
    pair = None
    p = out_dir / "code_pairs.jsonl"
    if p.exists():
        for line in p.read_text(encoding="utf-8").splitlines():
            r = json.loads(line)
            if int(r["ours"], 16) == oa:
                pair = r
                break
    return dict(
        exe="0x%08x" % xa,
        exe_name=(daodb.table().get(xa) or {}).get("name"),
        ours="0x%08x" % oa,
        our_names=names,
        pair=pair
        and dict(exe=pair["exe"], status=pair["status"], detail=pair["detail"]),
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--link-dir", default=str(L.ROOT / "build" / "pure-exe"))
    ap.add_argument(
        "--image",
        default="DAOrigins",
        help="the image stem in --link-dir: <stem>.exe and <stem>.map",
    )
    ap.add_argument("--out", default=str(L.ROOT / "build" / "exe"))
    ap.add_argument("--jobs", type=int, default=12)
    a = ap.parse_args()
    link, out = Path(a.link_dir), Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    exe, ours = load(daodb.EXE), load(link / (a.image + ".exe"))
    try:
        res = dict(
            headers=headers(exe, ours),
            imports=imports(exe, ours, out, a.jobs),
            exports=exports(exe, ours),
            resources=resources(exe, ours),
            tls=tls(exe, ours, link / (a.image + ".map")),
            load_config=load_config(exe, ours),
            debug=debug(exe, ours),
            entry=entry(exe, ours, link / (a.image + ".map"), out),
        )
    finally:
        exe.close()
        ours.close()
    (out / "pe_compare.json").write_text(
        json.dumps(res, indent=1, default=str), encoding="utf-8"
    )
    h, i = res["headers"], res["imports"]
    print(
        "file flags: exe %s, ours %s"
        % (h["file_characteristics"]["exe"], h["file_characteristics"]["ours"])
    )
    print(
        "optional header fields that differ: %s"
        % {k: (v["exe"], v["ours"]) for k, v in h["optional_differs"].items()}
    )
    print(
        "imports: %d DLLs in the exe, %d ours; missing %s, extra %s; IAT DLL order same: %s; IAT %d vs %d bytes"
        % (
            len(i["dll_order"]["exe"]),
            len(i["dll_order"]["ours"]),
            i["dlls_missing"],
            i["dlls_extra"],
            i["iat_dll_order_same"],
            i["iat_size"]["exe"],
            i["iat_size"]["ours"],
        )
    )
    print("  descriptor order exe:  %s" % " ".join(i["dll_order"]["exe"]))
    print("  descriptor order ours: %s" % " ".join(i["dll_order"]["ours"]))
    for k, v in i["per_dll"].items():
        print(
            "  %-16s exe %3d ours %3d common %3d (same place %3d) missing %3d extra %3d hints differ %3d by ordinal %s"
            % (
                k,
                v["exe"],
                v["ours"],
                v["common"],
                v["same_order_in_common"],
                len(v["missing"]),
                len(v["extra"]),
                v["hint_differs"],
                v["by_ordinal"],
            )
        )
    print("  missing imports by cause: %s" % i["missing_by_cause"])
    e = res["exports"]
    print(
        "exports: %s %d, ours %s %d; missing %s; extra %s"
        % (
            e["module_name"]["exe"],
            e["count"]["exe"],
            e["module_name"]["ours"],
            e["count"]["ours"],
            e["missing"],
            e["extra"],
        )
    )
    r = res["resources"]
    print(
        "resources: exe %d, ours %d, identical %d, same order: %s, .rsrc vsize %s vs %s"
        % (
            r["count"]["exe"],
            r["count"]["ours"],
            r["data_identical"],
            r["order_same"],
            r["vsize"]["exe"],
            r["vsize"]["ours"],
        )
    )
    print("tls: exe %s; ours %s" % (res["tls"]["exe"], res["tls"]["ours"]))
    print(
        "load config differs in: %s"
        % {
            k: (
                res["load_config"]["exe"][k],
                (res["load_config"]["ours"] or {}).get(k),
            )
            for k in res["load_config"]["differs"]
        }
    )
    print("debug: exe %s; ours %s" % (res["debug"]["exe"], res["debug"]["ours"]))
    print("entry: %s" % res["entry"])


if __name__ == "__main__":
    main()
