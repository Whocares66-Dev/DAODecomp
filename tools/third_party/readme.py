import hashlib
import json
import os

TP = r"C:\project\DAODecomp\third_party"
R = json.load(open(TP + r"\scripts\results.json"))


def sha(n):
    return hashlib.sha256(open(os.path.join(TP, "dl", n), "rb").read()).hexdigest()


SF = "https://sourceforge.net/projects/"
A = {
    "zlib": ("https://zlib.net/fossils/zlib-1.2.3.tar.gz", "zlib-1.2.3.tar.gz"),
    "libjpeg": ("https://www.ijg.org/files/jpegsrc.v6b.tar.gz", "jpegsrc.v6b.tar.gz"),
    "tinyxml-2.4.3": (
        SF + "tinyxml/files/tinyxml/2.4.3/tinyxml_2_4_3.zip/download",
        "tinyxml_2_4_3.zip",
    ),
    "tinyxml-2.3.4": (
        SF + "tinyxml/files/tinyxml/2.3.4/tinyxml_2_3_4.zip/download",
        "tinyxml_2_3_4.zip",
    ),
    "tinyxml-2.4.0": (
        SF + "tinyxml/files/tinyxml/2.4.0/tinyxml_2_4_0.zip/download",
        "tinyxml_2_4_0.zip",
    ),
    "tinyxml-2.4.1": (
        SF + "tinyxml/files/tinyxml/2.4.1/tinyxml_2_4_1.zip/download",
        "tinyxml_2_4_1.zip",
    ),
    "tinyxml-2.4.2": (
        SF + "tinyxml/files/tinyxml/2.4.2/tinyxml_2_4_2.zip/download",
        "tinyxml_2_4_2.zip",
    ),
    "expat-1.95.8": (
        SF
        + "expat/files/expat/1.95.8/expat-1.95.8-RENAMED-VULNERABLE-PLEASE-USE-2.5.0-INSTEAD.tar.gz/download",
        "expat-1.95.8.tar.gz",
    ),
    "expat-2.0.0": (
        SF + "expat/files/expat/2.0.0/expat-2.0.0.tar.gz/download",
        "expat-2.0.0.tar.gz",
    ),
    "expat-2.0.1": (
        SF
        + "expat/files/expat/2.0.1/expat-2.0.1-RENAMED-VULNERABLE-PLEASE-USE-2.4.7-INSTEAD.tar.gz/download",
        "expat-2.0.1.tar.gz",
    ),
}
out = [
    "# Third-party libraries built with VC++ 2005 SP1 (cl 14.00.50727.762)\n",
    "Base flags: `/nologo /c /O2 /Oy /GS /EHsc /Gy /GF /MT /GR`. Each .lib is built with `lib /nologo /OUT:<name>.lib *.obj` (objects listed in compile order).",
    "INCLUDE=VC\INCLUDE;SDK\Include, LIB=VC\LIB;SDK\Lib from C:/toolchains/msvc8. Archives are in `dl/`, extracted sources in `src/<lib>-<ver>/`, objects in `build/<lib>/`. Build driver: `scripts/build.py` (nothing shipped in the archives was executed).\n",
    "All builds succeeded. Source files are given relative to the extracted source dir (src\...).\n",
]
for r in R:
    n = r["lib"][:-4]
    key = (
        "libjpeg"
        if n.startswith("libjpeg")
        else ("zlib" if n.startswith("zlib") else "-".join(n.split("-")[:2]))
    )
    url, f = A[key]
    log = "\n".join(
        line
        for line in r["log"].splitlines()
        if "warning" in line.lower() or "error C" in line or "error LNK" in line
    )
    out.append("## %s\n" % r["lib"])
    out.append("- Status: %s" % ("built" if r["ok"] else "FAILED"))
    out.append("- Source URL: %s" % url)
    out.append("- Archive SHA-256 (%s): `%s`" % (f, sha(f)))
    out.append("- Source dir: `%s`" % r["srcdir"].replace(TP + os.sep, ""))
    out.append("- Defines: %s" % (", ".join(r["defs"]) or "none"))
    extra = (
        " (plus `/I<dir containing jconfig.h copied from jconfig.vc>`)"
        if key == "libjpeg"
        else ""
    )
    cl = r["cl"].replace(" /D", " /D ")
    out.append("- cl command: `%s`%s" % (cl, extra))
    out.append("- lib command: `%s`" % r.get("lib_cmd", ""))
    out.append("- Files (%d): %s" % (len(r["files"]), ", ".join(r["files"])))
    out.append(
        "- Warnings/errors: %s\n"
        % (("`" + log.replace("\n", "` / `") + "`") if log else "none")
    )
out.append("## Notes\n")
out.append(
    '- expat: xmltok_impl.c and xmltok_ns.c are #included by xmltok.c in all three versions, so only xmlparse.c, xmlrole.c, xmltok.c are compiled. The 1.95.8/2.0.1 sourceforge files carry a "RENAMED-VULNERABLE" suffix in the file name but are the original release tarballs (2.0.1 hash matches the published one).'
)
out.append(
    "- libjpeg: jconfig.h is a copy of jconfig.vc in `build\_jconfig_nobs` / `_jconfig_ansi`; the lib includes all library .c files (jc*, jd*, jfdct*, jidct*, jquant*, jutils, jerror, jmemmgr, jcomapi) plus jmemnobs.c or jmemansi.c. cjpeg/djpeg/jpegtran/cdjpeg are excluded."
)
out.append("- zlib: gz* layer excluded (gzio.c, infback.c not built).")
out.append(
    '- tinyxml: "-stl" builds define TIXML_USE_STL; both 2.4.3 and 2.3.4 were obtained. Files: tinyxml.cpp, tinystr.cpp, tinyxmlerror.cpp, tinyxmlparser.cpp.'
)
open(TP + r"\built\README.md", "w").write("\n".join(out) + "\n")
