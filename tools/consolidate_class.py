"""Build one class translation unit, verify it, and optionally stage the replacement."""
import argparse
import hashlib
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
CLASS = re.compile(r"\b(?:class|struct|union)\s+(?:__declspec\s*\(\s*align\(\d+\)\s*\)\s*)?(" + IDENT + r")\b")


def mask(s):
    return LEX.sub(lambda m: re.sub(r"[^\n]", " ", m[0]), s)


def norm(s):
    # Literal values are significant in inline functions and array bounds.
    return re.sub(r"\s+", "", LEX.sub(lambda m: "" if m[0].startswith("/") else m[0], s))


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
                while finish > 0 and text[finish-1] == "\\":
                    finish = text.find("\n", finish+1)
                finish = end if finish < 0 else finish
                first = text[pos:finish]
                # Preserve the declarations within #if and pack regions in their scope.
                if re.match(r"#\s*(?:if\b|ifdef\b|ifndef\b)", first):
                    depth = 1
                    for directive in re.finditer(r"(?m)^\s*#\s*(if|ifdef|ifndef|endif)\b[^\n]*", code[finish:end]):
                        depth += -1 if directive[1] == "endif" else 1
                        if not depth:
                            finish += directive.end()
                            break
                    else:
                        raise ValueError("conditional directive spans an annotation or namespace boundary")
                elif re.match(r"#\s*pragma\s+pack\s*\(\s*push", first):
                    pack = re.search(r"(?m)^\s*#\s*pragma\s+pack\s*\(\s*pop[^\n]*", code[finish:end])
                    if not pack:
                        raise ValueError("pack directive spans an annotation or namespace boundary")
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
                    yield from walk(j+1, pairs.get(j, end), nested)
                    pos = pairs.get(j, end) + 1
                    continue
                if j not in pairs:
                    raise ValueError("annotation inside an unclosed non-namespace declaration")
                j = pairs[j]
                semi = re.match(r"\s*;", code[j+1:end])
                if semi:
                    j += semi.end()
            yield scope, text[pos:j+1].strip()
            pos = j + 1

    return list(walk(0, len(text), ())), open_ns


def type_name(block):
    # Ignore template parameter declarations before finding the declared class.
    head = re.sub(r"^\s*template\s*<[^{};]*?>\s*", "", mask(block), count=1)
    match = CLASS.match(head)
    return match[1] if match else None


def members(block):
    s = block[block.index("{")+1:block.rindex("}")]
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
    for arg in re.split(r",(?![^<>]*>)", m[2]):
        arg = arg.partition("=")[0].strip()
        name = re.search(r"(?<=[\s*&])([A-Za-z_]\w*)$", arg)
        if name and name[1] not in {"int","long","short","char","double","float","bool","void",
                                      "signed","unsigned","const","volatile","wchar_t"}:
            prefix = arg[:name.start()].strip()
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
            if re.search(r"\b(?:virtual|private|protected)\b|#|(?:class|struct)\s+\w+\s*:", mask(block)):
                continue
            if not (block.startswith("struct ") or re.match(r"class\s+\w+\s*\{\s*public:", block)):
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
            replacements[first] = block[:block.rindex("}")] + "\n".join(extra) + "\n};"
    return [(ns, replacements.get(i, block), path) for i, (ns, block, path) in enumerate(deps)
            if i not in consumed]


def merged_header(cls, family, selected, targets):
    view = cls + "<?>" if family else cls
    lines, stats = classview.build(view)
    ns = cls.split("::")[:-1]
    short = cls.split("::")[-1]
    base_lists = {tuple((b["class"], b.get("virtual", False)) for b in v["bases"] if b.get("direct"))
                  for v in selected.values()}
    if len(base_lists) != 1:
        raise ValueError("specializations have different base lists")
    bases = next(iter(base_lists))
    inheritance = ", ".join(("virtual " if virtual else "") + "public " + base for base, virtual in bases)
    methods, keys, fields = [], {}, []
    originals = [m for block in targets for m in members(block)]
    slots = classview.virtual_lines(view, {"vftables": next(iter(selected.values()))["vftables"]}, short)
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
        fields = [m for m in members(targets[0]) if "(" not in mask(m) and not m.startswith("static ")]
    else:
        data_start = next(i for i, line in enumerate(lines) if "// data members at their proven offsets" in line)
        fields = [line.strip() for line in lines[data_start+1:] if re.match(r"\s+\S.*;\s*// \+0x", line)]
        if not fields and targets:
            opts = [[m for m in members(b) if "(" not in mask(m) and not m.startswith("static ")] for b in targets]
            fields = max(opts, key=len)
    decl = ("template<class T>\n" if family else "") + f"class {short}"
    if inheritance:
        decl += " : " + inheritance
    body = "\n".join("    " + m for m in methods + fields)
    return wrap(ns, decl + " {\npublic:\n" + body + "\n};")


def git(*args, data=None):
    return subprocess.run(["git", *args], cwd=ROOT, input=data, capture_output=True, check=True).stdout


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
        header = (f'diff --git {json.dumps("a/" + name)} {json.dumps("b/" + name)}\n'
                  + ("new file mode 100644\n" if add else "deleted file mode 100644\n")
                  + f"--- {old}\n+++ {new}\n"
                  + (f"@@ -0,0 +1,{count} @@\n" if add else f"@@ -1,{count} +0,0 @@\n"))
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


def generate(cls, selected, work):
    parts = cls.split("::")
    if not all(re.fullmatch(IDENT, p) for p in parts):
        raise ValueError("use the qualified primary class name for a template family")
    family = any(n != cls for n in selected)
    matched = [r for v in selected.values() for r in v["matched"]]
    files = sorted({Path(row["file"]) for row in matched})
    if not matched or any(v["open"] for v in selected.values()):
        raise ValueError("class has outstanding work or no matched functions")
    subs = {p.parent for p in files}
    if len(subs) != 1:
        raise ValueError(f"matched functions span multiple subsystem directories: {sorted(map(str, subs))}")
    header = Path("include", *parts).with_suffix(".h")
    source = next(iter(subs)) / (parts[-1] + ".cpp")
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
        prefix = text[:annotations[0].start()]
        decls, active_ns = units(prefix)
        for ns, block in decls:
            name = type_name(block)
            q = "::".join((*ns, name)) if name else None
            if block.startswith("#") and not ns and all(
                    not line.strip() or line.lstrip().startswith("#") for line in mask(block).splitlines()):
                direct.append(block)
            elif q == cls and "{" in block:
                targets.append(block)
            else:
                dependencies.append((ns, block, p))
            if q and "{" in block:
                definitions[q].append((p.as_posix(), block))
        bodies.append("// From " + p.as_posix() + "\n" + "".join(f"namespace {n} {{\n" for n in active_ns)
                      + text[annotations[0].start():].rstrip() + "\n")
    if Counter(inputs) != Counter(int(r["address"], 16) for r in matched) or len(set(inputs)) != len(inputs):
        raise ValueError("source annotation inventory changed or a file also holds another class")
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
        if dep and (ROOT / "include" / dep).is_file():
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
        for i, (_, block, _) in enumerate(dependencies):
            name = type_name(block)
            if i not in selected_deps and name and name in needed:
                selected_deps.add(i)
                needed.update(re.findall(IDENT, mask(block)))
        if before == len(selected_deps):
            break
    hdr, cpp = [], []
    seen = set()
    for i, (ns, block, path) in enumerate(dependencies):
        key = (ns, re.sub(r"\s+", " ", block).strip())
        if key in seen:
            continue
        seen.add(key)
        out = hdr if i in selected_deps else cpp
        out.append(wrap(ns, block))
    includes = "\n".join([*dict.fromkeys(direct), *sorted(published)])
    header_text = "\n\n".join(s.rstrip() for s in ["#pragma once", includes, *hdr, declaration] if s) + "\n"
    include_rel = Path(os.path.relpath(header, source.parent)).as_posix()
    source_text = f'#include "{include_rel}"\n\n' + "\n".join(cpp + bodies)
    for path, content in ((source, source_text), (header, header_text)):
        dest = work / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(content, encoding="utf-8")
    return source, header, files, hashes, conflicts


def consolidate(cls, dry):
    if not all(re.fullmatch(IDENT, p) for p in cls.split("::")):
        raise ValueError("expected a qualified class name; use the primary name of a template")
    classes = (json.loads(hierarchy.OUT.read_text(encoding="utf-8"))
               if dry and hierarchy.OUT.exists() else hierarchy.build())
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
            hierarchy.save_json(report_file, dict(class_name=cls, verified=False, diagnostic=str(exc)), indent=2)
            raise
        try:
            report = classcheck.verify(attempt / source, cls, classes)
        except (ValueError, OSError, KeyError) as exc:
            report = dict(class_name=cls, verified=False, diagnostic=str(exc))
        artifacts = {}
        for p in (source, header):
            artifacts[p] = (attempt / p).read_bytes()
            (work / p).parent.mkdir(parents=True, exist_ok=True)
            os.replace(attempt / p, work / p)
        if "diagnostic" in report:
            report["diagnostic"] = re.sub(re.escape(str(attempt)), lambda _: str(work),
                                          report["diagnostic"], flags=re.I)
        report.update(source=source.as_posix(), header=header.as_posix(), inputs=[p.as_posix() for p in files],
                      declaration_variants=conflicts)
        hierarchy.save_json(report_file, report, indent=2)
    if "functions" not in report:
        raise ValueError(f"{report['diagnostic']} (see {report_file})")
    if not dry and report["verified"]:
        current = hierarchy.select(hierarchy.build(), cls)
        if current != selected:
            raise ValueError("class inventory changed during verification; rerun")
        stage(files, artifacts, hashes)
    print(f"{cls}: {report['functions']['matched']}/{report['functions']['total']} functions, "
          + ", ".join(f"{k} {report[k]['status']}" for k in ("compile", "vftables", "rtti", "size")))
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

