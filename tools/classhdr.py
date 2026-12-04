#!/usr/bin/env python3
"""Pilot: turn `classview.py <Class>` into a shareable header (include/<path>/<Class>.h).

usage: python tools/classhdr.py GUI::GUIPaperdoll > include/GUI/GUIPaperdoll.h

Choices (all of them are knobs for the later hand edit):
 * flat class: no bases (inherited bytes are padding, since the files' stand-ins do the same);
 * virtuals in slot order, gaps filled with vfNN placeholders; secondary vftable slots are dropped;
 * every proven offset becomes an anonymous union of all names/types seen there that are complete in the header
   (primitives, pointers, arrays of them); by-value class types become padding (no name offered);
 * methods copied verbatim except those mentioning a template (cannot be forward declared);
 * every qualified or capitalised type named in a signature or pointer member is forward declared.
"""

import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO / "tools"))
from classview import PRIM  # noqa: E402

BUILTIN = set(k for k in PRIM if "::" not in k and k[0].islower()) | {
    "void",
    "unsigned",
    "int",
    "char",
    "float",
    "bool",
    "short",
    "long",
    "double",
    "const",
    "unsigned char",
    "unsigned int",
    "unsigned short",
    "unsigned long",
    "signed",
    "uint8_t",
    "uint16_t",
    "uint32_t",
    "int32",
    "uint8",
    "uint16",
    "int8_t",
    "int16_t",
    "int32_t",
    "wchar_t",
    "size_t",
}
IDENT = re.compile(r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*")
SCALAR = {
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
    "uint8_t": 1,
    "uint16_t": 2,
    "uint32_t": 4,
    "int32": 4,
    "uint8": 1,
}


TYPEMAP = {
    "int32": "int",
    "uint8_t": "unsigned char",
    "uint16_t": "unsigned short",
    "uint32_t": "unsigned int",
    "uint8": "unsigned char",
    "int8_t": "char",
    "int16_t": "short",
    "int32_t": "int",
    "uint16": "unsigned short",
}


def type_size(t):
    t = t.strip()
    if t.endswith("*"):
        return 4
    return SCALAR.get(t)


def idents(sig):
    """type names in a declaration: the return type and parameter types, not the function or parameter names."""
    sig = re.sub(r"\s*throw\(\)", "", sig)
    sig = re.sub(r"\b(virtual|static|const|inline|operator)\b", " ", sig)
    pieces = []
    m = re.match(r"^(.*?)\(([^()]*)\)\s*;?$", sig.strip())
    if m:
        head = m.group(1).split()
        pieces.append(" ".join(head[:-1]))  # return type (drop function name)
        for raw_prm in m.group(2).split(","):
            prm = raw_prm.strip()
            prm = (
                re.sub(r"\s+\w+$", "", prm)
                if re.search(r"[\w*&]\s+\w+$", prm)
                and not re.fullmatch(r"\w+\s+\w+", prm)
                else re.sub(r"\s+\w+$", "", prm)
                if len(prm.split()) > 1 and prm.split()[-1] not in BUILTIN
                else prm
            )
            pieces.append(prm)
    else:
        pieces.append(sig)
    out = set()
    for pc in pieces:
        for mm in IDENT.finditer(pc):
            w = mm.group(0)
            if (
                w in BUILTIN
                or w.startswith("vf")
                or (w[0].islower() and "::" not in w)
                or w.startswith("_")
            ):
                continue
            if re.fullmatch(r"0x[0-9A-Fa-f]+|\d+", w):
                continue
            out.add(w)
    return out


def parse(qual):
    short = qual.split("::")[-1]
    cv = subprocess.run(
        [sys.executable, str(REPO / "tools" / "classview.py"), qual],
        capture_output=True,
        text=True,
        check=False,
    ).stdout
    lines = cv.splitlines()
    virt = {}  # slot -> decl text
    sec = []
    meths = []
    members = []  # (off, [(type, name)], first=(type,name))
    sect = "v"
    params = set()
    for ln in lines:
        s = ln.strip()
        if s.startswith("// matched methods"):
            sect = "m"
            continue
        if s.startswith("// data members"):
            sect = "d"
            continue
        if (
            s.startswith("//")
            or not s
            or s.startswith(("class", "struct", "public:", "}", "namespace"))
        ):
            continue
        if sect == "v" and s.startswith("virtual"):
            mm = re.match(r"(virtual .+?);\s*(?://|/\*)(.*)$", s)
            if not mm:
                continue
            m2 = re.search(r"slot (\d+)", mm.group(2))
            if not m2:
                continue
            secondary = "of the table at" in mm.group(2)
            decl = re.sub(r"/\*.*?\*/", "", mm.group(1)).strip()
            decl = re.sub(r"\s+", " ", decl)
            if (
                decl.startswith("virtual void ") is False
                and re.match(r"virtual\s+\w", decl) is None
            ):
                continue
            if "<" in decl:
                decl = "virtual void vf%d()" % int(m2.group(1))
            if "()" not in decl and "(" in decl and decl.endswith(")") is False:
                continue
            decl = re.sub(r"\s*=\s*0\s*$", "", decl)
            decl = re.sub(
                r"\b(?:vf[0-9A-Fa-f]+|_purecall)\(", "vf%d(" % int(m2.group(1)), decl
            )
            if secondary:
                if (
                    re.search(r"\bvf\d+\(", decl) is None
                    and "matched," in mm.group(2)
                    and "not yet" not in mm.group(2)
                ):
                    sec.append(decl.replace("virtual ", "", 1) + ";")
                    params |= idents(decl)
                continue
            virt[int(m2.group(1))] = decl + ";"
            params |= idents(decl)
        elif sect == "m":
            mm = re.match(r"(.+?);\s*//", s) or re.match(r"(.+?;)\s*$", s)
            if not mm:
                continue
            d = mm.group(1).rstrip(";") + ";"
            if "<" in d:
                continue
            meths.append(d)
            params |= idents(d)
        elif sect == "d":
            if s.startswith("//") or " unproven" in s:
                continue
            mm = re.match(r"(.+?);\s*//\s*\+0x([0-9A-Fa-f]+)\s*(.*)$", s)
            if not mm:
                continue
            decl, off, rest = mm.group(1), int(mm.group(2), 16), mm.group(3)
            alts = [decl]
            ma = re.search(r"also: (.*)$", rest)
            if ma:
                alts.extend(
                    a.group(1).strip()
                    for a in re.finditer(
                        r"(.+?) \((?:own|used|structs\.csv|base-of-matched), \d+ files\)(?:, )?",
                        ma.group(1),
                    )
                )
            ents = []
            for raw_a in alts:
                m3 = re.match(
                    r"^(.+?)\[(.+)\]\s+(\w+)$", raw_a
                )  # int[0x20000 / 4] name
                a = (
                    "%s %s[%s]" % (m3.group(1), m3.group(3), m3.group(2))
                    if m3 and not re.search(r"\w\s+\w+\[", raw_a)
                    else raw_a
                )
                m4 = re.match(r"^(.+?)\s+(\w+)(\[.+\])?$", a)
                if not m4 or "<" in a or "?" in a:
                    continue
                t, n, arr = m4.group(1).strip(), m4.group(2), m4.group(3)
                t = TYPEMAP.get(t, t)
                ents.append((t, n, arr))
            members.append((off, ents))
    mx = re.search(r"sizeof\(" + re.escape(short) + r"\) == (0x[0-9A-Fa-f]+)", cv)
    total = int(mx.group(1), 16) if mx else None
    bases = [
        (b, int(o, 16))
        for b, o in re.findall(
            r"(\S+) \+0x([0-9A-Fa-f]+)",
            (re.search(r"bases at offsets: (.*)", cv) or [0, ""])[1]
            if re.search(r"bases at offsets: (.*)", cv)
            else "",
        )
    ]
    if not bases:
        mb = re.search(r"^(?:class|struct) \S+ : public ([\w:]+)", cv, re.M)
        bases = [(mb.group(1), 0)] if mb else []
    return dict(
        virt=virt,
        meths=meths + sec,
        members=members,
        total=total,
        params=params,
        bases=bases,
    )


def sources(short):
    """(path, text) of every src file that mentions the class, preferring the pristine original that consolidate.py saved
    for files it has already converted (their own declarations are gone from src)."""
    import consolidate

    texts = {}
    for p in consolidate.SRC.rglob("*.cpp"):
        try:
            texts[str(p.relative_to(REPO)).replace("\\", "__").replace("/", "__")] = (
                p.read_bytes().decode("utf-8", "replace")
            )
        except OSError:
            pass
    store = consolidate.LOGDIR / "orig" / short
    if store.is_dir():
        for q in store.iterdir():
            try:
                texts[q.name] = q.read_bytes().decode("utf-8", "replace")
            except OSError:
                pass
    return [(k, v) for k, v in texts.items() if short in v]


def mine(qual):
    """method declarations found in the files' own blocks of the class (callee methods classview does not list)."""
    import collections
    import consolidate

    cnt = collections.Counter()
    short = qual.split("::")[-1]
    for _p, tx in sources(short):
        for a, b, _ns in consolidate.find_blocks(tx, qual):
            body = tx[a:b]
            body = body[body.index("{") + 1 : body.rindex("}")]
            body = re.sub(r"//[^\n]*|/\*.*?\*/", "", body, flags=re.S)
            depth = 0
            flat = []
            for ch in body:  # drop inline bodies and nested braces
                if ch == "{":
                    depth += 1
                elif ch == "}":
                    depth -= 1
                    if depth == 0:
                        flat.append(";")
                elif depth == 0:
                    flat.append(ch)
            for raw_st in "".join(flat).split(";"):
                st = re.sub(r"\s+", " ", raw_st).strip()
                if (
                    not st
                    or "(" not in st
                    or "<" in st
                    or "=" in st
                    or st.startswith(
                        (
                            "virtual",
                            "friend",
                            "typedef",
                            "using",
                            "public",
                            "private",
                            "template",
                        )
                    )
                ):
                    continue
                st = re.sub(r"^(public|private|protected):\s*", "", st)
                mm = re.search(r"(~?\w+)\s*\(", st)
                if (
                    not mm
                    or mm.group(1).startswith("vf")
                    or mm.group(1) == short
                    or mm.group(1).startswith("~")
                    or re.search(r"\b(operator)\b", st)
                ):
                    continue
                if not re.match(
                    r"^(static\s+)?[\w:\s\*&]+?[\s\*&]\w+\s*\(.*\)\s*(const)?$", st
                ):
                    continue
                cnt[st + ";"] += 1
    return cnt


def mine_statics(qual):
    import consolidate

    names = set()
    short = qual.split("::")[-1]
    for _p, tx in sources(short):
        for a, b, _ns in consolidate.find_blocks(tx, qual):
            body = tx[a:b]
            body = body[body.index("{") + 1 :]
            depth_free = re.sub(
                r"(?:struct|class)\s+\w+\s*\{[^{}]*\}\s*;", "", body
            )  # nested types out
            for m in re.finditer(r"static\s+[\w:]+\s+(\w+)\s*;", depth_free):
                names.add(m.group(1))
    return names


def main():
    qual = sys.argv[1]
    short = qual.split("::")[-1]
    nss = qual.split("::")[:-1]
    d = parse(qual)
    virt, meths, members, total, params = (
        d["virt"],
        d["meths"],
        d["members"],
        d["total"],
        d["params"],
    )
    flat = "--noflat" not in sys.argv
    seen_cls = {qual}
    todo = list(d["bases"]) if flat else []
    while todo:
        b, boff = todo.pop(0)
        if b in seen_cls:
            continue
        seen_cls.add(b)
        try:
            bd = parse(b)
        except Exception:
            continue
        for slot, decl in bd["virt"].items():
            if boff == 0 and slot not in virt:
                virt[slot] = decl
            elif boff and not re.search(r"\bvf\d+\(", decl) and "~" not in decl:
                meths.append(decl.replace("virtual ", "", 1))
        for m in bd["meths"]:
            if re.match(r"(static\s+)?~?\w+\(", m) or re.match(r"(virtual\s+)?~", m):
                continue  # constructors and destructors of a flattened base
            if m not in meths:
                meths.append(m)
        for off, ents in bd["members"]:
            members.append((off + boff, ents))
        params |= bd["params"]
        if boff == 0 and bd["total"] and not total:
            pass
        todo += [(bb, bo + boff) for bb, bo in bd["bases"]]
    members.sort(key=lambda x: x[0])

    # fill virtual slots
    nslots = max(virt) + 1 if virt else 0
    vlines = ["    " + virt.get(i, "virtual void vf%d();" % i) for i in range(nslots)]

    mined = mine(qual)
    for d_, _n in mined.most_common():
        meths.append(d_)
        params |= idents(d_)

    TYPEWORDS = {
        "int",
        "short",
        "char",
        "long",
        "float",
        "double",
        "bool",
        "void",
        "unsigned",
        "signed",
        "wchar_t",
    }

    def strip_name(prm):
        prm = prm.strip()
        prm = re.sub(r"\s*=.*$", "", prm)
        toks = re.findall(r"[\w:]+|[*&]", prm)
        if (
            len(toks) >= 2
            and re.fullmatch(r"\w+", toks[-1])
            and toks[-1] not in TYPEWORDS
            and toks[-2] not in ("unsigned", "signed")
        ):
            toks = toks[:-1] if toks[-2] not in ("const",) else toks
        elif len(toks) >= 2 and toks[-1] in ("*", "&"):
            pass
        return "".join(toks)

    def key(d):
        mm = re.search(
            r"(~?\w+)\s*\(([^)]*)\)\s*(const)?\s*(?:throw\(\))?\s*;?\s*$",
            re.sub(r"\s*throw\(\)", "", d).rstrip(";") + ";",
        )
        if not mm:
            return d
        prms = (
            [strip_name(x) for x in mm.group(2).split(",")]
            if mm.group(2).strip() not in ("", "void")
            else []
        )
        return (mm.group(1), tuple(prms), bool(mm.group(3)))

    vkeys = {key(v) for v in virt.values()}
    vnames = {key(v)[0] for v in virt.values()}
    uniq_m, seen_k = [], set()
    for m in meths:
        k = key(m)
        if (
            k in seen_k
            or k in vkeys
            or (k[0] in vnames and m.lstrip().startswith("static") is False and False)
        ):
            continue
        seen_k.add(k)
        uniq_m.append(m)
    meths = uniq_m

    fwd = set()
    out = []
    out.append(
        "// Shared declaration of %s, generated by tools/classhdr.py from tools/classview.py, then tuned by hand."
        % qual
    )
    out.append(
        "// Flat (no bases): inherited bytes are padding. Members at one offset are an anonymous union of every name seen."
    )
    out.append("#ifndef %s_H" % re.sub(r"\W", "_", qual.upper()))
    out.append("#define %s_H" % re.sub(r"\W", "_", qual.upper()))
    if any("__m128" in m for m in meths):
        out.append("#include <xmmintrin.h>")
    body = []
    pos = 4 if virt else 0
    used = {m.split("(")[0].split()[-1] for m in meths if "(" in m} | {
        key(v)[0] for v in virt.values()
    }
    padn = 0

    def pad(upto):
        nonlocal pos, padn
        if upto > pos:
            body.append("    char pad_%04X[0x%X];" % (pos, upto - pos))
            pos = upto

    merged = {}
    for off, ents in members:
        merged.setdefault(off, []).extend(ents)
    offs = sorted(merged)
    primary = {e[0][1] for e in merged.values() if e}
    for idx, off in enumerate(offs):
        ents = merged[off]
        nxt = offs[idx + 1] if idx + 1 < len(offs) else (total or off + 4)
        width = nxt - off if nxt > off else 4
        if off < pos:
            continue
        good, guarded = [], []
        for t, n, arr in ents:
            cnt = 1
            if arr:
                try:
                    cnt = eval(arr[1:-1], {}, {})
                except Exception:
                    continue
            sz = type_size(t)
            if sz is None:
                if re.fullmatch(r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*", t) and t not in (
                    "void",
                    "auto",
                ):
                    guarded.append(
                        (t, n, arr or "")
                    )  # by-value class: only if the file defines that class itself
                continue
            if sz * cnt > width:
                continue
            good.append((t, n, arr or ""))
            if t.endswith("*"):
                fwd |= idents(t)
        seen = set(used)
        uniq = []
        for gi, (t, n, a) in enumerate(good):
            if n in seen or (gi and n in primary):
                continue
            seen.add(n)
            uniq.append((t, n, a))
        guarded = [
            (t, n, a)
            for t, n, a in guarded
            if n not in seen and n not in primary - {ents[0][1]} and not seen.add(n)
        ]
        if not uniq and not guarded:
            continue
        used.update(n for t, n, a in uniq + guarded)
        pad(off)
        if guarded:
            # DAOH_NOUNION (set by consolidate.py after a union error): the first by-value member alone, exact width
            t0, n0, a0 = guarded[0]
            body.append(
                "#if defined(DAOH_NOUNION) && defined(DAOH_HAS_%s)"
                % t0.replace("::", "_")
            )
            body.append("    %s %s%s;  // +0x%X" % (t0, n0, a0, off))
            body.append("#ifdef DAOH_NOUNION_PAD")
            body.append(
                "    char padw_%X[0x%X - sizeof(%s)%s];"
                % (off, width, t0, " * (%s)" % a0[1:-1] if a0 else "")
            )
            body.append("#else")
            body.append(
                "    typedef char chk_%X_%s[sizeof(%s)%s == 0x%X ? 1 : -1];"
                % (off, n0, t0, " * (%s)" % a0[1:-1] if a0 else "", width)
            )
            body.append("#endif")
            body.append("#else")
            body.append("    union {  // +0x%X" % off)
            for t, n, a in uniq:
                body.append("        %s %s%s;" % (t, n, a))
            for t, n, a in guarded:
                body.append("#ifdef DAOH_HAS_%s" % t.replace("::", "_"))
                body.append("        %s %s%s;" % (t, n, a))
                body.append("#endif")
            body.append("        char slot_%X[0x%X];" % (off, width))
            body.append("    };")
            for t, n, a in guarded:
                body.append("#ifdef DAOH_HAS_%s" % t.replace("::", "_"))
                body.append(
                    "    typedef char chk_%X_%s[sizeof(%s)%s <= 0x%X ? 1 : -1];"
                    % (off, n, t, " * (%s)" % a[1:-1] if a else "", width)
                )
                body.append("#endif")
            body.append("#endif")
            pos = off + width
            continue
        size = max(
            type_size(t) * (eval(a[1:-1], {}, {}) if a else 1) for t, n, a in uniq
        )
        if len(uniq) == 1:
            t, n, a = uniq[0]
            body.append("    %s %s%s;  // +0x%X" % (t, n, a, off))
        else:
            body.append("    union {  // +0x%X" % off)
            for t, n, a in uniq:
                body.append("        %s %s%s;" % (t, n, a))
            body.append("    };")
        pos = off + size
    if total:
        pad(total)
    fwd |= params
    fwd.discard(short)
    fwd.discard(qual)
    ns_fwd = {}
    for f in sorted(fwd):
        if (
            f == qual
            or f.endswith("::" + short)
            and f[: -len(short) - 2].split("::") == nss
        ):
            continue
        parts = f.split("::")
        ns_fwd.setdefault("::".join(parts[:-1]), []).append(parts[-1])
    for ns, names in sorted(ns_fwd.items()):
        if ns == "":
            out.append(" ".join("class %s;" % n for n in names))
        else:
            ns_open = "".join("namespace %s { " % p for p in ns.split("::"))
            out.append(
                ns_open
                + " ".join("class %s;" % n for n in names)
                + " "
                + "}" * len(ns.split("::"))
            )
    out.extend("namespace %s {" % n for n in nss)
    out.append("class %s {" % short)
    out.append("public:")
    gci = any("GetClassInfo" in v for v in virt.values())
    vlines = [
        (
            "#ifdef DAOH_GCI_GUARD_T\n    %s\n#else\n%s\n#endif"
            % (re.sub(r"GetClassInfo", "vf%d" % i, vl.strip()), vl)
        )
        if "GetClassInfo" in vl
        else vl
        for i, vl in enumerate(vlines)
    ]
    if gci:
        out.append("#ifdef DAOH_GCI_GUARD_T")
        out.append(
            "    struct GetClassInfo { static DAOH_GCI_GUARD_T s_guard; };   // function-local-static guard idiom"
        )
        out.append("#endif")
    out.extend(
        "#ifdef DAOH_STATIC_%s\n    static DAOH_STATIC_%s %s;\n#endif" % (sn, sn, sn)
        for sn in sorted(mine_statics(qual))
        if sn != "s_guard"
    )
    out += vlines
    out += ["    " + m for m in sorted(set(meths))]
    out += body
    out.append("};")
    out.extend("}" for _ in nss)
    out.append("#endif")
    print("\n".join(out))


if __name__ == "__main__":
    main()
