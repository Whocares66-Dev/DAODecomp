"""Stand-in kind 'duplicate definition', counted by tools/standin_kinds.py: a qualified function (a class member,
a template member or an explicit specialization) whose body more than one src/ .cpp file defines. The original
defined each once -- in its own unit, or in a header every user includes; a body repeated per unit is a private
copy. One item per defining file of each such name."""
import re
from collections import defaultdict

import classdb

# an out-of-line definition starting at column 0: `[template<...>] [specifiers] Ret A::B<..>::name(`
DEFINITION = re.compile(
    r"^(?!\s)(?:template\s*<[^>]*>\s*)?(?:(?:inline|static|__forceinline|virtual|const|unsigned|signed)\s+)*"
    r"[\w:<>,\s\*&]*?\b((?:\w+(?:<[^<>()]*>)?::)+~?\w+)\s*\(",
    re.M,
)


def definitions(text):
    """{qualified name} of the out-of-line function bodies a .cpp text defines."""
    code = classdb.strip(text)
    names = set()
    for m in DEFINITION.finditer(code):
        close = code.find(")", m.end())
        body = code.find("{", close)
        semi = code.find(";", close)
        if body != -1 and (semi == -1 or body < semi):
            names.add(m.group(1))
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
