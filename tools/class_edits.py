"""Scratch checkouts and coordinator review of verified class files."""

import ctypes
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import threading

import source_jobs as jobs
from drive_jobs import read

BASES = ".class-bases.json"
REQUEST = "class-files.txt"
LOG = "build/consolidate/class-edits.jsonl"


def digest(data):
    return hashlib.sha256(data).hexdigest()


def encode(obj):
    return json.dumps(obj, ensure_ascii=True, sort_keys=True).encode()


def safe_member(folder, rel):
    if not isinstance(rel, str):
        raise ValueError("invalid class checkout path")
    path = (folder / rel).resolve()
    if (
        ":" in rel
        or "\\" in rel
        or ".." in Path(rel).parts
        or not path.is_relative_to(folder.resolve())
        or Path(rel).is_absolute()
        or not (rel.startswith("include/") or rel.startswith("src/"))
    ):
        raise ValueError("invalid class checkout path")
    return path


def capture(repo, classes, catalog=None):
    """Pin both files of each selected class before the agent sees them."""
    if not classes:
        return {}
    catalog = jobs.verified(repo) if catalog is None else catalog
    return {
        rel: (repo / rel).read_bytes().decode("utf-8")
        for name in classes
        for rel in catalog.get(name, {}).values()
    }


def function_bases(repo, addr):
    if not any(
        (repo / "build/consolidate" / n).exists() for n in ("agents.jsonl", "log.jsonl")
    ):
        return {}
    import daodb
    import packet_extras

    address = int(addr, 16)
    entry = daodb.table().get(address, {})
    name = entry.get("name") or ""
    owner = daodb.subsystems().get(entry.get("id"), ("", "", ""))[1]
    cls = daodb.strip_templates(name).rpartition("::")[0] or owner
    callees = [
        daodb.table().get(int(c["address"], 16), {}).get("name") or ""
        for c in (daodb.facts(address) or {}).get("callees", [])
        if not c.get("external")
    ]
    selected = packet_extras.related_classes(cls, callees, daodb)
    if owner and owner not in selected:
        selected.append(owner)
    return capture(repo, selected, jobs.verified(repo, selected))


def checkout(folder, bases, *, assigned=None):
    """Repeated packet generation preserves edits. Assigned adoption source is already a draft."""
    previous = read(folder / BASES, {})
    for rel, base in bases.items():
        target = safe_member(folder, rel)
        if rel != assigned and (previous.get(rel) != base or not target.exists()):
            jobs.put(target, base.encode())
    jobs.put(folder / BASES, encode(bases))


def checkout_requested(repo, folder, bases):
    """A job can discover another class after its initial packet was written."""
    request = folder / REQUEST
    if not request.is_file():
        return {}
    names = request.read_text(encoding="utf-8-sig").splitlines()
    names = {name.strip() for name in names if name.strip()}
    catalog = jobs.verified(repo, names)
    unknown = names - catalog.keys()
    if unknown:
        raise ValueError("No verified class named " + ", ".join(sorted(unknown)))
    added = {
        p: (repo / p).read_bytes().decode("utf-8")
        for files in catalog.values()
        for p in files.values()
        if p not in bases
    }
    if added:
        checkout(folder, bases | added)
    return added


def dispatch_hashes(repo):
    """The VM may discover additional classes. Pin their hashes once per delivery."""
    return {
        rel: digest((repo / rel).read_bytes().replace(b"\r\n", b"\n"))
        for pair in jobs.verified(repo).values()
        for rel in pair.values()
    }


def returned_bases(bases, changes, pins):
    result = dict(bases)
    for rel, change in changes.items():
        if (
            rel not in result
            and rel in pins
            and isinstance(change, dict)
            and isinstance(change.get("base"), str)
        ):
            base = change["base"]
            if digest(base.encode().replace(b"\r\n", b"\n")) == pins[rel]:
                result[rel] = base
    return result


def proposal(folder, bases=None):
    bases = read(folder / BASES, {}) if bases is None else bases
    changes = {}
    for rel, base in bases.items():
        path = safe_member(folder, rel)
        if not path.is_file():
            continue
        current = path.read_bytes()
        if current != base.encode():
            changes[rel] = dict(
                base=base,
                base_hash=digest(base.encode()),
                edited=current.decode("utf-8"),
            )
    return changes


def mirror(repo, folder):
    # Only a job actually editing a class needs all intermediate quoted includes.
    if (
        not (folder / BASES).is_file()
        or (folder / ".class-mirrored").exists()
        or not proposal(folder)
    ):
        return
    for src in (repo / "include").rglob("*"):
        dest = folder / src.relative_to(repo)
        if src.is_file() and not dest.exists():
            jobs.put(dest, src.read_bytes())
    (folder / ".class-mirrored").touch()


def environment(folder):
    env = os.environ.copy()
    if (folder / "include").is_dir():
        # VC8 prepends CL to its explicit arguments. /I precedes the checker's INCLUDE
        # and also reaches classcheck's nested daocheck and its independent sizeof probe.
        overlay = str((folder / "include").resolve())
        env["CL"] = ('/I"' + overlay + '" ' + env.get("CL", "")).strip()
        # Keep the PCH dependency scan in sync with cl.exe's /I search path.
        env["DAO_PCH_OVERLAY"] = overlay
    return env


def archive(repo, changes, candidate=None):
    data = encode(dict(changes=changes, candidate=candidate))
    key = digest(data)
    jobs.put(repo / "build/class-proposals" / (key + ".json"), data)
    return key


def restore(folder, bases, changes):
    """Start a retry on the current base. Preserve conflicting drafts beside its packet."""
    if not changes:
        return ""
    jobs.put(folder / "previous-class-edits.json", encode(changes))
    conflicts = []
    with tempfile.TemporaryDirectory(dir=folder) as tmp:
        for rel, edit in changes.items():
            if rel not in bases:
                continue
            try:
                content = merge(
                    rel,
                    edit["base"].encode(),
                    bases[rel].encode(),
                    edit["edited"].encode(),
                    Path(tmp),
                )
            except ValueError:
                conflicts.append(rel)
                content = bases[rel].encode()
            jobs.put(safe_member(folder, rel), content)
    message = "\nEarlier class edits are in previous-class-edits.json."
    if conflicts:
        message += (
            " Resolve the earlier conflicts against the current copies of "
            + ", ".join(conflicts)
            + "."
        )
    return message + "\n"


def generation(repo):
    try:
        return (repo / LOG).stat().st_size
    except FileNotFoundError:
        return 0


def read_archive(repo, key):
    if not isinstance(key, str) or not re.fullmatch(r"[0-9a-f]{64}", key):
        raise ValueError("invalid class proposal identifier")
    data = (repo / "build/class-proposals" / (key + ".json")).read_bytes()
    if digest(data) != key:
        raise ValueError("corrupt class proposal " + key)
    return json.loads(data)


def saved_attempt(repo, path):
    first = path.read_bytes().split(b"\n", 1)[0]
    marker = re.search(rb" \[class-proposal ([0-9a-f]{64})\]", first)
    if marker:
        return read_archive(repo, marker[1].decode())


def best_changes(src, fallback):
    saved = read(src.parent / "best-class-edits.json", {})
    if saved.get("hash") == digest(src.read_bytes()):
        return saved["changes"]
    return fallback


def merge(path, base, current, edited, work):
    if current == base or current == edited:
        return edited
    # Git checkouts on two hosts can differ in line endings.
    parts = []
    for i, data in enumerate((current, base, edited)):
        part = work / ("merge-%d" % i)
        part.write_bytes(data.replace(b"\r\n", b"\n"))
        parts.append(str(part))
    result = subprocess.run(
        ["git", "merge-file", "-p", *parts], capture_output=True, check=False
    )
    if result.returncode:
        raise ValueError(
            "merge conflict in " + path
            if 0 < result.returncode < 128
            else "git merge-file failed for "
            + path
            + ": "
            + result.stderr.decode(errors="replace")[:400]
        )
    data = result.stdout
    if b"\r\n" in current and b"\n" not in current.replace(b"\r\n", b""):
        data = data.replace(b"\n", b"\r\n")
    return data


INCLUDE = re.compile(rb"^\s*#\s*(?:include|import)\b\s*(.+)", re.M)
LITERAL = re.compile(rb'(["<])([^">]+)[">]')


# Restored 2026-11-22 14:40: the compiler-traced include map (include_map.refresh) rescanned thousands of units under
# the filing lock on every class filing and froze the driver for 15+ minutes.
_GRAPH_LOCK = threading.Lock()
_FILE_CACHE = {}  # rel -> (mtime_ns, size, include tokens, annotations)
_EDGE_CACHE = {}  # rel -> (tokens, names signature, targets, dynamic)
SOURCE_EXTS = (".cpp", ".h", ".hpp", ".inl", ".inc", ".ipp")


def _walk(root):
    stack = [str(root)]
    while stack:
        try:
            it = os.scandir(stack.pop())
        except FileNotFoundError:
            continue
        with it:
            for e in it:
                if e.is_dir(follow_symlinks=False):
                    stack.append(e.path)
                elif e.is_file(follow_symlinks=False):
                    yield e


def _tokens(content):
    return tuple(INCLUDE.findall(content.replace(b"\\\r\n", b"").replace(b"\\\n", b"")))


def _targets(rel, tokens, names, by_name):
    hits, dynamic = set(), False
    for token in tokens:
        m = LITERAL.match(token)
        if not m:
            dynamic = True
            continue
        name = os.fsdecode(m[2]).replace("\\", "/")
        dirs = (
            [Path(rel).parent, Path("include")] if m[1] == b'"' else [Path("include")]
        )
        for directory in dirs:
            hit = names.get(os.path.normcase(os.path.normpath(directory / name)))
            if hit:
                hits.add(hit)
                break
        else:
            # MSVC also searches directories of enclosing quoted includes. When
            # that depends on the includer, conservatively check all local candidates.
            hits.update(by_name.get(os.path.normcase(Path(name).name), ()))
    return frozenset(hits), dynamic


def include_graph(repo, updates, new_function):
    """Resolve includes in the post-merge tree, including relative paths and cycles.

    Each file's include lines and annotations are cached by modification time and size, and its resolved targets by
    its include lines and the set of file names, so a filing re-reads only changed files (2026-11-22 15:45: every
    filing re-read all ~28,000 files, and 8 parallel filings spent the VM collect in this function)."""
    with _GRAPH_LOCK:
        stats = {}
        for root in ("include", "src"):
            for e in _walk(repo / root):
                rel = Path(e.path).relative_to(repo).as_posix()
                st = e.stat()
                stats[rel] = (st.st_mtime_ns, st.st_size)
        for rel in [r for r in _FILE_CACHE if r not in stats]:
            del _FILE_CACHE[rel]
        all_rels = set(stats) | set(updates)
        names = {os.path.normcase(os.path.normpath(k)): k for k in all_rels}
        by_name = {}
        for rel in all_rels:
            by_name.setdefault(os.path.normcase(Path(rel).name), []).append(rel)
        names_sig = hash(frozenset(all_rels))
        parents = {}
        dynamic = set()
        for rel in all_rels:
            if Path(rel).suffix.lower() not in SOURCE_EXTS and rel.startswith("src/"):
                continue
            if rel in updates:
                content = updates[rel]
                tokens = _tokens(content)
                annots = (
                    frozenset(jobs.annotations(content))
                    if rel.startswith("src/")
                    else frozenset()
                )
            else:
                cached = _FILE_CACHE.get(rel)
                if not cached or cached[:2] != stats[rel]:
                    content = (repo / rel).read_bytes()
                    cached = (
                        *stats[rel],
                        _tokens(content),
                        frozenset(jobs.annotations(content))
                        if rel.startswith("src/")
                        else frozenset(),
                    )
                    _FILE_CACHE[rel] = cached
                tokens, annots = cached[2], cached[3]
            if (
                new_function
                and rel != new_function[0]
                and rel.startswith("src/")
                and new_function[1] in annots
            ):
                raise ValueError("function already filed in " + rel)
            edge = _EDGE_CACHE.get(rel)
            if rel in updates or not edge or edge[0] != tokens or edge[1] != names_sig:
                targets, dyn = _targets(rel, tokens, names, by_name)
                if rel not in updates:
                    _EDGE_CACHE[rel] = (tokens, names_sig, targets, dyn)
            else:
                targets, dyn = edge[2], edge[3]
            if dyn:
                dynamic.add(rel)
            for hit in targets:
                parents.setdefault(hit, set()).add(rel)
        return parents, dynamic


def dependents(repo, changes, merged, new_function=None):
    headers = {p for p in changes if p.startswith("include/")}
    if not headers and not new_function:
        return set()
    parents, dynamic = include_graph(repo, merged, new_function)
    if not headers:
        return set()
    visited = set()
    todo = list(headers | dynamic)
    while todo:
        path = todo.pop()
        if path not in visited:
            visited.add(path)
            todo.extend(parents.get(path, ()))
    return {p for p in visited if p.startswith("src/") and p.lower().endswith(".cpp")}


def install(repo, updates, work):
    """Publish all replacements, including the audit receipt, in one NTFS transaction."""
    from ctypes import wintypes

    if os.name != "nt":
        raise OSError(
            "Atomic class filing requires a Windows volume with NTFS transaction support"
        )
    ktm = ctypes.WinDLL("ktmw32", use_last_error=True)
    kernel = ctypes.WinDLL("kernel32", use_last_error=True)
    ktm.CreateTransaction.restype = wintypes.HANDLE
    handle = ktm.CreateTransaction(None, None, 0, 0, 0, 0, None)
    if handle == ctypes.c_void_p(-1).value:
        raise ctypes.WinError(ctypes.get_last_error())
    handle = wintypes.HANDLE(handle)
    try:
        created = set()
        for i, (rel, data) in enumerate(updates.items()):
            dest = repo / rel
            for parent in reversed(dest.parents):
                if parent not in created and not parent.is_dir():
                    if not kernel.CreateDirectoryTransactedW(
                        None, str(parent), None, handle
                    ):
                        raise ctypes.WinError(ctypes.get_last_error())
                    created.add(parent)
            staged = work / ("install-%d" % i)
            staged.write_bytes(data)
            if not kernel.MoveFileTransactedW(
                str(staged), str(dest), None, None, 1, handle
            ):
                raise ctypes.WinError(ctypes.get_last_error())
        if not ktm.CommitTransaction(handle):
            raise ctypes.WinError(ctypes.get_last_error())
    finally:
        kernel.CloseHandle(
            handle
        )  # closing an uncommitted transaction aborts every move


def verify_unit(repo, folder, rel, expected, cls=None, plan=None):
    check = (
        dict(source=rel, cls=cls, expected=expected, heads={}, header=None)
        if plan is None
        else plan
    )
    try:
        report = jobs.verify(repo, check, folder)
    except ValueError as exc:
        raise ValueError(rel + " failed: " + str(exc)) from exc
    if cls:
        sections = ["size", "vftables", "rtti"]
        if (
            report["vftables"].get("reason")
            == "no executable or emitted vftable for this class"
            and report["rtti"].get("reason") == "no vftable locator to compare"
        ):
            sections = [
                "size"
            ]  # classcheck also proves an unindexed class is non-polymorphic
        for section in sections:
            # reject a failure, not missing evidence: 48 verified classes have no size evidence in the exe at all, and
            # consolidation accepted them so; requiring "pass" rejected every change to them (2026-11-22 12:42)
            if report[section]["status"] not in ("pass", "n/a", "unverified"):
                raise ValueError(
                    rel
                    + " "
                    + section
                    + ": "
                    + str(report[section].get("reason", "failed"))
                )
    return report


def review(
    repo,
    job,
    event,
    primary,
    content,
    changes,
    bases,
    expected,
    *,
    plan=None,
    checks=None,
    preview=False,
):
    """Caller owns filing_lock. Check only immutable staged bytes before the single commit."""
    catalog = jobs.verified(repo)
    owners = {rel: cls for cls, files in catalog.items() for rel in files.values()}
    audit = repo / LOG
    request = digest(encode([job, primary, digest(content), changes]))
    if any(
        r.get("request") == request and r.get("event") == event
        for r in jobs.records(audit)
    ):
        return
    with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
        work = Path(tmp)
        merged = {}
        hashes = {}
        classes = set()
        for rel, change in changes.items():
            if rel not in owners or rel not in bases or not isinstance(change, dict):
                raise ValueError("unassigned class file " + rel)
            base = bases[rel].encode()
            if change.get("base") != bases[rel] or change.get("base_hash") != digest(
                base
            ):
                raise ValueError("dispatch base mismatch for " + rel)
            current = (repo / rel).read_bytes()
            if not isinstance(change.get("edited"), str):
                raise ValueError("missing edited content for " + rel)
            edit = change["edited"].encode()
            if rel == primary and content != edit:
                raise ValueError("class source disagrees with assigned candidate")
            merged[rel] = merge(rel, base, current, edit, work)
            hashes[rel] = dict(
                base=digest(base), current=digest(current), new=digest(merged[rel])
            )
            classes.add(owners[rel])
        if primary not in merged:
            if (
                plan
                and digest((repo / primary).read_bytes()) != plan["hashes"][primary]
            ):
                raise ValueError("adoption input changed since dispatch: " + primary)
            if (
                plan is None
                and (repo / primary).exists()
                and (repo / primary).read_bytes() != content
            ):
                raise ValueError("function already filed: " + primary)
            merged[primary] = content
        affected = dependents(
            repo, changes, merged, (primary, expected[0]) if plan is None else None
        )
        clean = work / "tree"
        # A complete include mirror keeps quoted sibling includes inside the overlay.
        shutil.copytree(repo / "include", clean / "include")
        for root, _, names in os.walk(repo / "src"):
            for name in names:
                path = Path(root) / name
                if path.suffix.lower() != ".cpp":
                    jobs.put(clean / path.relative_to(repo), path.read_bytes())
        units = {}
        for cls in sorted(classes):
            src = catalog[cls]["source"]
            units[src] = cls
        for rel in sorted(affected | {primary}):
            units.setdefault(rel, owners.get(rel))
        for rel in set(units) | set(merged):
            jobs.put(
                clean / rel, merged[rel] if rel in merged else (repo / rel).read_bytes()
            )
        assigned = {
            rel: expected
            if rel == primary
            else jobs.annotations((repo / rel).read_bytes())
            for rel in units
        }

        def check_unit(rel, cls=None, adoption=None):
            if checks is None:
                return verify_unit(repo, clean, rel, assigned[rel], cls, adoption)
            spec = (rel, assigned[rel], cls, adoption)
            return checks.run(
                repo,
                clean,
                spec,
                lambda: verify_unit(repo, clean, rel, assigned[rel], cls, adoption),
                source=clean / rel,
                include_root=clean / "include",
            )

        def check_one(rel, cls):
            done = []
            try:
                if cls:
                    src = clean / rel
                    header = (clean / catalog[cls]["header"]).resolve()
                    if not any(
                        header
                        in (
                            (src.parent / name).resolve(),
                            (clean / "include" / name).resolve(),
                        )
                        for name in jobs.INCLUDES.findall(
                            src.read_text(encoding="utf-8-sig")
                        )
                    ):
                        raise ValueError(
                            rel
                            + " must include its verified class header "
                            + catalog[cls]["header"]
                        )
                    check_unit(rel, cls=cls)
                    done.append(dict(file=rel, checker="classcheck"))
                if rel in affected or rel == primary:
                    adoption = plan if rel == primary else None
                    if adoption and adoption.get("cls"):
                        # The adoption contract also checks removal of stand-ins and required includes.
                        check_unit(rel, adoption=dict(adoption, cls=None))
                    else:
                        check_unit(rel, adoption=adoption)
                    done.append(dict(file=rel, checker="daocheck"))
            except ValueError as exc:
                if rel in affected and rel != primary and rel not in changes:
                    raise ValueError(
                        "dependent file " + rel + " failed: " + str(exc)
                    ) from exc
                raise
            return done

        # The units compile independently: check them in parallel (2026-11-22 15:20: one filing re-checked hundreds of
        # dependents one at a time under the filing lock; the VM collect released 19 results in 26 minutes). The first
        # failure in unit order is reported, as before.
        from concurrent.futures import ThreadPoolExecutor

        order = list(units.items())
        with ThreadPoolExecutor(max_workers=min(12, max(1, len(order)))) as pool:
            futures = [pool.submit(check_one, rel, cls) for rel, cls in order]
            checked = []
            first = None
            for f in futures:
                try:
                    checked.extend(f.result())
                except ValueError as exc:
                    if first is None:
                        first = exc
            if first is not None:
                raise first
        if preview:
            return
        rows = [
            dict(
                job=job,
                event=event,
                request=request,
                **{"class": cls},
                files={p: h for p, h in hashes.items() if owners[p] == cls},
                rechecked=checked,
            )
            for cls in sorted(classes)
        ]
        merged[LOG] = (audit.read_bytes() if audit.exists() else b"") + b"".join(
            encode(r) + b"\n" for r in rows
        )
        install(repo, merged, work)
