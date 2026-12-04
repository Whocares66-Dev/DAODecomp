#!/usr/bin/env python3
"""Finish a claim: on MATCH, file the candidate into src/; otherwise record the give-up for the next agent.

usage: python tools/accept.py <candidate.cpp> --model "Claude Haiku 4.5" --checks 7 [--notes "what decided it"]
       python tools/accept.py <candidate.cpp> --giveup --model ... --checks 12 --notes "what still differs, what you tried"

On MATCH the file goes to src/<Subsystem>/<0xADDR>_<Name>.cpp (one function a file, with its own declarations, so
agents never edit the same file), the claim is released and a line is added to build/attempts.jsonl. A candidate that
does not MATCH is refused unless --giveup is given; then its best code is kept in build/attempts/<addr>.cpp for the next
agent and the claim released.
"""

import argparse
import datetime
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

ANNOT = re.compile(r"//\s*FUNCTION:\s*(0x[0-9a-fA-F]+)")
# headers another agent is changing: class edits to them are refused (one path a line, e.g. include/Foo.h)
LOCKED = Path(
    __import__("os").environ.get(
        "DAO_LOCKED_HEADERS", r"C:\project\DAODecomp\build\out\vm-headers.lf"
    )
)


def locked_headers():
    try:
        return {
            line.strip().replace("\\", "/")
            for line in LOCKED.read_text(encoding="utf-8").splitlines()
            if line.strip()
        }
    except OSError:
        return set()


def main(argv=None, *, provenance=None, changes=None, bases=None):
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("candidate")
    ap.add_argument("--model", required=True)
    ap.add_argument(
        "--checks", type=int, default=0, help="how many times you ran daocheck"
    )
    ap.add_argument("--notes", default="")
    ap.add_argument("--giveup", action="store_true")
    ap.add_argument(
        "--result",
        help='a JSON file {"giveup": bool, "checks": N, "notes": "..."} in place of those '
        "options (for agents allowed only one fixed command line)",
    )
    ap.add_argument("--class-result", type=Path, help=argparse.SUPPRESS)
    a = ap.parse_args(argv)
    if a.result:
        import json as _json

        r = _json.loads(open(a.result, encoding="utf-8").read())
        a.giveup = bool(r.get("giveup", a.giveup))
        a.checks = int(r.get("checks", a.checks) or 0)
        a.notes = str(r.get("notes", a.notes) or "")
    src = Path(a.candidate).resolve()
    content = src.read_bytes()
    addrs = [
        int(m.group(1), 16)
        for m in ANNOT.finditer(content.decode("utf-8-sig", errors="replace"))
    ]
    if len(addrs) != 1:
        print(
            "the candidate must annotate exactly one function (it has %d)" % len(addrs)
        )
        return 2
    addr = addrs[0]
    import class_edits
    import source_jobs

    repo = daodb.REPO
    job = "0x%08X" % addr
    if (
        src.parent.parent == repo / "scratch"
        and re.fullmatch(r"0x[0-9a-fA-F]{8}", src.parent.name)
        and src.parent.name.upper() != job.upper()
    ):
        print("Candidate annotation disagrees with its assigned scratch directory.")
        return 2
    state = repo / "build/work-packets" / job
    batch = (state / "delivered-bases.json").is_file() and not provenance
    if a.class_result:
        if a.class_result.resolve().parent != repo / "build/vm-returns" / job:
            raise ValueError("expected a coordinator VM return for " + job)
        payload = json.loads(a.class_result.read_bytes())
        changes, bases = payload["changes"], payload["bases"]
    if changes is None and src.parent == (repo / "scratch" / job).resolve():
        bases = class_edits.read(state / "class-bases.json", {})
        changes = class_edits.proposal(src.parent, bases)
        if src.name == "best.cpp":
            changes = class_edits.best_changes(src, changes)
    if src.parent == repo / "build/attempts":
        saved = class_edits.saved_attempt(repo, src)
        if saved:
            changes = saved["changes"]
            bases = {rel: change["base"] for rel, change in changes.items()}
    locked = locked_headers()
    touched = sorted(rel for rel in (changes or {}) if rel.replace("\\", "/") in locked)
    if touched:
        print(
            "not filed: the class edit changes %s, which another agent is changing now (%s); report what the "
            "header lacks instead" % (", ".join(touched), LOCKED)
        )
        return 1
    # Most jobs have no class proposal. Compile these concurrently and retry under the
    # filing lock only if a concurrent class-edit transaction crossed their comparison.
    stamp = class_edits.generation(repo)
    early = compare(src, addr) if not changes and not bases else None
    with source_jobs.filing_lock(repo):
        if stamp != class_edits.generation(repo):
            early = None
        return file_candidate(
            a, src, content, addr, provenance, changes or {}, bases or {}, batch, early
        )


def standins(text, repo=None):
    """Classes the candidate defines that are the program's shared classes, which AGENTS.md forbids copying (headers,
    never stand-ins): one include/ defines, one the address library names as the owner of functions, one with RTTI in
    the exe (a class the program shares), or anything defined inside namespace std. A class local to the file that none
    of these knows (a functor, a helper in the original's own .cpp) is allowed, and so are structs inside a function."""
    import header_spans

    shared = _CACHE.get("shared")
    if shared is None:
        repo = repo or daodb.REPO
        shared = set()
        for p in (repo / "include").rglob("*.h"):
            shared.update(
                n
                for n, _, _ in header_spans.class_spans(
                    p.read_text(encoding="utf-8", errors="replace")
                )
            )
        for t in daodb.table().values():
            n = t.get("name") or ""
            if t.get("kind") == "function" and "::" in n:
                shared.add(
                    daodb.strip_templates(re.sub(r"\(.*", "", n)).rsplit("::", 1)[0]
                )
        image = Path(daodb.EXE).read_bytes()
        for m in re.finditer(rb"\.\?A[UV]([A-Za-z_][\w@]*?)@@\x00", image):
            shared.add(
                "::".join(reversed(m.group(1).decode(errors="replace").split("@")))
            )
        _CACHE["shared"] = shared
    code = header_spans.classdb.strip(text)
    out = []
    if RAW_FIELD.search(code) or RAW_MACRO.search(code):
        out.append(
            "<raw field offsets>"
        )  # AGENTS.md: fields through their declarations, never (char*)p + N
    for name, start, _ in header_spans.class_spans(text):
        if re.search(r"\)\s*(?:const\s*)?\{[^{}]*$", code[:start][-400:]):
            continue  # a helper struct inside a function body
        short = name.split("::")[-1]
        if name.startswith("std::") or name in shared or PLACEHOLDER.search(short):
            out.append(
                name
            )  # a shared class, the standard library, or a made-up name standing for a real class
    return out


_CACHE = {}
# a class named after an address or as a placeholder never existed in the source: it stands for a real (perhaps not yet
# named) class
RAW_FIELD = re.compile(
    r"\*\s*\(\s*[\w:<>\s]+\*+\s*\)\s*\(\s*\(\s*(?:const\s+)?(?:unsigned\s+)?char\s*\*\s*\)\s*\w+\s*\+"
)
RAW_MACRO = re.compile(
    r"^\s*#\s*define\s+\w+\s*\([^)]*\)[^\n]*\(\s*(?:unsigned\s+)?char\s*\*\s*\)", re.M
)
PLACEHOLDER = re.compile(
    r"(?:^|_)(?:FUN|DAT|LAB|SUB)_[0-9A-Fa-f]{6,8}|[0-9A-Fa-f]{8}|0x[0-9A-Fa-f]{4,}|Unknown|StandIn|Stand_in|Placeholder",
    re.I,
)


def compare(src, addr, env=None):
    p = subprocess.run(
        [sys.executable, str(daodb.REPO / "tools/daocheck.py"), str(src), "--json"],
        env=env,
        capture_output=True,
        text=True,
        check=False,
    )
    try:
        results = json.loads(p.stdout[p.stdout.index("[") :])
        res = results[0]
        if p.returncode or len(results) != 1 or int(res["address"], 16) != addr:
            res = dict(match=False, score=res.get("score"))
    except (ValueError, IndexError):
        res = dict(match=False, score=None, errors=[p.stdout.strip()[:500]])
    return res


def file_candidate(a, src, content, addr, provenance, changes, bases, batch, early):
    import class_edits
    import source_jobs

    repo = daodb.REPO
    if changes and batch:
        class_edits.mirror(repo, src.parent)
    res = early or compare(
        src, addr, class_edits.environment(src.parent) if changes else None
    )
    if res.get("match") and not a.giveup:
        copies = standins(content.decode("utf-8", errors="replace"))
        if copies:
            print(
                "not filed: the candidate defines its own %s; include the real header instead (a missing member is "
                "a header gap to report, not a reason for a local copy)"
                % ", ".join(sorted(copies))
            )
            return 1
    if content != src.read_bytes():
        print("Candidate changed during comparison. Run accept again.")
        return 1
    name = daodb.table().get(addr, {}).get("name") or "FUN_%08X" % addr
    record = dict(
        address="0x%08X" % addr,
        name=name,
        model=a.model,
        checks=a.checks,
        notes=a.notes,
        result="match" if res.get("match") else "giveup",
        score=res.get("score"),
        when=datetime.datetime.now().isoformat(timespec="seconds"),
    )
    if provenance:
        record.update({k: provenance[k] for k in ("host", "vm_event", "when")})
    rejection = None
    if changes:
        record["class_proposal"] = class_edits.archive(
            repo, changes, content.decode("utf-8")
        )
    if res.get("match") or (changes and not batch and not a.giveup):
        sub = daodb.subsystem(addr).replace(":", "_")
        safe = re.sub(r"[^A-Za-z0-9_]+", "_", daodb.strip_templates(name)).strip("_")[
            :80
        ]
        dest = daodb.REPO / "src" / sub / ("0x%08X_%s.cpp" % (addr, safe))
        rel = dest.relative_to(repo).as_posix()
        if changes:
            event = (
                provenance["vm_event"]
                if provenance
                else record["address"] + "/" + record["class_proposal"]
            )
            try:
                if not batch:
                    class_edits.review(
                        repo,
                        record["address"],
                        event,
                        rel,
                        content,
                        changes,
                        bases,
                        [addr],
                    )
            except (ValueError, OSError, subprocess.SubprocessError) as exc:
                rejection = str(exc)
                record["notes"] = "Class edit rejected: " + rejection + "\n" + a.notes
                a.notes = record["notes"]
                a.giveup = True
                res = dict(match=False, score=res.get("score"))
                if provenance is not None:
                    provenance["rejection"] = rejection
            else:
                res = dict(match=True, score=0)
                record.update(result="match", score=0)
        else:
            if bases:
                import tempfile

                with tempfile.TemporaryDirectory(dir=repo / "build/consolidate") as tmp:
                    clean = Path(tmp)
                    source_jobs.put(clean / rel, content)
                    source_jobs.relative_headers(repo, clean, rel)
                    res = compare(clean / rel, addr)
            if res.get("match"):
                source_jobs.put(dest, content)
        if res.get("match"):
            record["file"] = rel
            print(
                "MATCH: returned proposal for collection"
                if changes and batch
                else "MATCH: filed as " + rel
            )
    if not res.get("match") and a.giveup:
        record["result"] = "giveup"
        keep = daodb.REPO / "build" / "attempts" / ("0x%08X.cpp" % addr)
        keep.parent.mkdir(parents=True, exist_ok=True)
        old = None
        if keep.exists():
            m = re.search(
                r"score (\d+)", keep.read_text(errors="replace").split("\n", 1)[0]
            )
            old = int(m.group(1)) if m else None
        score, code = res.get("score"), src
        try:  # the agent's own best of this run (tools/daocheck.py keeps it), when better than where it ended
            mine = json.loads(src.with_name("best.json").read_text())["score"]
            if src.with_name("best.cpp").exists() and (score is None or mine < score):
                score, code = mine, src.with_name("best.cpp")
                print(
                    "filing best.cpp (score %s), better than the candidate (score %s)"
                    % (mine, res.get("score"))
                )
        except (OSError, ValueError, KeyError):
            pass
        record["score"] = score
        best_changes = changes
        if code.name == "best.cpp":
            best_changes = class_edits.best_changes(code, changes)
        best_key = (
            class_edits.archive(repo, best_changes, code.read_bytes().decode("utf-8"))
            if best_changes
            else None
        )
        if rejection:
            print(record["notes"])
        if (score is not None and (old is None or score < old)) or (
            rejection and not keep.exists()
        ):
            marker = (" [class-proposal " + best_key + "]") if best_key else ""
            line = "// best attempt, score %s (0 = match), %s%s: %s\n" % (
                score,
                a.model,
                marker,
                a.notes.replace("\n", " "),
            )
            source_jobs.put(keep, line.encode() + code.read_bytes())
        if record.get("class_proposal"):
            state = repo / "build/work-packets" / record["address"]
            source_jobs.put(
                state / "retry-edits.json", class_edits.encode(record["class_proposal"])
            )
        print("recorded the give-up (score %s)" % res.get("score"))
    elif not res.get("match"):
        print(
            "not a MATCH (score %s): keep working, or pass --giveup with notes"
            % res.get("score")
        )
        return 1
    import jsonlog

    jsonlog.append(daodb.REPO / "build" / "attempts.jsonl", json.dumps(record))
    if (
        not provenance
    ):  # a batch owns its claim until every terminal artifact is durable
        (daodb.REPO / "build" / "claims" / ("0x%08X" % addr)).unlink(missing_ok=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
