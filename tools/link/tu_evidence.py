"""Score rebuilt files against the GOG image without using the Stage-1 TU map.

Run build_objs.py --set plain first. The TSV gives one row per manifest unit.
The anchors TSV records GOG VAs in subsection order. A clean score means one
observed contribution consistent with the evidence; unknown gaps in the
original image cannot certify an exact first/last byte. A cut is a bracket,
unless an independently identified section boundary pins it down.
"""

import argparse
import bisect
import csv
import json
import re
import struct
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from itertools import groupby, pairwise
from pathlib import Path

import layout
import pch_build
from coff import Coff, DIR32
from tu_bounds import MAIN_END, buckets, regions
from common import gog
from ehtrees import trees, stubs, stub_users
from sections import gog_layout

KINDS = ("clean", "fragment", "merged", "stray", "unresolved")


@dataclass(frozen=True)
class Anchor:
    family: str
    va: int
    src: str
    symbol: str
    site: int = 0
    # GOG destination of an initializer, or main function owning an EH tree.
    owner_va: int = 0


@dataclass
class Body:
    src: str
    symbol: str
    cls: str
    end: int
    filename: str = ""
    packaged: bool = False


@dataclass
class Score:
    kind: str = "unresolved"
    peers: set = field(default_factory=set)
    evidence: list = field(default_factory=list)
    counts: Counter = field(default_factory=Counter)
    excluded: int = 0


def member_class(name, symbol):
    # A non-template VC8 member has an access/convention code A..X. Y/Z
    # designate free functions (including functions in a namespace).
    if (
        "<" in name
        or symbol.startswith("??_")
        or not re.match(r"^\?[^$]*?@@[A-X]", symbol)
    ):
        return ""
    return name.rpartition("::")[0]


def source_literal(image, va):
    """Only a whole relative __FILE__ literal. Keep directory identity."""
    raw = image.b(va, 512)
    if raw.startswith(b".\x00\\\x00"):
        s = raw[: len(raw) // 2 * 2].decode("utf-16le", "replace").partition("\0")[0]
    else:
        s = raw.partition(b"\0")[0].decode("ascii", "replace")
    return s.lower() if re.fullmatch(r"\.\\[\w .\\-]+\.(?:c|cpp|cxx)", s, re.I) else ""


def initializes(thunk, variable):
    if not thunk.startswith("??__E") or not thunk.endswith("@@YAXXZ"):
        return False
    target = thunk[5:-7]
    # VC8 embeds either the complete decorated data symbol (class static)
    # or its name and scope (namespace/global variable) in the thunk.
    return target in (
        variable,
        variable.removeprefix("_"),
        variable.removeprefix("?").partition("@@")[0],
    )


def private_funcinfos(image, reg):
    # Resolve the whole image, including functions absent from our manifest.
    # VC8 can fold a handler or FuncInfo independently of the parent body.
    groups = {n: (lo, hi) for n, lo, hi in gog_layout(image)["rows"]}
    funcs = trees(image, *groups[".xdata$x"])
    st = stubs(image, *reg["text$x"], funcs)
    base, size, _ = image.sec[".text"]
    sx = sorted(image.ib + image.d(p) for p in range(*groups[".rdata$sxdata"], 4))
    fi_by_handler = defaultdict(set)
    for fi, addrs in st.items():
        for a in addrs:
            i = bisect.bisect_right(sx, a) - 1
            if i >= 0:
                fi_by_handler[sx[i]].add(fi)
    users = stub_users(image, base, base + size, fi_by_handler)
    fi_sites = defaultdict(set)
    for handler, sites in users.items():
        for fi in fi_by_handler[handler]:
            fi_sites[fi].update(sites)
    private_fi = {}
    for handler, candidates in fi_by_handler.items():
        if len(candidates) == 1:
            fi = next(iter(candidates))
            if len(users.get(handler, ())) == 1 and len(fi_sites[fi]) == 1:
                private_fi[next(iter(fi_sites[fi])) + 1] = fi
    return private_fi


def definition_owners(objects, pch_objects):
    strong, duplicate, definitions = {}, set(), Counter()
    for src, path in objects.items():
        strong[src], pick_any = layout.coff_ext_defs(path)
        definitions.update(strong[src] | pick_any)
        duplicate.update(pick_any)
    for path in pch_objects:
        strong_pch, pick_any = layout.coff_ext_defs(path)
        definitions.update(strong_pch | pick_any)
        duplicate.update(pick_any)
    duplicate.update(n for n, count in definitions.items() if count > 1)
    unique = {s: names - duplicate for s, names in strong.items()}
    owners = {n: s for s, names in unique.items() for n in names}
    return unique, owners, duplicate


def scan(manifest, objects, image, pch_objects):
    reg = regions(image)
    private_fi = private_funcinfos(image, reg)
    unique, owners, duplicate = definition_owners(objects, pch_objects)
    occurrences = Counter(
        int(r["address"], 16)
        for row in manifest.values()
        for r in row.get("results") or []
        if r.get("symbol") and r["address"] != "?"
    )
    anchors, bodies, skipped, neutral = set(), {}, Counter(), {}
    # Resolve global definitions from actual matched operands, including
    # references from a different TU. Statics have a file-qualified key.
    addresses = defaultdict(set)
    data_defs, initializers = {}, []
    initialized = defaultdict(set)
    for src, path in sorted(objects.items()):
        obj = Coff(path)
        for s in obj.symbols.values():
            if s["section"] <= 0 or s["storage"] not in (2, 3):
                continue
            sec = obj.sections[s["section"]]
            name = s["name"]
            if (
                sec["name"] not in (".data", ".bss", ".rdata")
                or name == sec["name"]
                or sec["flags"] & layout.IMAGE_SCN_LNK_COMDAT
                or name.startswith("$")
            ):
                continue
            if s["storage"] == 2 and owners.get(name) != src:
                continue
            key = (src if s["storage"] == 3 else "", name)
            data_defs[key] = (src, sec["name"])

        local_va = {}
        for r in manifest[src].get("results") or []:
            name = r.get("symbol")
            if not name or r["address"] == "?" or not r.get("match"):
                skipped[src] += 1
                continue
            va = int(r["address"], 16)
            sym = obj.defined(name)
            if not sym:
                skipped[src] += 1
                continue
            sec = obj.sections[sym["section"]]
            end = va + r["size"]
            local_va[name] = va
            # /Gy packages ordinary external functions as NODUPLICATES.
            # Selection alone never proves a cut. Pick-any, associative,
            # and multiply defined functions cannot identify their owner.
            shared = (
                name in duplicate
                or occurrences[va] != 1
                or (
                    sec["flags"] & layout.IMAGE_SCN_LNK_COMDAT
                    and name not in unique[src]
                )
            )
            if shared:
                skipped[src] += 1
                if name in duplicate and occurrences[va] == 1:
                    neutral[va] = end
            main = (
                not shared
                and reg["text"][0] <= va < MAIN_END
                and sec["name"] == ".text"
            )
            filenames = set()
            for offset, idx, typ in sec["relocs"]:
                pos = offset - sym["value"]
                site = va + pos
                if (
                    typ != DIR32
                    or not (0 <= pos <= r["size"] - 4)
                    or site not in image.relocs
                ):
                    continue
                t = obj.symbols[idx]
                n = t["name"]
                addend = struct.unpack_from("<I", sec["data"], offset)[0]
                addr = (image.d(site) - addend) & 0xFFFFFFFF
                key = (src if t["storage"] == 3 else "", n)
                addresses[key].add((addr, site))
                # A generated dynamic initializer names its variable. Require
                # its matched body to address that exact definition.
                if initializes(name, n) and t["section"] > 0:
                    target_sec = obj.sections[t["section"]]
                    if (
                        target_sec["name"] in (".bss", ".data")
                        and not target_sec["flags"] & layout.IMAGE_SCN_LNK_COMDAT
                    ):
                        initialized[src, name].add(addr)
                if main and n == "__ehhandler$" + name and site in private_fi:
                    anchors.add(
                        Anchor(".xdata$x", private_fi[site], src, name, site, va)
                    )
                if not main or addend or not reg["rdata"][0] <= addr < reg["rdata"][1]:
                    continue
                if n.startswith("??_C@"):
                    anchors.add(Anchor("string pool", addr, src, n, site, va))
                    filename = source_literal(image, addr)
                    if filename:
                        filenames.add(filename)
                elif n.startswith("??_7") and addr - 4 in image.relocs:
                    col = image.d(addr - 4)
                    if (
                        reg["rdata$r"][0] <= col < reg["rdata$r"][1]
                        and col + 12 in image.relocs
                    ):
                        anchors.add(Anchor("vftable", addr, src, n, site, va))
                        anchors.add(Anchor("RTTI locator", col, src, n, addr - 4))
            if main:
                body = Body(
                    src,
                    name,
                    member_class(r["name"], name),
                    end,
                    packaged=bool(sec["flags"] & layout.IMAGE_SCN_LNK_COMDAT),
                )
                if len(filenames) == 1:
                    body.filename = filenames.pop()
                bodies[va] = body
                anchors.add(Anchor(".text", va, src, name))

        for sec in obj.sections[1:]:
            if sec["name"] != ".CRT$XCU" or sec["flags"] & layout.IMAGE_SCN_LNK_COMDAT:
                continue
            for _, idx, typ in sec["relocs"]:
                t = obj.symbols[idx]
                if typ == DIR32:
                    initializers.append((src, t["name"], local_va.get(t["name"])))

    for key, (src, secname) in data_defs.items():
        hits = addresses.get(key, ())
        vas = {va for va, _ in hits}
        if len(vas) == 1:
            va = vas.pop()
            region = secname[1:]
            if reg[region][0] <= va < reg[region][1]:
                anchors.add(
                    Anchor(secname, va, src, key[1], min(site for _, site in hits))
                )
    slots = defaultdict(list)
    for slot in range(*reg["crt"], 4):
        if slot in image.relocs:
            slots[image.d(slot)].append(slot)
    for src, name, annotated_va in initializers:
        va = annotated_va
        if va is None:
            hits = {v for v, _ in addresses.get(("", name), ())}
            va = hits.pop() if len(hits) == 1 and owners.get(name) == src else None
        if (
            occurrences[va] <= 1
            and len(slots.get(va, ())) == 1
            and name not in duplicate
        ):
            targets = initialized[src, name]
            anchors.add(
                Anchor(
                    ".CRT$XCU",
                    slots[va][0],
                    src,
                    name,
                    va,
                    next(iter(targets)) if len(targets) == 1 else 0,
                )
            )

    markers = sorted(
        a
        for a in image.relocs
        if reg["data"][0] <= a < reg["data"][1]
        and reg["rdata"][0] <= image.d(a) < reg["rdata"][1]
        and image.b(image.d(a), 15) == b"bad allocation\0"
    )
    return anchors, bodies, neutral, skipped, markers


def class_runs(starts, bodies, neutral, image):
    """Unknown functions and non-padding gaps interrupt a same-class witness."""
    run, end = [], 0
    for va in starts:
        if va >= MAIN_END:
            break
        body = bodies.get(va)
        if run and (
            va < end or va - end >= 16 or image.b(end, va - end).strip(b"\xcc\x90")
        ):
            yield run
            run = []
        if body and body.cls:
            if run and bodies[run[-1]].cls != body.cls:
                yield run
                run = []
            run.append(va)
            end = body.end
        elif va in neutral and not body:
            end = neutral[va]
        else:
            if run:
                yield run
            run = []
    if run:
        yield run


def initializer_constraints(scores, tracks, anchors, markers):
    # A reference proves a global's address, but by itself cannot place its
    # definition with the referring code. A matched initializer and its
    # ordinary XCU slot tie the definition to a compiler contribution.
    initialized = [a for a in anchors if a.family == ".CRT$XCU" and a.owner_va]
    targets = Counter(a.owner_va for a in initialized)
    slots = Counter(a.va for a in initialized)
    paired = {
        (a.src, a.owner_va): a
        for a in initialized
        if targets[a.owner_va] == slots[a.va] == 1
    }
    for src, records in tracks[".data"].items():
        aa = [a for a in records if (src, a.va) in paired]
        for left, right in pairwise(aa):
            i = bisect.bisect_right(markers, left.va)
            if i < len(markers) and markers[i] < right.va:
                scores[src].kind = "merged"
                scores[src].evidence.append(
                    f".data {left.va:#010x} {left.symbol} | "
                    f"_bad_alloc_Message {markers[i]:#010x} | {right.va:#010x} {right.symbol}"
                )

    # Different objects have the same order in every subsection. Opposite
    # order of two private initialized variables and their ordinary XCU slots
    # therefore places them (and the slots between) in a single object.
    slot_owners = defaultdict(set)
    for a in anchors:
        if a.family == ".CRT$XCU":
            slot_owners[a.va].add(a.src)
    for family in (".data", ".bss"):
        by_addr = sorted(
            (a.va, paired[a.src, a.va].va, a.src)
            for a in anchors
            if a.family == family and (a.src, a.va) in paired
        )
        for i, (v1, slot1, src1) in enumerate(by_addr):
            for v2, slot2, src2 in by_addr[i + 1 :]:
                if slot1 <= slot2 or v1 == v2:
                    continue
                files = {src1, src2}
                for slot, owners in slot_owners.items():
                    if slot2 < slot < slot1 and len(owners) == 1:
                        files.update(owners)
                if len(files) == 1:
                    continue
                for src in files:
                    if scores[src].kind == "clean":
                        scores[src].kind = "fragment"
                    scores[src].peers.update(files - {src})
                    scores[src].evidence.append(
                        f"{family} {v1:#010x} < {v2:#010x}, "
                        f"initialized by XCU slots {slot1:#010x} > {slot2:#010x}"
                    )


def classify(srcs, anchors, bodies, runs, markers, edges):
    scores = {src: Score() for src in srcs}
    tracks = defaultdict(lambda: defaultdict(list))
    for a in sorted(anchors, key=lambda a: (a.family, a.va, a.src, a.symbol, a.site)):
        tracks[a.family][a.src].append(a)
    for family, files in tracks.items():
        for src, aa in files.items():
            scores[src].counts[family] = len({a.va for a in aa})
            if family in (".text", ".data", ".bss", ".CRT$XCU", ".rdata"):
                scores[src].kind = "clean"

    def share(group, why):
        files = {bodies[v].src for v in group}
        if len(files) < 2:
            return
        for src in files:
            scores[src].kind = "fragment"
            scores[src].peers.update(files - {src})
            own = [v for v in group if bodies[v].src == src]
            scores[src].evidence.append(
                f"{why}, {src} at " + ", ".join(f"{v:#010x}" for v in own)
            )

    named = defaultdict(list)
    coherent = set()
    for va, b in sorted(bodies.items()):
        if b.filename:
            named[b.filename].append(va)
            coherent.add(va)
    # A relative filename can recur in a different project. Never join
    # through another named source or across a debug-bucket boundary.
    named_order = sorted(v for vs in named.values() for v in vs)
    for (name, _), members in groupby(
        named_order, lambda v: (bodies[v].filename, bisect.bisect_right(edges, v))
    ):
        group = list(members)
        share(
            group, f"{name} in matched bodies " + ", ".join(f"{v:#010x}" for v in group)
        )
    for run in runs:
        # Debug buckets have incompatible compiler settings. Never bridge
        # their boundaries with a same-class claim.
        for _, members in groupby(run, lambda v: bisect.bisect_right(edges, v)):
            group = list(members)
            if len(group) > 1:
                coherent.update(group)
            share(
                group,
                f"{bodies[group[0]].cls} contiguous .text {group[0]:#010x}..{group[-1]:#010x}",
            )

    # In each independently ordered section, two distinct original source
    # identities inside a file's extent force a cut. EH records must have a
    # single referring function. Shared read-only pools have no such property.
    fi_users = Counter(a.va for a in anchors if a.family == ".xdata$x")
    private_eh = {
        a.owner_va for a in anchors if a.family == ".xdata$x" and fi_users[a.va] == 1
    }
    rooted = {v for v, b in bodies.items() if b.filename or not b.packaged} | (
        coherent & private_eh
    )
    # Constructors and destructors can be separated by unannotated adjustor
    # thunks. Count their references to the same class's own vftable+COL as
    # positive observations. Pooled tables never supply a cut endpoint.
    table_users = defaultdict(set)
    for a in anchors:
        if a.family == "vftable":
            b = bodies[a.owner_va]
            if (
                b.symbol.startswith(("??0", "??1"))
                and layout.daodb.demangle(a.symbol) == b.cls + "::vftable"
            ):
                table_users[a.va, b.cls].add(a.owner_va)
    for users in table_users.values():
        if len(users) > 1:
            coherent.update(users)
    for family in (".text", ".xdata$x"):
        files = tracks[family]
        labels = []
        for aa in files.values():
            for a in aa:
                v = a.va if family == ".text" else a.owner_va
                if bodies[v].filename and (family == ".text" or fi_users[a.va] == 1):
                    labels.append((a.va, bodies[v].filename))
        labels.sort()
        positions = [v for v, _ in labels]
        for src, records in files.items():
            # Even NODUPLICATES /Gy bodies can be ICF keepers. An unnamed
            # packaged endpoint needs a class run and a private GOG EH tree.
            aa = [
                a
                for a in records
                if (a.va if family == ".text" else a.owner_va) in rooted
            ]
            if family == ".xdata$x":
                aa = [a for a in aa if fi_users[a.va] == 1]
            if not aa:
                continue
            i = bisect.bisect_left(positions, aa[0].va)
            j = bisect.bisect_right(positions, aa[-1].va)
            for (left, n1), (right, n2) in pairwise(labels[i:j]):
                if n1 != n2:
                    scores[src].kind = "merged"
                    scores[src].evidence.append(
                        f"{family} cut ({left:#010x} {n1}, {right:#010x} {n2}]"
                    )

    # EH-bearing, separately retained functions provide the debug bucket
    # witness. Ordinary folded leaves can appear on either side.
    for src, aa in tracks[".xdata$x"].items():
        code = sorted(
            a.owner_va for a in aa if fi_users[a.va] == 1 and a.owner_va in rooted
        )
        for left, right in pairwise(code):
            i = bisect.bisect_right(edges, left)
            if i < len(edges) and edges[i] <= right:
                scores[src].kind = "merged"
                scores[src].evidence.append(
                    f".text {left:#010x} | debug bucket boundary "
                    f"{edges[i]:#010x} | {right:#010x} (distinct EH records)"
                )

    initializer_constraints(scores, tracks, anchors, markers)

    # A stray has a positively identified home in a different existing file.
    # A renamed file alone, or an isolated distant function, proves nothing.
    for src, sc in scores.items():
        if sc.kind != "merged":
            continue
        own = Path(src).name.lower()
        origins = {b.filename for b in bodies.values() if b.src == src and b.filename}
        if own not in {Path(n).name for n in origins}:
            continue
        for name in sorted(origins):
            homes = {
                bodies[v].src
                for v in named[name]
                if Path(bodies[v].src).name.lower() == Path(name).name
            }
            if len(homes) == 1 and src not in homes:
                sc.kind = "stray"
                sc.peers.update(homes)
                sc.evidence.append(
                    f"{name} at "
                    + ", ".join(
                        f"{v:#010x}" for v in named[name] if bodies[v].src == src
                    )
                )
    # Positive clean witness. A family represented on both sides of another
    # observed owner leaves an open question unless a separate cut is known.
    # Pool users, ICF keepers and header COMDATs do not divide the run.
    ordered = sorted((v, bodies[v].src) for v in coherent | rooted)
    islands = defaultdict(list)
    for src, rows in groupby(ordered, key=lambda row: row[1]):
        vs = [v for v, _ in rows]
        islands[src].append((vs[0], vs[-1]))
    for src, sc in scores.items():
        if sc.kind != "clean":
            continue
        intervals = islands[src]
        if len(intervals) == 1:
            lo, hi = intervals[0]
            sc.evidence.append(f"one observed .text run {lo:#010x}..{hi:#010x}")
        elif len(intervals) > 1:
            sc.kind = "unresolved"
            sc.evidence.append(
                "separated .text runs without a proven cut: "
                + ", ".join(f"{lo:#010x}..{hi:#010x}" for lo, hi in intervals)
            )
        elif sc.counts[".CRT$XCU"] or not sc.counts[".text"]:
            # A data-only unit may have established addresses but no positive
            # code placement. Report the observed extents, preserving an open
            # result if another ordinary contribution falls between them.
            for family in (".CRT$XCU", ".data", ".bss", ".rdata"):
                records = tracks[family].get(src)
                if not records:
                    continue
                lo, hi = records[0].va, records[-1].va
                sc.evidence.append(f"{family} {lo:#010x}..{hi:#010x}")
                if any(
                    lo < a.va < hi
                    for other, rows in tracks[family].items()
                    if other != src
                    for a in rows
                ):
                    sc.kind = "unresolved"
                    sc.evidence.append(
                        "intervening definition; original owner unproven"
                    )
                    break
        else:
            sc.kind = "unresolved"
            sc.evidence.append("isolated packaged bodies; no independent TU witness")
    return scores


def evaluate(manifest, objects, *, pch_objects=()):
    image = gog()
    anchors, bodies, neutral, skipped, markers = scan(
        manifest, objects, image, pch_objects
    )
    starts = sorted(
        v for v, r in layout.daodb.table().items() if r["kind"] == "function"
    )
    scores = classify(
        manifest,
        anchors,
        bodies,
        class_runs(starts, bodies, neutral, image),
        markers,
        sorted(buckets()),
    )
    for src, n in skipped.items():
        scores[src].excluded = n
    for src, score in scores.items():
        if not score.evidence:
            score.evidence.append(
                "no object" if src not in objects else "no uniquely owned placement"
            )
    return scores, anchors


def write(out, scores, anchors):
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(
            ("file", "score", "peers", "anchor_counts", "excluded_bodies", "evidence")
        )
        for src, s in sorted(scores.items()):
            w.writerow(
                (
                    src,
                    s.kind,
                    " | ".join(sorted(s.peers)),
                    json.dumps(s.counts, sort_keys=True),
                    s.excluded,
                    " | ".join(s.evidence),
                )
            )
    with out.with_name(out.stem + "-anchors.tsv").open(
        "w", encoding="utf-8", newline=""
    ) as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(("section", "gog_va", "file", "symbol", "witness_va", "owner_va"))
        for a in sorted(
            anchors, key=lambda x: (x.family, x.va, x.src, x.symbol, x.site)
        ):
            w.writerow(
                (
                    a.family,
                    f"{a.va:#010x}",
                    a.src,
                    a.symbol,
                    f"{a.site:#010x}" if a.site else "",
                    f"{a.owner_va:#010x}" if a.owner_va else "",
                )
            )


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--plain", type=Path, default=layout.L.LINK / "plain")
    ap.add_argument("--out", type=Path, default=layout.L.ROOT / "build/tu-evidence.tsv")
    args = ap.parse_args()
    manifest = json.loads((args.plain / "manifest.json").read_text(encoding="utf-8"))
    objects = {
        s: args.plain / "objs" / (s + ".obj") for s, r in manifest.items() if r["ok"]
    }
    root = args.plain.resolve().parents[2]
    pch_objects = pch_build.collect_pch_objects(args.plain / "pch_manifest.json")
    scores, anchors = evaluate(manifest, objects, pch_objects=pch_objects)
    for path in sorted((root / "src").rglob("*.cpp")):
        src = path.relative_to(root).as_posix()
        if src not in scores:
            why = (
                "PCH creator; header contributions have no independent source anchor"
                if pch_build.is_pch_source(path, root)
                else "no plain object in manifest"
            )
            scores[src] = Score(evidence=[why])
    write(args.out, scores, anchors)
    counts = Counter(s.kind for s in scores.values())
    print(
        f"{len(scores)} files, {len(anchors)} anchors: "
        + ", ".join(f"{k}={counts[k]}" for k in KINDS)
    )
    print(args.out)


if __name__ == "__main__":
    main()
