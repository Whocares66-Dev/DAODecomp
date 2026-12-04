"""Immutable project inputs and an optimistic prepare/commit loop for source filings."""

import ctypes
import hashlib
import os
from pathlib import Path
import tempfile
import threading
from functools import lru_cache

import class_edits
import source_jobs as jobs


def read(path):
    try:
        return path.read_bytes()
    except FileNotFoundError:
        return None


def hash_file(path):
    data = read(path)
    return None if data is None else hashlib.sha256(data).digest()


class Watch:
    """An unsignalled NTFS change notification proves the directory inventory is unchanged."""

    def __init__(self, directory, subtree):
        self.handle = None
        if os.name == "nt" and directory.is_dir():
            kernel = ctypes.windll.kernel32
            kernel.FindFirstChangeNotificationW.restype = ctypes.c_void_p
            handle = kernel.FindFirstChangeNotificationW(str(directory), subtree, 0x1F)
            if handle != ctypes.c_void_p(-1).value:
                self.handle = ctypes.c_void_p(handle)

    def clean(self):
        return (
            self.handle
            and ctypes.windll.kernel32.WaitForSingleObject(self.handle, 0) == 258
        )

    def __del__(self):
        if self.handle:
            ctypes.windll.kernel32.FindCloseChangeNotification(self.handle)


class Block:
    """Cache immutable bytes per source directory. A rename or timestamp-preserving write expires the block."""

    def __init__(self, repo, directory, subtree):
        self.watch = Watch(directory, subtree)
        self.files = {}
        if subtree:
            self.collect(repo, class_edits._walk(directory))
        else:
            with os.scandir(directory) as entries:
                self.collect(repo, entries)

    def collect(self, repo, entries):
        for entry in entries:
            if entry.is_file(follow_symlinks=False):
                path = Path(entry.path)
                rel = path.relative_to(repo).as_posix()
                if (
                    rel.startswith("include/")
                    or path.suffix.lower() in class_edits.SOURCE_EXTS
                ):
                    data = read(path)
                    if data is not None:
                        self.files[rel] = data


_blocks = {}
_cache_lock = threading.Lock()


class Tree:
    def __init__(self, repo):
        self.repo = repo
        self.files = {}
        self.blocks = []
        # Monitor top-level membership too, including initially absent trees.
        self.roots = [
            (repo / name, (repo / name).is_dir()) for name in ("include", "src")
        ]
        self.directories = []
        with _cache_lock:
            keys = []
            for root, exists in self.roots:
                if not exists:
                    continue
                parent_watch = Watch(root, False)
                self.directories.append(parent_watch)
                keys.append((root, False))
                keys.extend((d, True) for d in root.iterdir() if d.is_dir())
            for key in keys:
                block = _blocks.get(key)
                if block is None or not block.watch.clean():
                    block = Block(repo, *key)
                    _blocks[key] = block
                self.blocks.append(block)
                self.files.update(block.files)
            for key in _blocks.keys() - set(keys):
                del _blocks[key]

    def clean(self):
        return (
            all(p.is_dir() == exists for p, exists in self.roots)
            and all(w.clean() for w in self.directories)
            and all(b.watch.clean() for b in self.blocks)
        )


# The same unedited translation units occur in many simultaneous filing overlays.
@lru_cache(maxsize=65536)
def tokens(data):
    return class_edits._tokens(data)


class Graph:
    def __init__(self, files, updates):
        self.files = files | updates
        self.names = {}
        self.by_name = {}
        for rel in self.files:
            self.names[os.path.normcase(rel)] = rel
            self.by_name.setdefault(
                os.path.normcase(rel.rsplit("/", 1)[-1]), []
            ).append(rel)
        self.children = {}
        self.dynamic = set()
        self._parents = None

    def edges(self, rel):
        if rel not in self.children:
            targets, dynamic = class_edits._targets(
                rel, tokens(self.files.get(rel, b"")), self.names, self.by_name
            )
            self.children[rel] = targets
            if dynamic:
                self.dynamic.add(rel)
        return self.children[rel]

    @property
    def parents(self):
        if self._parents is None:
            parents = {}
            for rel in self.files:
                for target in self.edges(rel):
                    parents.setdefault(target, set()).add(rel)
            self._parents = parents
        return self._parents

    @staticmethod
    def walk(paths, edges):
        seen = set()
        todo = list(paths)
        while todo:
            rel = todo.pop()
            if rel not in seen:
                seen.add(rel)
                todo.extend(edges(rel))
        return seen

    def inputs(self, paths):
        deps = self.walk(paths, self.edges)
        if not deps.isdisjoint(self.dynamic):
            # A macro include can select any project header, including a src/ sibling.
            deps.update(p for p in self.files if not p.lower().endswith(".cpp"))
        return deps

    def dependents(self, headers):
        if not headers:
            return set()
        parents = self.parents
        seeds = set(headers) | self.dynamic
        affected = self.walk(seeds, lambda p: parents.get(p, ())) | self.dynamic
        return {
            r for r in affected if r.startswith("src/") and r.lower().endswith(".cpp")
        }

    def stage(self, folder, paths):
        for rel in self.inputs(paths):
            if rel in self.files:
                dest = folder / rel
                dest.parent.mkdir(parents=True, exist_ok=True)
                dest.write_bytes(self.files[rel])

    def signature(self, paths):
        return tuple(
            (p, jobs.digest(self.files[p]))
            for p in sorted(self.inputs(paths))
            if p in self.files
        )


TABLES = (
    "build/out/hierarchy.json",
    "build/symbols.json",
    "tools/daocheck.py",
    "tools/classcheck.py",
    "tools/class_generated.py",
    "tools/class_size.py",
    "tools/coff.py",
    "tools/daodb.py",
)
CATALOG = ("build/consolidate/log.jsonl", "build/consolidate/agents.jsonl")


class Attempt:
    def __init__(self, repo, checks, bases):
        self.repo = repo
        self.checks = checks
        self.bases = bases
        self.tree = Tree(repo)
        self.pins = {}
        self.extra = {repo / p: hash_file(repo / p) for p in TABLES + CATALOG}
        self.context = tuple(self.extra[repo / p] for p in TABLES)
        self.actions = []
        self.on_failure = []
        self.queries = []
        self.require_clean_tree = False

    def pin(self, paths):
        for p in paths:
            if p.startswith(("include/", "src/")) and p not in self.pins:
                data = self.tree.files.get(p)
                self.pins[p] = (
                    hashlib.sha256(data).digest() if data is not None else None
                )

    def adoption(self, plan, content, *, normalized=False, error=None):
        rel = plan["source"]
        self.pin([rel])
        current = self.tree.files.get(rel)
        if current is None and plan.get("repair") and rel not in plan["hashes"]:
            return content
        if current is None:
            raise ValueError(error or "adoption input changed since dispatch: " + rel)
        if rel not in self.bases:
            valid = jobs.digest(current) == plan["hashes"][rel]
            if normalized:
                valid = (
                    valid
                    or jobs.digest(current.replace(b"\r\n", b"\n"))
                    == plan["text_hashes"][rel]
                )
            base = (
                current
                if valid
                else read(
                    jobs.paths(self.repo, plan["job"])[0]
                    / "bases"
                    / plan["hashes"][rel]
                )
            )
            if base is None or not valid and jobs.digest(base) != plan["hashes"][rel]:
                raise ValueError(
                    error or "adoption input changed since dispatch: " + rel
                )
            self.bases[rel] = base
        with tempfile.TemporaryDirectory(dir=self.repo / "build/consolidate") as tmp:
            return class_edits.merge(rel, self.bases[rel], current, content, Path(tmp))

    def graph(self, updates, roots, headers=(), function=None):
        graph = Graph(self.tree.files, updates)
        affected = graph.dependents(headers)
        roots = set(roots)
        inputs = graph.inputs(roots | affected)
        self.queries.append((updates, roots, set(headers), function, affected, inputs))
        self.pin(set(updates) | inputs)
        if function:
            dest, addr = function
            for rel, data in graph.files.items():
                if (
                    rel != dest
                    and rel.startswith("src/")
                    and addr in jobs.annotations(data)
                ):
                    raise ValueError("function already filed in " + rel)
        return graph, affected

    def headers_together(self, updates, catalog, tree):
        import daocheck

        changed = {
            p
            for p in updates
            if p.startswith(("src/", "include/")) and not p.endswith(".cpp")
        }
        if not changed:
            return
        graph, units = self.graph(updates, changed, changed)
        providers = {v["header"] for v in catalog.values()} | changed
        # Dedupe bundles can change independent families. Probe the combinations that
        # occur in actual consumers, plus each changed header's own include closure.
        groups = {frozenset(graph.inputs([rel]) & providers) for rel in units | changed}
        for group in sorted(groups, key=sorted):

            def check(group=group):
                graph.stage(tree, group)
                with tempfile.TemporaryDirectory(dir=tree) as tmp:
                    work = Path(tmp)
                    probe = work / "headers.cpp"
                    probe.write_text(
                        "".join(
                            '#include "' + (tree / h).as_posix() + '"\n'
                            for h in sorted(group)
                        )
                    )
                    rc, listing, _, _ = daocheck.compile_unit(
                        probe, ["/Zs", "/EHsc", "/I" + str(tree / "include")], work
                    )
                    if rc:
                        raise ValueError(
                            "headers do not compile together: " + listing[-2000:]
                        )

            self.checks.cached(
                ("headers", sorted(group)),
                (self.context, graph.signature(group)),
                check,
            )

    def refresh(self):
        """A concurrent unrelated filing need not discard the completed gate."""
        if self.tree.clean():
            return True
        if self.require_clean_tree:
            return False
        fresh = Tree(self.repo)
        if any(self.tree.files.get(p) != fresh.files.get(p) for p in self.pins):
            return False
        for updates, roots, headers, function, old, inputs in self.queries:
            graph = Graph(fresh.files, updates)
            new = graph.dependents(headers)
            if new != old or graph.inputs(roots | new) != inputs:
                return False
            if function and any(
                rel != function[0]
                and rel.startswith("src/")
                and function[1] in jobs.annotations(data)
                for rel, data in graph.files.items()
            ):
                return False
            # Shadowing may switch between two headers already pinned by different units.
            if self.tree.files.keys() != fresh.files.keys():
                previous = Graph(self.tree.files, updates)
                if any(previous.edges(p) != graph.edges(p) for p in inputs):
                    return False
        self.tree = fresh
        return True

    def valid(self):
        return self.tree.clean() and all(
            hash_file(p) == h for p, h in self.extra.items()
        )

    def reject(self):
        for action in self.on_failure:
            action()

    def publish(self):
        for action in self.actions:
            action()


def prepare(repo, build, checks=None):
    """Return an ordered consumer. Preparation (including VM imports) can run on a worker."""
    (repo / "build/consolidate").mkdir(parents=True, exist_ok=True)
    checks = checks or jobs.ReturnChecks()

    bases = {}

    def one():
        attempt = Attempt(repo, checks, bases)
        try:
            commit = build(attempt)
        except (ValueError, OSError) as exc:

            def commit(error=exc):
                attempt.reject()
                raise error

        return attempt, commit

    first = one()

    def consume():
        attempt, commit = first
        for _retry in range(8):
            if attempt.refresh():
                with jobs.filing_lock(repo):
                    if attempt.valid():
                        return commit()
            attempt, commit = one()
        raise RuntimeError("filing inputs kept changing; retry the saved result")

    return consume
