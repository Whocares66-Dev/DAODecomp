"""Exact x86 size witnesses for classcheck. All numeric measurements come from the PE or
address-library field offsets. An unrecognised instruction sequence supplies no evidence.
"""

from collections import defaultdict
from functools import lru_cache
import json
import re
import struct

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

import classdb
import daodb
from classview import split_owner
from classhdr import type_size


REG = r"e(?:ax|bx|cx|dx|si|di|bp)"
NUM = r"(?:0x[\da-f]+|[0-9]+)"
ITERATORS = {
    "__ehvec_ctor": ("ctor", "dtor"),
    "__ehvec_dtor": ("dtor",),
    "`vector constructor iterator'": ("ctor",),
}


def body(pe, address):
    length = daodb.extent(address)
    if not length:
        return []
    return [
        (a, op, args)
        for a, _, op, args in Cs(CS_ARCH_X86, CS_MODE_32).disasm_lite(
            pe.read(address, length), address
        )
    ]


def literal(s):
    return int(s, 0) if re.fullmatch(NUM, s) else None


def jump_targets(code):
    return {literal(arg) for _, op, arg in code if op.startswith(("j", "loop"))}


def pushed_arguments(code, call, count, targets):
    """Nearest push first. Reject merges, stack stores and other stack adjustments."""
    args = []
    for i in range(call - 1, max(-1, call - 32), -1):
        if code[i + 1][0] in targets:
            break
        _, op, arg = code[i]
        if op == "push":
            args.append(arg)
            if len(args) == count:
                return args
        elif op not in ("mov", "lea", "test", "xor", "cmp") or (
            op in ("mov", "lea", "xor") and not re.fullmatch(REG, arg.split(",")[0])
        ):
            # VC8 interleaves updates of its EH state above the pushed arguments.
            m = re.fullmatch(r"(?:byte|dword) ptr \[esp \+ (" + NUM + r")\], .+", arg)
            if op != "mov" or not m or int(m[1], 0) < 4 * (count - len(args)):
                break
    return []


def iterator_sizes(pe):
    found = defaultdict(dict)
    table = daodb.table()
    for target, row in table.items():
        roles = ITERATORS.get(row["name"])
        if not roles or row["kind"] != "function":
            continue
        for caller in (daodb.facts(target) or {}).get("callers", []):
            code = body(pe, int(caller["address"], 16))
            targets = jump_targets(code)
            for i, (site, op, arg) in enumerate(code):
                if op != "call" or literal(arg) != target:
                    continue
                args = pushed_arguments(code, i, 3 + len(roles), targets)
                if not args or not literal(args[1]):
                    continue
                owners = []
                for callback, role in zip(args[3:], roles, strict=True):
                    addr = literal(callback)
                    name = table.get(addr, {}).get("name", "")
                    cls, method = split_owner(name)
                    short = cls.rsplit("::", 1)[-1]
                    if (
                        not cls
                        or method != ("~" if role == "dtor" else "") + short
                        or daodb.foldable(addr)
                    ):
                        break
                    owners.append(cls)
                else:
                    if len(set(owners)) == 1:
                        desc = f"array stride: {row['name']} at {site:#x}, {', '.join(args[3:])} for {owners[0]}"
                        found[owners[0]][desc] = literal(args[1])
    return found


def count_divisor(code, i, diff):
    """VC8 signed ptrdiff division, including high-half multiply and sign correction."""
    ops = [(op, arg) for _, op, arg in code[i : i + 7]]
    if not ops:
        return
    m = re.fullmatch(diff + ", (" + NUM + ")", ops[0][1])
    if ops[0][0] == "sar" and m and int(m[1], 0) < 31:
        return 1 << int(m[1], 0)
    m = re.fullmatch("eax, (" + NUM + ")", ops[0][1])
    if ops[0][0] != "mov" or not m or ops[1:2] != [("imul", diff)] or diff == "eax":
        return
    magic = int(m[1], 0)
    j = 2
    if magic >= 1 << 31:
        if ops[j : j + 1] != [("add", "edx, " + diff)] or diff == "edx":
            return
        j += 1
    shift = 0
    if ops[j : j + 1] and ops[j][0] == "sar":
        m = re.fullmatch("edx, (" + NUM + ")", ops[j][1])
        if not m:
            return
        shift = int(m[1], 0)
        j += 1
    if ops[j : j + 3] != [
        ("mov", "eax, edx"),
        ("shr", "eax, 0x1f"),
        ("add", "eax, edx"),
    ]:
        return
    if magic and shift < 31:
        scale = 1 << (32 + shift)
        divisor = (scale + magic - 1) // magic
        # Require a unique integer divisor whose rounded-up reciprocal is this magic.
        if (
            divisor > 1
            and (scale + divisor - 1) // divisor == magic
            and scale // (divisor + 1) + 1 < magic
        ):
            return divisor


def vector_count(code):
    """First size() calculation on entry: (_Mylast - _Myfirst) / sizeof(T)."""
    container = "ecx"
    for i, (_, op, arg) in enumerate(code):
        if op == "push" and re.fullmatch(REG, arg):
            continue
        if op == "mov" and re.fullmatch(REG + ", ecx", arg):
            container = arg.split(",")[0]
            continue
        m = re.fullmatch(f"({REG}), dword ptr \\[{container} \\+ 4\\]", arg)
        if op != "mov" or not m:
            return
        begin = m[1]
        if i + 1 >= len(code) or code[i + 1][1:] != ("test", f"{begin}, {begin}"):
            return
        j = i + 2
        while j < len(code) and code[j][1] == "push":
            j += 1
        if j >= len(code) or code[j][1] != "jne":
            return
        target = literal(code[j][2])
        for k in range(j + 1, min(j + 5, len(code) - 1)):
            _, mov_op, mov_arg = code[k]
            m = re.fullmatch(f"({REG}), dword ptr \\[{container} \\+ 8\\]", mov_arg)
            if (
                code[k][0] != target
                or mov_op != "mov"
                or not m
                or container == begin
                or m[1] == begin
            ):
                continue
            if code[k + 1][1:] == ("sub", f"{m[1]}, {begin}"):
                size = count_divisor(code, k + 2, m[1])
                if size:
                    return code[k + 1][0], size
        return


def scaled_return(code, member=False, container=False):
    """Interpret a straight-line return of first + n*T. Track both ABI arguments.
    Used for _Ufill(first,n,value) and simple matched typed array accessors.
    """
    regs, stack, sp = {}, {4: (1, 0), 8: (0, 1)}, 0
    if member or container:
        regs["ecx"] = "container" if container else (1, 0)
        stack = {4: (0, 1)}

    def add(x, y, scale=1):
        if isinstance(x, tuple) and isinstance(y, tuple):
            return (x[0] + scale * y[0], x[1] + scale * y[1])

    for site, op, args in code:
        dst, _, src = args.partition(", ")
        if op == "push":
            sp -= 4
            stack[sp] = regs.get(dst)
        elif op == "pop" and re.fullmatch(REG, dst):
            regs[dst] = stack.pop(sp, None)
            sp += 4
        elif op == "call" and literal(dst):
            # Require balanced ESP at return so a callee-cleaned call cannot masquerade as cdecl.
            for r in ("eax", "ecx", "edx"):
                regs.pop(r, None)
        elif op == "add" and dst == "esp" and literal(src) is not None:
            sp += literal(src)
        elif op == "mov" and re.fullmatch(REG, dst):
            m = re.fullmatch(r"dword ptr \[esp(?: \+ (" + NUM + r"))?\]", src)
            first = re.fullmatch(r"dword ptr \[(" + REG + r") \+ 4\]", src)
            if container and first and regs.get(first[1]) == "container":
                regs[dst] = (1, 0)
            else:
                regs[dst] = stack.get(sp + int(m[1] or "0", 0)) if m else regs.get(src)
        elif op == "mov" and re.fullmatch(r"byte ptr \[esp \+ " + NUM + r"\]", dst):
            offset = sp + int(dst[dst.index("+") + 1 : -1], 0)
            stack.pop(offset & ~3, None)
        elif op == "add" and re.fullmatch(REG, dst):
            regs[dst] = add(regs.get(dst), regs.get(src))
        elif op == "imul" and re.fullmatch(REG, dst) and ", " in src:
            reg, factor = src.split(", ")
            regs[dst] = (
                add((0, 0), regs.get(reg), literal(factor)) if literal(factor) else None
            )
        elif (
            op == "shl"
            and re.fullmatch(REG, dst)
            and literal(src) is not None
            and literal(src) < 31
        ):
            regs[dst] = add((0, 0), regs.get(dst), 1 << literal(src))
        elif op == "lea" and re.fullmatch(REG, dst):
            m = re.fullmatch(
                r"\[(" + REG + r") \+ (" + REG + r")(?:\*([1248]))?\]", src
            )
            regs[dst] = (
                add(regs.get(m[1]), regs.get(m[2]), int(m[3] or 1)) if m else None
            )
        elif op == "ret" and sp == 0:
            value = regs.get("eax")
            if isinstance(value, tuple) and value[0] == 1 and value[1] > 0:
                return site, value[1]
            return
        else:
            return


def range_stride(code, cls, method):
    """One typed source range from stack args first,last. Both the initial empty
    test and the back edge compare those pointers, with one update per element.
    """
    regs, sp = {}, 0
    for idx, (_, op, arg) in enumerate(code):
        dst, _, src = arg.partition(", ")
        if op == "cmp" and regs.get(dst) == 4 and regs.get(src) == 8:
            i = idx
            break
        if op == "push" and re.fullmatch(REG, dst):
            sp -= 4
        elif op in ("mov", "sub", "sar", "shl", "add") and re.fullmatch(REG, dst):
            m = re.fullmatch(r"dword ptr \[esp \+ (" + NUM + r")\]", src)
            regs[dst] = (
                (sp + int(m[1], 0) if m else regs.get(src)) if op == "mov" else None
            )
        else:
            return
    else:
        return
    first, last = dst, src
    if i + 1 >= len(code) or code[i + 1][1] != "je":
        return
    exit_addr = literal(code[i + 1][2])
    calls = []
    for j in range(i + 2, len(code) - 2):
        site, op, arg = code[j]
        if site >= exit_addr:
            return
        if op == "add" and arg.startswith(first + ", ") and literal(arg.split(", ")[1]):
            if (
                code[j + 1][1:] != ("cmp", f"{first}, {last}")
                or code[j + 2][1] != "jne"
            ):
                return
            start = literal(code[j + 2][2])
            if (
                not start
                or not code[i + 1][0] < start <= site
                or code[j + 2][0] >= exit_addr
            ):
                return
            size = literal(arg.split(", ")[1])
            if method == "_Destroy":
                if len(calls) != 1:
                    return
                idx, target = calls[0]
                dtor = cls + "::~" + cls.rsplit("::", 1)[-1]
                if (
                    daodb.table().get(target, {}).get("name") != dtor
                    or code[idx - 1][1:] != ("mov", "ecx, " + first)
                    or code[idx - 1][0] < start
                ):
                    return
            else:
                # A copy loop may work a byte or word at a time. Independently
                # require the VC8 pointer-difference round trip in its return value.
                if size & (size - 1) or i < 5:
                    return
                ops = [x[1:] for x in code[i - 5 : i]]
                shift = size.bit_length() - 1
                if (
                    ops[:2] != [("mov", "eax, " + last), ("sub", "eax, " + first)]
                    or ops[2][0] != "sar"
                    or ops[3][0] != "shl"
                    or ops[2][1] != ops[3][1]
                    or ops[2][1].split(", ")[0] != "eax"
                    or literal(ops[2][1].split(", ")[1]) != shift
                    or ops[4][0] != "add"
                    or not ops[4][1].startswith("eax, ")
                    or regs.get(ops[4][1][5:]) != 12
                ):
                    return
            return site, size
        dst = arg.split(",")[0]
        if (
            op == "call"
            and first in ("esi", "edi", "ebp", "ebx")
            and last in ("esi", "edi", "ebp", "ebx")
        ):
            calls.append((j, literal(arg)))
            continue
        if op == "mov" and (
            arg == f"{dst}, {dst}"
            or (
                dst not in (first, last)
                and (
                    re.fullmatch(REG, dst)
                    or dst.startswith(("byte ptr [", "word ptr [", "dword ptr ["))
                )
            )
        ):
            continue
        if op == "push" or (op == "sub" and dst not in (first, last)):
            continue
        return


@lru_cache(maxsize=1)
def container_methods():
    methods = defaultdict(list)
    for addr, row in daodb.table().items():
        if row["kind"] != "function":
            continue
        name = row["name"]
        m = re.fullmatch(
            r"(?:std::vector|ECBase::ECDynArray)<(.+)>::(size|GetCount|resize|_Ufill|_Destroy|operator\[\])",
            name,
        )
        if m:
            methods[m[1]].append((addr, name, m[2]))
        m = re.fullmatch(r"std::_Copy_opt<(.+)\*,\1\*>", name)
        if m:
            methods[m[1]].append((addr, name, "_Copy_opt"))
    return methods


@lru_cache(maxsize=1)
def retired_stl_sizes():
    """Recover type contracts for matched STL instantiations removed from src/."""
    import csv

    removed = daodb.REPO / "dev/std-functions-removed.tsv"
    elements = daodb.REPO / "dev/proven-stl-element-types.tsv"
    if not removed.is_file() or not elements.is_file():
        return {}
    with removed.open(encoding="utf-8") as f:
        names = {
            int(r["address"], 16): r["name"] for r in csv.DictReader(f, delimiter="\t")
        }
    sizes = defaultdict(set)
    with elements.open(encoding="utf-8") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            addr = int(row["address"], 16)
            name, element = row["template"], row["element"]
            if name == names.get(addr) and element and "?" not in element:
                sizes[addr, name, element].add(int(row["size"]))
    return {
        key: next(iter(values)) for key, values in sizes.items() if len(values) == 1
    }


def container_sizes(cls, pe, matched):
    found = {}
    for address, name, method in container_methods().get(cls, []):
        retired = None
        if address not in matched and address not in published_definitions():
            retired = retired_stl_sizes().get((address, name, cls))
            if retired is None:
                continue
        code = body(pe, address)
        if method in ("size", "GetCount", "resize"):
            proof = vector_count(code)
        elif method == "operator[]":
            proof = vector_count(code) or scaled_return(code, container=True)
        elif method == "_Ufill":
            proof = scaled_return(code)
        else:
            proof = range_stride(code, cls, method)
        # The archived size only corroborates a stride measured from the executable.
        if proof and (retired is None or proof[1] == retired):
            site, size = proof
            found[
                f"container stride: {name} at {address:#x}, instruction {site:#x}"
            ] = size
    return found


def memory_count(code, kind):
    """Measure the initial transfer. Require contiguous destination bytes, and for
    copies the same source offset. Track string-instruction tails in bytes.
    """
    regs = {"ecx": ("this", 0)}
    stack, sp = {4: ("source", 0)}, 0
    size, first = 0, None
    widths = {"byte": 1, "word": 2, "dword": 4}
    field = re.compile(
        r"(byte|word|dword) ptr \[(" + REG + r")(?: \+ (" + NUM + r"))?\]"
    )

    def address(m):
        base = regs.get(m[2])
        if isinstance(base, tuple) and base[0] in ("this", "source"):
            return base[0], base[1] + int(m[3] or "0", 0)

    for site, op, args in code:
        dst, _, src = args.partition(", ")
        srcmem, dstmem = field.fullmatch(src), field.fullmatch(dst)
        if op == "push":
            sp -= 4
            stack[sp] = regs.get(dst, literal(dst))
        elif op == "pop":
            regs[dst] = stack.pop(sp, None)
            sp += 4
        elif op == "mov" and re.fullmatch(REG, dst):
            m = re.fullmatch(r"dword ptr \[esp \+ (" + NUM + r")\]", src)
            if m:
                regs[dst] = stack.get(sp + int(m[1], 0))
            elif srcmem:
                regs[dst] = ("load", address(srcmem), widths[srcmem[1]])
            else:
                regs[dst] = regs.get(src, literal(src))
        elif op == "xor" and dst == src and re.fullmatch(REG, dst):
            regs[dst] = 0
        elif op == "sub" and dst == "esp" and literal(src) is not None:
            sp -= literal(src)
        elif op == "mov" and dstmem:
            width = widths[dstmem[1]]
            expected = 0 if kind == "memset" else ("load", ("source", size), width)
            if (
                address(dstmem) != ("this", size)
                or regs.get(src, literal(src)) != expected
            ):
                break
            size += width
            first = first or site
        elif op == "call" and not size:
            name = daodb.table().get(literal(args), {}).get("name", "").lstrip("_")
            second = ("source", 0) if kind == "memcpy" else 0
            if (
                name == kind
                and stack.get(sp) == ("this", 0)
                and stack.get(sp + 4) == second
            ):
                count = stack.get(sp + 8)
                if isinstance(count, int) and count > 0:
                    return site, count, True
            return
        elif op.split()[-1] in ("movsb", "movsw", "movsd", "stosb", "stosw", "stosd"):
            repeat = op.startswith("rep ")
            string_op = op.split()[-1]
            count = regs.get("ecx") if repeat else 1
            prefix = "movs" if kind == "memcpy" else "stos"
            if (
                not string_op.startswith(prefix)
                or not args.startswith(
                    ("byte ptr es:[edi]", "word ptr es:[edi]", "dword ptr es:[edi]")
                )
                or regs.get("edi") != ("this", size)
                or not isinstance(count, int)
                or count <= 0
                or (
                    regs.get("esi") != ("source", size)
                    if kind == "memcpy"
                    else regs.get("eax") != 0
                )
            ):
                break
            size += count * {"b": 1, "w": 2, "d": 4}[string_op[-1]]
            first = first or site
            regs["edi"] = ("this", size)
            if kind == "memcpy":
                regs["esi"] = ("source", size)
            if repeat:
                regs["ecx"] = 0
        elif op == "ret":
            return (first, size, True) if size else None
        else:
            break
    if size:
        return first, size, False


def matched_operations(cls, pe, definitions, actual):
    found = {}
    short = cls.rsplit("::", 1)[-1]
    for addr, definition in definitions:
        owner, _ = split_owner(daodb.table().get(addr, {}).get("name", ""))
        if owner != cls:
            continue
        sig, _, statements = definition.partition("{")
        # Only a directly annotated member definition, with a single sizeof operand
        # on the complete receiver. Reject casts, helpers, member buffers and dead code.
        m = re.match(
            r"\s*(?:std::)?(memcpy|memset)\s*\(\s*this\s*,\s*(0|&\s*\w+)\s*,\s*"
            r"sizeof\s*\(\s*(\*\s*this|"
            + re.escape(cls)
            + "|"
            + re.escape(short)
            + r")\s*\)\s*\)\s*;",
            statements,
        )
        if m:
            kind, arg = m.group(1, 2)
            if kind == "memcpy":
                if not arg.startswith("&") or not re.search(
                    r"\(\s*(?:const\s+)?(?:"
                    + re.escape(cls)
                    + "|"
                    + re.escape(short)
                    + r")\s*(?:const\s*)?&\s*"
                    + re.escape(arg[1:].strip())
                    + r"\s*\)",
                    sig,
                ):
                    continue
            elif arg != "0":
                continue
            proof = memory_count(body(pe, addr), kind)
            # A dword REP may have a separately emitted tail. Never report its prefix.
            only_transfer = re.fullmatch(
                r"\s*(?:return\s+\*this\s*;\s*)?}", statements[m.end() :]
            )
            if proof and ((proof[2] and only_transfer) or proof[1] == actual):
                site, size, _ = proof
                found[
                    f"whole-object {kind}: {cls} at {addr:#x}, instruction {site:#x}"
                ] = size
        m = re.fullmatch(
            r"\s*return\s+(?:this\s*\+\s*(\w+)|&\s*this\s*\[\s*(\w+)\s*\])\s*;\s*}\s*",
            statements,
        )
        if m and re.search(
            r"\(\s*(?:unsigned(?: int)?|int|size_t)\s+" + (m[1] or m[2]) + r"\s*\)", sig
        ):
            proof = scaled_return(body(pe, addr), member=True)
            if proof:
                site, size = proof
                found[
                    f"array stride: typed this in {cls} at {addr:#x}, return {site:#x}"
                ] = size
    return found


def function_body(text):
    """Limit a source witness to its annotated definition. Decline macro bodies,
    namespace wrappers and declarations with no body."""
    text = classdb.strip(text).strip()
    head = re.match(r"[^{};#]+\([^{};]*\)\s*(?:const\s*)?\{", text)
    if not head:
        return ""
    depth = 1
    for i in range(head.end(), len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if not depth:
                return text[: i + 1]
    return ""


def definitions(source, rows):
    """Associate a definition only with its own byte-matched FUNCTION annotation."""
    import daocheck

    text = source.read_text(encoding="utf-8")
    annotations = list(daocheck.ANNOT.finditer(text))
    matched = {int(r["address"], 16) for r in rows if r["match"]}
    out = []
    for i, m in enumerate(annotations):
        addr = int(m[1], 16)
        if addr not in matched:
            continue
        chunk = function_body(
            text[
                m.end() : annotations[i + 1].start()
                if i + 1 < len(annotations)
                else len(text)
            ]
        )
        if chunk:
            out.append((addr, chunk))
    return out


def cursor_steps(code, factory):
    """Create(*cursor, owner, blueprint) followed by a literal bump of that cursor."""
    targets = jump_targets(code)
    for i, (site, op, arg) in enumerate(code):
        if op != "call" or literal(arg) != factory or site in targets:
            continue
        # A nonvolatile register holds the cursor across the call. Look only
        # through pushes, reads and stack-local writes, and never across a join.
        before = code[max(0, i - 10) : i]
        for k, (_load, load_op, load_arg) in enumerate(before):
            m = re.fullmatch(f"({REG}), dword ptr \\[(ebx|esi|edi|ebp)\\]", load_arg)
            if load_op != "mov" or not m or m[1] == m[2]:
                continue
            value, cursor = m.groups()
            args_after = []
            for addr, after_op, after_arg in before[k + 1 :]:
                if addr in targets:
                    break
                if after_op == "push":
                    args_after.append(after_arg)
                elif after_op == "mov" and (
                    after_arg.startswith("dword ptr [esp + ")
                    or (
                        re.fullmatch(REG, after_arg.split(",")[0])
                        and after_arg.split(",")[0] not in (cursor, value)
                    )
                ):
                    continue
                else:
                    break
            else:
                if len(args_after) != 3 or args_after[-1] != value:
                    continue
                for addr, step_op, step_arg in code[i + 1 : i + 5]:
                    if addr in targets:
                        break
                    n = re.fullmatch(
                        r"dword ptr \[" + cursor + r"\], (" + NUM + ")", step_arg
                    )
                    if step_op == "add" and n and int(n[1], 0):
                        yield site, addr, int(n[1], 0)
                        break
                    if not (
                        step_op == "mov"
                        and re.fullmatch(REG, step_arg.split(",")[0])
                        and step_arg.split(",")[0] != cursor
                        or step_op == "add"
                        and step_arg.startswith("esp, ")
                    ):
                        break


def placement_sizes(cls, pe, names):
    """The blueprint ABI has a virtual GetNodeSize. Confirm which concrete type it
    constructs in this span; an arbitrary placement buffer can have spare capacity.
    """
    if not cls.startswith("GraphicsStructures::ObjectNode") or cls.endswith(
        "Blueprint"
    ):
        return {}
    blueprint = cls + "Blueprint"
    record = daodb.vtable_record(blueprint)
    if not record:
        return {}
    found = {}
    for vt in record["value"].get("vftables", []):
        slots = {s["slot"]: s for s in vt["slots"]}
        getter = slots.get(3, {})
        instantiate = slots.get(2, {})
        if (
            not getter.get("name", "").endswith("::GetNodeSize")
            or instantiate.get("name") != blueprint + "::Instantiate"
        ):
            continue
        table = int(vt["address"], 16)
        start, accessor = struct.unpack("<II", pe.read(table + 8, 8))
        if start != int(instantiate["function"], 16) or accessor != int(
            getter["function"], 16
        ):
            continue
        code = body(pe, accessor)
        if len(code) != 2 or code[0][1] != "mov" or code[1][1:] != ("ret", ""):
            continue
        m = re.fullmatch(r"eax, (" + NUM + ")", code[0][2])
        if not m or not int(m[1], 0):
            continue
        node_size = int(m[1], 0)
        for factory in names.get(cls + "::Create", []):
            ctors = names.get(cls + "::" + cls.split("::")[-1], [])
            if not any(
                op == "call" and literal(arg) in ctors
                for _, op, arg in body(pe, factory)
            ):
                continue
            for caller in [start, *names.get(blueprint + "::InstantiateHook", [])]:
                for call, step, span in cursor_steps(body(pe, caller), factory):
                    found[
                        f"placement size: {blueprint} vftable {table:#x}, GetNodeSize at {accessor:#x}, "
                        f"{cls}::Create at {call:#x}"
                    ] = node_size
                    if span == node_size:
                        found[
                            f"placement cursor: {cls}::Create at {call:#x}, advance at {step:#x}"
                        ] = span
    return found


def contained_sizes(cls, hierarchy, pe):
    """An independently witnessed occupied byte at gap-1 makes inter-member padding
    impossible. A verified declaration identifies siblings. CSV offsets alone might
    instead describe an alias, a union or a field inside the child.
    """
    from consolidate_class import members

    fields = daodb.structs()
    lower = {}
    for r in fields.get(cls, []):
        width = type_size(r["type"])
        if width and int(r["size"], 0) == width and r["evidence"]:
            lower[int(r["offset"], 0) + width] = r
        # A by-value field can itself have a proven last occupied byte. Use
        # the inner scalar offset and width, never an aggregate stand-in size.
        for child in fields.get(r["type"], []):
            width = type_size(child["type"])
            if (
                width
                and int(child["size"], 0) == width
                and child["evidence"]
                and r["evidence"]
            ):
                end = int(r["offset"], 0) + int(child["offset"], 0) + width
                lower[end] = dict(
                    field=r["field"] + "." + child["field"],
                    evidence=r["evidence"] + ", " + child["evidence"],
                )
    # A primary polymorphic subobject contains its four-byte vfptr, even if the
    # field index has no named members. Check the PE locator offset, not sizeof.
    for vt in hierarchy.get(cls, {}).get("vftables", []):
        va = int(vt["address"], 16)
        if vt.get("offset", 0) == 0 and pe.section_of(va) == ".rdata":
            (locator,) = struct.unpack("<I", pe.read(va - 4, 4))
            if pe.section_of(locator) == ".rdata" and pe.read(locator, 8) == bytes(8):
                lower[4] = dict(
                    field="vfptr", evidence=f"primary vftable {va:#x}, COL {locator:#x}"
                )
    if not lower:
        return {}
    found = {}
    for parent, rows in fields.items():
        if parent == cls or parent not in hierarchy:
            continue
        bases = hierarchy[parent].get("bases", [])
        base = [
            b for b in bases if b["class"] == cls and b["direct"] and not b["virtual"]
        ]
        by_value = [r for r in rows if r["type"] == cls and r["field"] != "sizeof"]
        if not by_value and not base:
            continue
        # A virtual base can be placed outside its base subobject.
        if any(b["virtual"] for b in hierarchy.get(cls, {}).get("bases", [])):
            base = []
        safe = re.sub(r"[<>:,]", "_", parent.replace("::", "__")).replace(" ", "")
        if not re.fullmatch(r"[\w.-]+", safe):
            continue
        report = daodb.REPO / "build/consolidate" / safe / "classcheck.json"
        if not report.is_file():
            continue
        rec = json.loads(report.read_bytes())
        if (
            rec.get("class_name") != parent
            or not rec.get("verified")
            or not rec.get("header")
        ):
            continue
        hdr = daodb.REPO / rec["header"]
        if not hdr.is_file():
            continue
        blocks = [
            block
            for owner, block in classdb.scan(hdr)[0]
            if owner == parent and not block.startswith("union ")
        ]
        if len(blocks) != 1:
            continue
        decls = [classdb.strip(d).strip() for d in members(blocks[0])]

        def declared(field, decls=decls):
            return any(
                re.fullmatch(r"[\w :<>*,]+\s*\b" + re.escape(field) + r"\s*;", d)
                for d in decls
            )

        starts = [(int(b["offset"]), "RTTI direct base") for b in base]
        starts.extend(
            (int(r["offset"], 0), r["field"] + " " + r["evidence"])
            for r in by_value
            if any(
                re.fullmatch(
                    re.escape(cls) + r"\s+" + re.escape(r["field"]) + r"\s*;", d
                )
                for d in decls
            )
        )
        for a, origin in starts:
            for follow in rows:
                if (
                    follow["field"] == "sizeof"
                    or not follow["evidence"]
                    or not declared(follow["field"])
                ):
                    continue
                b = int(follow["offset"], 0)
                if b - a == max(lower):
                    last = lower[b - a]
                    found[
                        f"containing class: {parent} +{a:#x} ({origin}) to {follow['field']} +{b:#x} "
                        f"({follow['evidence']}); {cls}::{last['field']} ({last['evidence']})"
                    ] = b - a
    return found


@lru_cache(maxsize=1)
def published_definitions():
    """Only use saved matched declarations for source-level type/sizeof contracts."""
    import csv

    path = daodb.REPO / "dev/proven-definitions.tsv"
    if not path.is_file():
        return {}
    with path.open(encoding="utf-8") as f:
        return {int(r["address"], 16): r for r in csv.DictReader(f, delimiter="\t")}


@lru_cache(maxsize=1)
def starts():
    return sorted(a for a, row in daodb.table().items() if row["kind"] == "function")


def text_references(pe, value):
    """Use raw hits only to locate candidate functions. Decode each from its real entry."""
    from bisect import bisect_right

    pattern = struct.pack("<I", value)
    for section, rva, _, length, raw in pe.sections:
        if section == ".text":
            pos = pe.data.find(pattern, raw, raw + length)
            while pos >= 0:
                address = pe.base + rva + pos - raw
                i = bisect_right(starts(), address)
                if i:
                    yield starts()[i - 1]
                pos = pe.data.find(pattern, pos + 1, raw + length)


def allocation_contract(text, addr, cls):
    import daocheck

    markers = list(daocheck.ANNOT.finditer(text))
    for i, marker in enumerate(markers):
        if int(marker[1], 16) != addr:
            continue
        end = markers[i + 1].start() if i + 1 < len(markers) else len(text)
        before = classdb.strip(text[: marker.start()])
        fn = function_body(text[marker.end() : end])
        # The concrete type (or an exact typedef) must be the operand of sizeof,
        # including every template argument. A pointer, capacity, pool block or
        # unrelated allocation in this translation unit supplies no object size.
        compact = re.sub(r"\s+", "", cls)
        m = re.search(
            r"\b(?:operator_new|operator\s+new)\s*\(\s*sizeof\s*\(([^()]+)\)\s*\)", fn
        )
        if m:
            if len(re.findall(r"\b(?:operator_new|operator\s+new)\s*\(", fn)) != 1:
                return False
        else:
            # A scalar new-expression implicitly supplies sizeof(T). Reject
            # visible custom allocation overloads, arrays and placement arguments.
            if (
                re.search(r"\boperator\s+new\s*\(", before)
                or len(re.findall(r"\bnew\b", fn)) != 1
            ):
                return False
            m = re.search(r"\bnew\s+([\w:]+)\s*[(;]", fn)
            if not m:
                return False
        operand = m[1].strip()
        if re.sub(r"\s+", "", operand) == compact:
            return True
        scope, _, short = cls.rpartition("::")
        owner, _ = split_owner(daodb.table().get(addr, {}).get("name", ""))
        if scope and operand == short and owner.rpartition("::")[0] == scope:
            return True
        if re.fullmatch(r"\w+", operand):
            aliases = re.findall(
                r"\btypedef\s+([^;{}#]+?)\s+" + operand + r"\s*;",
                before + fn[: m.start()],
            )
            return len(aliases) == 1 and re.sub(r"\s+", "", aliases[0]) == compact
    return False


def inlined_placement(cls, pe, entry, names, matched):
    """Exact-size typed allocation followed by in-place vptr initialization. This
    also covers constructors VC8 inlined, for which there is no constructor CALL.
    """
    news = set(names.get("operator_new", []) + names.get("operator new", []))
    found = {}
    for vt in entry.get("vftables", []):
        if vt.get("offset", 0) != 0:
            continue
        table = int(vt["address"], 16)
        for addr in set(text_references(pe, table)):
            row = matched.get(addr) or published_definitions().get(addr)
            if not row:
                continue
            path = daodb.REPO / row["file"]
            if not path.is_file():
                continue
            text = path.read_text(encoding="utf-8")
            if text.lstrip().startswith("// best attempt") or not allocation_contract(
                text, addr, cls
            ):
                continue
            code = body(pe, addr)
            calls = [
                i
                for i, (_, op, arg) in enumerate(code)
                if op == "call" and literal(arg) in news
            ]
            if len(calls) != 1:
                continue
            (i,) = calls
            targets = jump_targets(code)
            args = pushed_arguments(code, i, 1, targets)
            if not args or not literal(args[0]):
                continue
            aliases = {"eax"}
            for site, op, arg in code[i + 1 : i + 26]:
                if site in targets or not aliases:
                    break
                dst, _, src = arg.partition(", ")
                if (
                    op == "mov"
                    and src == hex(table)
                    and any(dst == f"dword ptr [{r}]" for r in aliases)
                ):
                    found[
                        f"placement allocation: sizeof({cls}) in {row['file']} at {code[i][0]:#x}, "
                        f"primary vftable {table:#x} at {site:#x}"
                    ] = literal(args[0])
                    break
                # Only the fall-through path is used. Calls preserve nonvolatile
                # aliases (e.g. a base constructor with the derived pointer in esi).
                if op in ("test", "cmp", "push", "je", "jne"):
                    continue
                if op == "call" and literal(arg) is not None:
                    aliases -= {"eax", "ecx", "edx"}
                    continue
                if op not in ("mov", "add", "lea", "xor") or not (
                    re.fullmatch(REG + "|esp", dst)
                    or re.fullmatch(r"(?:dword|byte) ptr \[.+\]", dst)
                ):
                    break
                if op == "mov" and src in aliases:
                    if re.fullmatch(REG, dst):
                        aliases.add(dst)
                else:
                    aliases.discard(dst)
    return found


@lru_cache(maxsize=1)
def array_declarations():
    """Candidate accessors in other matched translation units, indexed by pointee.
    A T** accessor is never evidence about T, even when sizeof(void*) matches.
    """
    methods = defaultdict(list)
    # Require the pointer return and first argument to name the same exact type.
    sig = re.compile(
        r"(?:const\s+)?([\w:]+)\s*\*\s*(?:__\w+\s+)?[\w:]+\s*\("
        r"\s*(?:const\s+)?\1\s*\*\s*(\w+)\s*,\s*"
        r"(?:unsigned(?: int)?|int|size_t)\s+(\w+)\s*\)"
    )
    for addr, row in published_definitions().items():
        m = sig.fullmatch(row["proven_definition"].strip())
        if m and row["convention"] in ("__cdecl", "__stdcall", "__thiscall"):
            methods[m[1]].append((addr, row, m[2], m[3]))
    return methods


def declared_strides(cls, pe):
    found = {}
    for addr, row, base, index in array_declarations().get(cls, []):
        path = daodb.REPO / row["file"]
        if not path.is_file():
            continue
        for _, fn in definitions(path, [dict(address=hex(addr), match=True)]):
            sig, _, statements = fn.partition("{")
            if sig.strip() != row["proven_definition"].strip():
                continue
            expr = rf"(?:{base}\s*\+\s*{index}|&\s*{base}\s*\[\s*{index}\s*\])"
            if not re.fullmatch(r"\s*return\s+" + expr + r"\s*;\s*}\s*", statements):
                continue
            proof = scaled_return(body(pe, addr))
            if proof:
                found[
                    f"array stride: {row['file']} at {addr:#x}, typed {base}[{index}] at {proof[0]:#x}"
                ] = proof[1]
    return found
