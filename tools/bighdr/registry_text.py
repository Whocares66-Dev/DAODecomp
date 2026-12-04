"""The message-registration templates onto their one real header, include/Messages/MessageFactoryRegistry.h.

MessageFactoryRegistry::RegisterText<T> and Messages::BindingTextRegistry::RegisterBindingText<T> are one template
each, instantiated once per message class: 431 files, each a private copy of the classes with a stand-in string and
the assignment split into member copies through a named local (which, with the real string, carries a /GS cookie the
exe has not). The original assigned a whole entry built as a temporary; the header has that body once.

Per file: the address, the method and T come from the annotation and the explicit instantiation; the file keeps its
own #include lines for T's class header (not the stand-in ones), and becomes
    #include "<T's header>"
    #include "Messages/MessageFactoryRegistry.h"
    // FUNCTION: 0x... <Class>::<Method><T>
    template void <Class>::<Method><T>(const ECBase::ECString& name);
A file whose T has no header in include/ keeps its own declaration of T (a block copied as it was).
Measured per file (tools/bighdr/measure.check) before and after; a file is kept only when no function gets worse.

usage: python tools/bighdr/registry_text.py <files.txt> <log.jsonl> [threads]
"""

import json
import re
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
from measure import check  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
STANDIN_INCLUDES = (
    "MessageFactoryEntries.h",
    "VC8WideStringStorage.h",
    "VC8StringOperations.h",
)
INST = re.compile(
    r"^template\s*(?:<\s*>)?\s*void\s+((?:\w+::)*?)(MessageFactoryRegistry|BindingTextRegistry)::"
    r"(RegisterText|RegisterBindingText)\s*<\s*([\w:]+)\s*>\s*\(",
    re.M,
)
ANNOT = re.compile(r"//\s*FUNCTION:\s*(0x[0-9A-Fa-f]{8})")
NL = chr(10)


def class_block(text, name):
    """A file-local definition of class/struct `name` (its whole block with the closing `};`), or None."""
    short = name.split("::")[-1]
    m = re.search(
        r"^[ \t]*(?:class|struct)[ \t]+%s\b[^;{]*\{" % re.escape(short), text, re.M
    )
    if not m:
        return None
    depth, i = 0, m.end() - 1
    while i < len(text):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                j = text.find(";", i)
                return text[m.start() : j + 1] if j >= 0 else None
        i += 1
    return None


def header_defines(rel_include, short):
    p = ROOT / "include" / rel_include
    if not p.exists():
        return False
    t = p.read_text(encoding="utf-8", errors="replace")
    return (
        re.search(r"(?:class|struct)\s+%s\b[^;]*\{" % re.escape(short), t) is not None
    )


USE = re.compile(r"\b(RegisterText|RegisterBindingText)\s*<\s*([\w:]+)\s*>\s*\(")


def convert(text):
    a = ANNOT.search(text)
    m = INST.search(text)
    if a and not m:
        # instantiated through a call in a helper function (r->RegisterText<T>(n)): the same template, same T
        u = USE.search(text, a.end())
        if u:
            method, typ = u.groups()
            cls = (
                "BindingTextRegistry"
                if method == "RegisterBindingText"
                else "MessageFactoryRegistry"
            )
            m = (None, cls, method, typ)
    if not a or not m:
        return None, "no annotation or no explicit instantiation"
    ns, cls, method, typ = m.groups() if hasattr(m, "groups") else m
    qual = (
        "Messages::BindingTextRegistry"
        if cls == "BindingTextRegistry"
        else "MessageFactoryRegistry"
    )
    if (cls, method) not in (
        ("MessageFactoryRegistry", "RegisterText"),
        ("BindingTextRegistry", "RegisterBindingText"),
    ):
        return None, "unexpected pairing %s::%s" % (cls, method)
    includes = [
        line
        for line in text.splitlines()
        if re.match(r'^\s*#\s*include\s*"', line)
        and not any(s in line for s in STANDIN_INCLUDES)
    ]
    short = typ.split("::")[-1]
    has_header = any(
        header_defines(re.search(r'"([^"]+)"', line).group(1), short)
        for line in includes
    )
    out = [line.split("//")[0].rstrip() if "//" in line else line for line in includes]
    if not has_header:
        block = class_block(text, typ)
        if block is None:
            return None, "no header and no local declaration of %s" % typ
        # the file's own declaration of T, kept as it was (it predates this change)
        namespaces = typ.split("::")[:-1]
        decl = block
        for n_ in reversed(namespaces):
            decl = "namespace %s {%s%s%s}" % (n_, NL, decl, NL)
        out.append('#include "Messages/MessageFactoryRegistry.h"')
        out += ["", decl]
    else:
        out.append('#include "Messages/MessageFactoryRegistry.h"')
    out += [
        "",
        "// FUNCTION: %s %s::%s<%s>" % (a.group(1), qual, method, typ),
        "template void %s::%s<%s>(const ECBase::ECString& name);" % (qual, method, typ),
        "",
    ]
    return NL.join(out), "ok" + ("" if has_header else " (T declared in the file)")


def worse(after, before):
    if not after["ok"]:
        return "does not compile: " + "; ".join(after.get("error", [])[:2])
    if not before["ok"]:
        return None
    b = {f["address"]: f for f in before["functions"]}
    a = {f["address"]: f for f in after["functions"]}
    for addr, bf in b.items():
        af = a.get(addr)
        if af is None:
            return "annotation lost " + addr
        if bf["match"] and not af["match"]:
            return "MATCH lost " + addr
        if (af["score"] or 0) > (bf["score"] or 0):
            return "score worse %s %s -> %s" % (addr, bf["score"], af["score"])
    return None


def run(f):
    p = ROOT / f
    orig = p.read_bytes()
    text = orig.decode("utf-8", "surrogateescape")
    new, note = convert(text)
    if new is None:
        return {"file": f, "kept": False, "note": note}
    before = check(str(ROOT), f)
    p.write_bytes(
        new.replace(NL, chr(13) + NL).encode("utf-8")
        if b"\r\n" in orig
        else new.encode("utf-8")
    )
    after = check(str(ROOT), f)
    w = worse(after, before)
    if w:
        p.write_bytes(orig)
    return {
        "file": f,
        "kept": w is None,
        "note": note if w is None else w,
        "before": sum(x["match"] for x in before["functions"]),
        "after": sum(x["match"] for x in after["functions"]),
    }


def main():
    files = [
        line.strip() for line in open(sys.argv[1], encoding="utf-8") if line.strip()
    ]
    n = int(sys.argv[3]) if len(sys.argv) > 3 else 16
    lock = threading.Lock()
    kept = gained = 0
    with open(sys.argv[2], "w", encoding="utf-8") as fo, ThreadPoolExecutor(n) as ex:
        for row in ex.map(run, files):
            with lock:
                fo.write(json.dumps(row) + NL)
                if row["kept"]:
                    kept += 1
                    gained += row["after"] - row["before"]
    print("files %d | kept %d | MATCH gained %d" % (len(files), kept, gained))


if __name__ == "__main__":
    main()
