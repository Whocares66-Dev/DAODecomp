"""Method declarations in headers against the exe: every declaration with its address in a `// 0xADDR` comment is checked
for (1) the address library's name at that address (the method's own name must agree), (2) the stack bytes the
declaration passes against the function's `ret N` (thiscall and stdcall pop their arguments; cdecl, variadic and static
members default to ret 0), (3) `static` against the body reading ecx before writing it, (4) the parameter count against
an address-library `signature` row (read from the code) when one exists.
usage: python tools/method_check.py <base> [HEAD]       the declarations added or changed in include/ since <base>
       python tools/method_check.py --all <header.h>...  every addressed declaration in the given headers
Prints FAIL/PASS per declaration; exit 1 if anything fails."""

import functools
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daocheck  # noqa: E402
import exe_functions as F  # noqa: E402
import header_scopes  # noqa: E402
import header_spans  # noqa: E402

DECL = re.compile(
    # A template prefix precedes the method specifiers. Treating it as
    # part of the return type loses static and incorrectly implies thiscall.
    # A return expression such as "return &ElementAt(n);" can otherwise
    # look like a method with a reference return type.
    r"^(?!\s*return\b)\s*(?:template\s*<[^<>;()]*>\s*)?"
    r"(?P<pre>(?:(?:virtual|static|inline|explicit|__forceinline)\s+)*)(?P<ret>[\w:<>,\s\*&]*?)\s*"
    r"(?P<conv>__thiscall|__cdecl|__stdcall|__fastcall)?\s*(?P<qual>(?:\w+(?:<[^()]*?>)?::)*)(?P<name>~?\w+|operator\s*[^\s(]+)\s*"
    r"\((?P<params>[^;{]*)\)\s*(?:const)?\s*(?:=\s*0)?\s*[;{].*?//(?P<comment>.*)$"
)
KEYWORDS = {
    "if",
    "while",
    "for",
    "switch",
    "return",
    "sizeof",
    "catch",
    "throw",
    "delete",
    "new",
    "__declspec",
    "defined",
    "void",
    "int",
    "char",
    "short",
    "long",
    "float",
    "double",
    "bool",
    "unsigned",
}  # (a function-pointer member parses as a method named `void`)
# an address cited as evidence, not as the declaration's own: a caller, a neighbour, "as in the matched X", a subclass
EVIDENCE = re.compile(
    r"(?:called by|callers?\b|\bcalls\b|\bas in\b|\bthe matched\b|\bmatched \w+::|subclass|\bused by\b|\btaken by\b|\bsee\b|\btail jump\b)"
    r"[^;]*$",
    re.I,
)
ADDR = re.compile(r"\b0x([0-9A-Fa-f]{6,8})\b")
BUILTIN = (
    r"(?:unsigned\s+|signed\s+)?(?:void|bool|char|short|int|long|float|double|__int64|wchar_t|unsigned|signed)"
    r"(?:\s+(?:int|long|char|short))?"
)
MACRO = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]*(__stdcall|__cdecl|__fastcall|__thiscall)?[ \t]*$",
    re.M,
)
_MACROS = {}


def macros():
    """the project's empty or calling-convention macros (GKERNEL_EXPORT, GSTDCALL...): name -> expansion"""
    if not _MACROS:
        for p in Path("include").rglob("*.h"):
            for m in MACRO.finditer(p.read_text(encoding="utf-8", errors="replace")):
                _MACROS.setdefault(m.group(1), m.group(2) or "")
        _MACROS["GSTDCALL"] = "__stdcall"
    return _MACROS


def expand_macros(line):
    """the code before the `//` comment with those macros expanded, as the compiler would see it"""
    code, sep, comment = line.partition("//")
    table = macros()
    return (
        re.sub(r"\b\w+\b", lambda m: table.get(m.group(0), m.group(0)), code)
        + sep
        + comment
    )


def library_name(lib):
    """the function's own name in a library name (no class, template arguments, parameters or adjustor)"""
    lib = re.sub(r"\(.*", "", lib)
    while True:  # template arguments may hold `::` (EraseVectorRange<std::wstring>): drop the innermost <...> first
        lib2 = re.sub(r"<[^<>]*>", "", lib)
        if lib2 == lib:
            break
        lib = lib2
    return re.sub(r"<.*", "", re.sub(r"`adjustor\{\d+\}'", "", lib).split("::")[-1])


def param_type(p):
    p = re.sub(r"=.*$", "", p).strip()  # default argument
    m = re.match(r"(.*?)(\b\w+)?(\s*\[[^\]]*\])?$", p)
    t = p
    if (
        m
        and m.group(2)
        and m.group(1).strip()
        and not m.group(1).strip().endswith(("::", ","))
    ):
        t = m.group(1).strip() + (m.group(3) or "")
    return t


@functools.lru_cache(maxsize=1)
def definition_headers():
    """Map qualified type names to candidate headers for a by-value parameter."""
    root = Path("include")
    headers = {}
    for path in root.rglob("*.h"):
        text = path.read_text(encoding="utf-8", errors="replace")
        for name, _, _ in header_scopes.definitions(text):
            headers.setdefault(name, set()).add(path.relative_to(root).as_posix())
    return headers


class IncompleteParameter(ValueError):
    pass


def probe_scope(cls, in_class):
    """Open the namespaces of a VC8 probe without splitting qualified template arguments."""
    prefix = cls.partition("<")[0].rpartition("::")[0] if in_class else cls
    namespaces = prefix.split("::") if prefix else []
    opened = "".join("namespace %s { " % n for n in namespaces)
    base = cls.removeprefix(prefix + "::") if in_class else ""
    return opened, base, "}" * len(namespaces)


def declared_bytes(header, cls, ptypes, *, in_class=True):
    """the stack bytes of the declared parameters, measured by VC8 in the header's own context"""
    if not ptypes:
        return 0
    terms = " + ".join(
        # Function parameters declared as arrays decay to pointers, regardless of the bound.
        "((sizeof(%s) + 3) & ~3)" % ("void*" if t.rstrip().endswith(("&", "*", "]")) else t)
        for t in ptypes
    )
    inc = header[len("include/") :] if header.startswith("include/") else header
    w = Path("build/method_check").resolve()
    w.mkdir(parents=True, exist_ok=True)
    opened, base, closed = probe_scope(cls, in_class)
    bodies = []
    if base:  # a derived class sees the nested types of the specialization
        bodies.append(
            '#include "%s"\n%sstruct dao_scope : %s { enum { n = %s }; };\nchar (*dao_probe)[dao_scope::n] = 1;\n%s'
            % (inc, opened, base, terms, closed)
        )
    bodies.append(
        '#include "%s"\n%schar (*dao_probe)[%s] = 1;\n%s' % (inc, opened, terms, closed)
    )
    import os
    import threading

    probe = "probe_%d_%d.cpp" % (
        os.getpid(),
        threading.get_ident(),
    )  # one per process/thread: no shared, locked file
    env = daocheck.compiler_environment(w, Path(".").resolve())

    def compile_probe(body):
        (w / probe).write_text(body, encoding="utf-8")
        p = subprocess.run(
            [
                str(daocheck.MSVC / "VC" / "Bin" / "cl.exe"),
                "/nologo",
                "/Zs",
                "/EHsc",
                "/GR",
                "/W0",
                probe,
            ],
            cwd=w,
            env=env,
            capture_output=True,
            text=True,
            errors="replace",
            check=False,
        )
        return p.stdout

    # VC8 prints a plausible bound after C2027 by counting an incomplete
    # type as zero bytes. Retry with its definition after the original header.
    missing = set()
    for body in bodies:
        output = compile_probe(body)
        undefined = re.findall(r"error C2027: use of undefined type '([^']+)'", output)
        if undefined:
            missing.update(undefined)
            candidates = [definition_headers().get(name, set()) for name in undefined]
            if any(len(paths) != 1 for paths in candidates):
                continue
            headers = sorted(set().union(*candidates))
            extra = "".join('#include "%s"\n' % h for h in headers)
            output = compile_probe(body.replace("\n", "\n" + extra, 1))
        m = re.search(r"to 'char \(\*\)\[(\d+)\]'", output)
        if m and (output.count("error C") == 1 or (not missing and body is bodies[-1])):
            return int(m.group(1))
    if missing:
        raise IncompleteParameter(
            "cannot measure by-value type " + ", ".join(sorted(missing))
        )
    return None


_RIM = {}


def returns_in_memory(header, cls, rtype, *, in_class=True):
    """VC8 returns a class through a hidden pointer unless it is a POD of 1, 2, 4 or 8 bytes; typedefs and enums of
    scalars come back in registers. Measured by the compiler in the header's own context."""
    key = (header, cls, rtype, in_class)
    if key in _RIM:
        return _RIM[key]
    inc = header[len("include/") :] if header.startswith("include/") else header
    w = Path("build/method_check").resolve()
    w.mkdir(parents=True, exist_ok=True)
    scope_open, base, closed = probe_scope(cls, in_class)
    expr = (
        "(__is_class(%s) || __is_union(%s)) && !(__is_pod(%s) && (sizeof(%s) == 1 || sizeof(%s) == 2 || sizeof(%s) == 4 "
        "|| sizeof(%s) == 8))"
    ) % ((rtype,) * 7)
    bodies = []
    if base:
        bodies.append(
            '#include "%s"\n%sstruct dao_scope : %s { enum { n = (%s) ? 2 : 1 }; };\nchar (*dao_probe)[dao_scope::n] = 1;\n%s'
            % (inc, scope_open, base, expr, closed)
        )
    bodies.append(
        '#include "%s"\n%schar (*dao_probe)[(%s) ? 2 : 1] = 1;\n%s'
        % (inc, scope_open, expr, closed)
    )
    import os
    import threading

    probe = "rim_%d_%d.cpp" % (os.getpid(), threading.get_ident())
    env = daocheck.compiler_environment(w, Path(".").resolve())
    _RIM[key] = True  # unmeasurable: assume a class, as before
    for body in bodies:
        (w / probe).write_text(body, encoding="utf-8")
        p = subprocess.run(
            [
                str(daocheck.MSVC / "VC" / "Bin" / "cl.exe"),
                "/nologo",
                "/Zs",
                "/EHsc",
                "/GR",
                "/W0",
                probe,
            ],
            cwd=w,
            env=env,
            capture_output=True,
            text=True,
            errors="replace",
            check=False,
        )
        mm = re.search(r"to 'char \(\*\)\[(\d+)\]'", p.stdout)
        if mm and (body is bodies[-1] or p.stdout.count("error C") == 1):
            _RIM[key] = mm.group(1) == "2"
            break
    return _RIM[key]


def check(header, lines):
    text = Path(header).read_text(encoding="utf-8", errors="replace")
    offsets = [0]
    for line in text.split("\n"):
        offsets.append(offsets[-1] + len(line) + 1)
    fails = 0
    for ln in lines:
        line = text.split("\n")[ln - 1] if 0 < ln <= len(text.split("\n")) else ""
        code0 = re.sub(
            r"__declspec\s*\(\s*\w+(?:\([^()]*\))?\s*\)\s*", "", expand_macros(line)
        )
        code0 = re.sub(
            r"\)\s*throw\s*\([^()]*\)", ")", code0
        )  # an exception specification is not a parameter
        m = DECL.match(code0)
        if not m or m.group("name") in KEYWORDS:
            continue  # not a declaration (`if (`, `return (`...)
        # the declaration's own address: the first one in its comment that is a function start (comments also cite
        # instruction addresses, vftables and callers)
        comment = m.group("comment")
        cited = [
            (int(am.group(1), 16), bool(EVIDENCE.search(comment[: am.start()])))
            for am in ADDR.finditer(comment)
        ]
        starts = [
            (a, ev) for a, ev in cited if F.is_function(a)
        ]  # an unnamed row (empty name) is still a function start
        if not starts:
            continue
        name = re.sub(r"\s+", "", m.group("name"))
        # a comment can cite several functions (the non-virtual wrapper beside a virtual slot): the one the declaration's
        # own name agrees with; with none agreeing, the first not cited as evidence (a caller or neighbour)
        va = next(
            (
                a
                for a, ev in starts
                if F.name_at(a)
                and library_name(F.name_at(a)) == re.sub(r"<.*", "", name)
            ),
            None,
        )
        if va is None:
            va = next((a for a, ev in starts if not ev), None)
            if va is None:
                continue
        cls = "::".join(header_spans.scope_at(text, offsets[ln - 1]))
        in_class = header_spans.in_class_at(text, offsets[ln - 1])
        qual = re.sub(r"<.*?>", "", m.group("qual") or "").rstrip(":")
        if qual:
            cls = (cls + "::" if cls else "") + qual
            in_class = True
        class_name = re.sub(r"<.*>", "", cls).split("::")[-1]
        is_static = "static" in m.group("pre")
        conv = m.group("conv") or ""
        params = header_spans.split_params(m.group("params"))
        if params == ["void"]:
            params = []
        variadic = any(p.strip() == "..." for p in params)
        problems = []
        lib = F.name_at(va)
        if name.startswith("~") and lib and "deleting destructor" in lib:
            # a virtual destructor's slot holds the deleting destructor: one flags argument, ret 4
            rb = F.ret_n(va)
            if rb not in (4, None):
                problems.append("deleting destructor ends ret %d, expected ret 4" % rb)
            fails += bool(problems)
            print(
                "%s %s:%d %s::%s %#x %s"
                % (
                    "FAIL" if problems else "PASS",
                    header,
                    ln,
                    cls,
                    name,
                    va,
                    "; ".join(problems),
                )
            )
            continue
        if lib is not None and library_name(lib) == "_purecall":
            # a pure virtual's slot holds the CRT's _purecall: the declaration must be pure; its name and ret say nothing
            if not re.search(r"=\s*0\s*;", line.split("//")[0]):
                problems.append(
                    "the slot holds _purecall: the declaration should be pure (= 0)"
                )
            fails += bool(problems)
            print(
                "%s %s:%d %s::%s %#x %s"
                % (
                    "FAIL" if problems else "PASS",
                    header,
                    ln,
                    cls,
                    name,
                    va,
                    "; ".join(problems),
                )
            )
            continue
        if lib is None:
            problems.append("no library function at %#x" % va)
        else:
            libname = library_name(lib)
            placeholder = re.fullmatch(
                r"(?:slot|vf|vfunc|vfunction|Slot|VFunc)_?\d+", name
            )  # unnamed virtual slot: name only
            folded = re.search(
                r"\bfold(?:ed|s)?\b|\bCOMDAT\b|identical body", m.group("comment"), re.I
            )
            ctor_overload = name == class_name and libname.startswith(
                name + "_"
            )  # X::X_Suffix: an X::X overload
            # F_<Class>: the library's name for the overload F(const Class &) (HandleMessage_SetFullScreenGUIMessage)
            first = re.match(
                r"\s*(?:const\s+)?(?:\w*::)*(\w+)\s*[&*]", m.group("params")
            )
            ctor_overload = ctor_overload or bool(
                first and libname == name + "_" + first.group(1)
            )
            if (
                lib
                and libname != re.sub(r"<.*", "", name)
                and not lib.startswith(("Stub::", "FUN_"))
                and not placeholder
                and not folded
                and not ctor_overload
            ):
                problems.append("library name %s" % lib)
        rb = F.ret_n(va)
        member = (
            in_class
            and not is_static
            and conv not in ("__cdecl", "__stdcall", "__fastcall")
        )
        stdcall_member = (
            in_class and not is_static and conv == "__stdcall"
        )  # 4: `this` passed on the stack
        callee_pops = (member or conv == "__stdcall") and not variadic
        ctor = in_class and name == class_name
        rtype = re.sub(
            r"\b(virtual|static|inline|explicit|__forceinline|const)\b",
            "",
            m.group("ret") or "",
        ).strip()
        builtin = re.fullmatch(
            r"(?:unsigned\s+|signed\s+)?(?:void|bool|char|short|int|long|float|double|__int64|wchar_t"
            r"|unsigned|signed)(?:\s+(?:int|long|char|short))?",
            rtype or "void",
        )
        # a class returned by value: the caller passes a hidden pointer to the result
        hidden = bool(
            rtype
            and not builtin
            and not rtype.endswith(("*", "&"))
            and not name.startswith("~")
            and not re.match(r"operator\s*\w", name)
            and not ctor
        )
        if hidden:
            hidden = returns_in_memory(header, cls, rtype, in_class=in_class)
        declared_stack = None
        if rb is not None and params is not None and not variadic:
            try:
                want = declared_bytes(
                    header, cls, [param_type(p) for p in params if p.strip() != "..."], in_class=in_class
                )
            except IncompleteParameter as error:
                problems.append(str(error))
                want = None
            declared_stack = want
            if want is not None and hidden:
                want += 4
            if want is not None:
                expect = (want + (4 if stdcall_member else 0)) if callee_pops else 0
                if ctor and member and rb == expect + 4:
                    expect = rb  # a class with a virtual base: the compiler's most-derived flag is a hidden argument
                if name.startswith("~") and rb == 4 and expect == 0:
                    expect = rb  # a deleting destructor body (its flags argument) at the destructor's address
                if rb != expect:
                    problems.append(
                        "ret %d, declaration pops %d (%s%s)"
                        % (
                            rb,
                            expect,
                            "thiscall" if member else conv or "cdecl",
                            "" if callee_pops else ", caller pops",
                        )
                    )
        if is_static and F.reads_ecx_first(va):
            problems.append("declared static but the body reads ecx first (thiscall?)")
        sig = F.signature(va)
        if sig:
            try:
                ps = F.parse_signature(sig)
                rparams = list(ps.params)
                if (
                    member
                    and ps.conv == "__thiscall"
                    and not ps.has_this
                    and rparams
                    and len(rparams)
                    == len([p for p in params if p.strip() != "..."]) + 1
                ):
                    rparams = rparams[
                        1:
                    ]  # the row's first parameter is `this` under another name (stats, builder...)
                elif (
                    member
                    and hidden
                    and ps.conv == "__thiscall"
                    and not ps.has_this
                    and rparams
                    and len(rparams)
                    == len([p for p in params if p.strip() != "..."]) + 2
                ):
                    rparams = rparams[
                        1:
                    ]  # raw ABI: `this` first, then the hidden result pointer (stripped below)
                n = len(rparams)
                row_bytes = sum(
                    8
                    if re.search(
                        r"\b(double|__int64|longlong|ulonglong|SInt64|UInt64)\b", q
                    )
                    else 4
                    for q in rparams
                )
                # parse_signature strips a leading argument named "this".
                # A static cdecl function receives that pointer on the stack.
                if is_static and ps.conv == "__cdecl" and ps.has_this:
                    n += 1
                    row_bytes += 4
            except ValueError:
                n = None  # a row not of the `ret conv f(params)` shape has no countable parameters
            if n is not None:
                if hidden and n == len([p for p in params if p.strip() != "..."]) + 1:
                    n -= 1  # the row is in raw ABI form: its first parameter is the hidden result pointer
                declared = len([p for p in params if p.strip() != "..."])
                byvalue = any(
                    not t.rstrip().endswith(("*", "&"))
                    and not re.fullmatch(BUILTIN, t.replace("const", "").strip())
                    for t in (param_type(p) for p in params if p.strip() != "...")
                )
                if hidden and row_bytes == (declared_stack or 0) + 4:
                    row_bytes -= 4  # the row in raw ABI form: the hidden result pointer
                if ctor and row_bytes == (declared_stack or 0) + 4:
                    row_bytes -= (
                        4  # the most-derived flag of a class with a virtual base
                    )
                if declared_stack is not None and (byvalue or n != declared):
                    # by-value classes and 64-bit values are several raw dwords in the row: compare stack bytes, not counts
                    if row_bytes != declared_stack:
                        problems.append(
                            "row passes %d bytes, declaration %d: %s"
                            % (row_bytes, declared_stack, sig[:80])
                        )
                elif declared_stack is not None and n != declared:
                    problems.append(
                        "%d parameters, signature row has %d: %s"
                        % (len(params), n, sig[:80])
                    )
        tag = "FAIL" if problems else "PASS"
        fails += bool(problems)
        print(
            "%s %s:%d %s::%s %#x %s"
            % (tag, header, ln, cls, name, va, "; ".join(problems))
        )
    return fails


if __name__ == "__main__":
    if sys.argv[1] == "--all":
        targets = {
            h: set(
                range(
                    1,
                    len(
                        Path(h)
                        .read_text(encoding="utf-8", errors="replace")
                        .split("\n")
                    )
                    + 1,
                )
            )
            for h in sys.argv[2:]
        }
    else:
        targets = header_spans.changed_lines(
            sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else "HEAD"
        )
    fails = sum(check(h, sorted(ls)) for h, ls in targets.items() if Path(h).exists())
    print("%d declarations fail" % fails)
    sys.exit(1 if fails else 0)
