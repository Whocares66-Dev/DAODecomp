"""Class consolidation and single-file header adoption for the ordinary driver."""

from contextlib import contextmanager
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time

import jsonlog
import work_id
from drive_jobs import FileLock, atomic_json, read, shared_file

ANNOT = re.compile(rb"//\s*FUNCTION:\s*(?:DAO\s+)?(0x[0-9a-fA-F]+)")
INCLUDES = re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]', re.M)


def paths(repo, job):
    key = work_id.filename(job)
    return repo / "build/work-packets" / key, repo / "scratch" / key


def records(path):
    if path.exists():
        with path.open(encoding="utf-8") as f:
            for line in f:
                try:
                    yield json.loads(line)
                except ValueError:
                    continue  # a concurrent writer may still be appending the last record


_VERIFIED = {}


def verified(repo, only=None):
    """The verified class catalog. Cached per repository until a class journal changes (2026-11-22 17:20: a VM send
    prepared ~120 jobs and rebuilt this catalog for each, 2-6 minutes holding the send lock)."""
    base = repo / "build/consolidate"
    key = tuple(
        ((base / log).stat().st_mtime_ns, (base / log).stat().st_size)
        if (base / log).exists()
        else None
        for log in ("log.jsonl", "agents.jsonl")
    )
    hit = _VERIFIED.get(str(repo))
    if hit and hit[0] == key and time.time() - hit[1] < 60:
        cached = hit[2]
        return (
            dict(cached)
            if only is None
            else {c: v for c, v in cached.items() if c in set(only)}
        )
    full = _verified(repo, base)
    _VERIFIED[str(repo)] = (key, time.time(), full)
    return (
        dict(full)
        if only is None
        else {c: v for c, v in full.items() if c in set(only)}
    )


def _verified(repo, base, only=None):
    names = {
        r["class"]
        for log in ("log.jsonl", "agents.jsonl")
        for r in records(base / log)
        if r.get("verified") or r.get("status") == "replaced"
    }
    result = {}
    from consolidate_drive import safe_dir

    for cls in names if only is None else names.intersection(only):
        rec = read(base / safe_dir(cls) / "classcheck.json", {})
        if (
            rec.get("header")
            and rec.get("source")
            and (repo / rec["header"]).is_file()
            and (repo / rec["source"]).is_file()
        ):
            result[cls] = {k: rec[k] for k in ("source", "header")}
    return result


def hierarchy_data(repo):
    import hierarchy

    classes = read(repo / "build/out/hierarchy.json")
    if classes is None:
        return hierarchy.build()
    # The hierarchy is a snapshot. Members matched by the function pipeline since then
    # can make a class (and its descendants) ready before the next full hierarchy rebuild.
    if any(e["open"] for e in classes.values()):
        import classdb

        matched = classdb.build()["funcs"]
        for e in classes.values():
            remaining = []
            for row in e["open"]:
                found = matched.get(int(row["address"], 16))
                if found:
                    e["matched"].append(dict(row, file=found[2]))
                else:
                    remaining.append(row)
            e["open"] = remaining
            e["complete"] = not remaining
    return classes


def class_queue(repo, classes, done):
    import daodb
    import hierarchy

    layouts = daodb.structs()
    ordered = hierarchy.order(classes)
    complete = set(ordered)

    def primary(cls):
        name = daodb.strip_templates(cls)
        return name if cls.endswith(">") and cls.startswith(name + "<") else cls

    families = {}
    for cls in classes:
        families.setdefault(primary(cls), []).append(cls)
    candidates = set()
    for name, family in families.items():
        if (
            name in done
            or not re.fullmatch(r"[A-Za-z_]\w*(?:::[A-Za-z_]\w*)*", name)
            or not all(cls in complete for cls in family)
        ):
            continue
        token = work_id.filename("class:" + name) + ".json"
        triage = repo / "build/triage"
        if (triage / token).exists() or (triage / "dropped" / token).exists():
            continue  # the base has had its turn, including when its final tier gave up
        if not any(
            classes[c]["bases"]
            or classes[c]["vftables"]
            or c in layouts
            or name in layouts
            for c in family
        ):
            continue
        files = {row["file"] for c in family for row in classes[c]["matched"]}
        if len({Path(p).parent for p in files}) != 1:
            continue
        if all(Path(p).name.startswith("0x") and (repo / p).is_file() for p in files):
            candidates.add(name)

    # Intermediate bases without source still carry dependencies. All specializations
    # of one primary must be ready before its shared header can be installed.
    ancestors, blocked = {}, set()
    for cls in ordered:
        dependencies = set()
        for base in classes[cls]["bases"]:
            parent = base["class"]
            dependencies.update(ancestors[parent])
            if primary(parent) in candidates:
                dependencies.add(primary(parent))
        ancestors[cls] = dependencies
        if dependencies - {primary(cls)}:
            blocked.add(primary(cls))
    ready = candidates - blocked
    for name in dict.fromkeys(primary(c) for c in ordered):
        if name in ready:
            yield "class:" + name


def inventory(repo, mode, only=None, batch=False):
    if batch:
        for job in only or ():
            if isinstance(job, str) and work_id.selected(job, mode):
                yield job
        return
    done = verified(repo)
    if "class" in work_id.WORK[mode]:
        yield from class_queue(repo, hierarchy_data(repo), done)
    if "adopt" in work_id.WORK[mode]:
        import classdb
        import adopt_headers

        for rel, _ in adopt_headers.targets(repo, done):
            yield "adopt:" + rel
        index = classdb.build()["classes"]
        sources = {r["source"] for r in done.values()}
        # A class's dependencies are already published. Order owners by their header include graph.
        headers = {
            Path(r["header"]).relative_to("include").as_posix(): c
            for c, r in done.items()
        }
        ranks = {}

        def rank(c, trail):
            if c in trail:
                return 0
            if c not in ranks:
                deps = INCLUDES.findall(
                    (repo / done[c]["header"]).read_text(encoding="utf-8-sig")
                )
                ranks[c] = 1 + max(
                    (rank(headers[h], trail | {c}) for h in deps if h in headers),
                    default=0,
                )
            return ranks[c]

        priorities = {r["source"]: rank(c, set()) for c, r in done.items()}
        files = {
            rel
            for cls in done
            for rel, _ in index.get(cls, ())
            if rel != done[cls]["source"]
            and (Path(rel).name.startswith("0x") or rel in sources)
        }
        for rel in sorted(files, key=lambda p: (priorities.get(p, len(done) + 1), p)):
            yield "adopt:" + rel


def annotations(data):
    return sorted(int(a, 16) for a in ANNOT.findall(data))


def digest(data):
    return hashlib.sha256(data).hexdigest()


def put(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        f.write(data)
    try:
        shared_file(os.replace, f.name, path)
    finally:
        Path(f.name).unlink(missing_ok=True)


def relative_headers(repo, folder, rel, seen=None):
    """Mirror quoted relative includes that would resolve beside the installed source/header."""
    seen = set() if seen is None else seen
    path = folder / rel
    if path in seen:
        return
    seen.add(path)
    for name in INCLUDES.findall(path.read_text(encoding="utf-8-sig")):
        origin = (repo / rel).parent.joinpath(name).resolve()
        if origin.is_relative_to(repo / "include") and origin.is_file():
            target = origin.relative_to(repo)
            dest = folder / target
            if not dest.exists():
                put(dest, origin.read_bytes())
            relative_headers(repo, folder, target, seen)


def prepare(repo, job, *, delivered=False):
    """Publish a trusted input manifest before the runner starts. Agents edit scratch only."""
    import adopt
    import classdb
    import consolidate_class as cc
    import daodb
    import hierarchy

    state, folder = paths(repo, job)
    prior = read(state / "plan.json")
    if prior:
        upgrade_legacy_best(repo, prior)
    kind, target = job.split(":", 1)
    header_job = job.startswith("adopt:include/")
    heads = {}
    if kind == "adopt" and not delivered:
        done = verified(repo)
        defined = {c for c, _ in classdb.scan(repo / target)[0]}
        cls = next(
            (
                c
                for c, r in done.items()
                if r["header" if header_job else "source"] == target
            ),
            None,
        )
        heads = {
            c: r["header"]
            for c, r in done.items()
            if c in defined and c != cls and r["header"] != target
        }
        if not heads:
            raise ValueError("file has no remaining stand-ins with verified headers")
        if prior and prior["heads"] != heads:
            prior = None
        if prior and not header_job and "edit_bases" not in prior:
            import class_edits

            prior["edit_bases"] = class_edits.capture(repo, [*heads, cls], done)
            atomic_json(state / "plan.json", prior)
    if prior and (
        delivered
        or all(
            (repo / p).is_file() and digest((repo / p).read_bytes()) == h
            for p, h in prior["hashes"].items()
        )
    ):
        if (folder / "packet.md").is_file() or (state / "packet-base.md").is_file():
            if delivered and prior.get("retry_seed"):
                seed_best(repo, prior, folder)
            continue_from_best(repo, prior, folder)
            if all((folder / p).is_file() for p in outputs(prior)):
                if prior.get("edit_bases"):
                    import class_edits

                    bases = prior["edit_bases"]
                    if not delivered:
                        classes = [
                            c for c, files in done.items() if files["header"] in bases
                        ]
                        current = class_edits.capture(
                            repo, [*heads, cls, *classes], done
                        )
                        if current != bases:
                            changes = draft_edits(prior, draft(prior, folder))
                            prior["edit_bases"] = current
                            atomic_json(state / "plan.json", prior)
                            class_edits.checkout(
                                folder, current, assigned=prior["source"]
                            )
                            feedback = class_edits.restore(folder, current, changes)
                            if feedback:
                                retry_context(repo, job, feedback)
                    class_edits.checkout(
                        folder, prior["edit_bases"], assigned=prior["source"]
                    )
                for rel in outputs(prior):
                    relative_headers(repo, folder, rel)
                return prior
    folder.mkdir(parents=True, exist_ok=True)
    state.mkdir(parents=True, exist_ok=True)
    if delivered:
        raise ValueError("incomplete delivered source packet")
    details = []
    if kind == "class":
        classes = hierarchy_data(repo)
        family = hierarchy.select(classes, target)
        if any(e["open"] for e in family.values()):
            raise ValueError("class has outstanding work")
        files = sorted({r["file"] for e in family.values() for r in e["matched"]})
        if not files or any(not Path(p).name.startswith("0x") for p in files):
            raise ValueError("expected individual matched function inputs")
        report_dir = repo / "build/consolidate" / target.replace("::", "__")
        rep = read(report_dir / "classcheck.json", {})
        header = Path("include", *target.split("::")).with_suffix(".h").as_posix()
        source = (Path(files[0]).parent / (target.split("::")[-1] + ".cpp")).as_posix()
        if (
            sorted(rep.get("inputs", [])) == files
            and rep.get("source") == source
            and rep.get("header") == header
            and all((report_dir / p).is_file() for p in (source, header))
        ):
            for rel in (source, header):
                put(folder / rel, (report_dir / rel).read_bytes())
        else:
            source_path, header_path, _, _, variants = cc.generate(
                target, family, folder
            )
            source, header = source_path.as_posix(), header_path.as_posix()
            import classcheck

            rep = classcheck.verify(folder / source, target, classes)
            rep["declaration_variants"] = variants
        details.extend(
            [
                json.dumps(family, indent=2),
                json.dumps({c: daodb.structs().get(c, []) for c in family}),
                json.dumps(
                    {
                        k: rep[k]
                        for k in (
                            "diagnostic",
                            "declaration_variants",
                            "size",
                            "compile",
                            "vftables",
                            "rtti",
                        )
                        if k in rep
                    }
                ),
            ]
        )
        cls = target
    elif header_job:
        import adopt_headers

        source, files, header = target, [target], None
        original = (repo / target).read_bytes()
        put(folder / source, adopt_headers.initial(original, heads).encode())
        details.extend(
            rel + "\n" + (repo / rel).read_text(encoding="utf-8-sig")
            for rel in sorted(set(heads.values()))
        )
        last = next(
            (
                r
                for r in reversed(list(records(repo / adopt_headers.LOG)))
                if r["file"] == target
            ),
            {},
        )
        if last.get("error"):
            details.append("Mechanical pass: " + last["error"])
    else:
        source, files, header = target, [target], None
        text = (repo / source).read_text(encoding="utf-8-sig")
        for rel in heads.values():
            text = adopt.insert_include(
                text, Path(rel).relative_to("include").as_posix()
            )
            details.append(rel + "\n" + (repo / rel).read_text(encoding="utf-8-sig"))
        put(folder / source, text.encode())
        relative_headers(repo, folder, source)
        details.append(adopt.compile_errors(folder / source)[1])
    originals = {p: (repo / p).read_bytes() for p in files}
    expected = sorted(a for data in originals.values() for a in annotations(data))
    if (not header_job and not expected) or len(expected) != len(set(expected)):
        raise ValueError("invalid input annotation set")
    if kind == "class" and expected != sorted(
        int(r["address"], 16) for e in family.values() for r in e["matched"]
    ):
        raise ValueError("hierarchy and input annotations disagree")
    plan = dict(
        job=job,
        source=source,
        header=header,
        cls=cls,
        heads=heads,
        expected=expected,
        hashes={p: digest(data) for p, data in originals.items()},
        text_hashes={
            p: digest(data.replace(b"\r\n", b"\n")) for p, data in originals.items()
        },
    )
    if header_job:
        plan["owner"] = done.get(cls)
    elif kind == "adopt":
        import class_edits

        plan["edit_bases"] = class_edits.capture(repo, [*heads, cls], done)
        class_edits.checkout(folder, plan["edit_bases"], assigned=source)
    for p in outputs(plan):
        relative_headers(repo, folder, p)
    details.extend(
        "Original " + p + "\n" + data.decode("utf-8-sig")
        for p, data in originals.items()
    )
    details.insert(
        0,
        "Edit only "
        + ", ".join((folder / p).relative_to(repo).as_posix() for p in writable(plan)),
    )
    put(folder / "packet.md", ("\n\n".join([job, *details]) + "\n").encode())
    put(state / "packet-base.md", (folder / "packet.md").read_bytes())
    atomic_json(state / "plan.json", plan)
    continue_from_best(repo, plan, folder)
    return plan


def retry_context(repo, job, hint):
    _, folder = paths(repo, job)
    packet = folder / "packet.md"
    original = packet.read_text(encoding="utf-8")
    if hint in original:
        return
    put(packet, (original + "\n## Coordinator feedback\n" + hint + "\n").encode())


def outputs(plan):
    return [p for p in (plan["source"], plan["header"]) if p]


def writable(plan):
    return list(dict.fromkeys([*outputs(plan), *plan.get("edit_bases", {})]))


def checker(plan):
    if plan["source"].startswith("include/"):
        return "source_check.py"
    return "classcheck.py" if plan["cls"] else "daocheck.py"


def check_args(plan, src):
    args = [str(src), "--json"]
    if plan["cls"]:
        args.extend(["--class-name", plan["cls"]])
    return args


def assignment(repo, job, budget):
    state, folder = paths(repo, job)
    plan = read(state / "plan.json")
    workspace = folder.relative_to(repo).as_posix()
    command = subprocess.list2cmdline(["python", "tools/source_check.py", job])
    instructions = (
        repo / "dev" / ("CONSOLIDATE.md" if plan["header"] else "ADOPT.md")
    ).read_text(encoding="utf-8")
    prompt = (
        instructions
        + "\nAssigned job "
        + job
        + ". Budget "
        + str(budget)
        + " checks. Read "
        + workspace
        + "/packet.md. Run from the repository root: "
        + command
        + "\nEdit only "
        + ", ".join(workspace + "/" + p for p in writable(plan))
        + "."
    )
    if job.startswith("adopt:src/"):
        prompt += " You may also request other verified classes in class-files.txt as described in ADOPT.md."
    return plan, workspace, command, prompt


def verdict(job, text):
    result = re.search(
        r"^RESULT " + re.escape(job) + r" (VERIFIED|GIVEUP)\b(?:[ \t]+(\d+)\b)?",
        text,
        re.M,
    )
    if result:
        return dict(
            result="match" if result[1] == "VERIFIED" else "giveup",
            checks=int(result[2] or 0),
        )


class RejectedCheck(ValueError):
    def __init__(self, checker_name, report):
        super().__init__(checker_name + " rejected candidate: " + draft_summary(report))
        self.report = report


def verify(repo, plan, folder):
    import classdb

    src = folder / plan["source"]
    if plan["source"].startswith("include/"):
        report, rc = check_draft(repo, plan, folder)
        if rc:
            raise RejectedCheck(checker(plan), report)
        return report
    if annotations(src.read_bytes()) != plan["expected"]:
        raise ValueError("candidate changed the assigned annotation set")
    text = src.read_text(encoding="utf-8-sig")
    includes = INCLUDES.findall(text)
    if plan["header"] and not any(
        (src.parent / h).resolve() == (folder / plan["header"]).resolve()
        for h in includes
    ):
        raise ValueError("class source must include its candidate header")
    if plan["heads"]:
        declared = {c for c, _ in classdb.scan(src)[0]}
        for c, rel in plan["heads"].items():
            if c in declared or not any(
                h == Path(rel).relative_to("include").as_posix()
                or (repo / plan["source"]).parent.joinpath(h).resolve() == repo / rel
                for h in includes
            ):
                raise ValueError("missing header adoption for " + c)
    report, rc = check_draft(repo, plan, folder)
    result = check_result(report)
    ok = (
        isinstance(result, dict)
        and result.get("verified")
        and result.get("class_name") == plan["cls"]
        if plan["cls"]
        else isinstance(result, list)
        and all(row["match"] for row in result)
        and sorted(int(row["address"], 16) for row in result) == plan["expected"]
    )
    if rc or not ok:
        raise RejectedCheck(checker(plan), report)
    return result


@contextmanager
def filing_lock(repo):
    root = repo / "build/consolidate"
    root.mkdir(parents=True, exist_ok=True)
    lock = FileLock(root / "filing.lock")
    while not lock.acquire():
        time.sleep(0.1)
    try:
        yield
    finally:
        lock.close()


def install_class(repo, plan, data):
    import consolidate_class as cc
    import hierarchy

    family = hierarchy.select(hierarchy_data(repo), plan["cls"])
    members = [r for e in family.values() for r in e["matched"]]
    if (
        any(e["open"] for e in family.values())
        or sorted(int(r["address"], 16) for r in members) != plan["expected"]
        or {r["file"] for r in members} != set(plan["hashes"])
    ):
        raise ValueError("class membership changed since dispatch")
    for attempt in range(3):
        try:
            cc.stage(
                [Path(p) for p in plan["hashes"]],
                {Path(p): b for p, b in data.items()},
                {Path(p): h for p, h in plan["hashes"].items()},
            )
            return
        except subprocess.CalledProcessError as exc:
            diagnostic = exc.stderr.decode(errors="replace")
            if "index.lock" not in diagnostic or attempt == 2:
                raise ValueError(
                    "Git could not install class: " + diagnostic[:600]
                ) from exc
            time.sleep(1 + attempt)


def attempts_dir(repo, job):
    return repo / "build/consolidate/attempts" / work_id.filename(job)


def check_draft(repo, plan, folder):
    """Preserve the entire checker response, including diagnostics around daocheck's JSON."""
    if plan["source"].startswith("include/"):
        import adopt_headers

        return adopt_headers.check_draft(repo, plan, folder)
    cmd = [
        sys.executable,
        str(repo / "tools" / checker(plan)),
        *check_args(plan, folder / plan["source"]),
    ]
    try:
        import class_edits

        class_edits.mirror(repo, folder)
        run = subprocess.run(
            cmd,
            cwd=repo,
            env=class_edits.environment(folder),
            capture_output=True,
            text=True,
            errors="replace",
            timeout=1800,
            check=False,
        )
    except (OSError, subprocess.TimeoutExpired) as exc:
        return {
            "error": str(exc),
            "stdout": as_text(getattr(exc, "stdout", "")),
            "stderr": as_text(getattr(exc, "stderr", "")),
        }, 2
    run.stdout, run.stderr = jsonlog.scrub(run.stdout), jsonlog.scrub(run.stderr)
    try:
        report = json.loads(run.stdout)
        if not run.stderr:
            return report, run.returncode
    except ValueError:
        report = None
        start = re.search(r"(?m)^\[", run.stdout)
        if start:
            try:
                report = json.loads(run.stdout[start.start() :])
            except ValueError:
                pass
    return dict(
        output=report, stdout=run.stdout, stderr=run.stderr, returncode=run.returncode
    ), run.returncode


def as_text(value):
    return value.decode(errors="replace") if isinstance(value, bytes) else value or ""


def check_result(report):
    return report.get("output", report) if isinstance(report, dict) else report


def draft_score(report):
    """Lexicographic ranking. A missing comparison must never look like a zero-score match."""
    result = check_result(report)
    if isinstance(result, dict) and "header_verified" in result:
        return (1, int(result["header_verified"]))
    if isinstance(result, list) and result:
        return (1, -sum(r["score"] for r in result))
    if not isinstance(result, dict) or "functions" not in result:
        return (0,)
    if result.get("compile", {}).get("status") == "fail":
        return (0, 1)
    f = result["functions"]
    rank = [1, f["matched"]]
    for key in ("vftables", "rtti", "size"):
        section = result.get(key, {})
        rank.append({"pass": 2, "unverified": 1}.get(section.get("status"), 0))
        entries = (
            section.get("tables", [])
            if key != "size"
            else section.get("classes", {}).values()
        )
        rank.append(sum(item.get("status") == "pass" for item in entries))
        if key == "vftables":
            rank.append(
                sum(
                    s["status"] == "pass"
                    for t in entries
                    for s in t.get("slot_checks", [])
                )
            )
    rows = f.get("results", [])
    return (*rank, len(rows), -sum(r["score"] for r in rows))


def draft_summary(report, expected=()):
    result = check_result(report)
    parts = []
    if isinstance(result, dict) and "header_verified" in result:
        return result.get("diagnostic") or "header verified"
    if isinstance(result, list):
        rows = result
        parts.append(
            "%d/%d functions match" % (sum(r["match"] for r in rows), len(rows))
        )
    elif isinstance(result, dict) and "functions" in result:
        f = result["functions"]
        parts.append("functions %d/%d matched" % (f["matched"], f["total"]))
        rows = f.get("results", [])
        parts.extend(f.get("owner_errors", [])[:2])
    else:
        diagnostic = (
            (result or {}).get("diagnostic")
            or (report or {}).get("error")
            or " ".join((report or {}).get(k, "") for k in ("stdout", "stderr")).strip()
        )
        return " ".join((diagnostic or "no check result").split())[:300]
    missing = sorted(set(expected) - {int(r["address"], 16) for r in rows})
    if missing:
        parts.append(
            "no comparison for " + ", ".join("0x%08X" % a for a in missing[:6])
        )
    parts.extend(
        "%s score %s (%s differing bytes)"
        % (r["address"], r["score"], r.get("byte_diffs", "?"))
        for r in [r for r in rows if not r["match"]][:6]
    )
    if isinstance(result, dict):
        if result.get("diagnostic"):
            parts.append(" ".join(result["diagnostic"].split())[:180])
        for key in ("vftables", "rtti", "size"):
            section = result.get(key, {})
            issues = [
                cls + " " + item["reason"]
                for cls, item in section.get("classes", {}).items()
                if item.get("status") != "pass" and item.get("reason")
            ]
            for table in section.get("tables", []):
                label = (
                    table.get("address")
                    or table.get("symbol")
                    or table.get("class_name", "")
                )
                slots = [
                    s for s in table.get("slot_checks", []) if s["status"] != "pass"
                ]
                issues.extend(
                    "%s slot %s %s: %s" % (label, s["slot"], s["status"], s["reason"])
                    for s in slots[:3]
                )
                if not slots and table["status"] != "pass":
                    issues.append(label + " " + table["reason"])
            if section.get("status") != "pass" or issues:
                parts.append(
                    "%s %s: %s"
                    % (
                        key,
                        section.get("status", "?"),
                        ", ".join(issues or [section.get("reason", "")])[:240],
                    )
                )
    return " ".join("; ".join(parts).split())


def candidate(plan, folder):
    return {
        p: (folder / p).read_bytes() for p in outputs(plan) if (folder / p).is_file()
    }


def draft(plan, folder):
    data = candidate(plan, folder)
    for rel, base in plan.get("edit_bases", {}).items():
        if rel not in data and (folder / rel).is_file():
            content = (folder / rel).read_bytes()
            if content != base.encode():
                data[rel] = content
    return data


def draft_edits(plan, data):
    return {
        rel: dict(
            base=base, base_hash=digest(base.encode()), edited=data[rel].decode("utf-8")
        )
        for rel, base in plan.get("edit_bases", {}).items()
        if rel in data and data[rel] != base.encode()
    }


def candidate_rank(plan, data, report):
    if not set(outputs(plan)) <= set(data) <= set(writable(plan)):
        return (-1,)
    if annotations(data[plan["source"]]) != plan["expected"]:
        return (0,)
    result = check_result(report)
    if (
        isinstance(result, list)
        and sorted(int(r["address"], 16) for r in result) != plan["expected"]
    ):
        return (1,)
    return (2, *draft_score(report))


def active_checks(repo, job, event):
    _, folder = paths(repo, job)
    return folder / ".checks" / digest(event.encode())[:16]


def tracked_check(repo, job):
    state, folder = paths(repo, job)
    plan = read(state / "plan.json")
    event = read(state / "active-attempt.json")
    if job.startswith("adopt:src/"):
        import class_edits

        bases = plan.get("edit_bases", {})
        try:
            added = class_edits.checkout_requested(repo, folder, bases)
        except ValueError as exc:
            print(str(exc))
            return 2
        if added:
            plan["edit_bases"] = bases | added
            atomic_json(state / "plan.json", plan)
            print("Checked out " + ", ".join(sorted(added)), file=sys.stderr)
    data = draft(plan, folder)
    report, rc = check_draft(repo, plan, folder)
    if event and data == draft(plan, folder):
        checks = active_checks(repo, job, event)
        checks.mkdir(parents=True, exist_ok=True)
        snapshot = Path(tempfile.mkdtemp(prefix=str(time.time_ns()) + "-", dir=checks))
        for label in ("source", "header"):
            if plan[label] in data:
                put(snapshot / label, data[plan[label]])
        for rel in data.keys() - outputs(plan):
            put(snapshot / rel, data[rel])
        atomic_json(
            snapshot / "check.json", report
        )  # publish the complete source/header pair
    print(json.dumps(report, indent=2))
    return rc


def evaluate_failure(
    repo, plan, data, folder, event, returned_checks, filing_report=None, checks=None
):
    if returned_checks is not None:
        return (data, *returned_checks)
    best = last_files = last_report = None
    best_rank = (-2,)
    if folder is not None:
        for path in sorted(
            active_checks(repo, plan["job"], event).glob("*/check.json")
        ):
            files = {
                plan[label]: (path.parent / label).read_bytes()
                for label in ("source", "header")
                if plan[label] and (path.parent / label).is_file()
            }
            files.update(
                {
                    rel: (path.parent / rel).read_bytes()
                    for rel in plan.get("edit_bases", {})
                    if (path.parent / rel).is_file()
                }
            )
            last_files, last_report = files, read(path)
            rank = candidate_rank(plan, files, last_report)
            if rank > best_rank:
                best, best_rank = (files, last_report), rank
    if filing_report is not None:
        final = filing_report
    elif last_files == data:
        final = last_report
    elif folder is not None:
        final, _ = check_draft(repo, plan, folder)
    else:
        # Older VM workers sent only the candidate. Judge those bytes in isolation.
        with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
            clean = Path(tmp)
            for p, content in data.items():
                put(clean / p, content)
            try:
                for p in data:
                    relative_headers(repo, clean, p)
                if checks is None:
                    final, _ = check_draft(repo, plan, clean)
                else:
                    final, _ = checks.run(
                        repo,
                        clean,
                        ("draft", plan),
                        lambda: check_draft(repo, plan, clean),
                    )
            except (OSError, ValueError) as exc:
                final = {"error": str(exc)}
    if candidate_rank(plan, data, final) > best_rank:
        best = (data, final)
    return (*best, final, last_report if last_report != final else None)


def plan_key(plan):
    # A previously adopted source can come back for a different set of headers.
    identity = {k: plan[k] for k in ("source", "header", "heads", "expected")}
    identity["inputs"] = plan.get("text_hashes", plan["hashes"])
    return digest(json.dumps(identity, sort_keys=True).encode())


def best_for(base, plan):
    best = read(base / "best.json")
    if best and best.get("plan") == plan_key(plan):
        return best


def upgrade_legacy_best(repo, plan):
    # Tie the old-format winner to its existing manifest before a new adoption can replace it.
    base = attempts_dir(repo, plan["job"])
    best = read(base / "best.json")
    if not best or "plan" in best:
        return
    with filing_lock(repo):
        best = read(base / "best.json")
        if best and "plan" not in best:
            name = "attempt-%02d" % best["attempt"]
            report = read(base / name / "check.json", {})
            data = candidate(plan, base / name)
            if set(data) == set(outputs(plan)):
                atomic_json(
                    base / "best.json",
                    dict(
                        best,
                        plan=plan_key(plan),
                        folder=name,
                        rank=candidate_rank(plan, data, report),
                        summary=draft_summary(report, plan["expected"]),
                    ),
                )


def keep_failure(repo, plan, data, report, last, agent_last, rec):
    """Immutable event folders. Publish best.json only after both files and both checks exist."""
    base = attempts_dir(repo, plan["job"])
    base.mkdir(parents=True, exist_ok=True)
    previous = [p for p in base.glob("attempt-*") if p.name[8:].isdigit()]
    existing = next(
        (
            p / "attempt.json"
            for p in previous
            if read(p / "attempt.json", {}).get("event") == rec["event"]
        ),
        None,
    )
    n = max((int(p.name[8:]) for p in previous), default=0) + 1
    att = existing.parent if existing else base / ("attempt-%02d" % n)
    if existing:
        info = read(existing)
    else:
        with tempfile.TemporaryDirectory(dir=base) as tmp:
            staging = Path(tmp) / "attempt"
            staging.mkdir()
            for p, content in data.items():
                put(staging / p, content)
            edits = draft_edits(plan, data)
            if edits:
                atomic_json(staging / "class-edits.json", edits)
            atomic_json(staging / "check.json", report)
            atomic_json(staging / (Path(checker(plan)).stem + ".json"), last)
            if agent_last is not None:
                atomic_json(staging / "agent-last.json", agent_last)
            put(staging / "notes.md", jsonlog.scrub(rec["notes"]).encode())
            info = dict(
                attempt=n,
                event=rec["event"],
                when=rec["when"],
                model=rec["model"],
                result=rec["result"],
                checks=rec["checks"],
                rank=candidate_rank(plan, data, report),
                summary=draft_summary(report, plan["expected"]),
                plan=plan_key(plan),
                folder=att.name,
            )
            atomic_json(staging / "attempt.json", info)
            shared_file(os.replace, staging, att)
    best = best_for(base, plan)
    if info["rank"][0] >= 0 and (not best or tuple(info["rank"]) > tuple(best["rank"])):
        atomic_json(base / "best.json", info)
    return info["attempt"]


def seed_best(repo, plan, folder):
    """A VM tier can regress from a draft delivered by its coordinator."""
    base = attempts_dir(repo, plan["job"])
    if not (base / "best.json").exists():
        info, report = plan["retry_seed"]
        for p, content in draft(plan, folder).items():
            put(base / "seed" / p, content)
        atomic_json(base / "seed/check.json", report)
        atomic_json(base / "best.json", dict(info, folder="seed"))


def triage_details(repo, job):
    base = attempts_dir(repo, job)
    plan = read(paths(repo, job)[0] / "plan.json")
    best = read(base / "best.json")
    if best and "plan" not in best:
        report = read(base / ("attempt-%02d" % best["attempt"]) / "check.json")
        if report:
            best = dict(
                best, summary=draft_summary(report, plan["expected"] if plan else [])
            )
    elif best and plan and best["plan"] != plan_key(plan):
        best = None
    return dict(
        attempts_dir=base.relative_to(repo).as_posix(),
        best_result=best["summary"] if best else "no complete candidate",
    )


def continue_from_best(repo, plan, folder):
    base = attempts_dir(repo, plan["job"])
    best = best_for(base, plan)
    state, _ = paths(repo, plan["job"])
    packet = folder / "packet.md"
    baseline = state / "packet-base.md"
    if not baseline.exists():
        # Delivered packets already contain the coordinator's history. An existing local packet
        # from the older archiver may also contain its last, truncated continuation.
        text = packet.read_text(encoding="utf-8")
        if not plan.get("retry_seed") and (base / "notes.md").is_file():
            text = text.split("\n## Earlier attempts\n", 1)[0]
        put(baseline, text.encode())
    original = baseline.read_text(encoding="utf-8")
    notes = []
    if plan.get("retry_seed"):
        original, _, inherited = original.partition("\n## Earlier attempts\n")
        seed = plan["retry_seed"][0]
        inherited = inherited.removeprefix(
            "Starting from attempt %s. %s\n" % (seed["attempt"], seed["summary"])
        )
        if inherited:
            notes.append(inherited.rstrip("\n"))
    if (base / "notes.md").is_file():  # earlier archive format
        notes.append((base / "notes.md").read_text(encoding="utf-8"))
    # Work predating the archive has only the journal's notes. Keep whatever survived.
    for row in records(repo / "build/consolidate/work.jsonl"):
        if (
            row.get("address") == plan["job"]
            and not row.get("archive_attempt")
            and row.get("notes")
        ):
            if not any(row["notes"] in note for note in notes):
                notes.append(row["notes"])
    for path in sorted(
        base.glob("attempt-*/notes.md"), key=lambda p: int(p.parent.name[8:])
    ):
        info = read(path.parent / "attempt.json")
        if info:
            notes.append(
                "Attempt %s (%s, %s)\n%s"
                % (
                    info["attempt"],
                    info["model"],
                    info["result"],
                    path.read_text(encoding="utf-8"),
                )
            )
    if notes:
        original += "\n## Earlier attempts\n"
    if best:
        saved = base / best.get("folder", "best")
        data = draft(plan, saved)
        if set(outputs(plan)) <= data.keys():
            for p, content in plan.get("edit_bases", {}).items():
                if p not in data:
                    put(folder / p, content.encode())
            for p, content in data.items():
                put(folder / p, content)
            changes = read(saved / "class-edits.json", {})
            if changes:
                import class_edits

                original += class_edits.restore(
                    folder, plan.get("edit_bases", {}), changes
                )
            original += "Starting from attempt %s. %s\n" % (
                best["attempt"],
                best["summary"],
            )
    put(packet, (original + "\n\n".join(notes) + "\n").encode())


class ReturnChecks:
    """Per-event, in-memory local compiler receipts. The filing pass reconstructs the checker inputs."""

    def __init__(self):
        self.results = {}

    def run(self, repo, folder, spec, check, *, source=None, include_root=None):
        import class_edits

        # Compare the actual overlay bytes on both passes. For a single unit, MSVC's include trace
        # lets unrelated class installations proceed without invalidating its expensive compile.
        def stamp(paths):
            return tuple(
                (repo / p).stat().st_mtime_ns if (repo / p).is_file() else None
                for p in paths
            )

        journals = (
            "build/consolidate/log.jsonl",
            class_edits.LOG,
            "build/consolidate/adopt-headers.jsonl",
        )
        tables = (
            "build/out/hierarchy.json",
            "build/symbols.json",
            "tools/daocheck.py",
            "tools/classcheck.py",
            "tools/class_generated.py",
            "tools/class_size.py",
            "tools/coff.py",
            "tools/daodb.py",
        )

        def signature():
            if source is not None:
                import include_map

                try:
                    paths, _ = include_map.compiler_includes(repo, source, include_root)
                except (ValueError, OSError, subprocess.SubprocessError):
                    return None  # An incomplete dependency trace requires another check at filing.
                inputs = []
                for p in sorted(map(Path, paths)):
                    if p.is_relative_to(folder):
                        inputs.append(
                            (p.relative_to(folder).as_posix(), digest(p.read_bytes()))
                        )
                    elif p.is_relative_to(repo / "include") or p.is_relative_to(
                        repo / "src"
                    ):
                        inputs.append((str(p), digest(p.read_bytes())))
                    else:
                        stat = p.stat()
                        inputs.append((str(p), stat.st_mtime_ns, stat.st_size))
                return (digest(source.read_bytes()), tuple(inputs), stamp(tables))
            files = tuple(
                sorted(
                    (p.relative_to(folder).as_posix(), digest(p.read_bytes()))
                    for p in folder.rglob("*")
                    if p.is_file()
                )
            )
            return files, stamp(journals + tables)

        generation = stamp(journals + tables)
        inputs = signature()
        key = (json.dumps(spec, sort_keys=True), inputs)
        if inputs is not None and key in self.results:
            result = self.results[key]
        else:
            try:
                result = check()
            except ValueError as exc:
                result = exc
            if inputs is not None and (
                generation == stamp(journals + tables) or inputs == signature()
            ):
                self.results[key] = result
        if isinstance(result, ValueError):
            raise result
        return result


def verify_outputs(repo, plan, data, edits, batch, checks, verification=None):
    import class_edits

    with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
        clean = Path(tmp)
        if edits and batch:
            class_edits.checkout(clean, plan["edit_bases"])
            for rel, edit in edits.items():
                put(clean / rel, edit["edited"].encode())
        for rel, content in data.items():
            put(clean / rel, content)
        for rel in data:
            relative_headers(repo, clean, rel)
        if verification is not None:
            src = plan["source"]
            affected = class_edits.dependents(repo, data, data)

            def check(trace):
                if affected - {src}:
                    class_edits.stage_units(repo, clean, units, data)
                result = verify(repo, plan, clean)
                if trace is not None:
                    trace.add(repo, clean, src)
                # Class creation normally introduces a new header with only its own source.
                # Any other consumer needs a proof from its own checker.
                for rel in sorted(affected - {src}):
                    class_edits.verify_unit(
                        repo,
                        clean,
                        rel,
                        annotations((clean / rel).read_bytes()),
                        owners.get(rel),
                    )
                    if trace is not None:
                        trace.add(repo, clean, rel)
                return result

            owners = (
                {v["source"]: c for c, v in verified(repo).items()}
                if affected - {src}
                else {}
            )
            units = {rel: owners.get(rel) for rel in affected}
            units[src] = plan["cls"]
            return verification.run(repo, plan, data, units, affected, check)
        return (
            checks.run(
                repo,
                clean,
                plan,
                lambda: verify(repo, plan, clean),
                source=clean / plan["source"],
                include_root=clean / "include"
                if (clean / "include").is_dir()
                else None,
            )
            if checks is not None
            else verify(repo, plan, clean)
        )


def finish(
    repo,
    row,
    event,
    *,
    batch=False,
    returned=None,
    returned_checks=None,
    returned_edits=None,
    dispatch_hashes=None,
    checks=None,
    preview=False,
    verification=None,
):
    """Serialize local/collected filings. Journal intent so replay after installation is idempotent."""
    job = row["address"]
    state, folder = paths(repo, job)
    plan = read(state / "plan.json")
    root = repo / "build/consolidate"
    root.mkdir(parents=True, exist_ok=True)
    if plan:
        if not preview:
            upgrade_legacy_best(repo, plan)
        if job.startswith("adopt:src/") and returned_edits and dispatch_hashes:
            import class_edits

            bases = class_edits.returned_bases(
                plan.get("edit_bases", {}), returned_edits, dispatch_hashes
            )
            if bases != plan.get("edit_bases", {}):
                plan = dict(plan, edit_bases=bases)
                if not preview:
                    atomic_json(state / "plan.json", plan)
    import class_edits

    def proposed_edits():
        edits = returned_edits or {}
        if plan and plan.get("edit_bases"):
            local = draft(plan, folder) if returned is None else returned
            edits = draft_edits(plan, local) | edits
        return edits

    if preview:
        edits = proposed_edits()
        if row["result"] == "match" and plan and set(returned) == set(outputs(plan)):
            if job.startswith("adopt:include/"):
                import adopt_headers

                if not edits:
                    adopt_headers.file_job(
                        repo,
                        plan,
                        returned[plan["source"]],
                        event,
                        checks=checks,
                        preview=True,
                    )
            elif edits:
                class_edits.review(
                    repo,
                    job,
                    event,
                    plan["source"],
                    returned[plan["source"]],
                    edits,
                    plan.get("edit_bases", {}),
                    plan["expected"],
                    plan=plan,
                    checks=checks,
                    preview=True,
                )
            else:
                verify_outputs(repo, plan, returned, edits, False, checks)
        elif plan and row["result"] != "match" and returned_checks is None:
            data = dict(returned)
            for rel, edit in edits.items():
                if rel in plan.get("edit_bases", {}):
                    data.setdefault(rel, edit["edited"].encode())
            evaluate_failure(repo, plan, data, None, event, None, checks=checks)
        return
    failure = None
    if plan and row.get("result") != "match":
        data = dict(returned) if returned is not None else draft(plan, folder)
        if returned is not None:
            for rel, edit in (returned_edits or {}).items():
                if rel in plan.get("edit_bases", {}):
                    data.setdefault(rel, edit["edited"].encode())
        failure = evaluate_failure(
            repo,
            plan,
            data,
            folder if returned is None else None,
            event,
            returned_checks,
            checks=checks,
        )
    with filing_lock(repo):
        journal = repo / "build/attempts.jsonl" if batch else root / "work.jsonl"
        old = next((r for r in records(journal) if r.get("event") == event), None)
        if old:
            row.update(result=old["result"], report=old["notes"])
            return
        rec = dict(
            address=job,
            event=event,
            model=row["model"],
            checks=row.get("checks") or 0,
            when=row["when"],
            layer=row.get("layer", 0),
            result=row["result"],
            notes=row.get("report", ""),
        )
        if returned is not None:
            rec["vm_event"] = event
        edits = proposed_edits()
        header_job = job.startswith("adopt:include/")
        if edits and not header_job:
            rec["class_proposal"] = class_edits.archive(repo, edits)
        filing_report = None
        if rec["result"] == "match":
            installed = False
            try:
                data = (
                    returned
                    if returned is not None
                    else {p: (folder / p).read_bytes() for p in outputs(plan)}
                )
                if set(data) != set(outputs(plan)):
                    raise ValueError("incomplete candidate")
                intent = state / (
                    "filing-" + hashlib.sha256(event.encode()).hexdigest() + ".json"
                )

                def installed_digest(content):
                    # git apply --index writes checkout line endings. Adoption installs the original bytes.
                    return digest(
                        content.replace(b"\r\n", b"\n") if plan["header"] else content
                    )

                hashes = {p: installed_digest(v) for p, v in data.items()}
                replay = (
                    not batch
                    and read(intent) == hashes
                    and all(
                        (repo / p).exists()
                        and installed_digest((repo / p).read_bytes()) == h
                        for p, h in hashes.items()
                    )
                    and (
                        not plan["header"]
                        or all(not (repo / p).exists() for p in plan["hashes"])
                    )
                )
                # Git may choose a different checkout EOL on the VM. The coordinator pins the exact bytes.
                hashes_to_check = plan["text_hashes"] if batch else plan["hashes"]

                def unchanged(rel, expected):
                    if not (repo / rel).is_file():
                        return False
                    data = (repo / rel).read_bytes()
                    return (
                        digest(data.replace(b"\r\n", b"\n") if batch else data)
                        == expected
                    )

                if header_job and edits:
                    raise ValueError("header adoption permits only the assigned header")
                if (
                    (not header_job or batch)
                    and not replay
                    and not edits
                    and not all(unchanged(rel, h) for rel, h in hashes_to_check.items())
                ):
                    raise ValueError("inputs changed since dispatch")
                if batch:
                    import vm_checks

                    verification = vm_checks.Verification(event, recording=True)
                if header_job:
                    import adopt_headers

                    adopt_headers.file_job(
                        repo,
                        plan,
                        data[plan["source"]],
                        event,
                        checks=checks,
                        verification=verification,
                        preview=batch,
                    )
                    installed = not batch
                elif edits:
                    class_edits.review(
                        repo,
                        job,
                        event,
                        plan["source"],
                        data[plan["source"]],
                        edits,
                        plan.get("edit_bases", {}),
                        plan["expected"],
                        plan=plan,
                        checks=checks,
                        verification=verification,
                        preview=batch,
                    )
                else:
                    report = verify_outputs(
                        repo, plan, data, edits, batch, checks, verification
                    )
                if verification is not None:
                    rec.update(verification.journal)
                if batch:
                    rec["vm_verification"] = None
                    if verification.receipt is not None:
                        payload = class_edits.encode(verification.receipt)
                        rec["vm_verification"] = digest(payload)
                        put(
                            state / "receipts" / (rec["vm_verification"] + ".json"),
                            payload,
                        )
                    for p, content in data.items():
                        put(state / "result" / p, content)
                else:
                    if not replay and not edits and not header_job:
                        atomic_json(intent, hashes)
                        if plan["header"]:
                            install_class(repo, plan, data)
                        else:
                            src = repo / plan["source"]
                            if (
                                digest(src.read_bytes())
                                != plan["hashes"][plan["source"]]
                            ):
                                raise ValueError(
                                    "adoption input changed during verification"
                                )
                            put(src, data[plan["source"]])
                    installed = True
                    if plan["header"]:
                        report.update(
                            source=plan["source"],
                            header=plan["header"],
                            inputs=list(plan["hashes"]),
                        )
                        review = root / plan["cls"].replace("::", "__")
                        review.mkdir(exist_ok=True)
                        atomic_json(review / "classcheck.json", report)
                        for p, content in data.items():
                            put(review / p, content)
                        if not any(
                            r.get("event") == event
                            for r in records(root / "agents.jsonl")
                        ):
                            jsonlog.append(
                                root / "agents.jsonl",
                                json.dumps(
                                    dict(
                                        rec,
                                        **{"class": plan["cls"]},
                                        verified=True,
                                        applied=True,
                                    )
                                ),
                            )
                        if not any(
                            r.get("event") == event for r in records(root / "log.jsonl")
                        ):
                            jsonlog.append(
                                root / "log.jsonl",
                                json.dumps(
                                    dict(
                                        event=event,
                                        **{"class": plan["cls"]},
                                        status="replaced",
                                        verified=True,
                                        when=rec["when"],
                                    )
                                ),
                            )
            except (ValueError, OSError, subprocess.SubprocessError) as exc:
                if installed:
                    raise  # retry publishing the receipt after a successful installation
                if isinstance(exc, RejectedCheck):
                    filing_report = exc.report
                rec.update(
                    result="giveup",
                    notes="Verification/filing failed: "
                    + str(exc)
                    + "\n"
                    + rec["notes"],
                )
        if plan and rec["result"] != "match":
            if failure is None:
                data = dict(returned) if returned is not None else draft(plan, folder)
                for rel, edit in edits.items():
                    if rel in plan.get("edit_bases", {}):
                        data.setdefault(rel, edit["edited"].encode())
                failure = evaluate_failure(
                    repo,
                    plan,
                    data,
                    folder if returned is None else None,
                    event,
                    returned_checks,
                    filing_report,
                )
            if plan.get("edit_bases"):
                best_edits = draft_edits(plan, failure[0])
                if best_edits:
                    rec["class_proposal"] = class_edits.archive(repo, best_edits)
                elif batch:
                    rec.pop("class_proposal", None)
            rec["archive_attempt"] = keep_failure(repo, plan, *failure, rec)
        if header_job and not batch and rec["result"] != "match" and plan:
            import adopt_headers

            if not any(r["event"] == event for r in records(repo / adopt_headers.LOG)):
                audit = adopt_headers.receipt(
                    plan["source"], plan["heads"], event, "agent"
                )
                audit["error"] = rec["notes"][:1000]
                adopt_headers.record(repo, audit)
        jsonlog.append(journal, json.dumps(rec))
        row.update(result=rec["result"], report=rec["notes"])
    if returned is None:
        shutil.rmtree(active_checks(repo, job, event), ignore_errors=True)
