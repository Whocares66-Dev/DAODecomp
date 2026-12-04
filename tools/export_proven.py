#!/usr/bin/env python3
"""Write what matched code proves, for addr-lib-agent to apply in Ghidra (so the next functions decompile better).

usage: python tools/export_proven.py        writes dev/proven-definitions.tsv

One row per matched function: its address, the address library's name, the kind (member, virtual, static, free),
the calling convention it compiles under, the decorated symbol, and the definition line from src/ that compiles to
the original's bytes. Kind and convention come from the decorated symbol the compiler gave the function, not from
reading the source. Parameter count and types and the return type are proven as far as the bytes go (a pointer's
pointee type only where it was used). Symbols are cached per file in build/out/cache/proven_symbols.json.
"""

import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import classdb  # noqa: E402
import daodb  # noqa: E402

REPO = daodb.REPO
CACHE = REPO / "build" / "out" / "cache" / "proven_symbols.json"
ACCESS = {
    **{c: "member" for c in "ABIJQR"},
    **{c: "virtual" for c in "EFMNUV"},
    **{c: "static" for c in "CDKLST"},
    **{c: "free" for c in "YZ"},
}
CONV = {"A": "__cdecl", "E": "__thiscall", "G": "__stdcall", "I": "__fastcall"}


def decode(sym):
    """'?Get@Foo@@QAEHXZ' -> ('member', '__thiscall'). C symbols: _f -> cdecl, _f@8 -> stdcall, @f@8 -> fastcall."""
    if not sym.startswith("?"):
        if sym.startswith("@"):
            return "free", "__fastcall"
        return "free", "__stdcall" if re.search(r"@\d+$", sym) else "__cdecl"
    m = re.search(r"@@([A-Z])([A-Z])([A-Z])?", sym)
    if not m:
        return "?", "?"
    kind = ACCESS.get(m.group(1), "?")
    letter = m.group(3) if kind in ("member", "virtual") else m.group(2)
    return kind, CONV.get(letter, "?")


def symbols(files):
    """file -> {address: decorated symbol}, from daocheck --json (cached by file modification time)."""
    cache = json.loads(CACHE.read_text()) if CACHE.exists() else {}

    def mtime(p):
        try:
            return p.stat().st_mtime_ns
        except OSError:
            return None

    todo = [
        p
        for p in files
        if "learned" not in cache.get(p.as_posix(), {})
        or cache[p.as_posix()].get("mtime") != mtime(p)
    ]

    def one(p):
        r = subprocess.run(
            [sys.executable, str(REPO / "tools" / "daocheck.py"), str(p), "--json"],
            cwd=REPO,
            capture_output=True,
            text=True,
            creationflags=getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0),
            check=False,
        )
        try:
            res = json.loads(r.stdout[r.stdout.index("[") :])
        except ValueError:
            return p, None
        return p, dict(
            symbols={x["address"]: x["symbol"] for x in res},
            learned=(res[0].get("learned") or {}) if res else {},
        )

    with ThreadPoolExecutor(8) as ex:
        for p, syms in ex.map(one, todo):
            if syms is not None:
                try:
                    cache[p.as_posix()] = dict(mtime=p.stat().st_mtime_ns, **syms)
                except OSError:
                    pass
    CACHE.parent.mkdir(parents=True, exist_ok=True)
    CACHE.write_text(json.dumps(cache))
    return cache


def main():
    idx = classdb.build()
    files = sorted((REPO / "src").rglob("*.cpp"))
    cache = symbols(files)
    by_addr = {}
    for entry in cache.values():
        for a, sym in entry["symbols"].items():
            by_addr[int(a, 16)] = sym
    out = REPO / "dev" / "proven-definitions.tsv"
    rows = []
    for addr, (definition, _owner, rel) in sorted(idx["funcs"].items()):
        if "(" not in definition:
            continue  # not a definition line (the scan found a namespace or a declaration line first)
        sym = by_addr.get(addr, "")
        kind, conv = decode(sym) if sym else ("?", "?")
        name = daodb.table().get(addr, {}).get("name", "")
        rows.append(
            "\t".join(
                [
                    "0x%08X" % addr,
                    name,
                    kind,
                    conv,
                    sym,
                    " ".join(definition.split()),
                    rel,
                ]
            )
        )
    out.write_text(
        "address\tlibrary_name\tkind\tconvention\tsymbol\tproven_definition\tfile\n"
        + "\n".join(rows)
        + "\n",
        encoding="utf-8",
    )
    print("%d definitions written to %s" % (len(rows), out.relative_to(REPO)))
    # what each matched caller proves about its callees: the decorated symbol it declared for that address, which
    # carries the parameter types and the convention the call needed (Ghidra demangles MSVC symbols itself)
    callees = {}
    for entry in cache.values():
        for sym, a_hex in (entry.get("learned") or {}).items():
            a = int(a_hex, 16)
            if (
                a in idx["funcs"]
                or not (sym.startswith("?") or sym.startswith("_"))
                or sym.startswith("??_7")
            ):
                continue
            callees.setdefault(a, {}).setdefault(sym, 0)
            callees[a][sym] += 1
    subs = daodb.subsystems()
    lines = [
        "address	library_name	subsystem	decorated_symbol	kind	convention	callers_agreeing	other_symbols"
    ]
    for a, syms in sorted(callees.items()):
        t = daodb.table().get(a, {})
        if t.get("kind") != "function":
            continue
        best = max(syms.items(), key=lambda kv: kv[1])
        kind, conv = decode(best[0])
        others = " ".join(s for s in syms if s != best[0])[:400]
        lines.append(
            "0x%08X	%s	%s	%s	%s	%s	%d	%s"
            % (
                a,
                t.get("name", ""),
                subs.get(t.get("id"), ("?",))[0],
                best[0],
                kind,
                conv,
                best[1],
                others,
            )
        )
    (REPO / "dev" / "proven-callees.tsv").write_text(
        chr(10).join(lines) + chr(10), encoding="utf-8"
    )
    print(
        "%d callees (not themselves matched yet) written to dev/proven-callees.tsv"
        % (len(lines) - 1)
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
