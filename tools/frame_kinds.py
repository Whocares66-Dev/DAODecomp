"""Stand-in kinds for locals grouped to pin the stack frame, counted by tools/standin_kinds.py.

  frame-layout struct  a struct or class whose only variables are plain automatic locals, each used only through
                       member access, the type named nowhere else: one object standing in for a function's
                       separate locals (with or without pad members)
  slot union           the same for a union, unless it is a bit pun (equal-size arithmetic members, no bool)
  bound temporary      a block-scope `const T &name = T(...)`: a temporary bound to a reference (usually cast back
                       to non-const) in place of a plain local
"""
import re

import classdb

OPEN = re.compile(r"\b(namespace|class|struct|union|enum)\b\s*(?:__declspec\s*\((?:[^()]|\([^()]*\))*\)\s*)*"
                  r"([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)?\s*(?::(?!:)[^{;()]*)?\{")
DECLSPEC = re.compile(r"__declspec\s*\((?:[^()]|\([^()]*\))*\)")
SIZES = {"char": 1, "unsigned char": 1, "signed char": 1, "UInt8": 1, "UByte": 1, "SInt8": 1, "BYTE": 1, "bool": 1,
         "short": 2, "unsigned short": 2, "UInt16": 2, "wchar_t": 2, "WORD": 2,
         "int": 4, "unsigned": 4, "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4, "DWORD": 4,
         "UInt32": 4, "SInt32": 4, "UInt": 4, "SInt": 4, "Float": 4, "UINT": 4, "BOOL": 4,
         "double": 8, "__int64": 8, "unsigned __int64": 8, "long long": 8, "unsigned long long": 8, "UInt64": 8,
         "Double": 8, "__m128": 16, "__m128d": 16, "__m128i": 16}

def spans(code):
    """[(kind, name, open, close, enclosing_function_span)] for every class/struct/union body, plus function spans."""
    opens = {m.end() - 1: m for m in OPEN.finditer(code)}
    stack, types, funcs = [], [], []
    for i, ch in enumerate(code):
        if ch == "{":
            m = opens.get(i)
            if m:
                stack.append((m.group(1), m.group(2), m.start(), i))
            else:
                incode = any(k in ("func", "block") for k, *_ in stack)
                prev = code[:i].rstrip()[-1:]
                kind = "block" if incode else ("init" if prev in "=,{" else ("func" if prev in ")" or re.search(r"\)\s*(const|throw\s*\(\s*\))?\s*(:[^;{}]*)?$", code[max(0, i - 300):i]) else "other"))
                stack.append((kind, None, i, i))
        elif ch == "}" and stack:
            kind, name, start, brace = stack.pop()
            fn = next((s for k, n, s, b in reversed(stack) if k == "func"), None)
            if kind == "func":
                funcs.append((start, i))
            elif kind in ("class", "struct", "union"):
                types.append((kind, name, start, brace, i, fn, [k for k, *_ in stack]))
    ends = dict(funcs)
    types = [(k, n, s, b, e, (fn, ends[fn]) if fn is not None else None, sc) for k, n, s, b, e, fn, sc in types]
    return types, funcs

def members(body):
    """(data declarators [(type, name, is_array)], method names) of a class body (nested bodies flattened)."""
    body = DECLSPEC.sub(" ", body)
    flat = body
    nested = []
    for _ in range(6):
        nested += re.findall(r"\b(?:struct|union)\s*\{([^{}]*)\}", flat)
        flat = re.sub(r"\{[^{}]*\}", ";", flat)
    data, methods = [], []
    for st in flat.split(";"):
        st = re.sub(r"^\s*(?:public|private|protected)\s*:", "", st).strip()
        if not st or st.startswith(("typedef", "friend", "using", "template", "enum", "static")) or st in ("struct", "union", "class"):
            continue
        if "(" in st and not re.search(r"\(\s*(?:__\w+\s+)?\*", st):
            mm = re.search(r"([~\w]+)\s*\(", st)
            methods.append(mm.group(1) if mm else "?")
            continue
        st = re.sub(r"^(?:struct|union|class)\s+", "", st)
        depth, cur, parts = 0, "", []
        for ch in st:
            depth += ch in "<([" ; depth -= ch in ">)]"
            if ch == "," and depth == 0:
                parts.append(cur); cur = ""
            else:
                cur += ch
        parts.append(cur)
        first = re.match(r"(.*?)([*&\s]*)(\w+)\s*(\[[^\]]*\])?\s*(?::\s*\w+)?\s*$", parts[0], re.S)
        if not first:
            continue
        typ = first.group(1).strip()
        if not typ:                       # `struct {...} name;` flattened: the name alone
            data.append(("<nested>", first.group(3), None))
            continue
        data.append((typ + first.group(2).replace(" ", ""), first.group(3), first.group(4)))
        for p in parts[1:]:
            n = re.match(r"\s*([*&\s]*)\s*(\w+)\s*(\[[^\]]*\])?", p)
            if n:
                data.append((typ + n.group(1).replace(" ", ""), n.group(2), n.group(3)))
    return data, methods

def size_of(typ, arr):
    if "*" in typ or "&" in typ:
        return None, True
    t = re.sub(r"\b(const|volatile)\s+", "", typ).strip()
    s = SIZES.get(t)
    if s is None:
        return None, False
    if arr:
        try:
            s *= int(eval(arr.strip("[]"), {}))
        except Exception:
            return None, False
    return s, False

def instances(code, kind, name, start, end, trailing_fn, funcs):
    """[(var, function span, decl end, plain)] for each variable of the type; other = uses of the type name besides
    plain local declarations (pointer/reference/cast/sizeof/template argument/global/member/parameter)."""
    inst, other = [], 0
    # In "struct { ... } locals = { ... };" the initializer belongs to
    # the declaration. Its braces and commas are not part of the name list.
    tail = re.match(r"\s*([^;{}]*?)(?:;|=\s*\{)", code[end + 1:end + 300])
    trailing = tail.group(1) if tail else ""
    static = bool(re.search(r"\bstatic\s+(?:const\s+)?$", code[max(0, start - 30):start]))
    for _ in range(3):
        trailing = re.sub(r"\([^()]*\)", "", trailing)
    for d in [x for x in re.sub(r"=.*", "", trailing).split(",") if x.strip()]:
        m = re.match(r"\s*([*&]*)\s*(\w+)\s*(\[?)", d)
        if m:
            inst.append((m.group(2), trailing_fn, end, not (m.group(1) or m.group(3) or static or trailing_fn is None)))
    if name:
        short = name.split("::")[-1]
        for m in re.finditer(r"(?<![\w.>])(?:(?:struct|union|class)\s+)?(?:\w+::)*%s\b(?!\s*::)" % re.escape(short), code):
            if start <= m.start() <= end:
                continue
            fn = next(((s, e) for s, e in sorted(funcs, key=lambda f: -f[0]) if s <= m.start() <= e), None)
            dm = re.match(r"\s*(\w+)\s*([;=(\[,{])", code[m.end():m.end() + 80])
            st = bool(re.search(r"\bstatic\s+(?:const\s+)?$", code[max(0, m.start() - 30):m.start()]))
            if dm and fn and dm.group(2) != "[" and not st and dm.group(1) not in ("operator",) \
                    and re.search(r"[;{}]\s*(?:const\s+)?$", code[max(0, m.start() - 400):m.start()]):
                inst.append((dm.group(1), fn, m.end(), True))
            else:
                other += 1
    return inst, other

def whole_uses(code, var, fn, pos):
    body = code[pos:fn[1]]
    allu = re.findall(r"(?<![\w.>])%s\b(\s*(?:\.|->)\s*\w+)?" % re.escape(var), body)
    return sum(1 for a in allu if not a) - 1, len({a for a in allu if a})   # minus the declaration itself

def check_file(text, rel):
    code = classdb.strip(text)
    types, funcs = spans(code)
    out = {"frame-layout struct": [], "slot union": [], "bound temporary": []}
    for kind, name, start, brace, end, fn, scope in types:
        data, methods = members(code[brace + 1:end])
        short = (name or "").split("::")[-1]
        if [m for m in methods if m.lstrip("~") != short] or len(data) < 2:
            continue
        inst, other = instances(code, kind, name, start, end, fn, funcs)
        if not inst or other or not all(p for *_, p in inst):
            continue
        uses = [whole_uses(code, v, f, pos) for v, f, pos, _ in inst]
        if any(w > 0 for w, _ in uses) or any(m == 0 for _, m in uses):
            continue
        line = code.count("\n", 0, start) + 1
        item = "%s:%d %s %s" % (rel, line, name or "<anonymous>", ",".join(v for v, *_ in inst))
        if kind in ("struct", "class"):
            out["frame-layout struct"].append(item)
        else:
            sizes = [size_of(t, a) for t, n, a in data if t != "<nested>"]
            has_bool = any(re.sub(r"\b(const|volatile)\s+", "", t).strip() == "bool" for t, n, a in data)
            unknown = any(s is None for s, _ in sizes) or any(p for _, p in sizes)
            differ = len({s for s, _ in sizes}) > 1
            tparams = set(re.findall(r"\b(?:class|typename)\s+(\w+)\s*[,>=]", code)) | set(
                re.findall(r"\btypedef\s+(?:volatile\s+)?typename\b[^;]*?\b(\w+)\s*;", code))
            if any(re.sub(r"\b(const|volatile)\s+", "", t).strip() in tparams for t, n, a in data):
                continue
            if unknown or differ or has_bool:
                out["slot union"].append(item)
    # bound temporary: a block-scope `const T &name = T(...)` (a temporary of the declared class bound to a
    # reference), whether or not a const_cast of it follows
    for m in re.finditer(r"(?<=[;{}])\s*const\s+((?:\w+::)*(\w+)(?:\s*<[^;{}]*?>)?)\s*&\s*(\w+)\s*=\s*"
                         r"(?:\w+::)*(\w+)\s*(?:<[^;{}]*?>)?\s*\(", code):
        if m.group(2) == m.group(4) and any(s <= m.start() <= e for s, e in funcs):
            at = code.index("const", m.start())
            out["bound temporary"].append("%s:%d %s" % (rel, code.count("\n", 0, at) + 1, m.group(3)))
    return out
