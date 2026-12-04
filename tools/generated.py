"""Read-only sweep of compiler-generated triage records over consolidated class objects."""

import argparse
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from functools import lru_cache
import json
import re
from pathlib import Path
import struct

import classcheck
import class_generated as gen
import classdb
import next as picker
import daodb
import hierarchy
import source_jobs


@lru_cache(maxsize=1)
def classes():
    return (
        json.loads(hierarchy.OUT.read_bytes())
        if hierarchy.OUT.is_file()
        else hierarchy.build()
    )


@lru_cache(maxsize=1)
def image():
    return classcheck.Pe(daodb.EXE)


def check_class(task):
    cls, paths, caller_refs = task
    try:
        report = classcheck.verify(
            daodb.REPO / paths["source"],
            cls,
            classes(),
            pe=image(),
            caller_refs=caller_refs,
        )
        slots = {
            s[
                "executable"
            ]: f"{table['address']} slot {s['slot']} refers to {s['symbol']}"
            for table in report["vftables"].get("tables", [])
            if table["status"] == "pass"
            for s in table.get("slot_checks", [])
        }
        return dict(
            name=cls,
            **paths,
            verified=report["verified"],
            generated=report["generated"],
            slots=slots,
            failures={
                k: report[k]["reason"]
                for k in ("compile", "functions", "size", "vftables", "rtti")
                if report[k]["status"] == "fail"
            },
        )
    except (OSError, ValueError, KeyError, struct.error) as exc:
        return dict(
            name=cls,
            **paths,
            verified=False,
            generated={},
            failures={"checker": str(exc)},
        )


def triage():
    found = {}
    for p in sorted((daodb.REPO / "build/triage").glob("0x*.json")):
        try:
            rec = json.loads(p.read_bytes())
        except FileNotFoundError:
            continue  # The coordinator may have filed it since glob().
        if rec["reason"].lower().startswith("compiler-generated"):
            found[int(p.stem, 16)] = rec
    return found


def audit(workers):
    selected = sorted(source_jobs.verified(daodb.REPO).items())
    todo = triage()
    with ProcessPoolExecutor(max_workers=workers) as pool:
        checked = list(
            pool.map(check_class, [(cls, paths, {}) for cls, paths in selected])
        )
        # A caller in one verified class may reference a helper defined only in another.
        # Recompile just the units that emitted an otherwise unlocated symbol. Conflicting
        # addresses (including folded aliases) are not a cross-unit identity witness.
        refs = defaultdict(dict)
        for unit in checked:
            if unit["verified"]:
                for sym, addresses in (
                    unit["generated"].get("caller_references", {}).items()
                ):
                    for addr, site in addresses.items():
                        refs[sym].setdefault(int(addr, 16), unit["source"] + " " + site)
        retry, positions = [], []
        for i, unit in enumerate(checked):
            unknown = {
                r["symbol"]
                for r in unit["generated"].get("results", [])
                if "address" not in r
            }
            known = {
                sym: next(iter(refs[sym].items()))
                for sym in unknown
                if len(refs[sym]) == 1
            }
            if known:
                retry.append((*selected[i], known))
                positions.append(i)
        for i, result in zip(positions, pool.map(check_class, retry), strict=True):
            checked[i] = result
    return todo, checked


def inventory(todo, checked):
    """Group by executable address. Folded helpers may have several valid emitting files."""
    catalog = {unit["name"]: unit for unit in checked}
    witnesses = defaultdict(list)
    associations = defaultdict(set)
    for unit in checked:
        for row in unit["generated"].get("results", []):
            if row.get("address"):
                witnesses[int(row["address"], 16)].append((unit, row))
    for cls, entry in classes().items():
        for table in entry["vftables"]:
            for slot in table["slots"]:
                a = int(slot["function"], 16)
                if a in todo:
                    associations[a].add(slot.get("defined") or cls)
    already = picker.matched()
    out = []
    for a, rec in sorted(todo.items()):
        dbrow = daodb.table().get(a, {})
        _, owner, method = daodb.subsystems().get(dbrow.get("id"), ("", "", ""))
        owner = owner or gen.split_owner(dbrow.get("name", ""))[0]
        family = daodb.strip_templates(owner)
        related = {c for c in (owner, family, *associations[a]) if c in catalog}
        hits = witnesses[a]

        def rank(hit, owner=owner, family=family):
            unit, row = hit
            grade = (
                0
                if row["status"] == "pass" and unit["verified"]
                else 1
                if row["status"] == "pass"
                else 2
                if row.get("symbol")
                else 3
            )
            return (
                grade,
                unit["name"] != owner,
                unit["name"] != family,
                unit["name"],
                row.get("symbol", ""),
            )

        item = dict(
            address=gen.hexva(a),
            name=dbrow.get("name") or rec.get("name") or "",
            owner=owner,
            already_annotated=a in already,
        )
        if hits:
            unit, row = min(hits, key=rank)
            ok = row["status"] == "pass" and unit["verified"]
            item.update(
                status="verified" if ok else "differs",
                unit=unit["name"],
                source=unit["source"],
                header=unit["header"],
                body=row,
            )
            if (
                row.get("class_review")
                and "vector deleting destructor" in item["name"]
                and row["kind"] == "scalar deleting destructor"
            ):
                item["review"] = (
                    "The executable has an array-deletion path. VC8 emitted the scalar form. Review the array-deletion use that requests the vector form."
                )
            if not unit["verified"]:
                item["check_failures"] = unit["failures"]
            if ok:
                if row.get("selector"):
                    item["filing"] = f"// FUNCTION: {gen.hexva(a)} {row['selector']}"
                else:
                    item["filing"] = "EH owner coverage through the matched parent"
        elif related:
            cls = (
                owner
                if owner in related
                else family
                if family in related
                else min(related)
            )
            unit = catalog[cls]
            item.update(
                status="differs", unit=cls, source=unit["source"], header=unit["header"]
            )
            item["reason"] = (
                "The current class check produced no object."
                if "compile" in unit["failures"]
                else "No independently identified emitted body for this address."
            )
            if not unit["verified"]:
                item["check_failures"] = unit["failures"]
            notes = " ".join(x.get("notes") or "" for x in rec.get("attempts", []))
            item["review"] = gen.fix_hint(
                item["name"] + " " + notes.lower(), missing=True
            )
            if item["review"] and "deleting destructor" in notes.lower():
                short = owner.rsplit("::", 1)[-1]
                block = dict(classdb.scan(daodb.REPO / unit["header"])[0]).get(
                    owner, ""
                )
                if re.search(
                    r"~" + re.escape(short) + r"\s*\(", block
                ) and not re.search(
                    r"virtual\s+~" + re.escape(short) + r"\s*\(", block
                ):
                    item["review"] = (
                        f"The header declares ~{short} without virtual. Check the destructor slot and its inherited signature."
                    )
            if item["address"] in unit.get("slots", {}):
                item["reason"] += " " + unit["slots"][item["address"]] + "."
            if method == "builds":
                item["reason"] += (
                    " The address library identifies the class whose vftable is installed."
                )
        else:
            item.update(
                status="no class", reason="No verified emitting class identified."
            )
        out.append(item)
    return out


def markdown(items, checked):
    count = Counter(i["status"] for i in items)
    checked_ok = sum(u["verified"] for u in checked)
    passed = {
        r["address"]
        for u in checked
        if u["verified"]
        for r in u["generated"].get("results", [])
        if r["status"] == "pass"
    }
    lines = [
        "# Compiler-generated function verification",
        "",
        f"**{count['verified']} verified through a class, {count['differs']} differ or lack an identified "
        f"body in an available class, and {count['no class']} have no verified emitting class.**",
        "",
        f"The audit read {len(items)} active compiler-generated triage records and checked "
        f"{len(checked)} catalogued class sources. {checked_ok} passed their current class checks. "
        f"Across those passing sources, {len(passed)} distinct executable addresses passed the generated-body "
        "comparison, including helpers outside triage.",
        "",
        "A generated match requires an identified COFF code symbol, an executable extent, and agreement on "
        "the complete relocated body. Vftable witnesses come from tables identified by RTTI. "
        "The checker follows handlers through their exception tables to the individual unwind and catch bodies. "
        "The generated section reports separately from the existing class acceptance criteria.",
        "",
        "The filing suggestions use the named FUNCTION annotation already read by daocheck and next.matched. "
        "Exception labels belong to their parent under the existing owner mechanism. "
        f"Of the triage addresses, {sum(i['already_annotated'] for i in items)} already have a FUNCTION annotation in src. "
        "Their existing coverage is independent of the class comparison. Each executable address counts once.",
        "",
        "## Verified through class",
        "",
    ]
    for it in (x for x in items if x["status"] == "verified"):
        row = it["body"]
        existing = (
            " An annotation already exists in src." if it["already_annotated"] else ""
        )
        lines.extend(
            [
                f"### {it['address']} · {row['kind']}",
                "",
                f"{it['source']} emitted ``{row['symbol']}`` ({row['size']} bytes, "
                f"{row['relocations']} relocations). Evidence includes {', '.join(row['evidence'])}.{existing}",
                "",
                "```cpp",
                it["filing"],
                "```",
                "",
            ]
        )
    lines.extend(["## Differs or lacks an identified emitted body", ""])
    for it in (x for x in items if x["status"] == "differs"):
        row = it.get("body", {})
        lines.extend(
            [
                f"### {it['address']} · {it['name']}",
                "",
                f"Class source `{it['source']}`. "
                + (
                    row.get("reason")
                    or it.get("reason")
                    or f"Compared ``{row.get('symbol', '')}`` against the executable."
                )
                + (" " + " ".join(row["errors"]) if row.get("errors") else ""),
                "",
            ]
        )
        if it.get("check_failures"):
            lines.extend(
                [
                    "Current class check failed in "
                    + ", ".join(it["check_failures"])
                    + ".",
                    "",
                ]
            )
        hint = it.get("review") or row.get("class_review")
        if it["already_annotated"]:
            lines.extend(
                ["An existing source annotation covers this address separately.", ""]
            )
        if hint:
            lines.extend([f"Class-edit review for `{it['header']}`. {hint}", ""])
        if row.get("diff"):
            lines.extend(
                [
                    "Executable on the left, class object on the right.",
                    "",
                    "```text",
                    *row["diff"],
                    "```",
                    "",
                ]
            )
    lines.extend(
        [
            "## No verified emitting class",
            "",
            "| Address | Address-library name | Attributed class | Already in src |",
            "|---|---|---|---|",
        ]
    )
    lines.extend(
        f"| {it['address']} | {it['name'].replace('|', '&#124;')} | {it['owner'] or 'Unknown'} | {'Yes' if it['already_annotated'] else ''} |"
        for it in items
        if it["status"] == "no class"
    )
    if checked_ok < len(checked):
        lines.extend(
            [
                "",
                "## Class checks that could not certify coverage",
                "",
                "| Class | Failed checks |",
                "|---|---|",
            ]
        )
        lines.extend(
            f"| {unit['name']} | {', '.join(unit['failures'])} |"
            for unit in checked
            if not unit["verified"]
        )
    return "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--workers", type=int, default=4)
    parser.add_argument(
        "--report",
        type=Path,
        default=daodb.REPO / "build/out/REPORT-compiler-generated.md",
    )
    args = parser.parse_args()
    if args.workers < 1:
        parser.error("--workers must be positive")
    todo, checked = audit(args.workers)
    items = inventory(todo, checked)
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(markdown(items, checked), encoding="utf-8")
    print(
        f"{len(checked)} class sources, {len(items)} set-asides",
        dict(Counter(x["status"] for x in items)),
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
