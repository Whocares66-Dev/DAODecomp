"""Stand-in kinds for forced volatile accesses and compiler barriers, counted by tools/standin_kinds.py
(same interface as tools/frame_kinds.py: check_file(text, rel) -> {kind: [items]}). AGENTS.md allows both as a
last resort; counting them keeps the total from growing.

  forced noinline  a `__declspec(noinline)` outside the Scaleform SDK headers: keeps out of line a call the
                   original's own inlining decided -- usually a sign the unit's content differs from the original's
  forced inline    a `__forceinline` outside the Scaleform SDK headers, the converse
  forced barrier   a call of _ReadWriteBarrier / _ReadBarrier / _WriteBarrier (declarations and
                   `#pragma intrinsic` lines are not counted; they go with the last call)
  forced volatile  a `volatile` qualifier in comment-stripped code, except
                     - GCC `asm volatile` (never compiled by VC8)
                     - the SDK threading primitives files (REAL_FILES)
                     - a statement naming an Interlocked* function (the API's `LONG volatile *` operand type)
                     - a declaration whose declared name is in REAL_NAMES for that file (the original's own
                       volatile members / variables: atomics, thread flags, SDK task and binding state)
                   each item carries its mechanism:
                     barrier RW / barrier R / barrier W
                     local          a volatile automatic or static local (`volatile T x`, `T *volatile p`)
                     local alias    a local pointer/reference to volatile (`volatile T &r = x`, `volatile T *p = &x`)
                     parameter      top-level volatile on a parameter (`T x` / `T *volatile p`), declaration or definition
                     param alias    a parameter pointer/reference to volatile (`const volatile T &x`)
                     cast read      a volatile cast at one read  (`(volatile T &)x`, `*(volatile T *)&x`, static_cast<volatile T &>)
                     cast write     a volatile cast at one store (the cast operand is assigned)
                     member         a volatile data member / global / static data member (incl. union views and
                                    members of file-local structs)
  slot placement   a placement `new (&name) T...` at the address of a named local, parameter or member: begins a
                   second object in another variable's storage to get the exe's stack-slot reuse
  explicit constructor call
                   `object.T::T(...)` / `p->T::T(...)`: re-runs a constructor on a live object (an assignment or
                   a by-value result written another way)
  dead branch      `if (0)` / `if (false)`: code kept only for what the compiler emits around it (unwind states,
                   frame size)
"""
import re

import classdb

REAL_FILES = {
    "include/gfx/GAtomic.h",            # GAtomicOps / GAtomicInt / GLock: the SDK's interlocked layer
    "include/gfx/GThreads.h",           # GEvent State/Temporary, GSemaphore Value
    "include/gfx/GThreads_win32.h",     # GMutexImpl LockCount
}
REAL_NAMES = {
    "include/gfx/GFxMovieDef.h": {"LoadingCanceled", "BindState", "BindingFrame", "BytesLoaded", "BindingCanceled"},
    "include/gfx/GFxPlayerImpl.h": {"Done"},
    "include/gfx/GFxResource.h": {"State", "pResource"},
    "include/gfx/GFxResourceHandle.h": {"ResourceCount", "pResources", "Frozen"},
    "include/gfx/GFxString.h": {"RefCount"},
    "include/gfx/GFxTaskManager.h": {"CurrentState"},
    "include/gfx/GRefCount.h": {"RefCount"},
    "include/GFxLoadCSSTask.h": {"Done"},                      # set with InterlockedExchange by the task
    "include/GFxLoadXMLTask.h": {"Done"},
    "include/Multithreading/AtomicInt.h": {"value"},          # Interlocked* operand
    "include/Renderer/GraphicsCommandRing.h": {"pendingCommands"},  # InterlockedIncrement/Decrement operand
    "src/ThirdParty_Scaleform/GThreadsWin32.cpp": {"pRunningThreads"},
    "src/ThirdParty_DirtySDK/DirtyNetWin.cpp": {"thread", "life"},   # receive-thread life flag (and its pointer)
    # every access in the exe is a separate store or reload: WeightTween::Update 0x008151F0 reloads it twice per
    # pass of its curve search with only stack stores between (plain: 490 bytes off)
    "include/Animation/WeightTween.h": {"elapsedSeconds"},
    # QueryTextureFilterSupport 0x0086B560 ors it three separate times (plain folds them into one or: 108 bytes off)
    "include/D3DDriver/D3DGraphicsDriver.h": {"unsupportedFilterFlags2"},
}
NOINLINE = re.compile(r"__declspec\s*\(\s*noinline\s*\)")
FORCEINLINE = re.compile(r"\b__forceinline\b")
# the Scaleform SDK's own headers force inlining as the SDK does; everything else is ours to justify
INLINE_EXEMPT = ("include/gfx/",)
BARRIER = re.compile(r"\b(_ReadWriteBarrier|_ReadBarrier|_WriteBarrier)\s*\(\s*(void)?\s*\)")
SLOT_PLACEMENT = re.compile(r"\bnew\s*\(\s*&\s*([A-Za-z_][\w.\->\[\]]*)\s*\)")
CTOR_CALL = re.compile(r"(?:\.|->)\s*(?:\w+::)*([A-Za-z_]\w*)::\1\s*\(")
DEAD_BRANCH = re.compile(r"\bif\s*\(\s*(?:0|false)\s*\)")
VOLATILE = re.compile(r"\bvolatile\b")
OPEN = re.compile(r"\b(namespace|class|struct|union|enum)\b[^;{}()]*\{")


def _funcs(code):
    """[(open brace, close brace)] of function bodies (outermost), as frame_kinds.spans finds them."""
    opens = {m.end() - 1 for m in OPEN.finditer(code)}
    stack, funcs = [], []
    for i, ch in enumerate(code):
        if ch == "{":
            if i in opens:
                stack.append(("type", i))
            else:
                incode = any(k in ("func", "block") for k, _ in stack)
                prev = code[:i].rstrip()[-1:]
                if incode:
                    kind = "block"
                elif prev in "=,{":
                    kind = "init"
                elif prev == ")" or re.search(r"\)\s*(const|throw\s*\(\s*\))?\s*(:[^;{}]*)?$", code[max(0, i - 300):i]):
                    kind = "func"
                else:
                    kind = "other"
                stack.append((kind, i))
        elif ch == "}" and stack:
            kind, start = stack.pop()
            if kind == "func":
                funcs.append((start, i))
    return funcs


def _stmt(code, pos):
    a = max(code.rfind(";", 0, pos), code.rfind("{", 0, pos), code.rfind("}", 0, pos)) + 1
    ends = [x for x in (code.find(";", pos), code.find("{", pos), code.find("}", pos)) if x >= 0]
    return a, (min(ends) if ends else len(code))


def _opener(code, pos, lo):
    """Index and char of the nearest unmatched '(' before pos (back to lo), or None."""
    depth = 0
    for i in range(pos - 1, lo - 1, -1):
        c = code[i]
        if c == ")":
            depth += 1
        elif c == "(":
            if depth == 0:
                return i
            depth -= 1
    return None


def _close(code, i):
    depth = 0
    for j in range(i, len(code)):
        if code[j] == "(":
            depth += 1
        elif code[j] == ")":
            depth -= 1
            if depth == 0:
                return j
    return len(code)


def _operand_end(code, j):
    """End of the unary operand that starts at j (identifier chain, member access, subscripts, calls)."""
    m = re.match(r"\s*[&*]*\s*(?:\(|[A-Za-z_])", code[j:])
    if not m:
        return j
    k = j
    while True:
        m = re.match(r"\s*[&*]*\s*", code[k:])
        k += m.end()
        if k < len(code) and code[k] == "(":
            k = _close(code, k) + 1
        else:
            m = re.match(r"[A-Za-z_]\w*(?:::\w+)*", code[k:])
            if not m:
                return k
            k += m.end()
        while True:
            m = re.match(r"\s*(?:\.|->)\s*[A-Za-z_]\w*|\s*\[", code[k:])
            if not m:
                break
            if m.group(0).strip() == "[":
                depth, q = 0, k + m.end() - 1
                for q in range(q, len(code)):
                    depth += code[q] == "["
                    depth -= code[q] == "]"
                    if depth == 0:
                        break
                k = q + 1
            else:
                k += m.end()
        m = re.match(r"\s*\(", code[k:])
        if m and code[k:k + m.end()].strip() == "(":
            k = _close(code, k + m.end() - 1) + 1
        return k


def _rw(code, end):
    rest = code[end:end + 12]          # `((volatile T &)x) = v`: the cast's own parentheses may close first
    return "write" if re.match(r"[\s)]*(?:[-+*/|&^%]|<<|>>)?=(?!=)", rest) else "read"


def _declared_name(code, pos, stop):
    seg = code[pos:stop]
    seg = re.split(r"=|\)|,|\[|(?<!:):(?!:)|;|\{", seg)[0]
    names = re.findall(r"[A-Za-z_]\w*", seg)
    return names[-1] if names else "?"


def _alias(code, pos, stop):
    """True when a `*` or `&` sits between this `volatile` and the declared name: the volatile is on the pointee."""
    seg = re.split(r"=|\)|,|(?<!:):(?!:)|;|\{|\[", code[pos:stop])[0]
    name = re.search(r"([A-Za-z_]\w*)\s*$", seg)
    return bool(re.search(r"[*&]", seg[:name.start()] if name else seg))


def classify(code, pos, funcs):
    """(mechanism, subject) of the `volatile` at pos."""
    s0, s1 = _stmt(code, pos)
    before = code[s0:pos]
    m = re.search(r"\b(static_cast|reinterpret_cast|const_cast)\s*<[^<>;]*$", before)
    if m:                                                  # static_cast<volatile T &>(x)
        lp = code.find("(", code.find(">", pos))
        end = _close(code, lp) + 1
        return "cast " + _rw(code, end), " ".join(code[lp + 1:end - 1].split())
    inf = any(a <= pos <= b for a, b in funcs)
    op = _opener(code, pos, s0)
    if op is not None:
        cl = _close(code, op)
        inner = code[op + 1:cl]
        words = re.sub(r"\b(const|volatile|unsigned|signed|struct|class|union|long|short|__restrict)\b", " ", inner)
        is_type = re.fullmatch(r"[\s\w:<>,*&]*[*&]\s*", inner) and not re.search(r"\w\s+\w", words.strip())
        if is_type and re.match(r"\s*[&*(A-Za-z_]", code[cl + 1:cl + 40]):   # C-style cast (T &)x, *(T *)&x
            end = _operand_end(code, cl + 1)
            return "cast " + _rw(code, end), " ".join(code[cl + 1:end].split())
        if not inf or re.search(r"\)\s*$", code[:op].rstrip()):            # parameter list
            name = _declared_name(code, pos + len("volatile"), cl)
            return ("param alias" if _alias(code, pos + len("volatile"), cl) else "parameter"), name
    name = _declared_name(code, pos + len("volatile"), s1)
    if inf:
        return ("local alias" if _alias(code, pos + len("volatile"), s1) else "local"), name
    return "member", name


def check_file(text, rel):
    rel = rel.replace("\\", "/")
    code = classdb.strip(text)
    funcs = _funcs(code)
    out = {"forced barrier": [], "forced volatile": [], "forced noinline": [], "forced inline": [],
           "slot placement": [], "explicit constructor call": [], "dead branch": []}
    line = lambda p: code.count("\n", 0, p) + 1
    if not rel.startswith(INLINE_EXEMPT):
        for m in SLOT_PLACEMENT.finditer(code):
            out["slot placement"].append("%s:%d %s" % (rel, line(m.start()), m.group(1)))
        for m in CTOR_CALL.finditer(code):
            out["explicit constructor call"].append("%s:%d %s" % (rel, line(m.start()), m.group(1)))
        for m in DEAD_BRANCH.finditer(code):
            out["dead branch"].append("%s:%d" % (rel, line(m.start())))
    if not rel.startswith(INLINE_EXEMPT):
        for kind, rx in (("forced noinline", NOINLINE), ("forced inline", FORCEINLINE)):
            for m in rx.finditer(code):
                ls = code.rfind("\n", 0, m.start()) + 1
                if code[ls:m.start()].lstrip().startswith("#"):
                    continue
                out[kind].append("%s:%d" % (rel, line(m.start())))
    for m in BARRIER.finditer(code):
        ls = code.rfind("\n", 0, m.start()) + 1
        lt = code[ls:m.start()]
        if lt.lstrip().startswith("#") or re.search(r"\bvoid\s*$", code[max(0, m.start() - 12):m.start()]):
            continue
        out["forced barrier"].append("%s:%d barrier %s" % (rel, line(m.start()),
                                     {"_ReadWriteBarrier": "RW", "_ReadBarrier": "R", "_WriteBarrier": "W"}[m.group(1)]))
    if rel in REAL_FILES:
        return out
    real = REAL_NAMES.get(rel, set())
    for m in VOLATILE.finditer(code):
        p = m.start()
        if re.search(r"\b(?:__)?asm(?:__)?\s*$", code[max(0, p - 12):p]):
            continue
        s0, s1 = _stmt(code, p)
        ls = code.rfind("\n", 0, p) + 1
        if code[ls:p].lstrip().startswith("#") and re.search(r"\b_?[Ii]nterlocked\w*", code[ls:code.find("\n", p)]):
            continue
        if re.search(r"\b_?[Ii]nterlocked\w*", code[s0:s1]):
            continue
        mech, name = classify(code, p, funcs)
        if mech in ("member", "local", "local alias") and name in real:
            continue
        out["forced volatile"].append("%s:%d %s %s" % (rel, line(p), mech, name))
    return out
