#!/usr/bin/env python3
"""One reconciled C++ declaration of a class, merged from everything matched code proves about it.

usage: python tools/classview.py GUI::DragonAgeGUISystem          print the merged declaration
       python tools/classview.py CCCreature --asserts             ... plus typedef offset/size checks (compile-time)
       python tools/classview.py 'ECBase::ECDynArray<?>'          a template: every instance's rows merged, generic T

Sources (all read only):
- dev/proven-layouts.tsv      member offset/type/name rows; role own > base-of-matched > used. Per offset the row with
                              the best (role, files) wins; the others are kept in a comment. A weaker member that
                              overlaps a stronger one is dropped (named in the stronger one's comment).
- dev/proven-definitions.tsv  exact definition lines of matched functions: the method signatures.
- vtables store (daodb)       direct bases, virtual slot order and names; unmatched slots are marked.
- data/structs.csv            sizeof, and fields as the weakest source.
It is a reference to copy from, not a compilable file: stand-in types it mentions may be missing, and unproven bytes are
padding. Every member carries `// +0xOFF` and, where its proof is thin, a mark saying so.
"""

import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO


class _Rank(dict):
    """A role's rank; an `-unnamed` role (export_layouts.py, 2026-11-21: the row's only class evidence is an unnamed
    function) ranks just below its plain role, as weaker evidence."""

    def __missing__(self, role):
        if role.endswith("-unnamed"):
            return self[role[: -len("-unnamed")]] - 0.5
        raise KeyError(role)


RANK = _Rank({"own": 3, "base-of-matched": 2, "used": 1, "structs.csv": 0})
FIX = {
    "uint": "unsigned int",
    "ushort": "unsigned short",
    "uchar": "unsigned char",
    "byte": "unsigned char",
    "ulong": "unsigned long",
    "undefined4": "int",
    "undefined2": "short",
    "undefined1": "char",
    "dword": "unsigned int",
    "word": "unsigned short",
    "longlong": "__int64",
    "ulonglong": "unsigned __int64",
    "undefined": "char",
    "undefined8": "__int64",
}
PRIM = {
    "char": 1,
    "unsigned char": 1,
    "signed char": 1,
    "bool": 1,
    "short": 2,
    "unsigned short": 2,
    "wchar_t": 2,
    "int": 4,
    "unsigned int": 4,
    "long": 4,
    "unsigned long": 4,
    "float": 4,
    "double": 8,
    "__int64": 8,
    "unsigned __int64": 8,
    "__m128": 16,
    "Vector4f": 16,
    "Vec4f": 16,
    "Math::Vector4f": 16,
    "Vector3": 12,
    "Quaternion": 16,
    "std::wstring": 28,
    "std::string": 28,
}
HEAD = ("static", "virtual", "inline", "extern")


# ---------------------------------------------------------------- name helpers


def depth0(s, ch):
    """Indexes of ch outside <> and ()."""
    d, out = 0, []
    for i, c in enumerate(s):
        if c in "<(":
            d += 1
        elif c in ">)":
            d -= 1
        elif d == 0 and c == ch:
            out.append(i)
    return out


def split_owner(name):
    """'A::B<x::y>::f(int)' -> ('A::B<x::y>', 'f')"""
    paren = [i for i, c in enumerate(name) if c == "("][:1]
    head = name[: paren[0]] if paren else name
    d, last = 0, -1
    for i in range(len(head) - 1):
        c = head[i]
        if c == "<":
            d += 1
        elif c == ">":
            d -= 1
        elif d == 0 and head[i : i + 2] == "::":
            last = i
    return (head[:last], head[last + 2 :]) if last >= 0 else ("", head)


def member_decl(definition, owner):
    """The definition line of a method with its `Owner::` qualifier removed, as an in-class declaration."""
    pre = definition.split("(")[0]
    d, last = 0, -1
    for i in range(len(pre) - 1):
        c = pre[i]
        if c == "<":
            d += 1
        elif c == ">":
            d -= 1
        elif d == 0 and pre[i : i + 2] == "::":
            last = i
    if last < 0:
        return definition + ";"
    d, start = 0, 0
    for i in range(last - 1, -1, -1):
        c = pre[i]
        if c == ">":
            d += 1
        elif c == "<":
            d -= 1
        elif d == 0 and c in " *&":
            start = i + 1
            break
    return (definition[:start] + definition[last + 2 :]).strip() + ";"


# ---------------------------------------------------------------- the sources

_CACHE = {"layouts": None, "defs": None}


def layouts():
    if _CACHE["layouts"] is None:
        loaded = {}
        with open(
            REPO / "dev" / "proven-layouts.tsv", encoding="utf-8", newline=""
        ) as f:
            for r in csv.DictReader(f, delimiter="\t"):
                loaded.setdefault(r["class"], []).append(r)
        # a member whose files disagreed on its class and was decided (tools/member_types.py): the decided type
        # leads, so new files declare it the same way (addr-lib-agent types a member only when files agree)
        dec = REPO / "dev" / "member-type-decisions.tsv"
        if dec.exists():
            with open(dec, encoding="utf-8", newline="") as f:
                for d in csv.DictReader(f, delimiter="\t"):
                    rows = loaded.get(d["class"], [])
                    same = [
                        r for r in rows if r["offset"].upper() == d["offset"].upper()
                    ]
                    if not same or not d.get("chosen_type"):
                        continue
                    best = max(same, key=lambda r: int(r.get("files") or 0))
                    named = [
                        r
                        for r in same
                        if r["type"].replace(" ", "").rstrip("*").split("::")[-1]
                        == d["chosen_type"].replace(" ", "").rstrip("*").split("::")[-1]
                    ]
                    lead = dict(named[0] if named else best)
                    lead.update(
                        type=d["chosen_type"]
                        + ("" if d["chosen_type"].endswith("*") else "*"),
                        role="own",
                        files=str(10**6),
                        used_in_bodies=str(10**6),
                    )
                    rows.append(lead)
        _CACHE["layouts"] = loaded
    return _CACHE["layouts"]


def definitions():
    """(by owner class, by address) from proven-definitions.tsv; only rows that read as a function definition."""
    if _CACHE["defs"] is None:
        by_owner, by_addr = {}, {}
        with open(
            REPO / "dev" / "proven-definitions.tsv", encoding="utf-8", newline=""
        ) as f:
            for r in csv.DictReader(f, delimiter="\t"):
                d = r["proven_definition"]
                if (
                    r["kind"] == "free"
                    or "(" not in d
                    or d.lstrip().startswith(("void* g_", "template"))
                    or " g_0_" in d
                ):
                    continue
                r["addr"] = int(r["address"], 16)
                owner, _ = split_owner(r["library_name"])
                by_owner.setdefault(owner, []).append(r)
                by_addr[r["addr"]] = r
        _CACHE["defs"] = (by_owner, by_addr)
    return _CACHE["defs"]


def layout_rows(cls):
    keys = layouts()
    short = split_owner(cls)[1] if "::" in cls else cls
    if cls.endswith("<?>"):
        base = split_owner(cls[:-3])[1]
        match = [k for k in keys if k.startswith("?$" + base + "@")]
    else:
        match = [k for k in keys if k == cls or (k == short and "::" in cls)]
    return [r for k in match for r in keys[k]]


def resolve(cls):
    """A template instance (ECDynArray<float>) is viewed as its generic form (ECDynArray<?>) when only that has data."""
    if (
        "<" not in cls
        and not definitions()[0].get(cls)
        and definitions()[0].get(cls + "<?>")
    ):
        return (
            cls + "<?>"
        )  # packet.py strips template arguments from a method's class name
    if (
        "<" in cls
        and not cls.endswith("<?>")
        and not definitions()[0].get(cls)
        and not layout_rows(cls)
    ):
        g = cls[: cls.index("<")] + "<?>"
        if definitions()[0].get(g) or layout_rows(g):
            return g
    return cls


def class_defs(cls):
    return definitions()[0].get(cls, [])


# ---------------------------------------------------------------- types and widths


def fixtype(t):
    t = re.sub(
        r"\[(0x[0-9a-fA-F]+)\]",
        lambda mm: "[%d]" % int(mm.group(1), 16),
        t.strip().lstrip(":"),
    )
    for k, v in FIX.items():
        t = re.sub(r"\b%s\b" % k, v, t)
    return t


def tsize(t, width):
    """(size, align, trusted) of a member type; width is the tsv's figure, used when the type is not known."""
    t = t.strip()
    t = re.sub(r"\[(0x[0-9a-fA-F]+)\]", lambda mm: "[%d]" % int(mm.group(1), 16), t)
    m = re.match(r"^(.*?)\s*\[(\d+)\]$", t)
    if m:
        es, al, ok = tsize(
            m.group(1),
            max(int(width) // max(int(m.group(2)), 1), 1) if width.isdigit() else 4,
        )
        return es * int(m.group(2)), al, ok
    if t.endswith("*") or t.endswith("&"):
        return 4, 4, True
    if t in PRIM:
        return PRIM[t], min(PRIM[t], 16) if PRIM[t] <= 16 else 4, True
    if t.startswith(
        ("std::vector<", "ECBase::ECDynArray<", "SmartData::Attribute<")
    ) and t.endswith(">"):
        return 16, 4, True
    w = int(width) if str(width).isdigit() else 0
    return w, 4, False


def storage_type(t, size):
    """A declarable type for a row whose type the tsv leaves as '?' (or a bare unknown)."""
    return {1: "char", 2: "short", 4: "int"}.get(size, None)


class Member:
    def __init__(self, off, typ, name, size, align, trusted, role, files, example):
        self.off, self.typ, self.name, self.size, self.align = (
            off,
            typ,
            name,
            size,
            align,
        )
        self.trusted, self.role, self.files, self.example = (
            trusted,
            role,
            files,
            example,
        )
        self.alts, self.overlaps = [], []

    @property
    def key(self):
        # a bare template name or '?' says less than a full type: it loses to a complete one of the same role
        bare = (
            self.typ == "?"
            or re.fullmatch(
                r"(SmartData::|ECBase::|::)?(Attribute|ECDynArray|Stub)", self.typ
            )
            is not None
        )
        return (RANK[self.role], 0 if bare else 1, self.files, self.size)


def gather_members(cls, rows_extra=True):
    """candidate Members per offset, merged by (offset, type, name)"""
    cand = {}
    for r in layout_rows(cls):
        off = int(r["offset"], 16)
        typ = fixtype(r["type"])
        if typ in ("?", ""):
            typ = "?"
        size, align, trusted = tsize(typ, r["width"])
        if typ == "?" and not size:
            size = int(r["width"]) if r["width"].isdigit() else 4
        k = (off, typ, r["field"])
        files = int(r["files"] or 0)
        if k in cand:
            m = cand[k]
            m.files += files
            if RANK[r["role"]] > RANK[m.role]:
                m.role = r["role"]
        else:
            cand[k] = Member(
                off,
                typ,
                r["field"],
                size,
                align,
                trusted,
                r["role"],
                files,
                r["example_file"],
            )
    if rows_extra:
        for r in daodb.structs().get(cls, []):
            if r["field"] == "sizeof" or r["field"].lower() in (
                "vptr",
                "vftable",
                "vtable",
                "vfptr",
                "__vftable",
            ):
                continue
            off = int(r["offset"], 16)
            typ = fixtype(r["type"])
            size, align, trusted = tsize(typ, r["size"])
            k = (off, typ, r["field"])
            if k not in cand:
                cand[k] = Member(
                    off,
                    typ,
                    r["field"],
                    size,
                    align,
                    trusted,
                    "structs.csv",
                    1,
                    "data/structs.csv",
                )
    return list(cand.values())


def reconcile(members, start, limit=None):
    """Choose non-overlapping members, strongest first; returns (chosen sorted by offset, dropped count)."""
    by_off = {}
    for m in members:
        by_off.setdefault(m.off, []).append(m)
    winners = []
    for ms in by_off.values():
        ms.sort(key=lambda m: m.key, reverse=True)
        w = ms[0]
        w.alts = [
            "%s %s (%s, %d files)" % (a.typ, a.name, a.role, a.files) for a in ms[1:5]
        ]
        winners.append(w)
    placed, dropped = [], 0
    for w in sorted(winners, key=lambda m: (m.key, -m.off), reverse=True):
        if w.off < start or (limit and w.off >= limit) or w.size <= 0:
            dropped += 1
            continue
        hit = [p for p in placed if w.off < p.off + p.size and p.off < w.off + w.size]
        if hit:
            hit[0].overlaps.append("%s %s +0x%X" % (w.typ, w.name, w.off))
            dropped += 1
            continue
        if w.trusted and w.align > 1 and w.off % w.align:
            dropped += 1
            continue
        placed.append(w)
    return sorted(placed, key=lambda m: m.off), dropped


# ---------------------------------------------------------------- the class


def vt(cls):
    rec = daodb.vtable_record(cls)
    return rec["value"] if rec else {"bases": [], "vftables": []}


def class_size(cls):
    for r in daodb.structs().get(cls, []):
        if r["field"] == "sizeof":
            return int(r["size"], 0)
    return None


def virtual_lines(cls, v, short_name):
    import packet

    out, done = [], set()
    for t in v.get("vftables", []):
        for s in t["slots"]:
            new, over = s.get("declared") == cls, s.get("defined") == cls
            if not (new or over):
                continue
            fn = int(s["function"], 16)
            fname = s["name"] or ""
            if "`" in fname and "deleting destructor" not in fname:
                continue  # an adjustor thunk: the compiler makes it for a secondary-base override, nothing to declare
            where = "slot %d" % s["slot"] + (
                " of the table at +%d" % t["offset"] if t.get("offset") else ""
            )
            if "deleting destructor" in fname:
                key = "~"
                if key in done:
                    continue
                done.add(key)
                mt = definitions()[1].get(fn)
                out.append(
                    "    virtual ~%s();  // %s, 0x%08X%s"
                    % (short_name, where, fn, ", matched" if mt else "")
                )
                continue
            mt = definitions()[1].get(fn)
            pure = fn == packet.PURECALL
            if mt and fname and not fname.startswith(("FUN_", "Stub::")):
                d = member_decl(mt["proven_definition"], cls)
                if not d.startswith("virtual"):
                    d = "virtual " + d
                note = "matched, 0x%08X" % fn
            else:
                alt = packet.slot_names().get((s.get("declared"), s["slot"]))
                nm, addr = (
                    (fname, fn)
                    if fname and not fname.startswith(("FUN_", "Stub::"))
                    else (alt or ("", fn))
                )
                if nm:
                    d = (
                        packet.method_decl(addr, nm, virtual=True)
                        or "virtual void vf%02X();" % s["slot"]
                    )
                    mt2 = definitions()[1].get(addr)
                    if mt2:
                        d = "virtual " + member_decl(
                            mt2["proven_definition"], cls
                        ).replace("virtual ", "", 1)
                else:
                    d = "virtual void vf%02X();" % int(s["offset"], 16)
                if pure:
                    d = d.rstrip(";") + " = 0;"
                note = (
                    "not yet matched"
                    + (", pure" if pure else "")
                    + (", named after %s" % nm if nm and nm != fname else "")
                )
            key = (
                d.split("(")[0] + str(t.get("extends")) + str(s["slot"])
                if over and not new
                else (True, s["slot"], t.get("extends"))
            )
            if key in done:
                continue
            done.add(key)
            tag = "new" if new else "override"
            if "not yet matched" in note:
                out.append("    %s  /* %s %s, %s */" % (d, tag, where, note))
            else:
                out.append("    %s  // %s %s, %s" % (d, tag, where, note))
    return out


def build(cls, member_filter=None, method_filter=None, notes=None):
    """-> (lines, stats). member_filter: None or a set of offsets to keep; method_filter: None or a set of addresses."""
    v = vt(cls)
    template = cls.endswith("<?>")
    plain = cls[:-3] if template else cls
    ns_parts = split_owner(plain)[0].split("::") if split_owner(plain)[0] else []
    name = split_owner(plain)[1]
    direct = [b for b in v.get("bases", []) if b.get("direct")]
    has_virt = any(t for t in v.get("vftables", []))
    # data
    size = class_size(cls)
    start = 0
    base_note = ""
    if direct:
        bs = class_size(direct[0]["class"])
        if bs:
            start = bs
            if len(direct) > 1:
                base_note = (
                    "secondary base(s) sit inside what follows: "
                    + ", ".join(
                        "%s at +0x%X" % (b["class"], b["offset"]) for b in direct[1:]
                    )
                    + "; "
                )
            base_note += "bases occupy +0..+0x%X (%s sizeof, structs.csv)" % (
                bs,
                direct[0]["class"],
            )
        else:
            base_note = (
                "size of base %s unknown: members below its end may be listed"
                % direct[0]["class"]
            )
    elif has_virt:
        start = 4
    defs = class_defs(cls)
    if not direct and not has_virt and any(r["kind"] == "virtual" for r in defs):
        has_virt, start = (
            True,
            4,
        )  # no RTTI record (a template): the matched virtuals say there is a vftable pointer
    all_members = gather_members(cls)
    inherited = [m for m in all_members if m.off < start]
    limit = size
    if template and not size:
        bm = [m.off + m.size for m in all_members if m.role == "base-of-matched"]
        limit = (
            max(bm) if bm else None
        )  # rows past the end of a base-of-matched row come from bigger classes using it
    chosen, dropped = reconcile(all_members, start, limit)
    shown = [
        m
        for m in chosen
        if member_filter is None
        or any(m.off <= o < m.off + m.size for o in member_filter)
    ]
    # methods
    meth = []
    seen_decl = {}
    virt_addrs = set()
    vlines = virtual_lines(cls, v, name) if v.get("vftables") else []
    for line in vlines:
        mm = re.search(r"0x([0-9A-F]{8})", line)
        if mm:
            virt_addrs.add(int(mm.group(1), 16))
    for r in sorted(defs, key=lambda r: (split_owner(r["library_name"])[1], r["addr"])):
        if r["addr"] in virt_addrs or (
            method_filter is not None and r["addr"] not in method_filter
        ):
            continue
        d = member_decl(r["proven_definition"], cls)
        if r["kind"] == "static" and not d.startswith("static"):
            d = "static " + d
        if (
            r["kind"] == "virtual"
            and not v.get("vftables")
            and not d.startswith("virtual")
        ):
            d = "virtual " + d
        if d in seen_decl:
            seen_decl[d].append(r["addr"])
            continue
        seen_decl[d] = [r["addr"]]
        meth.append(d)
    meth = [
        "    %s  // %s"
        % (
            d,
            ", ".join("0x%08X" % a for a in seen_decl[d][:3])
            + (" +%d more" % (len(seen_decl[d]) - 3) if len(seen_decl[d]) > 3 else ""),
        )
        for d in meth
    ]
    meth_addr = {a for d in seen_decl.values() for a in d}
    L = []
    L.append(
        "// Merged view of %s (classview.py): %d matched methods, %d proven members."
        % (cls, len(defs), len(chosen))
    )
    L.append(
        '// Marks: [thin] = proven by one weak use only; [type?] = type unknown, width from the tsv; "also:" = other'
    )
    L.append(
        "// names/types seen at that offset (not chosen). Padding is unproven bytes: keep offsets, do not delete it."
    )
    if template:
        L.append(
            "// Template: rows of every instance merged; T is the element type. Per-instance sizes may differ."
        )
    L += ["namespace %s {" % n for n in ns_parts]
    if template:
        L.append("template<class T>")
    bases = ""
    if direct:
        bases = " : " + ", ".join(
            "%spublic %s" % ("virtual " if b.get("virtual") else "", b["class"])
            for b in direct
        )
    L.append("class %s%s {" % (name, bases))
    if len(direct) > 1:
        L.append(
            "    // bases at offsets: "
            + ", ".join("%s +0x%X" % (b["class"], b["offset"]) for b in direct)
        )
    L.append("public:")
    if vlines:
        L.append(
            "    // virtual functions, in vftable slot order (new ones first, then overrides). An override only overrides if the base"
        )
        L.append(
            "    // you declare has that virtual: with a padded stand-in base, drop the overrides (and those of secondary tables)."
        )
        L += vlines
    elif has_virt is False and not direct:
        pass
    if meth:
        L.append(
            "    // matched methods%s (exact signatures)"
            % (" not in the vtable listing above" if vlines else "")
        )
        L += meth
    if method_filter is not None and len(defs) > len(meth_addr) + len(virt_addrs):
        L.append(
            "    // ... %d more matched methods: python tools/classview.py %s"
            % (len(defs) - len(meth_addr) - len(virt_addrs), cls)
        )
    L.append(
        "    // data members at their proven offsets%s"
        % ("; " + base_note if base_note else "")
    )
    if has_virt and not direct:
        L.append("    // +0x0 vftable pointer (compiler-made)")
    pos = start
    used_names = set()
    for m in shown:
        if m.name in used_names:
            m.name = "%s_%X" % (m.name, m.off)
            m.alts.append("(name already used at another offset)")
        used_names.add(m.name)
        if m.off > pos:
            L.append(
                "    char pad_%04X[0x%X];  // +0x%X unproven" % (pos, m.off - pos, pos)
            )
        decl_t = m.typ
        thin = ""
        if m.typ == "?":
            decl_t = storage_type(m.typ, m.size)
            if decl_t is None:
                decl_t, name_sfx = "char", "[%d]" % m.size
            else:
                name_sfx = ""
            thin = " [type?]"
        else:
            name_sfx = ""
        am = re.match(r"^(.*?)(\[\d+\](?:\[\d+\])*)$", decl_t)
        if am and name_sfx == "":
            decl_t, name_sfx = am.group(1).strip(), am.group(2)
        if m.role in ("used", "structs.csv") and m.files <= 1:
            thin += " [thin]"
        elif not m.trusted and m.typ != "?":
            thin += " [width from tsv]"
        extra = ""
        if m.alts:
            extra += "; also: " + ", ".join(m.alts[:3])
        if m.overlaps:
            extra += "; overlapped by weaker: " + ", ".join(m.overlaps[:3])
        how = (
            "decided (dev/member-type-decisions.tsv)"
            if m.files >= 10**6
            else "%s, %d files" % (m.role, m.files)
        )
        L.append(
            "    %s %s%s;  // +0x%X %s%s%s"
            % (decl_t, m.name, name_sfx, m.off, how, thin, extra)
        )
        pos = m.off + m.size
    if member_filter is not None and len(shown) < len(chosen):
        L.append(
            "    // ... %d other proven members omitted here: python tools/classview.py %s"
            % (len(chosen) - len(shown), cls)
        )
    if size:
        if pos < size and member_filter is None:
            L.append(
                "    char pad_%04X[0x%X];  // +0x%X to the end, unproven"
                % (pos, size - pos, pos)
            )
        L.append(
            "    // static_assert(sizeof(%s) == 0x%X);  // structs.csv" % (name, size)
        )
    else:
        L.append(
            "    // sizeof unknown (structs.csv has none); members proven up to +0x%X"
            % pos
        )
    L.append("};")
    L += ["}" for _ in ns_parts]
    if inherited and direct:
        L.append(
            "// %d proven member rows lie inside the base (below +0x%X): see python tools/classview.py %s"
            % (len(inherited), start, direct[0]["class"] if direct else "?")
        )
    stats = dict(
        methods=len(defs),
        virtuals=len(vlines),
        members=len(chosen),
        dropped=dropped,
        size=size,
        start=start,
        last=pos,
        inherited=len(inherited),
        slots_unmatched=sum("not yet matched" in line for line in vlines),
    )
    return L, stats


def packet_section(cls, body, callees, max_lines=150):
    """Markdown for a packet: the merged class, or '' when fewer than 3 matched methods back it."""
    if not cls:
        return ""
    nl = chr(10)
    try:
        view = resolve(cls)
        if len(class_defs(view)) < 3:
            return ""
        lines, stats = build(view)
        cut = ""
        if len(lines) > max_lines:
            touched = {int(x, 16) for x in re.findall(r"\+ (0x[0-9a-f]+)\]", body)}
            lines, stats = build(
                view, method_filter=set(callees)
            )  # first drop the methods the function does not call
            if len(lines) > max_lines:
                lines, stats = build(
                    view, member_filter=touched, method_filter=set(callees)
                )
            cut = (
                " It was longer than %d lines, so matched methods it does not call (and, if still long, members its instructions do not touch) "
                "are left out; all virtuals stay; the full view is `python tools/classview.py %s`."
                % (max_lines, view)
            )
    except Exception as e:  # a packet must never fail for this
        return nl + "## The class so far" + nl + nl + "(classview failed: %s)" % e + nl
    head = "## The class so far (merged from %d matched methods)" % stats["methods"]
    text = (
        "Everything matched code proves about %s, reconciled: bases, virtuals in slot order, matched method "
        "signatures, data members at proven offsets (padding is unproven bytes). Copy what this function needs into your "
        "file; keep member names and types as given unless the bytes contradict them. [thin] means one weak use proved "
        "it. Types named here may need stand-ins.%s" % (view, cut)
    )
    return (
        nl
        + head
        + nl
        + nl
        + text
        + nl
        + nl
        + "```cpp"
        + nl
        + nl.join(lines)
        + nl
        + "```"
        + nl
    )


def asserts(cls, lines, stats):
    """typedef-style compile-time checks for the members declared in the view."""
    name = split_owner(cls[:-3] if cls.endswith("<?>") else cls)[1]
    out = []
    for line in lines:
        m = re.match(
            r"\s+[\w:<>,\* ]+? (\w+)(?:\[[^\]]*\])*;\s+// \+0x([0-9A-F]+) ", line
        )
        if m and not m.group(1).startswith("pad_"):
            out.append(
                "typedef char chk_%s[offsetof(%s, %s) == 0x%s ? 1 : -1];"
                % (m.group(1), name, m.group(1), m.group(2))
            )
    if stats["size"]:
        out.append(
            "typedef char chk_size[sizeof(%s) == 0x%X ? 1 : -1];"
            % (name, stats["size"])
        )
    return out


def main():
    argv = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not argv:
        print(__doc__)
        return 0
    cls = argv[0]
    flt = [a for a in sys.argv[1:] if a.startswith("--members=")]
    mf = {int(x, 16) for x in flt[0].split("=")[1].split(",")} if flt else None
    cls = resolve(cls)
    lines, stats = build(cls, member_filter=mf)
    print("\n".join(lines))
    if "--asserts" in sys.argv:
        print("#include <stddef.h>")
        print("\n".join(asserts(cls, lines, stats)))
    print("// stats: %s" % stats)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
