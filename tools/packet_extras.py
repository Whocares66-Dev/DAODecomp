"""Extra context for larger functions, as an experiment (2026-11-20): half the functions get it (ab_group 'B'), so its
effect on the match rate can be measured against the other half ('A').

- inline_candidates: small matched methods of this function's class and its callees' classes, with their bodies: the
  original may have inlined one of them where the agent writes a call (or the reverse).
- stack_map: the original's frame (locals reserved, callee-saved registers) and the stack slots its code touches.
- diagnose: the likely cause of a difference between the original and a candidate, for daocheck's report.
"""

import json
import re
import zlib

import capstone

_MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
_MD.detail = False


def ab_group(address):
    """'B' gets the extra context, 'A' does not: a fixed half of all functions, by a hash of the address."""
    return "B" if zlib.crc32(b"%08X" % address) % 2 else "A"


def _ins(code, address):
    return list(_MD.disasm(code, address))


# ---------- inline candidates ----------


def _body(path, address):
    """The source of the function annotated with address in path: the annotation line to the matching closing brace."""
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return ""
    m = re.search(r"//\s*FUNCTION:\s*0x0*%X\b[^\n]*\n" % address, text, re.I)
    if not m:
        return ""
    i = text.find("{", m.end())
    if i < 0:
        return ""
    depth, j = 0, i
    while j < len(text):
        depth += {"{": 1, "}": -1}.get(text[j], 0)
        j += 1
        if depth == 0:
            break
    return text[m.end() : j].strip()


def inline_candidates(
    cls, callee_classes, daodb, classdb, max_size=48, limit=8, max_chars=3500
):
    """Markdown: small matched methods (up to max_size bytes) of cls and of the callees' classes, with bodies."""
    idx = classdb.build()
    want = [c for c in [cls] + [c for c in callee_classes if c and c != cls] if c]
    rows = []
    for c in want[:4]:
        for a, _definition, _ in classdb.class_methods(c, idx):
            size = daodb.extent(a) or 999
            if size <= max_size:
                rel = idx["funcs"].get(a, (None, None, None))[2]
                if rel:
                    rows.append((c != cls, size, a, rel))
    rows.sort()
    out, used = [], 0
    for _, size, a, rel in rows[:limit]:
        body = _body(daodb.REPO / rel, a)
        if not body or used + len(body) > max_chars:
            continue
        used += len(body)
        out.append("// 0x%08X, %d bytes (%s)\n%s" % (a, size, rel, body))
    if not out:
        return ""
    return (
        "\n## Small methods already matched (the original may have inlined one of these)\n\n"
        "If the original has no call where your code calls one of these (or the reverse), the compiler inlined it: "
        "with /Ob1 a function is inlined only when its body is visible and marked inline (or defined inside its "
        "class). Paste the body below into your class declaration to get the same inlining.\n\n```cpp\n%s\n```"
        % "\n\n".join(out)
    )


# ---------- stack map ----------

_REGS = ("ebx", "esi", "edi", "ebp")


def prologue(ins):
    """(callee-saved registers pushed in the prologue, bytes reserved for locals, uses an ebp frame, has EH setup)."""
    saved, frame, ebp_frame, eh = [], 0, False, False
    for i in ins[:16]:
        op = i.op_str
        if i.mnemonic == "push" and op in _REGS:
            saved.append(op)
        elif i.mnemonic == "mov" and op == "ebp, esp":
            ebp_frame = True
        elif i.mnemonic == "sub" and op.startswith("esp, "):
            try:
                frame += int(op.split(", ")[1], 0)
            except ValueError:
                pass
        elif "fs:[0]" in op:
            eh = True
        elif i.mnemonic == "call":
            break
    return saved, frame, ebp_frame, eh


def stack_map(code, address):
    """Markdown: the original's frame and the stack slots it touches (offsets from esp at entry, so arguments are
    positive and locals negative), with the widths and whether the slot's address is taken (an array or object)."""
    ins = _ins(code, address)
    if not ins:
        return ""
    saved, frame, ebp_frame, eh = prologue(ins)
    delta = 0  # esp relative to its value on entry
    slots = {}
    for i in ins:
        op, mn = i.op_str, i.mnemonic
        for m in re.finditer(
            r"(byte|word|dword|qword|tbyte)? ?(?:ptr )?\[(esp|ebp)(?: ([+-]) (0x[0-9a-f]+|\d+))?\]",
            op,
        ):
            width, base, sign, disp = m.group(1), m.group(2), m.group(3), m.group(4)
            d = int(disp, 0) if disp else 0
            d = -d if sign == "-" else d
            if base == "esp":
                off = delta + d
            elif ebp_frame:
                off = d - 4  # ebp = esp after `push ebp`
            else:
                continue
            s = slots.setdefault(off, set())
            s.add(
                "&"
                if mn == "lea"
                else {"byte": 1, "word": 2, "dword": 4, "qword": 8, "tbyte": 10}.get(
                    width, 4
                )
            )
        if mn == "push":
            delta -= 4
        elif mn == "pop":
            delta += 4
        elif mn == "sub" and op.startswith("esp, "):
            try:
                delta -= int(op.split(", ")[1], 0)
            except ValueError:
                pass
        elif mn == "add" and op.startswith("esp, "):
            try:
                delta += int(op.split(", ")[1], 0)
            except ValueError:
                pass
        elif mn in ("ret", "jmp") and i.address > address + len(code) - 8:
            break
    args = sorted(o for o in slots if o > 0)
    locs = sorted((o for o in slots if o < 0), reverse=True)
    lines = [
        "\n## Stack frame of the original\n",
        "- callee-saved registers pushed: %s; locals reserved: %d bytes%s%s"
        % (
            ", ".join(saved) or "none",
            frame,
            "; ebp frame" if ebp_frame else "",
            "; C++ exception handling (a local with a destructor, or try)"
            if eh
            else "",
        ),
        "- your source needs locals and temporaries totalling about %d bytes (the compiler may also keep some "
        "in registers, and reuses slots for temporaries in different scopes)" % frame,
    ]
    if args:
        lines.append(
            "- stack arguments read (offset from esp at entry; +4 is the first): %s"
            % ", ".join("+0x%x" % o for o in args[:16])
        )
    if locs:
        lines.append(
            "- local slots touched (negative offsets; & = its address is taken: an array, object or out-parameter): %s"
            % ", ".join(
                "-0x%x %s" % (-o, "/".join(str(w) for w in sorted(slots[o], key=str)))
                for o in locs[:24]
            )
        )
    return "\n".join(lines)


# ---------- diagnosis of a difference ----------


def diagnose(orig, mine, address):
    """Likely causes of a difference, from the two instruction streams (heuristics: hints, not verdicts)."""
    a, b = _ins(orig, address), _ins(mine, address)
    if not a or not b:
        return []
    out = []
    sa, fa, _, ea = prologue(a)
    sb, fb, _, eb = prologue(b)
    if fa != fb:
        out.append(
            "frame: the original reserves %d bytes of locals, yours %d: %s"
            % (
                fa,
                fb,
                "you have fewer or smaller locals (a temporary object, a buffer, a copied struct?)"
                if fa > fb
                else "you have more or larger locals (a copy the original avoids? pass by reference?)",
            )
        )
    if sorted(sa) != sorted(sb):
        out.append(
            "callee-saved registers: the original pushes %s, yours %s: it keeps %s values live in registers "
            "(often a loop counter, a pointer kept across calls, or `this`)"
            % (
                ", ".join(sa) or "none",
                ", ".join(sb) or "none",
                "more" if len(sa) > len(sb) else "fewer",
            )
        )
    if ea != eb:
        out.append(
            "exception handling: %s"
            % (
                "the original sets up EH (fs:[0]): it has a local with a destructor "
                "(a string, a smart pointer, a lock) that yours lacks"
                if ea
                else "yours sets up EH and the original does not: a local of yours has a "
                "destructor the original avoids (pass by reference, or a POD type)"
            )
        )
    ca, cb = sum(i.mnemonic == "call" for i in a), sum(i.mnemonic == "call" for i in b)
    if ca < cb:
        out.append(
            'calls: the original makes %d calls, yours %d: it inlined something you call (see "Small methods '
            'already matched" in the packet, or define that helper inline)' % (ca, cb)
        )
    elif ca > cb:
        out.append(
            "calls: the original makes %d calls, yours %d: you inlined (or left out) something it calls"
            % (ca, cb)
        )
    ma, mb = [i.mnemonic for i in a], [i.mnemonic for i in b]
    if ma == mb and orig != mine:
        out.append(
            "the instruction sequence is the same; only registers, offsets or constants differ: the shape is "
            'right (dev/compiler_tips.md "Only one register differs")'
        )
    elif not out and abs(len(orig) - len(mine)) > max(16, len(orig) // 5):
        out.append(
            "size: the original is %d bytes, yours %d: a block is %s"
            % (len(orig), len(mine), "missing" if len(orig) > len(mine) else "extra")
        )
    return out


# ---------- experiment 2 (2026-11-21): group C gets neighbours and near twins instead ----------


def ab3_group(address):
    """A: nothing extra; B: stack map, inline candidates, likely causes; C: neighbours in the exe and near twins.
    Ended 2026-11-21 (~650 runs: A 38%, B 35%, C 32%; neither helped): every function is A now."""
    return "A"


def _ab3_group_experiment(address):
    return "ABC"[zlib.crc32(b"%08X" % address) % 3]


def neighbours(address, daodb, classdb, per_side=2, window=0x3000, max_chars=4500):
    """Markdown: the matched functions just before and after this one in the exe (same source file, probably):
    their code shares the file's helpers, statics and types."""
    idx = classdb.build()
    funcs = idx["funcs"]
    addrs = sorted(funcs)
    import bisect

    i = bisect.bisect_left(addrs, address)
    before = [a for a in addrs[max(0, i - per_side) : i] if address - a <= window]
    after = [
        a for a in addrs[i : i + per_side + 1] if a != address and a - address <= window
    ][:per_side]
    out, used = [], 0
    for a in before[::-1] + after:
        rel = funcs[a][2]
        body = _body(daodb.REPO / rel, a)
        if not body or used + len(body) > max_chars:
            continue
        used += len(body)
        out.append(
            "// 0x%08X (%s from this one), %s\n%s"
            % (
                a,
                ("%d bytes before" % (address - a))
                if a < address
                else ("%d bytes after" % (a - address)),
                rel,
                body,
            )
        )
    if not out:
        return ""
    return (
        "\n## Neighbours in the exe, already matched (probably the same source file)\n\n"
        "Functions next to each other in the exe usually come from one .cpp file: they share its helpers, "
        "static data, inline functions and types. Reuse their declarations.\n\n```cpp\n%s\n```"
        % "\n\n".join(out)
    )


_CACHE = {}


def _grams(shape, n=4):
    lines = shape.split("\n")
    return {
        hash("\n".join(lines[i : i + n])) for i in range(max(1, len(lines) - n + 1))
    }


def near_twins(address, shapes, limit=2, min_sim=0.30, max_chars=5000):
    """Markdown: matched functions whose instruction shape is most like this one's (Jaccard over 4-instruction
    windows), when no exact twin exists: worked examples of very similar code."""
    s = shapes.shape(address)
    if not s:
        return ""
    by, files = shapes.index()
    if s in by:
        return ""  # an exact twin: the packet shows it already
    nt = _CACHE.get("nt")
    if nt is None:
        nt = []
        for sh, addrs in by.items():
            g = _grams(sh)
            for a in addrs:
                if a in files:
                    nt.append((len(sh.split("\n")), g, a))
        _CACHE["nt"] = nt
    n = len(s.split("\n"))
    mine = _grams(s)
    scored = []
    for ln, g, a in nt:
        if a == address or not (0.7 * n <= ln <= 1.4 * n):
            continue
        inter = len(mine & g)
        if not inter:
            continue
        j = inter / len(mine | g)
        if j >= min_sim:
            scored.append((j, a))
    scored.sort(reverse=True)
    out, used = [], 0
    for j, a in scored[:limit]:
        try:
            text = files[a].read_text(encoding="utf-8", errors="replace")
        except OSError:
            continue
        if used + len(text) > max_chars:
            continue
        used += len(text)
        out.append(
            "### %s (%.0f%% of its instruction windows are the same)\n```cpp\n%s\n```"
            % (files[a].relative_to(shapes.daodb.REPO).as_posix(), 100 * j, text)
        )
    if not out:
        return ""
    return (
        "\n## Similar code, already matched (near twins)\n\nThese compile to instructions much like this "
        "function's: most likely similar source (another type, another member, one step more or less). Use them "
        "as worked examples of how such code was written.\n\n" + "\n\n".join(out)
    )


# ---------- verified class headers (consolidation, 2026-11-21) ----------


def verified_headers(daodb):
    """class name -> its header under include/, for every class the consolidation pipeline verified and replaced."""
    headers = _CACHE.get("headers")
    if headers is None:
        headers = {}
        log = daodb.REPO / "build" / "consolidate" / "log.jsonl"
        agents = daodb.REPO / "build" / "consolidate" / "agents.jsonl"
        done = set()
        for p in (log, agents):
            if p.exists():
                for line in p.read_text(encoding="utf-8").splitlines():
                    try:
                        r = json.loads(line)
                    except ValueError:
                        continue
                    if r.get("status") == "replaced" or r.get("verified"):
                        done.add(r["class"])
        for cls in done:
            safe = (
                cls.replace("::", "__")
                .replace("<", "_")
                .replace(">", "_")
                .replace(",", "_")
                .replace(" ", "")
            )
            rep = daodb.REPO / "build" / "consolidate" / safe / "classcheck.json"
            try:
                h = json.loads(rep.read_text(encoding="utf-8")).get("header") or ""
            except (OSError, ValueError):
                continue
            if h and (daodb.REPO / h).exists():
                headers[cls] = h[len("include/") :] if h.startswith("include/") else h
        _CACHE["headers"] = headers
    return headers


def related_classes(cls, callee_names, daodb):
    want = []
    try:
        h = json.loads(
            (daodb.REPO / "build" / "out" / "hierarchy.json").read_text(
                encoding="utf-8"
            )
        )
    except (OSError, ValueError):
        h = {}
    todo, seen = [cls] if cls else [], set()
    while todo:  # this class and its bases, transitively
        c = todo.pop()
        if c in seen:
            continue
        seen.add(c)
        want.append(c)
        todo += [
            b.get("class") for b in (h.get(c) or {}).get("bases", []) if b.get("class")
        ]
    want.extend(
        "::".join(daodb.strip_templates(n).split("::")[:-1])
        for n in callee_names
        if "::" in n
    )
    return list(dict.fromkeys(want))


def header_section(cls, callee_names, daodb):
    """Markdown: verified headers for this function's class and bases and for its callees' classes."""
    heads = verified_headers(daodb)
    if not heads:
        return ""
    rows, bodies, used = [], [], 0
    for c in related_classes(cls, callee_names, daodb):
        if c in heads:
            rows.append(
                '#include "%s"   // %s: verified against the exe'
                % (heads[c].replace(chr(92), "/"), c)
            )
            try:  # what it declares, so the members and methods are in front of the agent
                text = (daodb.REPO / "include" / heads[c]).read_text(
                    encoding="utf-8", errors="replace"
                )
            except OSError:
                continue
            if used + len(text) <= 9000:
                used += len(text)
                bodies.append(
                    "// include/%s\n%s" % (heads[c].replace(chr(92), "/"), text.strip())
                )
    if not rows:
        return ""
    return (
        "\n## Verified class headers (include them instead of declaring these classes)\n\n"
        "These classes are consolidated: their members, offsets, virtual functions in slot order and method "
        "signatures were all verified against the exe. Include the header and do not declare the class yourself "
        "(a second declaration is a redefinition error); if a type it includes clashes with one of your own "
        "stand-ins, keep the header's.\n\n```cpp\n%s\n```"
        % "\n".join(rows)
        + (
            "\n\nWhat they declare (call these methods by these signatures; their bodies are already matched):\n\n"
            "```cpp\n%s\n```" % "\n\n".join(bodies)
            if bodies
            else ""
        )
    )


def header_group(address):
    """The headers experiment (2026-11-21): 'show' or 'hide' the verified-headers section, half each by a hash of the
    address, among the functions that would get one."""
    # ended 2026-11-21 15:25: both halves matched at 38%, so every function with a relevant header gets it
    return "show"
