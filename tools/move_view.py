#!/usr/bin/env python3
"""Move files off a private class view onto the real header.

usage: python tools/move_view.py --cls CClientExoApp --header CClientExoApp.h --files list.txt
           [--test probe.cpp] [--global g_clientExoApp] [--min-offset 88] [--dry-run] [--jobs 6]

For each file in list.txt (one repo-relative .cpp per line) that declares its own `class <cls> { ... };`:
  1. the private view's field offsets come from cl's /d1reportSingleClassLayout<cls> on the file; the real class's
     from the same report on a probe file (default: a generated file that only includes the header);
  2. each private field is renamed to the real member at the same offset (a field that starts where no real member
     starts, at or past --min-offset, leaves the file alone: the real header lacks it);
  3. the private class block (and `extern <cls>* <global>;`) is replaced by `#include "<header>"`;
  4. the result is checked with daocheck (6 jobs); it replaces the file only if no function that matched before
     stops matching (a compile error counts as losing every function that matched).
Nothing outside the listed files changes. Prints one line per file and a summary; --json FILE saves the table.
"""

import argparse
import json
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import daocheck as D  # noqa: E402

REPO = D.daodb.REPO
CNW = getattr(subprocess, "CREATE_NO_WINDOW", 0) | getattr(
    subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0
)
BS = chr(92)


def layout_report(src, cls, workdir):
    env = D.compiler_environment(workdir)
    cmd = [
        str(D.MSVC / "VC" / "Bin" / "cl.exe"),
        "/nologo",
        "/c",
        "/Zs",
        "/EHsc",
        "/GR",
        "/MT",
        "/d1reportSingleClassLayout" + cls,
        str(src),
    ]
    p = subprocess.run(
        cmd,
        env=env,
        capture_output=True,
        text=True,
        errors="replace",
        stdin=subprocess.DEVNULL,
        cwd=str(workdir),
        creationflags=CNW,
        check=False,
    )
    return p.stdout + p.stderr


def parse_layout(out, cls):
    """[(offset, member name)] of the class's own members (no vfptr/base/pad rows)."""
    rows, inside = [], False
    for line in out.splitlines():
        if re.match(r"^(class|struct) " + re.escape(cls) + r"\b", line):
            inside = True
            continue
        if not inside:
            continue
        if line.strip().startswith("+---") and rows:
            break
        m = re.match(r"^\s*(\d+)\s*\|\s*(.*)$", line)
        if m:
            desc = m.group(2).strip()
            if desc.startswith("{") or desc.startswith("<") or not desc:
                continue
            name = desc.split()[-1]
            rows.append((int(m.group(1)), name))
    return rows, inside


def private_block(text, cls):
    return re.search(
        r"^class "
        + re.escape(cls)
        + BS
        + "b[^"
        + BS
        + "n;]*"
        + BS
        + "{.*?^"
        + BS
        + "};[ "
        + BS
        + "t]*$",
        text,
        re.S | re.M,
    )


def virtual_names(block):
    """names of the virtual functions of a class block, in declaration order (a destructor is '~')"""
    return [
        "~" if m.group(2) else m.group(3)
        for m in re.finditer(r"\x08virtual\x08([^;{]*?)(~?)(\w+)\s*\(", block)
    ]


def rewrite(path, cls, header, glob, real, min_off, workdir, subs=(), slots=None):
    raw = Path(path).read_text(encoding="utf-8", errors="replace")
    crlf = "\r\n" in raw
    text = raw.replace("\r\n", "\n")
    m = private_block(text, cls)
    if not m:
        return None, "no private class block"
    rows, seen = parse_layout(layout_report(path, cls, workdir), cls)
    if not seen:
        return None, "no layout (file does not compile alone?)"
    ren = {}
    ren_slots = {}
    for off, name in rows:
        if re.match(r"^pad\w*$", name):
            continue
        if off in real:
            if real[off] != name:
                ren[name] = real[off]
        elif off >= min_off:
            return None, "field %s at 0x%X does not start a real member" % (name, off)
    start, end = m.start(), m.end()
    wrap = re.search(r"(^|\n)[ \t]*namespace \w+[ \t]*\{[ \t]*\n\s*$", text[:start])
    if wrap and re.match(r"\s*\}", text[end:]):
        start = wrap.start() + (1 if wrap.group(1) else 0)
        end = end + re.match(r"\s*\}[ \t]*", text[end:]).end()
    if slots:
        priv = virtual_names(m.group(0))
        for i, n in enumerate(priv):
            if i < len(slots) and n != "~" and slots[i] != "~" and n != slots[i]:
                ren_slots[n] = slots[i]
    out = text[:start] + '#include "' + header + '"\n' + text[end:]
    if glob:
        out = re.sub(
            r"^extern "
            + re.escape(cls)
            + BS
            + "* "
            + re.escape(glob)
            + ";[ "
            + BS
            + "t]*"
            + BS
            + "n",
            "",
            out,
            flags=re.M,
        )
    for a, b in ren.items():
        out = re.sub(
            r"(?<![" + BS + "w])" + re.escape(a) + r"(?![" + BS + "w])", b, out
        )
    for a, b in ren_slots.items():
        out = re.sub(
            r"(?<![" + BS + "w])" + re.escape(a) + r"(?=" + BS + "s*" + BS + "()",
            b,
            out,
        )
    for pat, rep in subs:
        out = re.sub(pat, rep, out)
    return (out.replace("\n", "\r\n") if crlf else out), "ok"


def check(path, root):
    p = subprocess.run(
        [sys.executable, str(HERE / "daocheck.py"), str(path), "--json"],
        cwd=root,
        capture_output=True,
        text=True,
        timeout=900,
        creationflags=CNW,
        check=False,
    )
    t = p.stdout
    try:
        return {r["address"]: bool(r["match"]) for r in json.loads(t[t.find("[") :])}
    except Exception:
        return None  # compile error


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--cls", required=True)
    ap.add_argument(
        "--header", required=True, help="include name, e.g. CClientExoApp.h"
    )
    ap.add_argument("--files", required=True)
    ap.add_argument(
        "--test", help="probe .cpp that includes the header (default: generated)"
    )
    ap.add_argument("--global", dest="glob", default="")
    ap.add_argument("--min-offset", type=int, default=4)
    ap.add_argument(
        "--sub",
        action="append",
        default=[],
        help="REGEX=>REPLACEMENT applied to the moved text (repeatable)",
    )
    ap.add_argument(
        "--base-slots",
        default="",
        help="comma list: names of the inherited virtual slots, in order (~ = destructor)",
    )
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--jobs", type=int, default=6)
    ap.add_argument("--json")
    a = ap.parse_args()
    files = [line.strip() for line in open(a.files) if line.strip()]
    work = Path(
        tempfile.mkdtemp(
            prefix="moveview",
            dir=str((REPO / "build").resolve()) if (REPO / "build").is_dir() else None,
        )
    ).resolve()
    probe = a.test or str(work / "probe.cpp")
    if not a.test:
        Path(probe).write_text('#include "%s"\n' % a.header)
    real_rows, seen = parse_layout(layout_report(probe, a.cls, work), a.cls)
    if not seen:
        sys.exit("the probe does not compile or does not define class " + a.cls)
    real = {off: n for off, n in real_rows if not re.match(r"^pad\w*$", n)}

    slots = None
    if a.base_slots is not None:
        hp = None
        for root in (REPO / "include", REPO):
            if (root / a.header).exists():
                hp = root / a.header
        if hp:
            ht = hp.read_text(errors="replace")
            hm = re.search(
                r"(class|struct) " + re.escape(a.cls) + r"\x08[^;{]*\{.*?^\};",
                ht,
                re.S | re.M,
            )
            if hm and "virtual" in hm.group(0):
                slots = [x for x in a.base_slots.split(",") if x] + virtual_names(
                    hm.group(0)
                )

    def one(f):
        src = REPO / f
        before = check(src, REPO)
        try:
            new, why = rewrite(
                src,
                a.cls,
                a.header,
                a.glob,
                real,
                a.min_offset,
                work,
                [x.split("=>", 1) for x in a.sub],
                slots,
            )
        except Exception as e:  # noqa
            return f, "error " + str(e)
        if new is None:
            return f, "left: " + why
        tmp = work / (re.sub(r"[^A-Za-z0-9_.]", "_", f))
        tmp.write_text(new, encoding="utf-8", newline="")
        after = check(tmp, REPO)
        if after is None:
            return f, "left: compile error after the move"
        lost = [x for x, m in (before or {}).items() if m and not after.get(x)]
        if lost:
            return f, "left: would lose " + ",".join(lost)
        if not a.dry_run:
            Path(src).write_text(new, encoding="utf-8", newline="")
        return f, "moved"

    with ThreadPoolExecutor(a.jobs) as ex:
        res = dict(ex.map(one, files))
    for f, r in res.items():
        print("%-8s %s" % (r.split(":")[0], f) + ("" if r == "moved" else "  " + r))
    print("moved %d of %d" % (sum(1 for r in res.values() if r == "moved"), len(res)))
    if a.json:
        Path(a.json).write_text(json.dumps(res, indent=1))


if __name__ == "__main__":
    main()
