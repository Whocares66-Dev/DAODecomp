"""Header adoption, with isolated VC8 drafts and coordinator verification."""

import datetime
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile
import uuid

import adopt
import class_edits
import classdb
import daocheck
import include_map
import jsonlog
import source_jobs as jobs

LOG = "build/consolidate/adopt-headers.jsonl"


def targets(repo, catalog, units=None):
    """Order providers before consumers, traversing both existing and proposed includes."""
    headers = {
        p.relative_to(repo).as_posix(): p for p in (repo / "include").rglob("*.h")
    }
    edges, candidates = {}, {}
    for rel, path in sorted(headers.items()):
        text = path.read_text(encoding="utf-8-sig")
        heads = {
            c: catalog[c]["header"]
            for c, _, _ in classdb.class_spans(text)
            if c in catalog and catalog[c]["header"] != rel
        }
        if heads:
            candidates[rel] = heads
        deps = set(heads.values())
        for name in jobs.INCLUDES.findall(text):
            for parent in (path.parent, repo / "include"):
                p = Path(os.path.normpath(parent / name))
                if p.is_relative_to(repo) and p.relative_to(repo).as_posix() in headers:
                    deps.add(p.relative_to(repo).as_posix())
                    break
        edges[rel] = deps
    if units:
        for pair in catalog.values():
            deps = edges.get(pair["header"])
            if deps is not None:
                deps.update(
                    p
                    for p in units.get(pair["source"], ())
                    if p in headers and p != pair["header"]
                )
    seen = set()

    def visit(rel):
        if rel not in seen:
            seen.add(rel)
            for dep in sorted(edges.get(rel, ())):
                yield from visit(dep)
            if rel in candidates:
                yield rel, candidates[rel]

    preferred = [p for rel in candidates for p, _ in visit(rel)]
    # An owning .cpp can include a descendant for an unrelated method. In such a
    # cycle the executable's actual inheritance order takes precedence.
    hierarchy = jobs.read(repo / "build/out/hierarchy.json", {})
    parents = {}
    for cls, pair in catalog.items():
        parents.setdefault(pair["header"], set()).update(
            catalog[b["class"]]["header"]
            for b in hierarchy.get(cls, {}).get("bases", ())
            if b["class"] in catalog
        )
    emitted = set()

    def base_first(rel):
        if rel not in emitted:
            emitted.add(rel)
            for base in sorted(parents.get(rel, ())):
                yield from base_first(base)
            if rel in candidates:
                yield rel, candidates[rel]

    for rel in preferred:
        yield from base_first(rel)


def add_includes(text, heads):
    nl = "\r\n" if "\r\n" in text else "\n"
    includes = set(jobs.INCLUDES.findall(text))
    needed = sorted(
        {Path(h).relative_to("include").as_posix() for h in heads.values()} - includes
    )
    if not needed:
        return text
    guard = re.search(
        r"(?m)^[ \t]*#\s*pragma\s+once[^\n]*\n|^[ \t]*#\s*ifndef\s+(\w+)[ \t\r]*\n"
        r"[ \t]*#\s*define\s+\1[ \t\r]*\n",
        text,
    )
    at = guard.end() if guard else int(text.startswith("\ufeff"))
    return (
        text[:at]
        + "".join('#include "' + name + '"' + nl for name in needed)
        + text[at:]
    )


def remove_spans(text, spans):
    # Nested declarations can be covered by their parent's deletion.
    pos, out = 0, []
    for start, end in sorted(spans, key=lambda span: (span[0], -span[1])):
        if start >= pos:
            out.append(text[pos:start])
            pos = end
    return "".join(out) + text[pos:]


def definition_span(text, start, end):
    template = re.search(r"\btemplate\s*<[^{};]*>\s*$", text[:start])
    return template.start() if template else start, end


def initial(data, heads):
    text = data.decode("utf-8")
    spans = []
    for cls, start, end in classdb.class_spans(text):
        if cls in heads and text[end - 1] == ";":
            spans.append(definition_span(text, start, end))
    reduced = remove_spans(text, spans)
    # Includes reintroduce these namespaces. Delete standalone empty wrappers
    # left behind around the old declaration, keeping other scopes untouched.
    scopes = {part for name in heads for part in name.split("::")[:-1]}
    if scopes:
        names = "|".join(map(re.escape, sorted(scopes)))
        empty = (
            r"(?m)^[ \\t]*namespace\\s+(?:" + names + r")\\s*\\{\\s*\\}[ \\t]*\\r?\\n"
        )
        reduced = re.sub(empty, "", reduced)
    return add_includes(reduced, heads)


def probe(repo, tree, rel, work, flags):
    """Compile a real C++ includer. VC8 does not compile a .h on its own."""
    source = work / "header-probe.cpp"
    source.write_text('#include "' + (tree / rel).as_posix() + '"\n', encoding="utf-8")
    opts = flags.split() + [
        "/I" + str(tree / "include"),
        "/I" + str(repo / "include"),
        "/Zs",
        "/showIncludes",
    ]
    code, out, _, _ = daocheck.compile_unit(source, opts, work)
    return code, out


def diagnostic(out, tree, repo):
    lines = [
        line
        for line in out.splitlines()
        if "error " in line and not line.startswith("Note:")
    ]
    msg = "\n".join(lines[:3]) or out[:1000]
    for root in (tree, repo):
        for spelling in (str(root), root.as_posix()):
            msg = re.sub(re.escape(spelling) + r"[\\/]", "", msg, flags=re.I)
    return jsonlog.scrub(msg)[:1000]


def obsolete_includes(text, rel, tree, heads, removed, catalog, diagnostics):
    """An existing include needed only by a removed stand-in may now redefine
    a base supplied by its replacement. Drop only the diagnosed canonical include.
    """
    spans = set()
    code = classdb.strip(re.sub(r"^\s*#\s*include[^\n]*", "", text, flags=re.M))
    for line in diagnostics.splitlines():
        hit = adopt.REDEF.search(line)
        if not hit or hit[2] != "C2011":
            continue
        name = hit[3]
        conflicts = catalog.get(name)
        if not conflicts or conflicts["header"] in heads.values():
            continue
        path = tree / conflicts["header"]
        if Path(line[: hit.start()]) != path:
            continue
        token = r"\b" + re.escape(name.split("::")[-1]) + r"\b"
        if re.search(token, code) or not any(
            re.search(token, block) for block in removed
        ):
            continue
        for inc in re.finditer(
            r'(?m)^[ \t]*#\s*include\s*[<"]([^">]+)[">][ \t]*(?://[^\n]*)?\r?\n', text
        ):
            if path in (
                Path(os.path.normpath((tree / rel).parent / inc[1])),
                Path(os.path.normpath(tree / "include" / inc[1])),
            ):
                spans.add(inc.span())
    return spans


def mechanical(repo, tree, rel, heads, original, flags, catalog):
    source = original.decode()
    removed = [
        source[start:end]
        for name, start, end in classdb.class_spans(source)
        if name in heads
    ]
    text = initial(original, heads)
    path = tree / rel
    for _ in range(10):
        jobs.put(path, text.encode())
        rc, out = probe(repo, tree, rel, tree, flags)
        if rc == 0:
            return text.encode()
        spans = set()
        definitions = list(classdb.class_spans(text))
        lines = text.splitlines(keepends=True)
        for line in out.splitlines():
            match = adopt.REDEF.search(line)
            if not match or Path(line[: match.start()]) != path:
                continue
            number, _, cls = match.groups()
            # A namespace and its definition often share a physical line. Use the
            # qualified name and the compiler's line before falling back to typedefs.
            begin = sum(map(len, lines[: int(number) - 1]))
            finish = begin + len(lines[int(number) - 1])
            span = next(
                (
                    definition_span(text, start, end)
                    for name, start, end in definitions
                    if name == cls
                    and start < finish
                    and begin < end
                    and text[end - 1] == ";"
                ),
                None,
            )
            if span is None:
                span = adopt.decl_at_line(text, int(number), cls)
            if span:
                spans.add(span)
        if not spans:
            spans = obsolete_includes(text, rel, tree, heads, removed, catalog, out)
        if not spans:
            raise ValueError(diagnostic(out, tree, repo))
        text = remove_spans(text, spans)
    raise ValueError("MSVC still reports duplicate declarations after ten iterations")


def check_header(repo, tree, rel, heads, catalog, original=None):
    path = tree / rel
    text = path.read_text(encoding="utf-8-sig")
    defined = {c for c, _, _ in classdb.class_spans(text)}
    includes = jobs.INCLUDES.findall(text)
    owners = [c for c, pair in catalog.items() if pair["header"] == rel]
    original = ((repo / rel).read_bytes() if original is None else original).decode(
        "utf-8-sig"
    )
    originally_defined = {c for c, _, _ in classdb.class_spans(original)}
    for cls in owners:
        if cls in originally_defined and cls not in defined:
            raise ValueError("missing own declaration of " + cls)
    for cls, header in heads.items():
        if cls in defined or not any(
            tree / header
            in (
                Path(os.path.normpath(path.parent / h)),
                Path(os.path.normpath(tree / "include" / h)),
            )
            for h in includes
        ):
            raise ValueError("missing header adoption for " + cls)
    flags = (
        daocheck.source_flags(
            (tree if (tree / catalog[owners[0]]["source"]).is_file() else repo)
            / catalog[owners[0]]["source"]
        )
        if owners
        else daocheck.DEFAULT_FLAGS
    )
    rc, out = probe(repo, tree, rel, tree, flags)
    if rc:
        raise ValueError(diagnostic(out, tree, repo))
    included = {
        os.path.normcase(
            os.path.normpath(line.partition("Note: including file:")[2].strip())
        )
        for line in out.splitlines()
        if line.startswith("Note: including file:")
    }
    if any(os.path.normcase(str(tree / h)) not in included for h in heads.values()):
        raise ValueError("MSVC did not include every assigned verified header")
    return included


def evidence(report):
    """Positive classcheck evidence that must survive adoption, including individual slots."""
    passed = set()
    for key in ("size", "vftables", "rtti"):
        section = report.get(key, {})
        if section.get("status") == "pass":
            passed.add((key,))
        for cls, item in section.get("classes", {}).items():
            if item.get("status") == "pass":
                passed.add((key, cls, item.get("actual")))
        for table in section.get("tables", []):
            addr = table.get("address", table.get("symbol"))
            if table.get("status") == "pass":
                passed.add((key, addr))
            for slot in table.get("slot_checks", []):
                if slot.get("status") == "pass":
                    passed.add((key, addr, slot["slot"]))
    return passed


def sync_headers(repo, tree, stamps):
    current = {}
    for folder, _, files in os.walk(repo / "include"):
        for name in files:
            p = Path(folder) / name
            rel = p.relative_to(repo).as_posix()
            stat = p.stat()
            current[rel] = (stat.st_mtime_ns, stat.st_size)
            if current[rel] != stamps.get(rel):
                jobs.put(tree / rel, p.read_bytes())
    for rel in stamps.keys() - current.keys():
        (tree / rel).unlink(missing_ok=True)
    stamps.clear()
    stamps.update(current)


def record(repo, rec, content=None):
    audit = repo / LOG
    rec["when"] = datetime.datetime.now().isoformat(timespec="seconds")
    if content is None:
        jsonlog.append(audit, json.dumps(rec))
    else:
        with tempfile.TemporaryDirectory(dir=audit.parent) as tmp:
            # accept.py uses the shared class-edit journal as its generation counter.
            # A function compared before this transaction must be checked again at filing.
            before = jobs.digest((repo / rec["file"]).read_bytes())
            after = jobs.digest(content)
            job = "adopt:" + rec["file"]
            change = dict(
                job=job,
                event=rec["event"],
                request=jobs.digest(class_edits.encode([job, rec["event"], after])),
                files={rec["file"]: dict(base=before, current=before, new=after)},
                rechecked=rec["rechecked"],
                **{"class": rec.get("owner")},
            )
            updates = {rec["file"]: content}
            for target, row in ((LOG, rec), (class_edits.LOG, change)):
                path = repo / target
                updates[target] = (
                    (path.read_bytes() if path.exists() else b"")
                    + class_edits.encode(row)
                    + b"\n"
                )
            class_edits.install(
                repo, updates, Path(tmp), event=job + " " + rec["event"]
            )


def review(
    repo,
    tree,
    rel,
    heads,
    catalog,
    original,
    content,
    rec,
    dry=False,
    *,
    attempt,
    verification=None,
    plan=None,
    preview=False,
):
    owner = next((c for c, pair in catalog.items() if pair["header"] == rel), None)
    updates = {rel: content}
    graph, _ = attempt.graph(updates, {rel, *heads.values()})
    graph.stage(tree, {rel})
    attempt.headers_together(updates, catalog, tree)

    def verify(trace):
        paths = check_header(repo, tree, rel, heads, catalog, original)
        if trace is not None:
            trace.add(repo, tree, rel, paths)
        return [dict(file=rel, checker="header")]

    rec["rechecked"] = (
        verification.run(repo, plan, updates, {rel: owner}, set(), verify)
        if verification
        else verify(None)
    )
    if not preview:
        rec.update(
            ok=True,
            adopted=not dry,
            owner=owner,
            **(verification.journal if verification else {}),
        )
        attempt.actions.append(lambda: record(repo, rec, None if dry else content))


def receipt(rel, heads, event, mode):
    return dict(
        file=rel,
        heads=heads,
        event=event,
        mode=mode,
        ok=False,
        adopted=False,
        rechecked=[],
    )


def run(repo, limit=None, dry=False):
    catalog = jobs.verified(repo)
    todo = list(targets(repo, catalog))
    if todo:
        # Refresh the inventory before preparing individual filings.
        units = include_map.refresh(repo)
        todo = list(targets(repo, catalog, units))
    run_id = uuid.uuid4().hex
    root = repo / "build/consolidate"
    root.mkdir(parents=True, exist_ok=True)
    print(f"{len(todo)} headers with stand-ins; run {run_id}", flush=True)
    import filing

    for rel, requested in todo[:limit]:

        def build(attempt, rel=rel, requested=requested):
            catalog = jobs.verified(repo)
            rec = receipt(rel, requested, run_id, "mechanical")
            with tempfile.TemporaryDirectory(dir=root) as tmp:
                tree = Path(tmp)
                try:
                    original = attempt.tree.files[rel]
                    current = {c for c, _, _ in classdb.class_spans(original.decode())}
                    heads = rec["heads"] = {
                        c: h for c, h in requested.items() if c in current
                    }
                    if not heads:
                        raise ValueError("already reconciled during this pass")
                    if any(
                        catalog.get(c, {}).get("header") != h for c, h in heads.items()
                    ):
                        raise ValueError("verified providers changed during this pass")
                    owner = next(
                        (v for v in catalog.values() if v["header"] == rel), None
                    )
                    roots = {rel, *heads.values()}
                    if owner:
                        roots.add(owner["source"])
                    graph, _ = attempt.graph({}, roots)
                    graph.stage(tree, roots)
                    flags = (
                        daocheck.source_flags(tree / owner["source"])
                        if owner
                        else daocheck.DEFAULT_FLAGS
                    )
                    content = mechanical(
                        repo, tree, rel, heads, original, flags, catalog
                    )
                    review(
                        repo,
                        tree,
                        rel,
                        heads,
                        catalog,
                        original,
                        content,
                        rec,
                        dry,
                        attempt=attempt,
                    )
                except (OSError, ValueError, subprocess.SubprocessError) as exc:
                    rec.update(
                        ok=False, adopted=False, error=diagnostic(str(exc), tree, repo)
                    )
                    attempt.actions.append(lambda: record(repo, rec))

            def commit():
                attempt.publish()
                return rec

            return commit

        rec = filing.prepare(repo, build)()
        print(
            rel,
            "adopted" if rec["adopted"] else rec.get("error", "dry run"),
            flush=True,
        )
    return run_id


def check_draft(repo, plan, folder):
    rel = plan["source"]
    owner = plan.get("owner")
    catalog = {plan["cls"]: owner} if owner else {}
    try:
        with tempfile.TemporaryDirectory(dir=folder) as tmp:
            tree = Path(tmp)
            sync_headers(repo, tree, {})
            data = (folder / rel).read_bytes()
            if jobs.annotations(data) != plan["expected"]:
                raise ValueError("candidate changed the assigned annotation set")
            jobs.put(tree / rel, data)
            check_header(repo, tree, rel, plan["heads"], catalog)
            if owner:
                src = owner["source"]
                jobs.put(tree / src, (repo / src).read_bytes())
                jobs.relative_headers(repo, tree, src)
                class_edits.verify_unit(
                    repo,
                    tree,
                    src,
                    jobs.annotations((repo / src).read_bytes()),
                    plan["cls"],
                )
        return dict(header_verified=True), 0
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        return dict(header_verified=False, diagnostic=str(exc)), 1


def file_job(
    repo,
    plan,
    content,
    event,
    *,
    checks=None,
    preview=False,
    verification=None,
    attempt=None,
):
    if attempt is None:
        import filing

        def build(attempt):
            file_job(
                repo,
                plan,
                content,
                event,
                preview=preview,
                verification=verification,
                attempt=attempt,
            )
            return attempt.publish

        return filing.prepare(repo, build, checks)()
    rel = plan["source"]
    for prior in jobs.records(repo / LOG):
        if prior["event"] == event and prior["file"] == rel and prior["adopted"]:
            if verification and "verification" in prior:
                verification.journal = {
                    k: prior[k] for k in ("verification", "fingerprint")
                }
            return
    rec = receipt(rel, plan["heads"], event, "agent")
    try:
        if verification is not None:
            verification.attempt = attempt
            verification.journal = {}
        content = attempt.adoption(
            plan, content, normalized=verification and verification.recording
        )
        original = attempt.tree.files[rel]
        if jobs.annotations(content) != plan["expected"]:
            raise ValueError("candidate changed the assigned annotation set")
        catalog = jobs.verified(repo)
        if any(catalog.get(c, {}).get("header") != h for c, h in plan["heads"].items()):
            raise ValueError("verified providers changed since dispatch")
        with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
            review(
                repo,
                Path(tmp),
                rel,
                plan["heads"],
                catalog,
                original,
                content,
                rec,
                attempt=attempt,
                verification=verification,
                plan=plan,
                preview=preview,
            )
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        if not preview:
            rec.update(error=jsonlog.scrub(str(exc))[:1000], ok=False, adopted=False)
            attempt.on_failure.append(lambda: record(repo, rec))
        raise
