#!/usr/bin/env python3
"""Test of build_objs.py's edit-during-compile guard (guarded_compile): a unit whose source changes while it
compiles is not published to the object cache and is reported as failed (rebuilt next run).

  python tools/link/build_race_test.py      (exit code 0 when it holds)
"""

import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import build_objs  # noqa: E402


def run(edit):
    with tempfile.TemporaryDirectory() as d:
        d = Path(d)
        src, out, cdir = d / "unit.cpp", d / "unit.obj", d / "cache"
        cdir.mkdir()
        src.write_text("int a;\n")
        build_objs.PLAN_SIG["t"] = build_objs.content_sig(src)

        def fn(f, rel, out_obj, work):
            out_obj.write_bytes(b"obj")
            if edit:
                f.write_text("int b;\n")  # edited while the compile runs
            return dict(ok=True, error=None, results=[])

        row, _ = build_objs.cached_compile(
            cdir,
            "k",
            out,
            lambda: build_objs.guarded_compile(fn, src, "t", out, d),
        )
        return row, (cdir / "k.json").exists(), out.exists()


def main():
    row, published, kept = run(edit=True)
    assert not row["ok"] and not published and not kept, (row, published, kept)
    row, published, kept = run(edit=False)
    assert row["ok"] and published and kept, (row, published, kept)
    print("build_race_test: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
