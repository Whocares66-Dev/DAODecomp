"""Build the open-source static libraries linked by the game (VC++ 2005 SP1):
  - zlib-1.2.3-O2Ob1.lib
  - libjpeg-6b-jmemnobs-O2Ob1.lib   (compiled as C++ via extern "C" wrappers: 304/304 exact incl. _update_box)
  - expat-1.95.7-wchar-dtd-ns-O2Ob1.lib (compiled as C++ via extern "C" wrappers: 259/259 exact incl. _doContent/_doProlog)
  - tinyxml-2.5.3-nostl-O2Ob1.lib   (/DNDEBUG)

(PhysX NxuStream2 and Logitech EZ LCD have their own scripts: build_nxustream.py, build_ezlcd.py.)

Usage:
  python tools/third_party/build.py [--out DIR] [--only zlib,libjpeg,expat,tinyxml]
  --out DIR: write build/ and built/ under DIR instead of third_party/ (for worktree test builds)
"""

import argparse
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import daodb  # noqa: E402

T = Path(os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8"))
BASE_OB1 = [
    "/nologo",
    "/c",
    "/O2",
    "/Ob1",
    "/Oy",
    "/GS",
    "/EHsc",
    "/Gy",
    "/GF",
    "/MT",
    "/GR",
]

ENV = dict(os.environ)
ENV["INCLUDE"] = str(T / "VC" / "INCLUDE") + ";" + str(T / "SDK" / "Include")
ENV["LIB"] = str(T / "VC" / "LIB") + ";" + str(T / "SDK" / "Lib")
ENV["PATH"] = str(T / "VC" / "Bin") + ";" + ENV["PATH"]

ZLIB_FILES = [
    f + ".c"
    for f in "adler32 compress crc32 deflate inffast inflate inftrees trees uncompr zutil".split()
]
JPEG_FILES = [
    f + ".c"
    for f in (
        "jcapimin jcapistd jccoefct jccolor jcdctmgr jchuff jcinit jcmainct jcmarker jcmaster jcomapi jcparam "
        "jcphuff jcprepct jcsample jctrans jdapimin jdapistd jdatadst jdatasrc jdcoefct jdcolor jddctmgr jdhuff "
        "jdinput jdmainct jdmarker jdmaster jdmerge jdphuff jdpostct jdsample jdtrans jerror jfdctflt jfdctfst "
        "jfdctint jidctflt jidctfst jidctint jidctred jquant1 jquant2 jutils jmemmgr jmemnobs"
    ).split()
]
EXPAT_FILES = ["xmlparse.c", "xmlrole.c", "xmltok.c"]
TINYXML_FILES = ["tinyxml.cpp", "tinystr.cpp", "tinyxmlerror.cpp", "tinyxmlparser.cpp"]


def build_lib(
    out_root, libname, srcdir, files, defs=(), extra_inc=(), cpp_extern_c=False
):
    srcdir = Path(srcdir)
    wd = Path(out_root) / "build" / libname
    if wd.exists():
        shutil.rmtree(wd)
    wd.mkdir(parents=True, exist_ok=True)
    incs = list(extra_inc)
    if cpp_extern_c:
        # BioWare compiled expat 1.95.7 and libjpeg 6b with the C++ front-end (e.g. VS /TP): C++ bool/AST codegen
        # matches _doContent (3,280 B), _doProlog (6,000 B), and _update_box (1,031 B) with 0 bytes diff, while
        # extern "C" keeps every public and static symbol unmangled.
        incs.append(str(srcdir))
        inputs = []
        for f in files:
            stem = Path(f).stem
            wrap = wd / (stem + ".cpp")
            wrap.write_text('extern "C" {\n#include "%s"\n}\n' % f, encoding="utf-8")
            inputs.append(str(wrap))
    else:
        inputs = [str(srcdir / f) for f in files]
    args = list(BASE_OB1) + ["/D" + d for d in defs] + ["/I" + str(i) for i in incs]
    cl = subprocess.run(
        [str(T / "VC" / "Bin" / "cl.exe")] + args + inputs,
        cwd=wd,
        env=ENV,
        capture_output=True,
        text=True,
        check=False,
    )
    if cl.returncode != 0:
        print(libname, "FAIL (cl)")
        print((cl.stdout + cl.stderr)[-2500:])
        sys.exit(1)
    objs = [Path(f).stem + ".obj" for f in files]
    built = Path(out_root) / "built"
    built.mkdir(parents=True, exist_ok=True)
    out = built / (libname + ".lib")
    if out.exists():
        out.unlink()
    lb = subprocess.run(
        [str(T / "VC" / "Bin" / "lib.exe"), "/nologo", "/OUT:" + str(out)] + objs,
        cwd=wd,
        env=ENV,
        capture_output=True,
        text=True,
        check=False,
    )
    if lb.returncode != 0:
        print(libname, "FAIL (lib)")
        print((lb.stdout + lb.stderr)[-2500:])
        sys.exit(1)
    print(libname, "OK ->", out)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "--out", help="Write build/ and built/ under DIR instead of third_party/"
    )
    ap.add_argument(
        "--only", help="Comma-separated subset of: zlib,libjpeg,expat,tinyxml"
    )
    args = ap.parse_args()
    src_root = daodb.third_party("src")
    out_root = Path(args.out).resolve() if args.out else daodb.third_party()
    wanted = (
        set(args.only.split(","))
        if args.only
        else {"zlib", "libjpeg", "expat", "tinyxml"}
    )

    if "zlib" in wanted:
        build_lib(
            out_root,
            "zlib-1.2.3-O2Ob1",
            src_root / "zlib-1.2.3" / "zlib-1.2.3",
            ZLIB_FILES,
        )

    if "libjpeg" in wanted:
        js = src_root / "libjpeg-6b" / "jpeg-6b"
        cfg = out_root / "build" / "_jconfig_nobs"
        cfg.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(js / "jconfig.vc", cfg / "jconfig.h")
        build_lib(
            out_root,
            "libjpeg-6b-jmemnobs-O2Ob1",
            js,
            JPEG_FILES,
            extra_inc=[cfg],
            cpp_extern_c=True,
        )

    if "expat" in wanted:
        es = src_root / "expat-1.95.7" / "expat-1.95.7" / "lib"
        build_lib(
            out_root,
            "expat-1.95.7-wchar-dtd-ns-O2Ob1",
            es,
            EXPAT_FILES,
            defs=[
                "XML_UNICODE_WCHAR_T",
                "XML_UNICODE",
                "COMPILED_FROM_DSP",
                "XML_STATIC",
            ],
            cpp_extern_c=True,
        )

    if "tinyxml" in wanted:
        ts = src_root / "tinyxml-2.5.3" / "tinyxml"
        build_lib(
            out_root, "tinyxml-2.5.3-nostl-O2Ob1", ts, TINYXML_FILES, defs=["NDEBUG"]
        )


if __name__ == "__main__":
    main()
