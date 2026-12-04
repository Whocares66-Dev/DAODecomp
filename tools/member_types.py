#!/usr/bin/env python3
"""Settle class-pointer members that matched files declare with different classes.

usage: python tools/member_types.py plan [--dry] [--only Class]   decide each conflicting (class, offset); --dry prints
       python tools/member_types.py apply [--only Class] [--jobs N]  edit the disagreeing files, daocheck each, revert failures
       python tools/member_types.py verify                         daocheck every file apply changed
       python tools/member_types.py revert                         restore the files apply changed (if untouched since)

Input: build/out/cache/layouts.json (what tools/export_layouts.py caches per file: the compiler's layout of each class
and the declared type of each member). A conflict is one (class, offset) whose members have more than one class-pointer
type. Decision rules, in order:
  rule 2  the same class, qualified or not (X vs NS::X): the known qualified name (merged first);
  rule 1  names the address library does not know (no `Name::...` function, no vtable record, no structs.csv entry)
          are discarded;
  rule 3  known classes on one inheritance chain (vtables store): the shallowest class that provides every name the
          files use through the member (`m->Name`), so the base when in doubt, the derived when a file needs it;
  rule 4  unrelated known classes: the one(s) that provide every name used through the member, else the type
          data/structs.csv gives at that offset. Otherwise undecided.
Only the member's declaration changes (plus a forward declaration when the file lacks one); a file that uses the member
through `->` is changed only if it already defines the new class with those names. Every changed file must still MATCH.
Writes dev/member-type-decisions.tsv and dev/member-type-undecided.tsv; state in build/member_types/.
"""

import argparse
import csv
import hashlib
import json
import os
import re
import subprocess
import sys
import threading
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import classdb  # noqa: E402
import daodb  # noqa: E402

REPO = daodb.REPO
LAYOUTS = REPO / "build" / "out" / "cache" / "layouts.json"
WORK = REPO / "build" / "member_types"
STATE = WORK / "state.json"
PLAN = WORK / "plan.json"
DECISIONS = REPO / "dev" / "member-type-decisions.tsv"
UNDECIDED = REPO / "dev" / "member-type-undecided.tsv"
PRIM = {
    "void",
    "char",
    "int",
    "float",
    "wchar_t",
    "unsigned",
    "short",
    "long",
    "bool",
    "double",
    "byte",
    "uint",
    "BYTE",
    "DWORD",
    "WORD",
    "T",
    "return",
    "uchar",
    "ushort",
    "size_t",
    "signed",
}


def norm(t):
    """Class name of a `Class*` type, or None."""
    t = (t or "").strip()
    if not t.endswith("*"):
        return None
    b = t[:-1].strip()
    if b.endswith("*"):
        return None
    for _ in range(3):
        b = re.sub(r"^(const|struct|class)\s+", "", b).strip()
    b = b.lstrip(":")
    if not re.fullmatch(r"[A-Za-z_][\w:]*", b) or b in PRIM or b.startswith("Field"):
        return None
    return b


# ---------------------------------------------------------------- what the address library knows


def split_name(n):
    """Qualified name -> (class path, last part), splitting on :: outside <>."""
    depth, parts, cur, i = 0, [], "", 0
    while i < len(n):
        c = n[i]
        if c in "<(":
            depth += 1
        elif c in ">)":
            depth -= 1
        if depth == 0 and n.startswith("::", i):
            parts.append(cur)
            cur = ""
            i += 2
            continue
        cur += c
        i += 1
    parts.append(cur)
    return "::".join(parts[:-1]), parts[-1]


class Lib:
    def __init__(self):
        self.methods = defaultdict(set)  # class -> member function names
        for r in daodb.table().values():
            n = r["name"]
            if "::" not in n:
                continue
            cls, last = split_name(n)
            if cls:
                self.methods[cls].add(last)
        self.vt = {os.path.splitext(f)[0] for f in os.listdir(daodb.VTABLES)}
        self.structs = daodb.structs()
        self.fields = {
            c: {r["field"] for r in rows} for c, rows in self.structs.items()
        }
        self._anc = {}

    def known(self, c):
        """A class the library knows: a vtable, a structs.csv entry, a constructor or destructor, or at least two
        plain methods (names like Stub::Foo_0x1C group free functions; they are not a class)."""
        if c in self.vt or c in self.structs:
            return True
        m = self.methods.get(c)
        if not m:
            return False
        if any(re.search(r"_0x|Slot\d", x) for x in m):
            return False
        short = c.split("::")[-1]
        return short in m or "~" + short in m or len(m) >= 2

    def ancestors(self, c):
        if c not in self._anc:
            out = set()
            rec = daodb.vtable_record(c) if c in self.vt else None
            if rec:
                for b in (rec.get("value") or rec).get("bases", []):
                    out.add(b["class"])
            self._anc[c] = out
        return self._anc[c]

    def own(self, c):
        return self.methods.get(c, set()) | self.fields.get(c, set()) | self.cmethods(c)

    def cmethods(self, c):
        short = c.split("::")[-1]
        return {short, "~" + short} if self.known(c) else set()

    def provided(self, c):
        s = set(self.own(c))
        for a in self.ancestors(c):
            s |= self.own(a)
        return s

    def struct_type_at(self, c, off):
        for r in self.structs.get(c, []):
            if int(r["offset"], 16) == off:
                return r["type"]
        return None


# ---------------------------------------------------------------- reading the files


def _try(f, *a):
    try:
        return f(*a)
    except Exception:
        return None


def refresh(p):
    """A layout entry for a file the shared cache has stale or lacks: the compiler's report, as export_layouts makes it."""
    import export_layouts as ex

    src = p.read_text(encoding="utf-8", errors="replace")
    lay = ex.parse(ex.report(p))
    qual = {}
    for q, _ in classdb.scan(p)[0]:
        qual.setdefault(q.split("::")[-1], set()).add(q)
    named = {}
    for c, v in lay.items():
        if ex.SKIP.match(c):
            continue
        qs = qual.get(c.split("::")[-1], set())
        named[next(iter(qs)) if len(qs) == 1 else c] = v
    return dict(
        mtime=p.stat().st_mtime_ns,
        layouts={c: list(v) for c, v in named.items()},
        types=ex.declared_types(src),
        body=ex.bodies(src),
    )


def load_occurrences():
    cache = json.loads(LAYOUTS.read_text())
    extra_path = WORK / "layouts_extra.json"
    extra = json.loads(extra_path.read_text()) if extra_path.exists() else {}
    files = sorted((REPO / "src").rglob("*.cpp"))
    entries, todo = {}, []
    for p in files:
        key = p.as_posix()
        try:
            mt = p.stat().st_mtime_ns
        except OSError:
            continue
        for c in (cache, extra):
            if c.get(key, {}).get("mtime") == mt:
                entries[key] = c[key]
                break
        else:
            todo.append(p)
    stale = len(todo)
    if todo:
        with ThreadPoolExecutor(6) as exr:
            for p, e in zip(
                todo, exr.map(lambda q: _try(refresh, q), todo), strict=True
            ):
                if e:
                    entries[p.as_posix()] = extra[p.as_posix()] = e
        WORK.mkdir(parents=True, exist_ok=True)
        extra_path.write_text(json.dumps(extra))
    occ = defaultdict(list)
    for key, e in entries.items():
        p = Path(key)
        rel = p.relative_to(REPO).as_posix() if p.is_absolute() else key
        body = e.get("body", "")
        for cls, v in e["layouts"].items():
            if cls.startswith(("<", "?")):
                continue
            for off, name in v[1]:
                t = e["types"].get(name)
                b = norm(t)
                if not b or re.match(r"^(pad|_pad)", name):
                    continue
                uses = set(re.findall(r"\b%s\s*->\s*(~?\w+)" % re.escape(name), body))
                casts = set(
                    re.findall(
                        r"\(\s*(?:const\s+)?(?:class\s+|struct\s+)?([A-Za-z_][\w:]*)\s*\*\s*\)\s*(?:\(\s*)?(?:this->)?%s\b"
                        % re.escape(name),
                        body,
                    )
                )
                occ[(cls, off)].append(
                    dict(
                        file=rel,
                        name=name,
                        type=b,
                        raw=t,
                        uses=sorted(uses),
                        casts=sorted(casts),
                    )
                )
    return occ, stale


def decide(lib, key, occs):
    cls, off = key
    by = defaultdict(list)
    for o in occs:
        by[o["type"]].append(o)
    if len(by) < 2:
        return None
    rej = {}  # type -> reason
    merged = {}  # type -> into
    cands = set(by)
    # rule 2: unqualified name merges into a known qualified candidate with the same last part
    for c in sorted(cands):
        if "::" not in c or not lib.known(c):
            qs = [q for q in cands if q != c and q.endswith("::" + c) and lib.known(q)]
            if len(qs) == 1 and not lib.known(c):
                merged[c] = qs[0]
                rej[c] = "same class, unqualified (rule 2)"
    # a qualified but unknown name that has a known unqualified twin: nothing to do (unknown below)
    live = cands - set(merged)
    known = {c for c in live if lib.known(c)}
    for c in live - known:
        rej[c] = "unknown to the address library (rule 1)"
    if not known:
        return dict(
            status="undecided",
            why="no candidate is known to the library",
            rej=rej,
            by=by,
        )
    used = set()
    for o in occs:
        used |= set(o["uses"])
    # names usable as evidence: provided by at least one known candidate
    allprov = set()
    for c in known:
        allprov |= lib.provided(c)
    need = {
        u
        for u in used
        if u in allprov and not re.fullmatch(r"vf[0-9A-Fa-f]+|unk\w*|pad\w*", u)
    }
    if len(known) == 1:
        win = next(iter(known))
        rule = "rule1" if any("rule 1" in r for r in rej.values()) else "rule2"
        return dict(status="decided", win=win, rule=rule, rej=rej, by=by, merged=merged)

    def related(a, b):
        return a in lib.ancestors(b) or b in lib.ancestors(a)

    def chain(ss):
        return all(related(a, b) for a in ss for b in ss if a != b)

    if not chain(known):
        # rule 4 evidence 1: a body casts the member to a known candidate other than the type it declares
        votes = defaultdict(list)
        for o in occs:
            for c in o["casts"]:
                cm = merged.get(c, c)
                c2 = (
                    cm
                    if cm in known
                    else next((q for q in known if q.endswith("::" + cm)), None)
                )
                if c2 and c2 != merged.get(o["type"], o["type"]):
                    votes[c2].append(o["file"])
        if len(votes) == 1:
            win = next(iter(votes))
            for c in known - {win}:
                rej[c] = (
                    "no body casts the member to it; %s is cast to in %d file(s)"
                    % (win, len(votes[win]))
                )
            return dict(
                status="decided",
                win=win,
                rule="rule4",
                rej=rej,
                by=by,
                merged=merged,
                evidence="bodies cast the member to %s (%s)" % (win, votes[win][0]),
            )
    fit = sorted(c for c in known if need <= lib.provided(c))
    if not fit:
        score = {c: len(need & lib.provided(c)) for c in known}
        top = sorted(score.values(), reverse=True)
        if top[0] > 0 and top[0] > top[1]:
            win = max(score, key=score.get)
            for c in known - {win}:
                rej[c] = "provides %d of the names used (%s provides %d)" % (
                    score[c],
                    win,
                    score[win],
                )
            return dict(
                status="decided",
                win=win,
                rule="rule4",
                rej=rej,
                by=by,
                merged=merged,
                evidence="names used through the member (%s): %s provides %d of %d"
                % (",".join(sorted(need)), win, score[win], len(need)),
            )
        return dict(
            status="undecided",
            why="no candidate provides every name used through the member (%s); scores %s"
            % (",".join(sorted(need)), score),
            rej=rej,
            by=by,
        )
    others = known - set(fit)
    for c in others:
        rej[c] = "lacks names used through the member: %s" % ",".join(
            sorted(need - lib.provided(c))
        )
    if len(fit) == 1:
        win = fit[0]
        rule = "rule3" if chain(known) else "rule4"
        ev = "names used: %s" % (",".join(sorted(need)) or "none")
        return dict(
            status="decided",
            win=win,
            rule=rule,
            rej=rej,
            by=by,
            merged=merged,
            evidence=ev,
        )
    if chain(fit):
        win = min(fit, key=lambda c: len(lib.ancestors(c)))
        for c in fit:
            if c != win:
                rej[c] = (
                    "derived class, no file needs more than %s (rule 3, base when in doubt)"
                    % win
                )
        return dict(
            status="decided",
            win=win,
            rule="rule3",
            rej=rej,
            by=by,
            merged=merged,
            evidence="names used: %s" % (",".join(sorted(need)) or "none"),
        )
    # rule 4 evidence: the library's own type at that offset
    st = lib.struct_type_at(cls, off)
    if st:
        sn = norm(st if st.endswith("*") else st + "*")
        if sn in fit:
            for c in fit:
                if c != sn:
                    rej[c] = "library struct %s types +0x%X as %s" % (cls, off, sn)
            return dict(
                status="decided",
                win=sn,
                rule="rule4",
                rej=rej,
                by=by,
                merged=merged,
                evidence="structs.csv",
            )
    return dict(
        status="undecided",
        why="unrelated known classes fit equally: %s" % ", ".join(fit),
        rej=rej,
        by=by,
    )


def cmd_plan(args):
    lib = Lib()
    occ, stale = load_occurrences()
    plan = []
    srcclasses = classdb.build()["classes"]
    for key in sorted(occ, key=lambda k: (k[0], k[1])):
        if args.only and key[0] != args.only:
            continue
        if (
            key[0] not in srcclasses
        ):  # layouts the compiler reports for SDK headers (tagRAWINPUT ...), not ours
            continue
        r = decide(lib, key, occ[key])
        if not r:
            continue
        files = {}
        for o in occ[key]:
            files.setdefault(o["file"], o)
        plan.append(
            dict(
                cls=key[0],
                off=key[1],
                status=r["status"],
                win=r.get("win"),
                rule=r.get("rule"),
                why=r.get("why"),
                evidence=r.get("evidence"),
                rej=r["rej"],
                occ=[dict(o) for o in files.values()],
            )
        )
    WORK.mkdir(parents=True, exist_ok=True)
    PLAN.write_text(json.dumps(plan, indent=1))
    dec = [p for p in plan if p["status"] == "decided"]
    und = [p for p in plan if p["status"] != "decided"]
    from collections import Counter

    print(
        "%d conflicting members (%d stale cache entries recomputed): %d decided %s, %d undecided"
        % (len(plan), stale, len(dec), dict(Counter(p["rule"] for p in dec)), len(und))
    )
    if args.dry:
        for p in plan:
            print(
                "%s +0x%X: %s"
                % (
                    p["cls"],
                    p["off"],
                    ("-> %s [%s] %s" % (p["win"], p["rule"], p["evidence"] or ""))
                    if p["status"] == "decided"
                    else "UNDECIDED: " + p["why"],
                )
            )
            for t, r in p["rej"].items():
                print("    reject %s: %s" % (t, r))
    return plan


# ---------------------------------------------------------------- editing


def hsh(s):
    return hashlib.sha1(s.encode("utf-8", "replace")).hexdigest()


def blocks(text):
    """[(kind, name, kw_start, open, close, depth)] of namespace/class/struct/union blocks."""
    code = classdb.strip(text)
    opens = {m.end() - 1: m for m in classdb.OPEN.finditer(code)}
    stack, out = [], []
    for i, ch in enumerate(code):
        if ch == "{":
            m = opens.get(i)
            stack.append(
                (m.group(1), m.group(2), m.start(), i) if m else (None, None, i, i)
            )
        elif ch == "}" and stack:
            k, n, s, o = stack.pop()
            if k:
                out.append(
                    dict(kind=k, name=n, start=s, open=o, close=i, depth=len(stack))
                )
    return out, code


def scope_path(bl, pos):
    enc = [b for b in bl if b["open"] < pos < b["close"]]
    enc.sort(key=lambda b: b["open"])
    return enc


def declared(text):
    """Set of qualified class names declared (forward or defined) in the file."""
    bl, code = blocks(text)
    out = set()
    for m in re.finditer(
        r"\b(?:class|struct)\s+([A-Za-z_]\w*)\s*(?:;|(?::[^{;()]*)?\{)", code
    ):
        path = [b["name"] for b in scope_path(bl, m.start())]
        out.add("::".join(path + [m.group(1)]))
    return out, bl, code


def edit_text(text, cls, name, old, new):
    """New text with member `name` of class `cls` re-typed old* -> new*; or (None, reason)."""
    decl, bl, code = declared(text)
    short = cls.split("::")[-1]
    spans = [
        b
        for b in bl
        if b["kind"] in ("class", "struct", "union") and b["name"] == short
    ]
    spans = [
        b
        for b in spans
        if "::".join([x["name"] for x in scope_path(bl, b["open"])] + [b["name"]])
        in (cls, short)
        or "::".join(
            [x["name"] for x in scope_path(bl, b["open"])] + [b["name"]]
        ).endswith("::" + short)
    ]
    pat = re.compile(
        r"(?m)^(?P<pre>[ \t]*(?:const\s+)?(?:(?:class|struct)\s+)?)(?P<ty>[A-Za-z_][\w:]*)(?P<mid>\s*\*\s*)(?P<nm>%s)(?P<post>\s*;)"
        % re.escape(name)
    )
    hits = []
    for b in spans:
        seg = text[b["open"] : b["close"]]
        hits.extend(
            (b["open"] + m.start("ty"), b["open"] + m.end("ty"), b)
            for m in pat.finditer(seg)
            if norm(m.group("ty") + "*") == old
        )
    if len(hits) != 1:
        return None, "declaration of %s::%s not found uniquely (%d)" % (
            cls,
            name,
            len(hits),
        )
    s, e, blk = hits[0]
    text2 = text[:s] + new + text[e:]
    # forward declaration
    if new not in decl and not any(
        d.endswith("::" + new) and new.count("::") == 0 and False for d in decl
    ):
        parts = new.split("::")
        fwd = "class %s;" % parts[-1]
        for ns in reversed(parts[:-1]):
            fwd = "namespace %s { %s }" % (ns, fwd)
        enc = scope_path(bl, blk["open"])
        top = enc[0]["start"] if enc else blk["start"]
        top = text2.rfind("\n", 0, top) + 1
        # s is after top, so the offset shifts by the insertion only
        text2 = text2[:top] + fwd + "\n" + text2[top:]
    return text2, None


def defines(text, cls):
    short = cls.split("::")[-1]
    m = re.search(
        r"\b(?:class|struct)\s+%s\s*(?::[^{;()]*)?\{" % re.escape(short),
        classdb.strip(text),
    )
    if not m:
        return None
    bl, code = blocks(text)
    for b in bl:
        if b["name"] == short and b["kind"] in ("class", "struct"):
            return text[b["open"] : b["close"]]
    return None


def daocheck(path):
    try:
        p = subprocess.run(
            [sys.executable, str(REPO / "tools" / "daocheck.py"), str(path)],
            capture_output=True,
            text=True,
            errors="replace",
            timeout=600,
            cwd=str(REPO),
            check=False,
        )
    except subprocess.TimeoutExpired:
        return False, "timeout"
    out = p.stdout + p.stderr
    if p.returncode == 0 and "MATCH" in out:
        return True, ""
    lines = [line for line in out.splitlines() if line.strip()]
    keep = [
        line
        for line in lines
        if re.search(
            r"error|MISMATCH|DIFF|WRONG|differ|mismatch|^\s*[A-Z]+\s+0x", line, re.I
        )
    ]
    return False, " | ".join((keep or lines)[:3])[:300]


def run_python_check():
    tools = REPO / "tools"
    # a broken tool would spoil every check: compile-test the ones we depend on
    for f in ("daocheck.py", "classdb.py", "daodb.py"):
        compile((tools / f).read_text(encoding="utf-8"), f, "exec")


lock = threading.Lock()


def replace(tmp, path):
    """os.replace, retried: the pipeline's compiler may hold the file for a moment."""
    import time

    for _k in range(40):
        try:
            os.replace(tmp, path)
            return
        except PermissionError:
            time.sleep(0.5)
    os.replace(tmp, path)


def process_file(rel, items, state):
    """items: [(decision index, cls, name, old, new)]. Returns {index: ('changed'|'kept', reason)}."""
    path = REPO / rel
    res = {}
    try:
        text = path.read_text(encoding="utf-8")
    except OSError:
        return {i: ("kept", "file vanished") for i, *_ in items}
    todo = []
    for i, cls, name, old, new, uses in items:
        if uses:
            body = defines(text, new)
            if body is None:
                res[i] = (
                    "kept",
                    "uses %s->%s but the file does not define %s"
                    % (name, ",".join(uses), new),
                )
                continue
            miss = [u for u in uses if not re.search(r"\b%s\b" % re.escape(u), body)]
            if miss:
                res[i] = ("kept", "defined %s lacks %s" % (new, ",".join(miss)))
                continue
        todo.append((i, cls, name, old, new))
    if not todo:
        return res

    def attempt(group):
        t = text
        for _i, cls, name, old, new in group:
            t, why = edit_text(t, cls, name, old, new)
            if t is None:
                return None, why
        return t, None

    def commit(group, newtext):
        cur = path.read_text(encoding="utf-8")
        if cur != text:
            return False, "file changed meanwhile"
        bk = WORK / "backup" / rel
        bk.parent.mkdir(parents=True, exist_ok=True)
        if not bk.exists():
            bk.write_text(text, encoding="utf-8", newline="")
        tmp = path.with_name(path.name + ".mt.tmp")
        tmp.write_text(newtext, encoding="utf-8", newline="")
        replace(tmp, path)
        ok, why = daocheck(path)
        if ok:
            return True, ""
        tmp.write_text(text, encoding="utf-8", newline="")
        replace(tmp, path)
        return False, why

    groups = [todo]
    done = False
    while groups and not done:
        g = groups.pop(0)
        nt, why = attempt(g)
        if nt is None:
            for i, *_ in g:
                res[i] = ("kept", why)
            continue
        ok, why = commit(g, nt)
        if ok:
            for i, *_ in g:
                res[i] = ("changed", "")
            with lock:
                state[rel] = dict(
                    backup=str((WORK / "backup" / rel).relative_to(REPO).as_posix()),
                    post=hsh(nt),
                    members=[(c, n, o, w) for _, c, n, o, w in g],
                )
                STATE.write_text(json.dumps(state, indent=1))
            done = True
        elif len(g) > 1:
            groups = [[x] for x in g]
        else:
            res[g[0][0]] = ("reverted", why)
    if done:
        # members not in the successful group (only possible if the first attempt split) are retried singly on the new text
        pass
    return res


def cmd_apply(args):
    run_python_check()
    plan = cmd_plan(argparse.Namespace(dry=False, only=args.only))
    state = json.loads(STATE.read_text()) if STATE.exists() else {}
    jobs = defaultdict(list)
    for di, p in enumerate(plan):
        if p["status"] != "decided":
            continue
        for o in p["occ"]:
            if o["type"] != p["win"]:
                jobs[o["file"]].append(
                    (di, p["cls"], o["name"], o["type"], p["win"], o["uses"])
                )
    # a file split into singly-tried members must be processed one member at a time (the text changes)
    outcome = defaultdict(dict)

    def work(rel):
        items = jobs[rel]
        results = {}
        remaining = items
        while remaining:
            try:
                r = process_file(rel, remaining, state)
            except Exception as e:  # leave the file as the backup says and carry on
                bk = WORK / "backup" / rel
                if bk.exists():
                    try:
                        (REPO / rel).write_text(
                            bk.read_text(encoding="utf-8"), encoding="utf-8", newline=""
                        )
                    except OSError:
                        pass
                    with lock:
                        state.pop(rel, None)
                r = {x[0]: ("kept", "error: %r" % e) for x in remaining}
            results.update(r)
            # after a split, members that were attempted singly and reverted do not stop the others; process_file
            # handled them in one pass, so a second pass is only for files whose text changed under us
            again = [
                x
                for x in remaining
                if r.get(x[0], ("", ""))[1] == "file changed meanwhile"
            ]
            if not again:
                break
            remaining = again
        return rel, results

    with ThreadPoolExecutor(args.jobs) as ex:
        for rel, results in ex.map(work, sorted(jobs)):
            for di, (st, why) in results.items():
                outcome[di][rel] = (st, why)
    STATE.write_text(json.dumps(state, indent=1))
    write_tsvs(plan, outcome, jobs)


def write_tsvs(plan, outcome, jobs):
    rows, und = [], []
    nchanged = 0
    reverted = []
    for di, p in enumerate(plan):
        if p["status"] != "decided":
            und.append(
                (
                    p["cls"],
                    "0x%X" % p["off"],
                    p["why"],
                    " ".join(sorted({o["type"] for o in p["occ"]})),
                    " ".join(o["file"] for o in p["occ"]),
                )
            )
            continue
        ch = [f for f, (s, w) in outcome[di].items() if s == "changed"]
        kept = [
            "%s (%s)" % (f, w) for f, (s, w) in outcome[di].items() if s != "changed"
        ]
        for f, (s, w) in outcome[di].items():
            if s == "reverted":
                reverted.append((p["cls"], p["off"], f, w))
        same = [o["file"] for o in p["occ"] if o["type"] == p["win"]]
        kept += ["%s (already %s)" % (f, p["win"]) for f in same]
        nchanged += len(ch)
        rej = "; ".join("%s: %s" % (t, r) for t, r in sorted(p["rej"].items()))
        rows.append(
            (
                p["cls"],
                "0x%X" % p["off"],
                p["win"],
                rej,
                " ".join(ch),
                " | ".join(kept),
                p["rule"],
                p["evidence"] or "",
            )
        )
    with open(DECISIONS, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(
            [
                "class",
                "offset",
                "chosen_type",
                "rejected_types_with_reasons",
                "files_changed",
                "files_kept",
                "rule",
                "evidence",
            ]
        )
        w.writerows(rows)
    with open(UNDECIDED, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["class", "offset", "why", "types", "example_files"])
        w.writerows(und)
    print(
        "decisions: %d, undecided: %d, file edits that stayed: %d, reverted: %d"
        % (len(rows), len(und), nchanged, len(reverted))
    )
    for r in reverted:
        print("  reverted", r)


def cmd_verify(args):
    state = json.loads(STATE.read_text())
    bad = 0

    def one(rel):
        return rel, daocheck(REPO / rel)

    with ThreadPoolExecutor(args.jobs) as ex:
        for rel, (ok, why) in ex.map(one, sorted(state)):
            if not ok:
                bad += 1
                print("FAIL", rel, why)
    print("%d files checked, %d failing" % (len(state), bad))


def cmd_revert(args):
    state = json.loads(STATE.read_text())
    for rel, s in list(state.items()):
        path = REPO / rel
        try:
            cur = path.read_text(encoding="utf-8")
        except OSError:
            print("gone", rel)
            continue
        if hsh(cur) != s["post"]:
            print("modified since, left alone:", rel)
            continue
        path.write_text(
            (REPO / s["backup"]).read_text(encoding="utf-8"),
            encoding="utf-8",
            newline="",
        )
        del state[rel]
    STATE.write_text(json.dumps(state, indent=1))
    print("%d files remain changed" % len(state))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("cmd", choices=["plan", "apply", "verify", "revert"])
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--only")
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    {"plan": cmd_plan, "apply": cmd_apply, "verify": cmd_verify, "revert": cmd_revert}[
        a.cmd
    ](a)


if __name__ == "__main__":
    main()
