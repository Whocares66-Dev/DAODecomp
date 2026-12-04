"""Replace a file's stand-in std::wstring with the real string types, mechanically.

A stand-in `namespace std { class wstring { ... }; }` is opaque storage (28 bytes, as the real VC8 one) plus member
declarations: the ones without a body are the exe's out-of-line string functions, the inline ones are the library's
inline members. Three real replacements are generated; the measurement picks the one that compiles to the original:
  std  : <string> + `template<>` explicit-specialization declarations of the out-of-line members (they stay calls, as
         in include/VC8StringOperations.h);
  ec   : ECBase::ECString (include/ECBase/ECString.h), whose own members are declared out of line there;
  pool : ECBase::PoolString (the pool-allocator basic_string) + specializations, as `std`.
Field accesses of the stand-in (its length and capacity words, the buffer/pointer union) become the real API
(size(), capacity(), c_str()).

Also: `#define std|wstring|string X` renames (and their #undef) are removed.

usage (library): transform(text, variant) -> new text or None (nothing to do / cannot)
"""

import functools
import re

STD_OPEN = re.compile(r"namespace\s+std\s*\{")
WSTRING = re.compile(r"(?:class|struct)\s+wstring\s*\{")
DEFINE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(std|wstring|string)\b[^\n]*\n", re.M)
SPEC_HEADER = {
    "std": ("<string>", "std::basic_string<wchar_t>", "std::wstring"),
    "pool": ('"ECBase/ECString.h"', "ECBase::PoolString", "ECBase::PoolString"),
}


def match_brace(t, i):
    """t[i-1] == '{'; returns the index just past the matching '}'."""
    d = 1
    n = len(t)
    while d and i < n:
        c = t[i]
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
        elif c == "/" and t.startswith("//", i):
            j = t.find("\n", i)
            i = n - 1 if j < 0 else j
        elif c == "/" and t.startswith("/*", i):
            j = t.find("*/", i + 2)
            i = n - 1 if j < 0 else j + 1
        elif c in "\"'":
            j = i + 1
            while j < n and t[j] != c:
                j += 2 if t[j] == "\\" else 1
            i = j
        i += 1
    return i


def find_std_blocks(t):
    out = []
    for m in STD_OPEN.finditer(t):
        end = match_brace(t, m.end())
        out.append((m.start(), end))
    # drop nested matches
    res = []
    for s, e in out:
        if not any(s > s2 and e <= e2 for s2, e2 in out):
            res.append((s, e))
    return res


def split_members(body):
    """Top-level statements of a class body: field and member declarations, inline bodies kept whole."""
    items, i, start, n = [], 0, 0, len(body)
    while i < n:
        c = body[i]
        if c == "{":
            i = match_brace(body, i + 1)
            # an inline body ends the declaration, unless a union/struct member follows with a name and ';'
            j = i
            while j < n and body[j] in " \t\r\n":
                j += 1
            m = re.match(r"(\w+)?\s*;", body[j:])
            if m:
                i = j + m.end()
            items.append(body[start:i].strip())
            start = i
            continue
        if c == ";":
            items.append(body[start:i].strip())
            start = i + 1
        elif c == "/" and body.startswith("//", i):
            j = body.find("\n", i)
            i = n if j < 0 else j
            continue
        i += 1
    rest = body[start:].strip()
    if rest:
        items.append(rest)
    return [
        re.sub(r"^(public|private|protected)\s*:\s*", "", x).strip()
        for x in items
        if x.strip()
    ]


SIZES = {
    "int": 4,
    "unsigned": 4,
    "unsigned int": 4,
    "size_t": 4,
    "long": 4,
    "unsigned long": 4,
    "char": 1,
    "wchar_t": 2,
    "short": 2,
    "unsigned short": 2,
    "float": 4,
}


def field_layout(members):
    """(name, offset) of the stand-in's data members; None where a size can't be read."""
    off, out = 0, []
    for m in members:
        if "(" in m and not m.startswith("union"):
            continue
        if m.startswith("union") or m.startswith("struct"):
            names = re.findall(
                r"(\w+)\s*(?:\[\s*(\w+)\s*\])?\s*;",
                m[m.find("{") + 1 : m.rfind("}")] + ";",
            )
            un = re.search(r"\}\s*(\w+)?\s*$", m)
            outer = un.group(1) if un and un.group(1) else None
            for nm, _ in names:
                out.append((nm if not outer else outer + "." + nm, off))
            off += 16
            continue
        mm = re.match(
            r"^(?:static\s+)?([\w\s]+?)\s*(\*?)\s*(\w+)\s*(?:\[\s*(\w+)\s*\])?$", m
        )
        if not mm:
            continue
        if m.startswith("static"):
            continue
        typ, ptr, name, cnt = mm.groups()
        size = 4 if ptr else SIZES.get(typ.strip(), 4)
        count = int(cnt, 0) if cnt else 1
        if typ.strip() in ("int", "unsigned int", "void") or ptr or size == 4:
            if off % 4:
                off += 4 - off % 4
        out.append((name, off))
        off += size * count
    return out


OUT_OF_LINE = [
    # stand-in member (normalized) -> real basic_string member declaration (with {T} = the specialized type)
    (r"^(?:__declspec\(noalias\)\s*)?wstring\s*\(\s*\)$", "{T}::basic_string()"),
    (
        r"^(?:__declspec\(noalias\)\s*)?wstring\s*\(\s*const\s+wchar_t\s*\*\s*\w*\s*\)$",
        "{T}::basic_string(const wchar_t*)",
    ),
    (
        r"^(?:__declspec\(noalias\)\s*)?wstring\s*\(\s*const\s+wstring\s*&\s*\w*\s*\)$",
        "{T}::basic_string(const {T}&)",
    ),
    (
        r"^(?:__declspec\(noalias\)\s*)?~wstring\s*\(\s*\)(?:\s*throw\s*\(\s*\))?$",
        "{T}::~basic_string()",
    ),
    (
        r"^(?:__declspec\(noalias\)\s*)?(?:wstring\s*&|void\*?)\s*operator\s*=\s*\(\s*const\s+wstring\s*&\s*\w*\s*\)$",
        "{T}& {T}::operator=(const {T}&)",
    ),
    (
        r"^(?:wstring\s*&|void)\s*operator\s*=\s*\(\s*const\s+wchar_t\s*\*\s*\w*\s*\)$",
        "{T}& {T}::operator=(const wchar_t*)",
    ),
    (
        r"^(?:wstring\s*&|void)\s*append\s*\(\s*const\s+wstring\s*&\s*\w*\s*\)$",
        "{T}& {T}::append(const {T}&)",
    ),
    (
        r"^(?:wstring\s*&|void)\s*append\s*\(\s*const\s+wchar_t\s*\*\s*\w*\s*\)$",
        "{T}& {T}::append(const wchar_t*)",
    ),
    (
        r"^wstring\s+substr\s*\(\s*unsigned(?:\s+int)?\s*\w*\s*,\s*unsigned(?:\s+int)?\s*\w*\s*\)\s*const$",
        "{T} {T}::substr(unsigned int, unsigned int) const",
    ),
    (
        r"^(?:wstring\s*&|void)\s*assign\s*\(\s*const\s+wstring\s*&\s*\w*\s*\)$",
        "{T}& {T}::assign(const {T}&)",
    ),
    (
        r"^(?:wstring\s*&|void)\s*assign\s*\(\s*const\s+wchar_t\s*\*\s*\w*\s*\)$",
        "{T}& {T}::assign(const wchar_t*)",
    ),
    (
        r"^(?:const\s+)?wchar_t\s*\*\s*c_str\s*\(\s*\)\s*(?:const)?$",
        "const wchar_t* {T}::c_str() const",
    ),
    (
        r"^unsigned(?:\s+int)?\s+size\s*\(\s*\)\s*(?:const)?$",
        "unsigned int {T}::size() const",
    ),
    (
        r"^unsigned(?:\s+int)?\s+length\s*\(\s*\)\s*(?:const)?$",
        "unsigned int {T}::length() const",
    ),
    (r"^void\s+clear\s*\(\s*\)$", "void {T}::clear()"),
    (r"^bool\s+empty\s*\(\s*\)\s*(?:const)?$", "bool {T}::empty() const"),
]


def specialization(decl, family):
    d = re.sub(r"\s+", " ", decl).strip()
    for pat, rep in OUT_OF_LINE:
        if re.match(pat, d):
            typ = SPEC_HEADER[family][1]
            return "template<> " + rep.replace("{T}", typ) + ";"
    return None


SIZE_FIELDS = {0x14: "size()", 0x18: "capacity()"}


PIECE = r"(?:[^?:;,(){}]|\([^()]*\))*"


def string_vars(text, typename=r"std::wstring"):
    """Names of variables, parameters and members declared with the stand-in string type."""
    names = set()
    for m in re.finditer(
        r"\b%s\b\s*(?:const\s*)?[&*]*\s*(?:const\s*)?(\w+)\s*(?=[;,)=(\[{])" % typename,
        text,
    ):
        names.add(m.group(1))
    names.discard("operator")
    return names


def rewrite_fields(text, layout, typename=r"std::wstring"):
    """Field accesses of the stand-in on string-typed names -> the real API. Returns (text, unresolved fields)."""
    vars_ = string_vars(text, typename)
    if not vars_:
        return text, []
    var = r"((?:\w+(?:\.|->))*(?:%s)|\(\s*\*\s*\w+\s*\))" % "|".join(
        sorted(map(re.escape, vars_))
    )
    buf = [n.split(".")[-1] for n, o in layout if o == 4]
    cap = [n for n, o in layout if o == 0x18 and "." not in n]
    by_off = {}
    for name, off in layout:
        if "." not in name:
            by_off.setdefault(off, []).append(name)
    if buf and cap:
        bufre = "|".join(map(re.escape, set(buf + [n for n, o in layout if o == 4])))
        caps = "|".join(map(re.escape, cap))
        tern = re.compile(
            r"\(?\s*%s(\.|->)(?:%s)\s*(?:>=|<|>)\s*\d+\s*\)?\s*\?\s*(%s)\s*:\s*(%s)"
            % (var, caps, PIECE, PIECE)
        )

        def fix(m):
            v, acc, a, b = m.group(1), m.group(2), m.group(3), m.group(4)
            if not (
                re.search(r"(\.|->)(?:%s)\b" % bufre, a)
                and re.search(r"(\.|->)(?:%s)\b" % bufre, b)
            ):
                return m.group(0)
            whole = m.group(0)
            lead = len(whole) - len(whole.lstrip())
            cast = re.match(r"\s*(\((?:const\s+)?\w+\s*\*+\s*\))", a)
            out = "%s%s%sc_str()" % (cast.group(1) if cast else "", v, acc)
            # keep parentheses balanced: an opening '(' eaten before the condition stays eaten only if closed inside
            opened = whole.lstrip().startswith("(") and whole.count("(") > whole.count(
                ")"
            )
            return whole[:lead] + ("(" if opened else "") + out

        text = tern.sub(fix, text)
    for off, rep in SIZE_FIELDS.items():
        for n in by_off.get(off, []):
            text = re.sub(
                r"%s(\.|->)%s\b(?!\s*=[^=])(?!\s*\()" % (var, re.escape(n)),
                r"\1\2" + rep,
                text,
            )
    unresolved = []
    for name, _off in layout:
        leaf = name.split(".")[-1]
        if leaf.startswith("pad") or leaf.startswith("_pad"):
            continue
        if re.search(r"%s(\.|->)%s\b(?!\s*\()" % (var, re.escape(leaf)), text):
            unresolved.append(name)
    return text, unresolved


def sub_code(pat, rep, text):
    """re.sub outside comments and string literals."""
    parts = re.split(r'(//[^\n]*|/\*.*?\*/|L?"(?:\\.|[^"\\])*")', text, flags=re.S)
    return "".join(p if i % 2 else re.sub(pat, rep, p) for i, p in enumerate(parts))


def insert_after_includes(text, lines):
    """Put lines after the last top-of-file #include/#undef/#define line before the first declaration."""
    pos = 0
    for m in re.finditer(
        r"^[ \t]*#[ \t]*(include|undef|pragma|define|ifndef|endif|if|else)\b[^\n]*\n",
        text,
        re.M,
    ):
        before = text[pos : m.start()]
        if (
            re.search(
                r"^\s*(class|struct|namespace|template|typedef|extern|static|void|int|bool|unsigned)\b",
                before,
                re.M,
            )
            and pos
        ):
            break
        pos = m.end()
    return text[:pos] + "".join(line + "\n" for line in lines) + text[pos:]


@functools.lru_cache(maxsize=1)
def ec_members():
    """Member names ECBase::ECString declares itself (include/ECBase/ECString.h)."""
    from pathlib import Path

    t = (
        Path(__file__).resolve().parents[2] / "include" / "ECBase" / "ECString.h"
    ).read_text(encoding="utf-8")
    body = t[t.index("class ECString") :]
    members = set(re.findall(r"(~?ECString|operator\s*\S+?|\w+)\s*\(", body)) | {
        "ECString",
        "~ECString",
    }
    return {re.sub(r"\s+", "", x) for x in members}


ECCOPY = re.compile(r"(?:class|struct)\s+ECString\s*(?::[^{;]*)?\{")


def remove_eccopies(text):
    """Remove `class ECString { ... };` copies (ECBase's string has one header). Returns (text, count)."""
    n = 0
    while True:
        m = ECCOPY.search(text)
        if not m:
            return text, n
        end = match_brace(text, m.end())
        j = end
        while j < len(text) and text[j] in " \t\r\n":
            j += 1
        if j < len(text) and text[j] == ";":
            end = j + 1
        text = text[: m.start()] + text[end:]
        n += 1
        # an `namespace ECBase { }` left empty goes too
        text = re.sub(r"namespace\s+ECBase\s*\{\s*\}\s*;?", "", text)


def transform(text, variant):
    """variant: 'std', 'ec' or 'pool'. Returns (new_text, notes) or (None, reason)."""
    notes = []
    new = text
    if DEFINE.search(new):
        names = DEFINE.findall(new)
        new = DEFINE.sub("", new)
        for n in set(names):
            new = re.sub(
                r"^[ \t]*#[ \t]*undef[ \t]+%s\b[^\n]*\n" % n, "", new, flags=re.M
            )
        notes.append("removed #define " + ",".join(sorted(set(names))))
    specs, layouts, members_all = [], [], []
    while True:
        blocks = find_std_blocks(new)
        hit = None
        for s, e in blocks:
            m = WSTRING.search(new, s, e)
            if m:
                hit = (s, e, m)
                break
        if not hit:
            break
        s, e, m = hit
        cend = match_brace(new, m.end())
        j = cend
        while j < e and new[j] in " \t\r\n":
            j += 1
        if j < e and new[j] == ";":
            cend = j + 1
        body = new[m.end() : cend - 1].rstrip().rstrip(";").rstrip()
        if body.endswith("}"):
            body = body[:-1]
        members = split_members(body)
        members_all += members
        layouts.append(field_layout(members))
        # remove the class; then the block if it is now empty
        new = new[: m.start()] + new[cend:]
        s2, e2 = s, e - (cend - m.start())
        inner = new[new.index("{", s2) + 1 : e2 - 1]
        if not re.sub(r"//[^\n]*|/\*.*?\*/", "", inner, flags=re.S).strip():
            k = e2
            while k < len(new) and new[k] in " \t":
                k += 1
            if k < len(new) and new[k] == ";":
                k += 1
            new = new[:s2] + new[k:]
    new, copies = remove_eccopies(new)
    if copies:
        notes.append("removed %d ECString class copies" % copies)
        if not members_all:
            if variant != "ec":
                return None, "only ECString copies: the ec variant covers it"
            return insert_after_includes(
                new, ['#include "ECBase/ECString.h"']
            ), "; ".join(notes)
    if not members_all and new == text:
        return None, "nothing to do"
    for mem in members_all:
        if "(" not in mem or "{" in mem and mem.rstrip().endswith("}") is not False:
            pass
        if "(" in mem and "{" not in mem:
            decl = re.sub(r"\s*=\s*0\s*$", "", mem)
            if variant in ("std", "pool"):
                sp = specialization(decl, variant)
                if sp is None:
                    return None, "member %s is not a basic_string member" % re.sub(
                        r"\s+", " ", decl
                    )
                if sp not in specs:
                    specs.append(sp)
            elif variant == "ec":
                # ECString declares its own out-of-line members; a basic_string member it does not redeclare stays a
                # call to the pool string's own (an explicit specialization of PoolString's member)
                nm = re.search(r"(~?\w+|operator\s*\S+?)\s*\(", decl)
                nm = nm.group(1).replace("wstring", "ECString") if nm else ""
                if nm not in ec_members():
                    sp = specialization(decl, "pool")
                    if sp and sp not in specs:
                        specs.append(sp)
    for lay in layouts:
        new, unresolved = rewrite_fields(new, lay)
        if unresolved:
            return None, "fields used: " + ",".join(unresolved)
    if variant == "std":
        includes = ["#include <string>"]
    else:
        includes = ['#include "ECBase/ECString.h"']
    if variant == "ec":
        new = sub_code(r"\bstd::wstring\b", "ECBase::ECString", new)
    elif variant == "pool":
        new = sub_code(r"\bstd::wstring\b", "ECBase::PoolString", new)
    new = insert_after_includes(new, includes + specs)
    if members_all:
        notes.append(
            "stand-in wstring -> %s (%d out-of-line members)" % (variant, len(specs))
        )
    return new, "; ".join(notes)
