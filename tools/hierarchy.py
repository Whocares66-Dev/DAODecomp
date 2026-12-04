"""Index executable class records, matched annotations and outstanding pipeline work."""

import argparse
import csv
import json
import os
import re
import tempfile
from collections import defaultdict
from pathlib import Path

import classdb
import classview
import daodb
import next as picker

OUT = daodb.REPO / "build/out/hierarchy.json"


def save_json(path, value, indent=None):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(
        "w", encoding="utf-8", dir=path.parent, delete=False
    ) as f:
        tmp = Path(f.name)
        try:
            json.dump(
                value,
                f,
                ensure_ascii=False,
                indent=indent,
                separators=None if indent else (",", ":"),
            )
            f.write("\n")
        except BaseException:
            f.close()
            tmp.unlink()
            raise
    try:
        os.replace(tmp, path)
    finally:
        tmp.unlink(missing_ok=True)


def owner(address):
    row = daodb.table().get(address, {})
    if row.get("kind") != "function":
        return ""
    name = row["name"]
    if name.startswith(("Stub::", "Unwind@", "Catch@", "Catch_All@", "EhHandler@")):
        return ""
    by_name = classview.split_owner(name)[0]
    sub, cls, how = daodb.subsystems().get(row["id"], ("", "", ""))
    if how == "owner" or sub.startswith(("Compiler:", "Linker:")):
        return ""
    return by_name or cls


def eligible(address, row, included):
    """Membership predicates from next.candidates, without the sort cost or claim exclusion."""
    sub, _, how = daodb.subsystems().get(row["id"], ("unknown", "", ""))
    name = row["name"]
    if (
        sub == "unknown"
        or how == "owner"
        or sub.startswith(("Compiler:", "Linker:"))
        or (not name and not sub.startswith("ThirdParty:") and address not in included)
        or name.startswith(("Stub::", "Unwind@", "Catch@", "Catch_All@", "EhHandler@"))
        or chr(96) in name
        or name.endswith("::except_block")
    ):
        return False
    facts = daodb.facts(address) or {}
    if not any(int(lo, 16) == address for lo, _ in facts.get("ranges", [])):
        return False
    dis = facts.get("disassembly", "")
    n = facts.get("instructions", 9)
    if n <= 2 and re.search(
        r": (?:SUB|ADD) ECX, ?-?0x[\da-f]+\s*\n[\da-f]{8}: JMP ", dis, re.I
    ):
        return False
    jump = re.search(r"^[\da-f]{8}: JMP 0x([\da-f]{8})\s*$", dis, re.I | re.M)
    return not (
        n == 1 and jump and daodb.table().get(int(jump[1], 16), {}).get("name") == name
    )


def record():
    return dict(bases=[], vftables=[], matched=[], open=[], complete=True)


def namespace_names(matched):
    """A qualified free function actually declared inside a namespace is not a member."""
    names = {"std", "stdext"}
    with (daodb.REPO / "dev/proven-definitions.tsv").open(encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            if row["kind"] != "free":
                continue
            scope, _ = classview.split_owner(row["library_name"])
            if (
                not scope
                or scope in names
                or matched.get(int(row["address"], 16), (None, None, None))[2]
                != row["file"]
            ):
                continue
            try:
                code = classdb.strip(
                    (daodb.REPO / row["file"]).read_text(encoding="utf-8")
                )
            except FileNotFoundError:
                continue
            # Qualified nested scopes can also represent classes nested in namespaces.
            # Only exclude scopes for which the complete namespace chain is present.
            pattern = r"\s*".join(
                r"\bnamespace\s+" + re.escape(n) + r"\s*\{" for n in scope.split("::")
            )
            if re.search(pattern, code):
                names.add(scope)
    return names


def build():
    classes = defaultdict(record)
    for cls in daodb.structs():
        classes[cls]
    if not daodb.VTABLES.is_dir():
        raise ValueError(f"missing vtable store {daodb.VTABLES}")
    for path in sorted(daodb.VTABLES.glob("*.json")):
        v = json.loads(path.read_text(encoding="utf-8"))["value"]
        entry = classes[v["class"]]
        for key in ("bases", "vftables"):
            for item in v.get(key, []):
                if item not in entry[key]:
                    entry[key].append(item)
        for base in entry["bases"]:
            classes[base["class"]]
    stored = {int(t["address"], 16) for v in classes.values() for t in v["vftables"]}
    for addr, row in daodb.table().items():
        if row["kind"] != "data" or addr in stored:
            continue
        table = re.fullmatch(r"(.+)::vftable(?:_at_([\da-fA-F]+))?", row["name"])
        if table:
            classes[table[1]]["vftables"].append(
                dict(
                    address=f"0x{addr:08X}",
                    slots=[],
                    offset=int(table[2] or "0", 16),
                    slots_known=False,
                    source="address library only",
                )
            )
    matched = classdb.build()["funcs"]
    namespaces = namespace_names(matched) - classes.keys()
    excluded = picker.compiler_made() | picker.library_covered()
    included = picker.queue_included()
    triaged = {}
    for path in (daodb.REPO / "build/triage").glob("0x*.json"):
        try:
            reason = json.loads(path.read_text(encoding="utf-8"))["reason"]
        except FileNotFoundError:
            continue
        triaged[int(path.stem, 16)] = not reason.lower().startswith(
            "compiler-generated"
        )
    for addr, row in sorted(daodb.table().items()):
        cls = owner(addr)
        if not cls or cls in namespaces:
            continue
        item = dict(address=f"0x{addr:08X}", name=row["name"])
        if addr in matched:
            classes[cls]["matched"].append(dict(item, file=matched[addr][2]))
        elif addr not in excluded and chr(96) not in row["name"]:
            open_work = (
                triaged[addr] if addr in triaged else eligible(addr, row, included)
            )
            if open_work:
                classes[cls]["open"].append(item)
                classes[cls]["complete"] = False
    return dict(sorted(classes.items()))


def order(classes):
    """Topologically visit complete ancestry, including intermediate bases without source."""
    done, visiting, blocked, result = set(), set(), set(), []

    def visit(name):
        if name in done:
            return True
        if name in visiting or name in blocked or not classes[name]["complete"]:
            return False
        visiting.add(name)
        ok = all(visit(b["class"]) for b in classes[name]["bases"])
        visiting.remove(name)
        if ok:
            done.add(name)
            result.append(name)
        else:
            blocked.add(name)
        return ok

    for name in sorted(classes):
        visit(name)
    return result


def select(classes, cls):
    """A bare template name selects all known specializations as a single work item."""
    names = [
        n
        for n in classes
        if n == cls
        or (
            "<" not in cls
            and n.startswith(cls + "<")
            and n.endswith(">")
            and daodb.strip_templates(n) == cls
        )
    ]
    if not names:
        raise ValueError(f"unknown class {cls}")
    return {n: classes[n] for n in names}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--order", action="store_true")
    args = ap.parse_args()
    classes = build()
    save_json(OUT, classes)
    if args.order:
        for name in order(classes):
            print(name)
    else:
        print(f"{len(classes)} classes in {OUT}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
