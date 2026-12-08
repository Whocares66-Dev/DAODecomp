"""Scope-aware class definitions in a header: which classes it defines, under which namespaces and enclosing classes.

Used by tools/workgraph.py to tell a private copy of a class (a header redefining a class another header owns) from
an unrelated nested type of the same short name (GFxValueDataStream's `struct Entry`, SafePointerNameMap's `Node`).
"""

import functools
import re
from collections import defaultdict

# a definition head: `namespace X {`, `class|struct|union X ... {` (bases allowed, no `;`, `(`, `=` before the brace)
HEAD = re.compile(
    r"\bnamespace\s+([A-Za-z_]\w*)\s*\{"
    r"|\b(?:class|struct|union)\s+(?:__declspec\s*\([^)]*\)\s*)?([A-Za-z_]\w*)\s*(?:final\s*)?"
    r"(?::(?!:)[^;{(=]*)?\{"
    r"|[{}]"
)
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)
STRING = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'')
PREPROC = re.compile(r"^[ \t]*#[^\n]*(?:\\\n[^\n]*)*", re.M)

# headers that are a third-party SDK's own: the classes they define are theirs, and they are never copies
# (gfx/: the Scaleform GFx SDK, in include/; EASTL/, EABase/: EA's open-source template library, from third_party/src)
SDK_DIRS = ("gfx/", "EASTL/", "EABase/")


@functools.lru_cache(maxsize=None)
def third_party_sdk_texts():
    """{include name: text} of the SDK headers outside include/ (EASTL/, EABase/ in daodb.THIRD_PARTY_INCLUDE's
    folders): they own the classes they define, as if they were in include/."""
    import daodb

    out = {}
    for root in reversed(daodb.third_party_include()):  # the first folder on the include path wins
        for d in SDK_DIRS:
            for p in (root / d).rglob("*.h") if (root / d).is_dir() else ():
                out[p.relative_to(root).as_posix()] = p.read_text(encoding="utf-8", errors="replace")
    return out


def is_sdk(rel):
    return rel.startswith(SDK_DIRS)


def definitions(text):
    """[(qualified name, namespace path, nested-in-class)] for every class/struct/union defined (with a body)."""
    t = PREPROC.sub(" ", STRING.sub('""', COMMENT.sub(" ", text)))
    stack = []  # entries: ('ns', name) | ('cls', name) | ('blk', None)
    out = []
    for m in HEAD.finditer(t):
        ns, cls = m.group(1), m.group(2)
        tok = m.group(0)
        if ns:
            stack.append(("ns", ns))
        elif cls:
            path = [n for k, n in stack if k in ("ns", "cls")]
            nspath = [n for k, n in stack if k == "ns"]
            in_block = any(k == "blk" for k, _ in stack)
            nested = any(k == "cls" for k, _ in stack)
            if (
                not in_block
            ):  # a local class inside a function body is not a header-level definition
                out.append(("::".join(path + [cls]), "::".join(nspath), nested))
            stack.append(("cls", cls))
        elif tok == "{":
            stack.append(("blk", None))
        elif tok == "}":
            if stack:
                stack.pop()
    return out


def copies(texts):
    """{header: sorted qualified names it defines that another header owns}.

    Ownership: a header owns the top-level (not nested) classes named after its file; an SDK header owns every
    top-level class it defines and takes precedence. A definition is a copy when another header owns the same
    qualified name, or when it is top-level with the owner's short name and the namespaces don't conflict: the same,
    or either one global (a copy that dropped the owner's namespace, or wrapped a global class in its own).
    Pathfinding::Block is not a copy of Gff4::Block. Nested classes match only by exact qualified name.
    """
    defs = {
        rel: definitions(t)
        for rel, t in {**third_party_sdk_texts(), **texts}.items()
    }
    owners = defaultdict(set)  # qualified name -> owning headers
    by_short = defaultdict(
        set
    )  # short name -> {(owner header, qualified name, namespace)}
    sdk_owned = set()
    for rel, ds in defs.items():
        stem = rel.rsplit("/", 1)[-1][:-2]
        for q, ns, nested in ds:
            short = q.rsplit("::", 1)[-1]
            if nested:
                continue
            if is_sdk(rel) or short == stem:
                owners[q].add(rel)
                by_short[short].add((rel, q, ns))
                if is_sdk(rel):
                    sdk_owned.add(q)
    for q in sdk_owned:  # an SDK header outranks a project header of the same name
        owners[q] = {h for h in owners[q] if is_sdk(h)}
    for s in list(by_short):
        by_short[s] = {(h, q, ns) for h, q, ns in by_short[s] if h in owners[q]}
    out = {}
    for rel, ds in defs.items():
        if is_sdk(rel):
            out[rel] = []
            continue
        found = set()
        for q, ns, nested in ds:
            if owners.get(q) and rel not in owners[q]:
                found.add(q)
                continue
            if nested or owners.get(q):
                continue
            short = q.rsplit("::", 1)[-1]
            for h, _oq, ons in by_short.get(short, ()):
                if h != rel and (ns == "" or ons == "" or ns == ons):
                    found.add(q)
                    break
        out[rel] = sorted(found)
    return {rel: out[rel] for rel in texts}
