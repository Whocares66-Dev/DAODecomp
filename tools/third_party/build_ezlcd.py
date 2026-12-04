"""Build Logitech's EZ LCD wrapper (CEzLcd, CLCD*) with the game's flags (VC++ 2005 SP1).
Sources are GitHub raw files pinned to a commit, fetched into their own empty dirs under
third_party/dl/ezlcd-<name>/ (by hand, see BUILD.md §4); nothing in them is executed.
Output: third_party/build/ezlcd-<name>[-O2]/*.obj, third_party/built/ezlcd-<name>-{O2Ob1,O2}.lib
Run: python tools/third_party/build_ezlcd.py [--out DIR] [g15ping]
The game's LCD strings are UTF-16 ("Logitech LCD"), so UNICODE/_UNICODE are defined.
BioWare compiled the Logitech LCD wrapper with /O2 /EHa (matching src/ThirdParty_LogitechLCD/*.cpp):
ezlcd-g15ping-O2.lib matches 148 functions (vs 125 for /O2 /Ob1 /EHsc, +23 functions / +2,925 B, 0 lost).
"""

import argparse
import glob
import os
import shutil
import stat
import subprocess
import sys
from pathlib import Path

T = os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8")
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import daodb  # noqa: E402

DEFS = ["WIN32", "_WINDOWS", "NDEBUG", "UNICODE", "_UNICODE"]

# name -> (source dir, include dirs, .cpp dirs); all relative to third_party/dl/ezlcd-<name>
SOURCES = {
    "g15ping": (
        ["include", r"include\LCDGUI"],
        ["src", r"src\LCDGUI"],
    ),  # jakubsuchybio/Util-G15-ping
}

# name -> sources left out: decompiled in src/ThirdParty_LogitechLCD (the same translation unit), so the library's
# copy would only define those functions a second time
EXCLUDE = {
    "g15ping": {"LCDOutput.cpp"},  # src/ThirdParty_LogitechLCD/CLCDOutput.cpp
}

env = dict(os.environ)
env["INCLUDE"] = T + r"\VC\INCLUDE;" + T + r"\SDK\Include"
env["LIB"] = T + r"\VC\LIB;" + T + r"\SDK\Lib"
env["PATH"] = T + r"\VC\Bin;" + env["PATH"]


def run(cmd, cwd):
    p = subprocess.run(
        cmd, cwd=cwd, env=env, capture_output=True, text=True, check=False
    )
    return p.returncode, (p.stdout + p.stderr).strip()


def build(src_root, out_root, name, variant, opt):
    base = os.path.join(src_root, "dl", "ezlcd-" + name)
    incs, cdirs = SOURCES[name]
    files = []
    for d in cdirs:
        files += sorted(glob.glob(os.path.join(base, d, "*.cpp")))
    files = [f for f in files if os.path.basename(f) not in EXCLUDE.get(name, ())]
    wd = os.path.join(
        out_root,
        "build",
        "ezlcd-" + name + ("" if variant == "O2Ob1" else "-" + variant),
    )
    if os.path.exists(wd):
        shutil.rmtree(wd)
    os.makedirs(wd)
    args = ["/nologo", "/c"] + opt + ["/Oy", "/GS", "/EHa", "/Gy", "/GF", "/MT", "/GR"]
    args += ["/D" + d for d in DEFS] + ["/I" + os.path.join(base, i) for i in incs]
    rc, log = run([T + r"\VC\Bin\cl.exe"] + args + files, wd)
    print(name, variant, "cl rc", rc)
    warns = [line for line in log.splitlines() if "error" in line or "warning" in line]
    print("\n".join(warns[:40]) if warns else "no warnings")
    if rc:
        print(log[-3000:])
        sys.exit(1)
    objs = [os.path.splitext(os.path.basename(f))[0] + ".obj" for f in files]
    out = os.path.join(out_root, "built", "ezlcd-%s-%s.lib" % (name, variant))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    if os.path.exists(out):
        os.chmod(out, stat.S_IWRITE)
        os.remove(out)
    rc, l2 = run([T + r"\VC\Bin\lib.exe", "/nologo", "/OUT:" + out] + objs, wd)
    print(l2)
    print(out, len(files), "files:", " ".join(os.path.basename(f) for f in files))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--out", help="Write build/ and built/ under DIR instead of third_party/"
    )
    ap.add_argument("names", nargs="*", default=list(SOURCES))
    args = ap.parse_args()
    src_root = str(daodb.third_party())
    out_root = os.path.abspath(args.out) if args.out else src_root
    for n in args.names:
        build(src_root, out_root, n, "O2Ob1", ["/O2", "/Ob1"])
        build(src_root, out_root, n, "O2", ["/O2"])


if __name__ == "__main__":
    main()
