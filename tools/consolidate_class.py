"""Build one class translation unit, verify it, and optionally stage the replacement."""

import argparse
import hashlib
import itertools
import json
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

import classcheck
import classview
import daocheck
import daodb
import hierarchy

ROOT = daodb.REPO
LEX = re.compile(r"""//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""", re.S)
IDENT = r"[A-Za-z_]\w*"
CLASS = re.compile(
    r"\b(?:class|struct|union)\s+(?:__declspec\s*\(\s*align\(\d+\)\s*\)\s*)?("
    + IDENT
    + r")\b"
)


def mask(s):
    return LEX.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), s)


def norm(s):
    # Literal values are significant in inline functions and array bounds.
    return re.sub(
        r"\s+", "", LEX.sub(lambda m: "" if m[0].startswith("/") else m[0], s)
    )


def wrap(ns, block):
    return "".join(f"namespace {n} {{\n" for n in ns) + block + "\n" + "}\n" * len(ns)


def units(text):
    """Split VC8 stand-in preambles at complete declarations, retaining namespace scope."""
    code = mask(text)
    stack, pairs = [], {}
    for i, ch in enumerate(code):
        if ch == "{":
            stack.append(i)
        elif ch == "}" and stack:
            pairs[stack.pop()] = i
    open_ns = []

    def walk(start, end, scope):
        pos = start
        while pos < end:
            m = re.search(r"\S", code[pos:end])
            if not m:
                break
            pos += m.start()
            if code[pos] == "#":
                finish = text.find("\n", pos)
                while finish > 0 and text[finish - 1] == "\\":
                    finish = text.find("\n", finish + 1)
                finish = end if finish < 0 else finish
                first = text[pos:finish]
                # Preserve the declarations within #if and pack regions in their scope.
                if re.match(r"#\s*(?:if\b|ifdef\b|ifndef\b)", first):
                    depth = 1
                    for directive in re.finditer(
                        r"(?m)^\s*#\s*(if|ifdef|ifndef|endif)\b[^\n]*", code[finish:end]
                    ):
                        depth += -1 if directive[1] == "endif" else 1
                        if not depth:
                            finish += directive.end()
                            break
                    else:
                        raise ValueError(
                            "conditional directive spans an annotation or namespace boundary"
                        )
                elif re.match(r"#\s*pragma\s+pack\s*\(\s*push", first):
                    pack = re.search(
                        r"(?m)^\s*#\s*pragma\s+pack\s*\(\s*pop[^\n]*", code[finish:end]
                    )
                    if not pack:
                        raise ValueError(
                            "pack directive spans an annotation or namespace boundary"
                        )
                    finish += pack.end()
                yield scope, text[pos:finish].strip()
                pos = finish
                continue
            stop = re.search(r"[;{}]", code[pos:end])
            if not stop:
                yield scope, text[pos:end].strip()
                break
            j = pos + stop.start()
            if code[j] == "{":
                ns = re.fullmatch(r"\s*namespace\s+(" + IDENT + r")\s*", code[pos:j])
                if ns:
                    nested = (*scope, ns[1])
                    if j not in pairs:
                        open_ns.append(ns[1])
                    yield from walk(j + 1, pairs.get(j, end), nested)
                    pos = pairs.get(j, end) + 1
                    continue
                if j not in pairs:
                    raise ValueError(
                        "annotation inside an unclosed non-namespace declaration"
                    )
                j = pairs[j]
                semi = re.match(r"\s*;", code[j + 1 : end])
                if semi:
                    j += semi.end()
            yield scope, text[pos : j + 1].strip()
            pos = j + 1

    return list(walk(0, len(text), ())), open_ns


def type_name(block):
    # Ignore template parameter declarations before finding the declared class.
    head = mask(block).lstrip()
    if head.startswith("template"):
        depth = 0
        for m in re.finditer("[<>]", head):
            depth += 1 if m[0] == "<" else -1
            if depth == 0:
                head = head[m.end() :].lstrip()
                break
    match = CLASS.match(head)
    return match[1] if match else None


# The public VC8 headers own both the templates and aliases such as wstring.
STD_HEADER = {
    name: header
    for header, names in {
        "string": "basic_string string wstring char_traits",
        "vector": "vector",
        "list": "list",
        "deque": "deque",
        "map": "map multimap",
        "set": "set multiset",
        "utility": "pair make_pair",
        "memory": "auto_ptr allocator",
        "functional": "less greater",
        "queue": "queue priority_queue",
        "stack": "stack",
        "bitset": "bitset",
        "sstream": "basic_stringstream basic_istringstream basic_ostringstream "
        "stringstream istringstream ostringstream wstringstream wistringstream wostringstream",
        "ios": "ios_base basic_ios ios wios",
        "istream": "basic_istream istream wistream",
        "ostream": "basic_ostream ostream wostream",
        "exception": "exception bad_exception",
        "stdexcept": "logic_error runtime_error domain_error invalid_argument length_error "
        "out_of_range range_error overflow_error underflow_error",
        "new": "bad_alloc",
        "typeinfo": "bad_cast bad_typeid",
        "xtree": "_Tree",
        "iterator": "iterator iterator_traits reverse_iterator",
    }.items()
    for name in names.split()
}


def std_declaration(ns, block):
    if ns != ("std",):
        return None
    return STD_HEADER.get(dependency_name(block))


def dependency_name(block):
    name = type_name(block)
    if not name and block.startswith("typedef "):
        alias = re.search(r"(\w+)\s*;$", mask(block))
        name = alias[1] if alias else None
    return name


def used_std_headers(text):
    return {
        STD_HEADER[n]
        for n in re.findall(r"\bstd\s*::\s*(\w+)", mask(text))
        if n in STD_HEADER
    }


def class_layout(header, text, selected, names, work):
    """Ask the same VC8 compiler for size and member offsets, including inherited fields."""
    header.write_text(text, encoding="utf-8")
    probe = work / "std_layout.cpp"
    force = ", ".join("sizeof(" + cls + ")" for cls in selected)
    probe.write_text(
        f'#include "{header.as_posix()}"\nunsigned sizes[] = {{{force}}};\n',
        encoding="utf-8",
    )
    flags = [*daocheck.DEFAULT_FLAGS.split(), "/d1reportAllClassLayout"]
    rc, log, _, _ = daocheck.compile_unit(probe, flags, work)
    layouts = defaultdict(list)
    pattern = r"^class ([^\t\n]+)\tsize\((\d+)\):\n\t\+---\n(.*?)^\t\+---"
    for name, size, body in re.findall(pattern, log, re.M | re.S):
        short = name.removeprefix("?$").split("@", 1)[0]
        if short in names:
            # Compare the enclosing members. The implementation of a standard base is allowed to change.
            fields = [
                (field.split()[-1], int(offset))
                for offset, field in re.findall(r"^ *(\d+)\t\| (?!\|)(.+)$", body, re.M)
            ]
            layouts[short].append((int(size), fields))
    error = re.search(r"(?:fatal )?error C\d+: [^\r\n]+", log) if rc else None
    return layouts, error[0] if error else ("VC8 layout probe failed" if rc else None)


def layout_difference(old, new, target, offsets, known_size):
    for cls, layouts in old.items():
        if len(layouts) != len(new.get(cls, [])):
            continue  # The sets of template instantiations can differ.
        for (size, fields), (new_size, new_fields) in zip(
            layouts, new[cls], strict=True
        ):
            actual = dict(new_fields)
            # Prefer proven offsets/size over a potentially incomplete draft stand-in.
            corrects_layout = False
            if cls == target:
                original = dict(fields)
                for field, expected in offsets.items():
                    if field in actual and actual[field] != expected:
                        return f"{cls}::{field} is at +0x{actual[field]:X}, expected +0x{expected:X}"
                    if (
                        field in original
                        and field in actual
                        and original[field] != expected
                    ):
                        corrects_layout = True
                if known_size is not None:
                    if new_size != known_size:
                        return f"sizeof({cls}) is {new_size}, expected {known_size}"
                    corrects_layout |= size != known_size
            if size != new_size and not corrects_layout:
                return f"sizeof({cls}) changes from {size} to {new_size}"
            for field, offset in fields:
                if cls == target and field in offsets:
                    continue
                new_offset = actual.get(field, offset)
                if offset != new_offset:
                    return (
                        f"{cls}::{field} moves from +0x{offset:X} to +0x{new_offset:X}"
                    )
    return None


def members(block):
    s = block[block.index("{") + 1 : block.rindex("}")]
    s = re.sub(r"\b(?:public|private|protected)\s*:", "", s)
    return [m for _, m in units(s)[0]]


def method_key(decl):
    """Discard parameter names but preserve overloads, cv qualification and return types."""
    sig = mask(decl).split("{", 1)[0].strip().rstrip(";").strip()
    sig = re.sub(r"\b(?:virtual|static|__forceinline|inline|__restrict)\b\s*", "", sig)
    m = re.fullmatch(r"(.*?)\((.*)\)(.*)", sig, re.S)
    if not m:
        return norm(sig)
    params = []
    for raw_arg in re.split(r",(?![^<>]*>)", m[2]):
        arg = raw_arg.partition("=")[0].strip()
        name = re.search(r"(?<=[\s*&])([A-Za-z_]\w*)$", arg)
        if name and name[1] not in {
            "int",
            "long",
            "short",
            "char",
            "double",
            "float",
            "bool",
            "void",
            "signed",
            "unsigned",
            "const",
            "volatile",
            "wchar_t",
        }:
            prefix = arg[: name.start()].strip()
            if prefix not in ("const", "volatile", "class", "struct"):
                arg = prefix
        params.append(norm(arg))
    return norm(m[1]) + "(" + ",".join(params) + ")" + norm(m[3])


def coalesce_dependencies(deps):
    """Combine compatible nonvirtual prototypes. Keep conflicting layouts visible."""
    groups = defaultdict(list)
    for i, (ns, block, _) in enumerate(deps):
        name = type_name(block)
        if name and "{" in block:
            groups[ns, name].append(i)
    replacements, consumed = {}, set()
    for indices in groups.values():
        if len(indices) < 2:
            continue
        by_layout = defaultdict(list)
        for i in indices:
            block = deps[i][1]
            # Keep access control and all virtual and inline method bodies intact.
            if re.search(
                r"\b(?:virtual|private|protected)\b|#|(?:class|struct)\s+\w+\s*:",
                mask(block),
            ):
                continue
            if not (
                block.startswith("struct ")
                or re.match(r"class\s+\w+\s*\{\s*public:", block)
            ):
                continue
            parts = members(block)
            if any("{" in m for m in parts):
                continue
            fields = tuple(norm(m) for m in parts if "(" not in mask(m))
            by_layout[fields].append(i)
        for group in by_layout.values():
            first, *rest = group
            if not rest:
                continue
            block = deps[first][1]
            present = {method_key(m) for m in members(block)}
            extra = []
            for i in rest:
                for m in members(deps[i][1]):
                    if "(" in mask(m) and method_key(m) not in present:
                        present.add(method_key(m))
                        extra.append(m)
                consumed.add(i)
            replacements[first] = block[: block.rindex("}")] + "\n".join(extra) + "\n};"
    return [
        (ns, replacements.get(i, block), path)
        for i, (ns, block, path) in enumerate(deps)
        if i not in consumed
    ]


def merged_header(cls, family, selected, targets):
    view = cls + "<?>" if family else cls
    lines, stats = classview.build(view)
    ns = cls.split("::")[:-1]
    short = cls.split("::")[-1]
    base_lists = {
        tuple(
            (b["class"], b.get("virtual", False)) for b in v["bases"] if b.get("direct")
        )
        for v in selected.values()
    }
    if len(base_lists) != 1:
        raise ValueError("specializations have different base lists")
    bases = next(iter(base_lists))
    inheritance = ", ".join(
        ("virtual " if virtual else "") + "public " + base for base, virtual in bases
    )
    methods, keys, fields = [], {}, []
    originals = [m for block in targets for m in members(block)]
    slots = classview.virtual_lines(
        view, {"vftables": next(iter(selected.values()))["vftables"]}, short
    )
    for decl in slots:
        key = method_key(decl)
        if key not in keys:
            keys[key] = len(methods)
            methods.append(decl.strip())
    for decl in originals:
        if "(" not in mask(decl) and not decl.startswith("static "):
            continue
        key = method_key(decl)
        if key not in keys:
            keys[key] = len(methods)
            methods.append(decl)
        elif "{" in decl and "{" not in methods[keys[key]]:
            # Preserve inline helpers present in the original class.
            methods[keys[key]] = decl

    # A coherent derived layout already excludes the inherited prefix. classview cannot
    # place its leading padding when the base's complete size is unknown.
    if bases and not stats["start"] and targets and len(set(map(norm, targets))) == 1:
        fields = [
            m
            for m in members(targets[0])
            if "(" not in mask(m) and not m.startswith("static ")
        ]
    else:
        data_start = next(
            i
            for i, line in enumerate(lines)
            if "// data members at their proven offsets" in line
        )
        fields = [
            line.strip()
            for line in lines[data_start + 1 :]
            if re.match(r"\s+\S.*;\s*// \+0x", line)
        ]
        if not fields and targets:
            opts = [
                [
                    m
                    for m in members(b)
                    if "(" not in mask(m) and not m.startswith("static ")
                ]
                for b in targets
            ]
            fields = max(opts, key=len)
    decl = ("template<class T>\n" if family else "") + f"class {short}"
    if inheritance:
        decl += " : " + inheritance
    body = "\n".join("    " + m for m in methods + fields)
    return wrap(ns, decl + " {\npublic:\n" + body + "\n};")


def git(*args, data=None):
    return subprocess.run(
        ["git", *args], cwd=ROOT, input=data, capture_output=True, check=True
    ).stdout


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def stage(files, created, hashes):
    """git apply --index locks the index and stages all adds/deletes in one checked patch."""
    if any((ROOT / p).exists() for p in created):
        raise ValueError("a destination already exists")
    paths = [p.as_posix() for p in files]
    if git("status", "--porcelain", "--", *paths, *(str(p) for p in created)):
        raise ValueError("input or destination has working tree or staged changes")
    if any(digest(ROOT / p) != hashes[p] for p in files):
        raise ValueError("sources changed during verification")
    patch = bytearray()

    def change(path, data, add):
        name = path.as_posix()
        old = "/dev/null" if add else json.dumps("a/" + name)
        new = json.dumps("b/" + name) if add else "/dev/null"
        lines = data.replace(b"\r\n", b"\n").splitlines(keepends=True)
        count = len(lines)
        header = (
            f"diff --git {json.dumps('a/' + name)} {json.dumps('b/' + name)}\n"
            + ("new file mode 100644\n" if add else "deleted file mode 100644\n")
            + f"--- {old}\n+++ {new}\n"
            + (f"@@ -0,0 +1,{count} @@\n" if add else f"@@ -1,{count} +0,0 @@\n")
        )
        patch.extend(header.encode())
        for line in lines:
            patch.extend((b"+" if add else b"-") + line)
            if not line.endswith(b"\n"):
                patch.extend(b"\n\\ No newline at end of file\n")

    for p in files:
        change(p, git("show", ":" + p.as_posix()), False)
    for p, data in created.items():
        change(p, data, True)
    git("apply", "--check", "--index", "--whitespace=nowarn", "-", data=patch)
    git("apply", "--index", "--whitespace=nowarn", "-", data=patch)


def outstanding_message(cls, matched, opened):
    """Say what keeps a class from consolidating: unmatched functions, or no matched file at all."""
    lines = [f"class {cls} has outstanding work or no matched functions"]
    if opened:
        lines.append(f"{len(opened)} function(s) not yet matched in src/:")
        lines += [
            f"  {r['address']} {r.get('name', '')}"
            for r in sorted(opened, key=lambda r: int(r["address"], 16))
        ]
    if not matched:
        lines.append("no function of the class has a matched file in src/")
    return "\n".join(lines)


_HEADER_STATE = {}


def header_state():
    """Texts, dirty set and class definitions of include/, judged the way tools/workgraph.py does; cached."""
    if not _HEADER_STATE:
        import header_scopes
        import workgraph

        inc = ROOT / "include"
        texts = {
            p.relative_to(inc).as_posix(): p.read_text(
                encoding="utf-8", errors="replace"
            )
            for p in inc.rglob("*.h")
        }
        copies = header_scopes.copies(texts)
        _HEADER_STATE.update(
            dirty={
                rel
                for rel, t in texts.items()
                if workgraph.DIRTY.search(workgraph._strip_decl_only_std(t))
                or copies[rel]
            },
            copies=copies,
            defs={
                rel: [q for q, _, _ in header_scopes.definitions(t)]
                for rel, t in texts.items()
            },
        )
    return _HEADER_STATE


def real_header_problem(cls, header):
    """None when include/<cls>.h is a clean, sole definition of the class; else the reason it is not."""
    rel = header.relative_to("include").as_posix()
    st = header_state()
    if rel in st["dirty"]:
        why = st["copies"][rel]
        return f"{header.as_posix()} is dirty per tools/workgraph.py" + (
            f" (private copies: {', '.join(why)})" if why else " (stand-in machinery)"
        )
    owners = sorted(r for r, d in st["defs"].items() if cls in d)
    if owners != [rel]:
        return f"{cls} is defined by {len(owners)} headers (want only {rel}): {', '.join(owners) or 'none'}"
    return None


def has_real_header(ns, name):
    return bool(name) and (ROOT / "include" / Path(*ns, name + ".h")).is_file()


def generate_real(cls, files, header, source, work):
    """The class has a hand-written header: keep it as it is and build only the class .cpp."""
    hashes, inputs, directives, flags, helpers, outstanding = {}, [], [], [], [], []
    seen_blocks, bodies, loaded = set(), [], []
    for p in files:
        data = (ROOT / p).read_bytes()
        hashes[p] = hashlib.sha256(data).hexdigest()
        text = data.decode("utf-8-sig").replace("\r\n", "\n")
        annotations = list(daocheck.ANNOT.finditer(text))
        if not annotations:
            raise ValueError(f"{p.as_posix()} has no FUNCTION annotation")
        loaded.append((int(annotations[0][1], 16), p, text, annotations))
    loaded.sort(key=lambda t: (t[0], t[1].as_posix()))
    rel = header.relative_to("include").as_posix()
    own = "#include <" + rel + ">"
    own_names = {rel.lower(), header.name.lower()}
    for _, p, text, annotations in loaded:
        inputs.extend(int(m[1], 16) for m in annotations)
        prefix = text[: annotations[0].start()]
        flags += [
            m[0].strip() for m in re.finditer(r"(?m)^[ \t]*//\s*FLAGS:[^\n]*", prefix)
        ]
        decls, active_ns = units(prefix)
        copies = []
        for ns, block in decls:
            name = type_name(block)
            if (
                block.startswith("#")
                and not ns
                and all(
                    not line.strip() or line.lstrip().startswith("#")
                    for line in mask(block).splitlines()
                )
            ):
                inc = re.fullmatch(r'#\s*include\s*[<"]([^">]+)[">]', block.strip())
                if inc and inc[1].replace("\\", "/").lower() in own_names:
                    continue  # the class's own header, included once at the top
                directives.append(block)
            elif (
                name
                and "{" in block
                and (has_real_header(ns, name) or std_declaration(ns, block))
            ):
                copies.append("::".join((*ns, name)))
            else:
                key = (ns, norm(block))
                if key not in seen_blocks:
                    seen_blocks.add(key)
                    helpers.append(wrap(ns, block))
        if copies:
            outstanding.append(
                f"{p.as_posix()}: private copy of {', '.join(sorted(set(copies)))}"
            )
        bodies.append(
            "// From "
            + p.as_posix()
            + "\n"
            + "".join(f"namespace {n} {{\n" for n in active_ns)
            + text[annotations[0].start() :].rstrip()
            + "\n"
        )
    if outstanding:
        raise ValueError(
            f"{len(outstanding)} function file(s) of {cls} still carry a private copy of a class "
            "that has a real header (outstanding; convert them to the real header first):\n  "
            + "\n  ".join(outstanding)
        )
    if len(set(inputs)) != len(inputs):
        raise ValueError("a function is annotated in more than one file of the class")
    text = "\n".join(dict.fromkeys(flags)) + ("\n" if flags else "")
    text += (
        "\n".join(dict.fromkeys([own, *directives]))
        + "\n\n"
        + "\n".join(helpers + bodies)
    )
    dest = work / source
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(text, encoding="utf-8")
    return source, header, files, hashes, []


def generate(cls, selected, work):
    parts = cls.split("::")
    if not all(re.fullmatch(IDENT, p) for p in parts):
        raise ValueError("use the qualified primary class name for a template family")
    family = any(n != cls for n in selected)
    matched = [r for v in selected.values() for r in v["matched"]]
    files = sorted({Path(row["file"]) for row in matched})
    opened = [r for v in selected.values() for r in v["open"]]
    if not matched or opened:
        raise ValueError(outstanding_message(cls, matched, opened))
    subs = {p.parent for p in files}
    if len(subs) != 1:
        raise ValueError(
            f"matched functions span multiple subsystem directories: {sorted(map(str, subs))}"
        )
    header = Path("include", *parts).with_suffix(".h")
    source = next(iter(subs)) / (parts[-1] + ".cpp")
    if not family and (ROOT / header).is_file():
        problem = real_header_problem(cls, header)
        if problem:
            raise ValueError(problem)
        return generate_real(cls, files, header, source, work)
    targets, bodies, dependencies, direct, conflicts = [], [], [], [], []
    definitions = defaultdict(list)
    hashes = {}
    inputs = []
    for p in files:
        data = (ROOT / p).read_bytes()
        hashes[p] = hashlib.sha256(data).hexdigest()
        text = data.decode("utf-8-sig").replace("\r\n", "\n")
        annotations = list(daocheck.ANNOT.finditer(text))
        inputs.extend(int(m[1], 16) for m in annotations)
        prefix = text[: annotations[0].start()]
        decls, active_ns = units(prefix)
        for ns, block in decls:
            name = type_name(block)
            q = "::".join((*ns, name)) if name else None
            if (
                block.startswith("#")
                and not ns
                and all(
                    not line.strip() or line.lstrip().startswith("#")
                    for line in mask(block).splitlines()
                )
            ):
                direct.append(block)
            elif q == cls and "{" in block:
                targets.append(block)
            else:
                dependencies.append((ns, block, p))
            if q and "{" in block:
                definitions[q].append((p.as_posix(), block))
        bodies.append(
            "// From "
            + p.as_posix()
            + "\n"
            + "".join(f"namespace {n} {{\n" for n in active_ns)
            + text[annotations[0].start() :].rstrip()
            + "\n"
        )
    if Counter(inputs) != Counter(int(r["address"], 16) for r in matched) or len(
        set(inputs)
    ) != len(inputs):
        raise ValueError(
            "source annotation inventory changed or a file also holds another class"
        )
    for name, versions in definitions.items():
        variants = {}
        for path, block in versions:
            variants.setdefault(norm(block), dict(file=path, declaration=block))
        if len(variants) > 1:
            conflicts.append(dict(type=name, variants=list(variants.values())))
    declaration = merged_header(cls, family, selected, targets)
    dependencies = coalesce_dependencies(dependencies)
    # Once a dependency has its own class header, use it throughout the unit.
    published = set()
    local = []
    for ns, block, path in dependencies:
        name = type_name(block)
        dep = Path(*ns, name + ".h") if name else None
        if (
            dep
            and not std_declaration(ns, block)
            and (ROOT / "include" / dep).is_file()
        ):
            published.add("#include <" + dep.as_posix() + ">")
        else:
            local.append((ns, block, path))
    dependencies = local
    # Keep only the transitive declarations needed by the header in the public include.
    # Preserve differing definitions for diagnosis by the compiler and the follow-up agent.
    needed = set(re.findall(IDENT, mask(declaration)))
    selected_deps = set()
    while True:
        before = len(selected_deps)
        for i, (_ns, block, _) in enumerate(dependencies):
            name = dependency_name(block)
            if i not in selected_deps and name and name in needed:
                selected_deps.add(i)
                needed.update(re.findall(IDENT, mask(block)))
        if before == len(selected_deps):
            break
    public = [
        wrap(ns, block)
        for i, (ns, block, _) in enumerate(dependencies)
        if i in selected_deps
    ]
    public_headers = used_std_headers("\n".join([declaration, *public]))
    libraries = [std_declaration(ns, block) for ns, block, _ in dependencies]
    public_headers.update(libraries[i] for i in selected_deps if libraries[i])
    target_library = STD_HEADER.get(parts[-1]) if parts[:-1] == ["std"] else None
    if cls == "std::ios_base::failure":
        target_library = "ios"
    if target_library:
        public_headers.add(target_library)
    # A baseline draft may itself be incomplete. Keep the offsets from the merged view
    # enforceable in the final classcheck compile, even when no paired layout dump exists.
    offsets = re.findall(
        r"(\w+)(?:\s*\[[^\]\n]*\])*\s*;\s*// \+0x([0-9A-Fa-f]+)\b", declaration
    )
    # A family-wide classview merges evidence from different T instantiations.
    # Compare each instantiated VC8 layout; only pin numeric offsets for a single concrete class.
    if len(selected) > 1:
        offsets = []
    offset_checks = []
    if offsets and public_headers and not target_library:
        offset_checks = ["#include <stddef.h>", "namespace {"]
        for i, cls_name in enumerate(selected):
            offset_checks.append(f"typedef {cls_name} StdLayoutClass{i};")
            for field, offset in offsets:
                offset_checks.append(
                    f"typedef char StdOffset{i}_{field}["
                    f"offsetof(StdLayoutClass{i}, {field}) == 0x{offset} ? 1 : -1];"
                )
        offset_checks.append("}\n")
    # Historical matched files also share a stand-in through this include guard.
    wstring_wrapper = re.compile(
        r'#\s*include\s*[<"](?:[^">]*/)?StdWString\.h[>"]', re.I
    )
    has_wrapper = any(wstring_wrapper.fullmatch(d) for d in direct)
    if has_wrapper and "wstring" in needed:
        public_headers.add("string")

    def render(real, reasons):
        hdr, cpp = [], []
        seen = set()
        private_includes = set()
        for i, (ns, block, _) in enumerate(dependencies):
            library = libraries[i]
            if (
                real
                and library
                and i not in selected_deps
                and library not in reasons
                and library not in public_headers
            ):
                # Standard headers share supporting types (allocator, pair, char_traits, etc.).
                private_includes.add(library)
                continue
            if library in real:
                continue  # also remove a private duplicate of a public standard type
            key = (ns, re.sub(r"\s+", " ", block).strip())
            if key in seen:
                continue
            seen.add(key)
            rendered = (
                f"// VC8 <{library}>: {reasons[library]}. Keep the matched layout.\n"
                + block
                if library in reasons
                else block
            )
            (hdr if i in selected_deps else cpp).append(wrap(ns, rendered))
        directives = []
        for d in direct:
            if wstring_wrapper.fullmatch(d):
                if "string" in real:
                    continue
                if "string" in reasons:
                    directives.append(
                        "// VC8 <string>: " + reasons["string"] + ".\n" + d
                    )
                    continue
            directives.append(d)
        includes = list(
            dict.fromkeys(
                [
                    *directives,
                    *sorted(published),
                    *(f"#include <{h}>" for h in sorted(real)),
                ]
            )
        )
        target = "" if target_library in real else declaration
        if target_library in reasons:
            target = f"// VC8 <{target_library}>: {reasons[target_library]}.\n" + target
        header_text = (
            "\n\n".join(
                s.rstrip()
                for s in ["#pragma once", "\n".join(includes), *hdr, target]
                if s
            )
            + "\n"
        )
        include_rel = Path(os.path.relpath(header, source.parent)).as_posix()
        private = [f"#include <{h}>\n" for h in sorted(private_includes - real)]
        source_text = f'#include "{include_rel}"\n\n' + "\n".join(
            private + cpp + offset_checks + bodies
        )
        return source_text, header_text

    real, reasons = public_headers.copy(), {}
    source_text, header_text = render(real, reasons)
    substitutes = set(libraries) & real
    if has_wrapper and "string" in real:
        substitutes.add("string")
    if target_library:
        substitutes.add(target_library)
    if substitutes:
        (work / header).parent.mkdir(parents=True, exist_ok=True)
        layout_names = {parts[-1]} | {
            type_name(dependencies[i][1])
            for i in selected_deps
            if dependencies[i][0][:1] != ("std",)
        }
        with tempfile.TemporaryDirectory(dir=work) as tmp:

            def measure(headers):
                return class_layout(
                    (work / header).resolve(),
                    render(headers, {})[1],
                    selected,
                    layout_names,
                    Path(tmp),
                )

            required = real - substitutes
            baseline, _ = measure(required)
            proven = {field: int(offset, 16) for field, offset in offsets}
            known_sizes = {
                int(row["size"], 0)
                for name in selected
                for row in daodb.structs().get(name, ())
                if row["field"] == "sizeof"
            }
            known_size = (
                next(iter(known_sizes))
                if len(selected) == len(known_sizes) == 1
                else None
            )

            def compare(layout):
                return layout_difference(
                    baseline, layout, parts[-1], proven, known_size
                )

            full_layout, _ = measure(real)
            difference = compare(full_layout)
            # A missing method on the real type is a classcheck diagnostic for the draft.
            # Fall back only when VC8 actually shows a layout conflict.
            if difference:
                rejected = {frozenset(real): difference}
                choices = sorted(substitutes)
                # A real header may include another indirectly. Keep the largest group
                # that compiles alongside the required stand-ins at the original offsets.
                options = (
                    group
                    for n in range(len(choices) - 1, 0, -1)
                    for group in itertools.combinations(choices, n)
                )
                for chosen in options:
                    real = required.union(chosen)
                    layout, error = measure(real)
                    reason = error or compare(layout)
                    if not reason:
                        break
                    rejected[frozenset(real)] = reason
                else:
                    real = required
                reasons = {
                    h: rejected[frozenset(real | {h})] for h in substitutes - real
                }
        if reasons:
            source_text, header_text = render(real, reasons)
    for path, content in ((source, source_text), (header, header_text)):
        dest = work / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(content, encoding="utf-8")
    return source, header, files, hashes, conflicts


def consolidate(cls, dry):
    if not all(re.fullmatch(IDENT, p) for p in cls.split("::")):
        raise ValueError(
            "expected a qualified class name; use the primary name of a template"
        )
    classes = (
        json.loads(hierarchy.OUT.read_text(encoding="utf-8"))
        if dry and hierarchy.OUT.exists()
        else hierarchy.build()
    )
    selected = hierarchy.select(classes, cls)
    work = ROOT / "build/consolidate" / cls.replace("::", "__")
    work.mkdir(parents=True, exist_ok=True)
    report_file = work / "classcheck.json"
    # Isolate verification from another invocation rebuilding the same review directory.
    with tempfile.TemporaryDirectory(prefix="attempt-", dir=work) as tmp:
        attempt = Path(tmp)
        try:
            source, header, files, hashes, conflicts = generate(cls, selected, attempt)
        except (ValueError, OSError, KeyError) as exc:
            hierarchy.save_json(
                report_file,
                dict(class_name=cls, verified=False, diagnostic=str(exc)),
                indent=2,
            )
            raise
        try:
            report = classcheck.verify(attempt / source, cls, classes)
        except (ValueError, OSError, KeyError) as exc:
            report = dict(class_name=cls, verified=False, diagnostic=str(exc))
        artifacts = {}
        for p in (source, header):
            if not (attempt / p).exists():
                continue  # a hand-written header is used as it is: only the class source is built
            artifacts[p] = (attempt / p).read_bytes()
            (work / p).parent.mkdir(parents=True, exist_ok=True)
            os.replace(attempt / p, work / p)
        if "diagnostic" in report:
            report["diagnostic"] = re.sub(
                re.escape(str(attempt)),
                lambda _: str(work),
                report["diagnostic"],
                flags=re.I,
            )
        report.update(
            source=source.as_posix(),
            header=header.as_posix(),
            inputs=[p.as_posix() for p in files],
            declaration_variants=conflicts,
        )
        hierarchy.save_json(report_file, report, indent=2)
    if "functions" not in report:
        raise ValueError(f"{report['diagnostic']} (see {report_file})")
    if not dry and report["verified"]:
        current = hierarchy.select(hierarchy.build(), cls)
        if current != selected:
            raise ValueError("class inventory changed during verification; rerun")
        from source_jobs import filing_lock

        with filing_lock(ROOT):
            stage(files, artifacts, hashes)
    print(
        f"{cls}: {report['functions']['matched']}/{report['functions']['total']} functions, "
        + ", ".join(
            f"{k} {report[k]['status']}"
            for k in ("compile", "vftables", "rtti", "size")
        )
    )
    print(report_file)
    return 0 if report["verified"] else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("class_name")
    ap.add_argument("--dry", action="store_true")
    args = ap.parse_args()
    try:
        return consolidate(args.class_name, args.dry)
    except (ValueError, OSError, subprocess.CalledProcessError) as exc:
        print(str(exc), file=sys.stderr)
        if isinstance(exc, subprocess.CalledProcessError):
            print(exc.stderr.decode(errors="replace"), file=sys.stderr)
        return 2


if __name__ == "__main__":
    raise SystemExit(main())
