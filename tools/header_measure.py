"""VC8 measurement of current project declarations in their translation units."""

import bisect
from collections import Counter, defaultdict
from functools import lru_cache
from threading import Lock
import ctypes
import os
from pathlib import Path
import re
import struct
import subprocess
from tempfile import TemporaryDirectory

import classdb
import header_spans
import daocheck
from header_gen import ROOT, ID, QUAL, cpp, family, members
from header_cv import Types, normalized

# Keep line-control directives out of the C++ scanner but retain their source positions.
DIRECTIVE = re.compile(rb'^#line (\d+) "([^"\r\n]+)"[^\n]*\n', re.M)
OPEN = re.compile(
    header_spans.HEADER_OPEN.pattern.replace(
        r"\s*(?::(?!:)", r"(?:\s*<[^;{}()]*>)?\s*(?::(?!:)"
    )
)


@lru_cache(1)
def project_headers(repo=ROOT):
    return tuple(
        sorted(
            p
            for root in (repo / "include", repo / "src")
            for p in root.rglob("*")
            if p.suffix.lower() in {".h", ".hpp", ".hxx", ".inl"}
        )
    )


@lru_cache(1)
def project_paths(repo):
    paths = [*(repo / "src").rglob("*.cpp"), *project_headers(repo)]
    return {os.path.normcase(str(p)): p.relative_to(repo).as_posix() for p in paths}


@lru_cache(32768)
def project_file(raw, repo):
    path = Path(os.fsdecode(raw).replace(chr(92) * 2, chr(92)))
    try:
        path.relative_to(repo)
    except ValueError:
        return None
    return project_paths(repo).get(os.path.normcase(os.path.normpath(path)))


def active_source(data, repo):
    """Keep project tokens in include order (a header can be included inside a namespace)."""
    starts, origins, parts, deps = [], [], [], set()
    pos = 0
    last, origin, line = 0, None, 0
    for m in DIRECTIVE.finditer(data):
        if origin and m.start() > last:
            chunk = data[last : m.start()].decode("utf8", "replace")
            starts.append(pos)
            origins.append((origin, line))
            parts.append(chunk)
            pos += len(chunk)
        origin = project_file(m[2], repo)
        line = int(m[1])
        last = m.end()
        if origin:
            deps.add(origin)
    if origin:
        starts.append(pos)
        origins.append((origin, line))
        parts.append(data[last:].decode("utf8", "replace"))
    return "".join(parts), starts, origins, deps


def declaration_name(name):
    """Strip arguments at each depth, preserving ownership of nested classes."""
    prefix, depth = [], 0
    for ch in name:
        if ch == "<":
            depth += 1
        elif ch == ">" and depth:
            depth -= 1
        elif not depth:
            prefix.append(ch)
    return "".join(prefix)


def specialization(name, block):
    head = OPEN.match(block)
    if not head:
        return ""
    text = block[head.end(2) :].lstrip()
    if not text.startswith("<"):
        return ""
    depth = 0
    for i, ch in enumerate(text):
        depth += (ch == "<") - (ch == ">")
        if not depth:
            spelling = normalized(name + text[: i + 1])
            if name.startswith("std::"):
                spelling = re.sub(r"(?<![\w:])allocator<", "std::allocator<", spelling)
            return spelling
    return ""


def site_for(name, sites, fields):
    """A project specialization cannot own debug records from the SDK primary template."""
    explicit = [s for s in sites if s[4] == name]
    if explicit:
        choices = explicit
    else:
        instantiated = name.endswith(">")
        choices = [s for s in sites if not s[4] and s[3] == instantiated]
    # A VC8 __if_not_exists block survives preprocessing even if the compiler skips
    # it. Reject same-named SDK records whose actual data members do not occur here.
    keys = {f["name"] for f in fields if re.fullmatch(ID, f["name"])}
    choices = [s for s in choices if keys <= s[5]]
    return choices[0] if len(choices) == 1 else None


def locations(data, wanted, repo=ROOT):
    source, starts, origins, deps = active_source(data, repo)

    def location(pos):
        i = bisect.bisect_right(starts, pos) - 1
        path, line = origins[i]
        return path, line + source.count("\n", starts[i], pos)

    definitions = defaultdict(list)
    for name, lo, hi in header_spans.class_spans(source, OPEN):
        if name not in wanted:
            continue
        block = source[lo:hi]
        path, line = location(lo)
        fields = {}
        cursor = 0
        for decl in members(block):
            start = block.find(decl, cursor)
            cursor = start + len(decl)
            # Record data names on their own lines. Uses inside method signatures
            # and inline bodies cannot locate a data declaration.
            signature = decl.partition("{")[0]
            if "(" in signature and not re.search(r"\(\s*[*&]", signature):
                method = re.search(r"(~?\w+)\s*\(", signature)
                if method:
                    fields.setdefault("method:" + method[1], []).append(
                        location(lo + start + method.start(1))
                    )
                continue
            # Store candidate identifiers; the compiler determines which are actual members.
            for match in re.finditer(ID, decl.partition("{")[0]):
                loc = location(lo + start + match.start())
                fields.setdefault(match[0], []).append(loc)
        template = bool(
            re.search(r"template\s*<[^;{}]*>\s*$", source[max(0, lo - 600) : lo])
        )
        definitions[name].append(
            (
                path,
                line,
                fields,
                template,
                specialization(name, block),
                set(re.findall(ID, block)),
            )
        )
    return definitions, deps


def cv_section(obj):
    # Only .debug$T is needed. Avoid expanding COFF's uninitialised sections and symbols.
    with obj.open("rb") as stream:
        hdr = stream.read(20)
        for _ in range(struct.unpack_from("<H", hdr, 2)[0]):
            sec = stream.read(40)
            if sec[:8] == b".debug$T":
                size, off = struct.unpack_from("<II", sec, 16)
                stream.seek(off)
                return stream.read(size)
    return b""


TABLE = re.compile(
    r"^(\S+)::\$vftable@[^:\n]*:\n((?:[ \t]*\|[^\n]*\n| *\d+\t\|[^\n]*\n)+)", re.M
)


def virtual_tables(log):
    tables = defaultdict(list)
    for table in TABLE.finditer(log):
        offset = re.search(r"^\s*\|\s*(-?\d+)\s*$", table[2], re.M)
        if offset:
            slots = {
                int(i): s.removeprefix("thunk: ").split("; goto ")[-1]
                for i, s in re.findall(r"^ *(\d+)\t\| &?([^\n]+)", table[2], re.M)
            }
            tables[table[1]].append(dict(offset=-int(offset[1]), slots=slots))
    return tables


_demangle_lock = Lock()


@lru_cache(65536)
def short_layout_name(name):
    if name.startswith("?$"):
        # Decorate a data symbol around the VC8 layout heading to decode its type arguments.
        symbol = ("?var@@3V" + name + "@@A").encode()
        buf = ctypes.create_string_buffer(16384)
        with _demangle_lock:  # DbgHelp is single-threaded
            ctypes.windll.dbghelp.UnDecorateSymbolName(symbol, buf, len(buf), 0)
        decoded = buf.value.decode("ascii", "replace")
        if decoded.endswith(" var"):
            return normalized(decoded[:-4])
    return name


def short_type(name):
    head = family(name)
    return head.rsplit("::", 1)[-1] + name[len(head) :]


def compiler(src, work, flags, repo):
    env = daocheck.compiler_environment(work, repo)
    env.pop("CL", None)
    env.pop("_CL_", None)
    cmd = [str(daocheck.MSVC / "VC/Bin/cl.exe"), "/nologo", *flags, str(src)]
    return subprocess.run(
        cmd,
        cwd=work,
        env=env,
        capture_output=True,
        stdin=subprocess.DEVNULL,
        check=False,
    )


def error_code(result):
    hits = re.findall(rb"(?:fatal )?error ([A-Z]+\d+)", result.stdout + result.stderr)
    return (
        ", ".join(sorted(set(h.decode() for h in hits)))
        or "compiler exit %d" % result.returncode
    )


def analyze(unit, wanted, work_root, force=(), fragment=None, repo=ROOT):
    path = repo / unit
    source = path.suffix.lower() == ".cpp"
    flags = (
        daocheck.source_flags(path).split()
        if source
        else daocheck.DEFAULT_FLAGS.split()
    )
    with TemporaryDirectory(dir=work_root) as tmp:
        work = Path(tmp)
        probe = work / "measure.cpp"
        include = '#include "' + path.as_posix() + '"\n'
        probe.write_text(include, encoding="utf8")
        original = path if source else probe
        if fragment is not None:
            fragment_path = work / "declaration.cpp"
            fragment_path.write_text(fragment, encoding="utf8")
            flags.insert(0, "/I" + str(path.parent))
            original = fragment_path
            include = '#include "declaration.cpp"\n'
            probe.write_text(include, encoding="utf8")
        # With only literal tokens and line controls the preprocessor has no work.
        # Types are still measured by VC8 with the original source and flags.
        raw = fragment.encode() if fragment is not None else path.read_bytes()
        directives = re.sub(rb"(?m)^#line [^\n]*", b"", raw)
        literal = (
            b"#" not in directives
            and b"\\\n" not in directives
            and b"\\\r\n" not in directives
            and not any(f.upper().startswith(("/D", "/FI", "/U")) for f in flags)
            and not re.search(
                rb"\b(?:__FILE__|__LINE__|__COUNTER__|__DATE__|__TIME__|_MSC_\w+|_M_\w+|__cplusplus)\b",
                raw,
            )
        )
        if literal:
            pre = None
            preprocessed = ('#line 1 "' + path.as_posix() + '"\n').encode() + raw
        else:
            pre = compiler(original, work, [*flags, "/E"], repo)
            preprocessed = pre.stdout
        defs, deps = locations(preprocessed, wanted, repo)
        result = dict(
            unit=unit, deps=sorted(deps), layouts=[], definitions=[], error=None
        )
        for name, sites in defs.items():
            for file, line, *_ in sites:
                result["definitions"].append((name, file, line))
        if pre and pre.returncode:
            result["error"] = error_code(pre)
            return result
        if not defs:
            return result
        names = {
            n
            for n, sites in defs.items()
            if len(sites) == 1 and not sites[0][3] and re.fullmatch(QUAL, n)
        }
        if force:
            names = set(force)
        if names:
            # No changes inside a definition. This makes unused private and empty types appear in CodeView.
            additions = []
            for i, n in enumerate(sorted(names)):
                if re.fullmatch(r"[\w: <>,*&]+", n):
                    stmt = "::%s *hg_compare_type_%d;" % (cpp(n), i)
                    if n in force:
                        stmt += " unsigned hg_compare_size_%d = sizeof(::%s);" % (
                            i,
                            cpp(n),
                        )
                        for token in sorted(
                            set(re.findall(QUAL, n[n.index("<") + 1 :]))
                        ):
                            if token not in {
                                "int",
                                "float",
                                "double",
                                "bool",
                                "char",
                                "short",
                                "long",
                                "unsigned",
                                "signed",
                                "void",
                                "const",
                                "wchar_t",
                                "__int64",
                            }:
                                stmt = "__if_exists(::%s) { %s }" % (token, stmt)
                    additions.append(stmt)
            probe.write_text(include + "\n".join(additions), encoding="utf8")
        obj = work / "unit.obj"
        opts = [*flags, "/Z7", "/d1reportAllClassLayout", "/c", "/Fo" + str(obj)]
        run = compiler(probe, work, opts, repo)
        result["force_failed"] = bool(run.returncode and force)
        if run.returncode and names:
            probe.write_text(include, encoding="utf8")
            run = compiler(original, work, opts, repo)
        if run.returncode:
            result["error"] = error_code(run)
            return result
        log = run.stdout.decode("utf8", "replace").replace("\r", "")
        # cl prints a unit's warnings into the middle of a layout line (the vftable lists are cut: a 22-slot table
        # reads as 11 or 17): drop each spliced diagnostic, "<path>(<line>) : warning Cnnnn: ...", up to its newline
        # (and its indented "see previous definition" continuation lines)
        log = re.sub(
            r"[A-Za-z]:[\\/][^\n]*?\(\d+\) : warning C\d+:[^\n]*\n(?: {8}[^\n]*\n)*",
            "",
            log,
        )
        types = Types(cv_section(obj))
        tables = virtual_tables(log)
        headings = defaultdict(list)
        for s, size in re.findall(
            r"^(?:class|struct|union) (\S+)\tsize\((\d+)\):", log, re.M
        ):
            headings[short_layout_name(s), int(size)].append(s)
        heading_count = Counter(h for names in headings.values() for h in names)
        for n, (size, _) in types.classes.items():
            base = declaration_name(n)
            if base not in defs:
                continue
            layout = types.layout(n)
            owner = site_for(n, defs[base], layout["fields"])
            if owner is None:
                continue
            file, line, identifiers = owner[:3]
            heading = headings.get((short_type(n), size), [])
            layout["tables"] = None
            if len(heading) == 1 and heading_count[heading[0]] == 1:
                layout["tables"] = tables.get(
                    heading[0], None if n in types.polymorphic else []
                )
            for f in layout["fields"]:
                locs = set(identifiers.get(f["name"], []))
                if len(locs) == 1:
                    f["file"], f["line"] = locs.pop()
                else:
                    # Prefer the data declaration over uses of the name in member signatures.
                    f["line"] = line
                    f["location_scope"] = "class"
            for table in layout["tables"] or []:
                table["lines"] = {}
                for slot, method in table["slots"].items():
                    short_method = method.rsplit("::", 1)[-1]
                    locs = set(identifiers.get("method:" + short_method, []))
                    if len(locs) == 1:
                        table["lines"][slot] = locs.pop()

            def inherited(typ, adj, ancestry):
                for base_class in types.layout(typ)["bases"]:
                    bn, delta = base_class["name"], base_class["offset"]
                    if delta is None or bn not in types.classes or bn in ancestry:
                        continue
                    for f in types.layout(bn)["fields"]:
                        base_site = site_for(
                            bn,
                            defs.get(declaration_name(bn), []),
                            types.layout(bn)["fields"],
                        )
                        if base_site:
                            base_file, base_line, ids = base_site[:3]
                            flocs = set(ids.get(f["name"], []))
                            f["file"], f["line"] = (
                                flocs.pop()
                                if len(flocs) == 1
                                else (base_file, base_line)
                            )
                        yield dict(f, offset=adj + delta + f["offset"], inherited=bn)
                    yield from inherited(bn, adj + delta, ancestry | {bn})

            layout["inherited"] = list(inherited(n, 0, {n}))
            layout.update(
                name=n,
                file=file,
                line=line,
                unsigned_char=any(flag.upper() == "/J" for flag in flags),
            )
            result["layouts"].append(layout)
        return result


SECTION = re.compile(r"^// From src/[^\n]+\.cpp[ \t]*$", re.M)


def declaration_fragments(unit, wanted, repo=ROOT):
    """When a combined .cpp fails, retain its shared prologue and each original declaration prefix."""
    path = repo / unit
    source = path.read_text(encoding="utf8", errors="replace")
    marks = [m.start() for m in SECTION.finditer(source)]
    bounds = sorted({0, *marks, len(source)})
    prefix = source[: marks[0]] if marks else ""

    def mapped(text, start):
        return '#line %d "%s"\n%s' % (
            1 + source.count("\n", 0, start),
            path.as_posix(),
            text,
        )

    seen = set()
    for start, end in zip(bounds, bounds[1:], strict=False):
        part = source[start:end]
        annotation = daocheck.ANNOT.search(part)
        body = part[: annotation.start()] if annotation else part
        if not re.search(r"\b(?:class|struct|union)\b|^\s*#\s*include", body, re.M):
            continue
        fragment = (mapped(prefix, 0) if start and prefix.strip() else "") + mapped(
            body, start
        )
        # A function annotation sometimes appears inside an open namespace.
        braces = classdb.strip(fragment)
        fragment += "\n" + "}" * max(0, braces.count("{") - braces.count("}")) + "\n"
        if fragment not in seen:
            seen.add(fragment)
            yield fragment
