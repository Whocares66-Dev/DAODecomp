"""Stand-in kind 'duplicate definition', counted by tools/standin_kinds.py: a qualified function (a class member,
a template member or an explicit specialization; overloads are different functions) whose body more than one
src/ .cpp file defines. The original defined each once -- in its own unit, or in a header every user includes; a body repeated per unit is a private
copy. One item per defining file of each such name."""
import re
from collections import defaultdict

import classdb

# an out-of-line definition starting at column 0: `[template<...>] [specifiers] Ret A::B<..>::name(`
DEFINITION = re.compile(
    r"^(?!\s)(?:template\s*<[^>]*>\s*)?(?:(?:inline|static|__forceinline|virtual|const|unsigned|signed"
    r"|__declspec\s*\([^()]*\))\s+)*"
    r"[\w:<>,\s\*&]*?\b((?:\w+(?:<(?:[^<>()]|<[^<>()]*>)*>)?::)+~?\w+)\s*\(",
    re.M,
)


# words that end a parameter's type rather than name the parameter
_TYPE_WORDS = {"int", "char", "short", "long", "float", "double", "bool", "void", "wchar_t", "__int64", "unsigned",
               "signed", "const", "volatile", "struct", "class", "enum", "typename"}
# words after which the next word is still part of the type
_QUALIFIERS = {"unsigned", "signed", "const", "volatile", "struct", "class", "enum", "typename"}


def _close(code, open_at):
    """Index of the parenthesis closing the one at open_at (-1 if none)."""
    depth = 0
    for i in range(open_at, len(code)):
        if code[i] == "(":
            depth += 1
        elif code[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    return -1


def _parameter(text):
    """One parameter's type: default value and parameter name dropped, tokens joined by single spaces."""
    depth = 0
    for i, ch in enumerate(text):
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        elif ch == "=" and depth == 0:
            text = text[:i]
            break
    tokens = re.findall(r"::|\w+|[^\w\s]", _spelling(text))
    # a global qualifier `::T` names the same type as `T`
    tokens = [t for i, t in enumerate(tokens) if t != "::" or (i and re.match(r"\w|>", tokens[i - 1])
                                                                and tokens[i - 1] not in _TYPE_WORDS)]
    # `T name`, `T *name`, `T<U> &name`: the last word names the parameter (not after a qualifier or `::`)
    if (len(tokens) > 1 and re.match(r"[A-Za-z_]\w*$", tokens[-1]) and tokens[-1] not in _TYPE_WORDS
            and tokens[-2] not in _QUALIFIERS and tokens[-2] != "::"):
        tokens = tokens[:-1]
    return " ".join(tokens)


def signature(params, tail):
    """`(types) [const]` of a definition: overloads are different functions, renamed parameters are not."""
    parts, depth, start = [], 0, 0
    for i, ch in enumerate(params):
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(params[start:i])
            start = i + 1
    parts.append(params[start:])
    types = [t for t in map(_parameter, parts) if t]
    if types == ["void"]:
        types = []
    return "(%s)%s" % (", ".join(types), " const" if re.match(r"\s*const(?!\w)", tail) else "")


def _spelling(text):
    """One spelling per type: a bare `unsigned` is `unsigned int`, whitespace collapsed."""
    text = re.sub(r"\bunsigned\b(?!\s+(?:int|char|short|long|__int64)\b)", "unsigned int", text)
    return re.sub(r"\s+", " ", text)


def definitions(text):
    """{qualified name with its parameter types} of the out-of-line function bodies a .cpp text defines."""
    code = classdb.strip(text)
    names = set()
    for m in DEFINITION.finditer(code):
        close = _close(code, m.end() - 1)
        if close == -1:
            continue
        body = code.find("{", close)
        semi = code.find(";", close)
        if body != -1 and (semi == -1 or body < semi):
            names.add(_spelling(m.group(1)) + signature(code[m.end():close], code[close + 1:body]))
    return names


def duplicates(texts):
    """{file: [name]} for every name defined in two or more of texts ({rel: .cpp text})."""
    where = defaultdict(set)
    for rel, text in texts.items():
        for n in definitions(text):
            where[n].add(rel)
    out = defaultdict(list)
    for n, files in where.items():
        if len(files) > 1:
            for rel in files:
                out[rel].append(n)
    return {rel: sorted(v) for rel, v in out.items()}
