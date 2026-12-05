"""Build PhysX 2.8.1 NxuStream2 with the game's flags (VC++ 2005 SP1).
Output: third_party/build/nxustream2[-O2]/*.obj, third_party/built/nxustream2-2.8.1-{O2Ob1,O2}.lib
Run: python tools/third_party/build_nxustream.py [--out DIR]
  --out DIR: build into DIR/build and DIR/built instead of third_party (a test build in a worktree's build/ folder)

NDEBUG: the exe's NXU has none of the source's assert() code (SchemaBlock::store's `if (mFlushed) assert(...)`,
SchemaBlock::~SchemaBlock, the CustomCopy getters, NXU's TinyXML); with it the library has 857 functions byte for byte
the exe's against 780 without it, and none matches only without it.
"""

import glob
import os
import re
import shutil
import subprocess
import sys

T = os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8")
SDK = r"C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1"
SRC = SDK + r"\Tools\NxuStream2"
INCS = [SRC] + [
    SDK + r"\SDKs" + s
    for s in (
        r"\Physics\include",
        r"\Foundation\include",
        r"\Cooking\include",
        r"\PhysXLoader\include",
        r"\NxCharacter\include",
    )
]
DEFS = ["WIN32", "NDEBUG"]
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
TP = os.path.abspath(os.path.join(ROOT, "third_party"))
if "--out" in sys.argv:
    TP = os.path.abspath(sys.argv[sys.argv.index("--out") + 1])

env = dict(os.environ)
env["INCLUDE"] = T + r"\VC\INCLUDE;" + T + r"\SDK\Include"
env["LIB"] = T + r"\VC\LIB;" + T + r"\SDK\Lib"
env["PATH"] = T + r"\VC\Bin;" + env["PATH"]


def run(cmd, cwd):
    p = subprocess.run(
        cmd, cwd=cwd, env=env, capture_output=True, text=True, check=False
    )
    return p.returncode, (p.stdout + p.stderr).strip()


def func_count(lib):
    rc, out = run([T + r"\VC\Bin\link.exe", "/dump", "/symbols", lib], TP)
    n = 0
    names = set()
    for line in out.splitlines():
        # function COMDAT/external definitions: "() External"/"() Static" with a section
        if re.search(r"\bSECT\w+\b.*\(\)\s+(External|Static)\b", line):
            n += 1
            names.add(line.split("| ", 1)[1].split(" ")[0])
    return "%d (%d unique)" % (n, len(names))


PATCH_FILE = "NXU_tinyxmlparser.cpp"


def prepare_source(filename, wd):
    """Return path to compile for filename.

    Applies BioWare's 3 local edits to an ephemeral copy of NXU_tinyxmlparser.cpp
    inside wd (leaving the read-only PhysX 2.8.1 SDK untouched):
      - ReadName (0x008DE5A0): name->reserve(32);
      - ReadText (0x008DEE90): text->reserve(32);
      - TiXmlElement::Parse (0x008DF220): static TIXML_STRING endTag; endTag = "</" + value + ">";
    This also emits the atexit destructor thunk (0x00AD8FE0) and retains both
    NXU_tinystr.obj operator+ overloads (0x008DE080, 0x008DE120) for 1,042 / 1,042
    byte-exact NxuStream2 parity (dev/nxu-patch-plan.md).
    """
    src_path = os.path.join(SRC, filename)
    if filename != PATCH_FILE:
        return src_path
    with open(src_path, "r", encoding="latin-1", newline="") as fp:
        text = fp.read()
    nl = "\r\n" if "\r\n" in text else "\n"
    hunks = (
        (
            '\t*name\t=\t"";' + nl + "\tassert(p);" + nl,
            '\t*name\t=\t"";' + nl + "\tname->reserve(32);" + nl + "\tassert(p);" + nl,
        ),
        (
            '\t*text\t=\t"";'
            + nl
            + "\tif (!trimWhiteSpace\t //\tcertain\ttags always\tkeep whitespace"
            + nl,
            '\t*text\t=\t"";'
            + nl
            + "\ttext->reserve(32);"
            + nl
            + "\tif (!trimWhiteSpace\t //\tcertain\ttags always\tkeep whitespace"
            + nl,
        ),
        (
            '\tTIXML_STRING endTag("</");'
            + nl
            + "\tendTag +=\tvalue;"
            + nl
            + '\tendTag +=\t">";'
            + nl,
            "\tstatic TIXML_STRING endTag;"
            + nl
            + '\tendTag = "</" + value + ">";'
            + nl,
        ),
    )
    for idx, (old, new) in enumerate(hunks, 1):
        count = text.count(old)
        assert count == 1, "%s: patch hunk %d expected 1 match, got %d" % (
            filename,
            idx,
            count,
        )
        text = text.replace(old, new, 1)
    dst_path = os.path.join(wd, filename)
    with open(dst_path, "w", encoding="latin-1", newline="") as fp:
        fp.write(text)
    return dst_path


def build(variant, opt):
    # every source file, NXU_hull.cpp included: its 68 functions in the exe (0x008D8A70..0x008DDDxx) are byte for byte its own
    files = sorted(os.path.basename(f) for f in glob.glob(SRC + r"\*.cpp"))
    wd = os.path.join(
        TP, "build", "nxustream2" + ("" if variant == "O2Ob1" else "-" + variant)
    )
    if os.path.exists(wd):
        shutil.rmtree(wd)
    os.makedirs(wd)
    args = ["/nologo", "/c"] + opt + ["/Oy", "/GS", "/EHsc", "/Gy", "/GF", "/MT", "/GR"]
    args += ["/D" + d for d in DEFS] + ["/I" + i for i in INCS]
    # /O2 /Ob1 order as in the other entries
    srcs = [prepare_source(f, wd) for f in files]
    rc, log = run([T + r"\VC\Bin\cl.exe"] + args + srcs, wd)
    print(variant, "cl rc", rc)
    warns = [line for line in log.splitlines() if "error" in line or "warning" in line]
    print("\n".join(warns[:40]) if warns else "no warnings")
    if rc:
        print(log[-3000:])
        sys.exit(1)
    objs = [os.path.splitext(f)[0] + ".obj" for f in files]
    out = os.path.join(TP, "built", "nxustream2-2.8.1-%s.lib" % variant)
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if os.path.exists(out):
        os.remove(out)
    rc, l2 = run([T + r"\VC\Bin\lib.exe", "/nologo", "/OUT:" + out] + objs, wd)
    print(l2)
    print(out, len(files), "files,", func_count(out), "function symbols")


build("O2Ob1", ["/O2", "/Ob1"])
build("O2", ["/O2"])
