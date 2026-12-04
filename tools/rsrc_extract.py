"""The exe's resources (.rsrc) as a buildable resource script, built again with the VC8-era tools and compared.

  extract  every resource of DAOrigins.exe to build/rsrc/res/ and a script build/rsrc/DAOrigins.rc (UTF-16) in the
           forms rc.exe takes: bitmaps as .bmp files (BITMAP; rc drops the 14-byte file header again), the version
           resource as a VERSIONINFO block decompiled from its bytes, every other type raw (`<name> <type> "<file>"`).
           rc.exe cannot write icons with the exe's numbering (its ICON statement numbers a group's images in a row;
           the exe's group 106 uses images 1-4 and 6-15, group 109 image 5) and reads a numeric type 3 or 14 as an
           icon file, so the icons (RT_ICON, RT_GROUP_ICON) go into a second resource file, build/rsrc/icons.res,
           written here in rc.exe's .res format;
  build    rc.exe (Windows SDK 6.0, C:\\toolchains\\msvc8\\SDK\\Bin) -> rc.res; its entries and icons.res's sorted
           into DAOrigins.res (the exe's data order); cvtres (VC8 SP1) -> DAOrigins.obj; link.exe /DLL /NOENTRY ->
           rsrc_only.dll, so the linker lays out .rsrc;
  update   the same .res entries written into a copy of that DLL with the UpdateResource API -> rsrc_updated.dll;
  compare  for both DLLs: the resource trees (type, name, language, size, code page, data hash) and the .rsrc bytes, the data
           entries' RVAs moved by the two sections' distance (where .rsrc sits follows the layout before it).

The resources are the game's assets: they stay in build/ (ignored), never committed.
Outputs build/rsrc/{DAOrigins.rc, icons.res, res/, rc.res, DAOrigins.res, DAOrigins.obj, rsrc_only.dll,
rsrc_updated.dll, compare.json}.
usage: python tools/rsrc_extract.py [extract] [build] [update] [compare]      (no step named: all four)
"""

import hashlib
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "rsrc"
MSVC = Path(os.environ.get("DAO_MSVC8_ROOT", r"C:\toolchains\msvc8"))
RC = MSVC / "SDK" / "Bin" / "rc.exe"
NO_WINDOW_LOW = 0x08000000 | 0x00004000
RT_BITMAP, RT_ICON, RT_GROUP_ICON, RT_VERSION = 2, 3, 14, 16


def _name(entry):
    return entry.name.string.decode("latin-1") if entry.name else entry.id


def tree(pe):
    """[{type, name, language, size, codepage, sha1, rva, entry_offset}] in directory order."""
    out = []
    for t in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for n in t.directory.entries:
            for lang in n.directory.entries:
                d = lang.data.struct
                data = pe.get_data(d.OffsetToData, d.Size)
                out.append(
                    dict(
                        type=_name(t),
                        name=_name(n),
                        language=lang.id,
                        size=d.Size,
                        codepage=d.CodePage,
                        sha1=hashlib.sha1(data).hexdigest(),
                        rva=d.OffsetToData,
                        entry_offset=d.get_file_offset(),
                    )
                )
    return out


def rc_token(v):
    """A resource name or type as the script writes it: a number, or a name (quoted if not an identifier)."""
    if isinstance(v, int):
        return str(v)
    return (
        v
        if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", v)
        else '"%s"' % v.replace('"', '""')
    )


def rc_string(s):
    return '"%s"' % s.replace("\\", "\\\\").replace('"', '""')


def version_block(data):
    """A VS_VERSIONINFO resource as a VERSIONINFO statement's body (rc.exe writes each value with its terminator)."""

    def node(off):
        length, vlen, typ = struct.unpack_from("<HHH", data, off)
        p, key = off + 6, ""
        while True:
            (c,) = struct.unpack_from("<H", data, p)
            p += 2
            if not c:
                break
            key += chr(c)
        p = (p + 3) & ~3
        value = None
        if vlen:
            n = vlen * 2 if typ == 1 else vlen
            value = data[p : p + n].decode("utf-16-le") if typ == 1 else data[p : p + n]
            p = (p + n + 3) & ~3
        kids = []
        while p < off + length:
            kid, p = node(p)
            kids.append(kid)
            p = (p + 3) & ~3
        return (key, typ, value, kids), off + length

    (key, _, fixed, kids), _ = node(0)
    f = struct.unpack("<13I", fixed)
    ver = lambda ms, ls: "%d,%d,%d,%d" % (ms >> 16, ms & 0xFFFF, ls >> 16, ls & 0xFFFF)  # noqa: E731
    lines = [
        " FILEVERSION " + ver(f[2], f[3]),
        " PRODUCTVERSION " + ver(f[4], f[5]),
        " FILEFLAGSMASK 0x%xL" % f[6],
        " FILEFLAGS 0x%xL" % f[7],
        " FILEOS 0x%xL" % f[8],
        " FILETYPE 0x%xL" % f[9],
        " FILESUBTYPE 0x%xL" % f[10],
        "BEGIN",
    ]

    def emit(k, depth):
        key, typ, value, kids = k
        pad = "    " * depth
        if kids or value is None:
            lines.append("%sBLOCK %s" % (pad, rc_string(key)))
            lines.append(pad + "BEGIN")
            for c in kids:
                emit(c, depth + 1)
            lines.append(pad + "END")
        elif typ == 1:
            lines.append(
                "%sVALUE %s, %s"
                % (
                    pad,
                    rc_string(key),
                    rc_string(value[:-1] if value.endswith("\0") else value),
                )
            )
        else:
            words = struct.unpack("<%dH" % (len(value) // 2), value)
            lines.append(
                "%sVALUE %s, %s"
                % (pad, rc_string(key), ", ".join("0x%x" % w for w in words))
            )

    for k in kids:
        emit(k, 1)
    lines.append("END")
    return lines


def res_entry(typ, name, language, data, flags=0x1010):
    """One resource in rc.exe's .res format (numeric type and name)."""
    hdr = struct.pack("<HHHH", 0xFFFF, typ, 0xFFFF, name)
    hdr = (
        struct.pack("<II", len(data), 8 + len(hdr) + 16)
        + hdr
        + struct.pack("<IHHII", 0, flags, language, 0, 0)
    )
    return hdr + data + bytes(-len(data) % 4)


def extract():
    import pefile

    pe = pefile.PE(str(daodb.EXE))
    (OUT / "res").mkdir(parents=True, exist_ok=True)
    lines = [
        "// The resources of DAOrigins.exe (tools/rsrc_extract.py extract). The icons are in icons.res.",
        "",
    ]
    icons = res_entry(0, 0, 0, b"", 0)  # a .res file starts with an empty entry
    rows = tree(pe)
    for r in rows:
        data = pe.get_data(r["rva"], r["size"])
        f = "res/%s_%s_%d.bin" % (r["type"], r["name"], r["language"])
        (OUT / f).write_bytes(data)
        lang = "LANGUAGE 0x%02X, 0x%02X" % (r["language"] & 0x3FF, r["language"] >> 10)
        if r["type"] in (RT_ICON, RT_GROUP_ICON):
            icons += res_entry(r["type"], r["name"], r["language"], data)
            continue
        if r["type"] == RT_VERSION:
            lines += [lang, "%s VERSIONINFO" % rc_token(r["name"])] + version_block(
                data
            )
            continue
        if r["type"] == RT_BITMAP:
            (hdr,) = struct.unpack_from("<I", data, 0)
            bits, colors = (
                struct.unpack_from("<H", data, 14)[0],
                struct.unpack_from("<I", data, 32)[0],
            )
            palette = 4 * (colors or (1 << bits if bits <= 8 else 0))
            f = f[:-4] + ".bmp"
            (OUT / f).write_bytes(
                b"BM"
                + struct.pack("<IHHI", 14 + len(data), 0, 0, 14 + hdr + palette)
                + data
            )
        lines += [
            lang,
            '%s %s "%s"'
            % (
                rc_token(r["name"]),
                "BITMAP" if r["type"] == RT_BITMAP else rc_token(r["type"]),
                f,
            ),
        ]
    (OUT / "DAOrigins.rc").write_text("\n".join(lines) + "\n", encoding="utf-16")
    (OUT / "icons.res").write_bytes(icons)
    print(
        "extract: %d resources -> %s, %s"
        % (len(rows), OUT / "DAOrigins.rc", OUT / "icons.res")
    )


def run(cmd):
    env = dict(
        os.environ,
        PATH=str(MSVC / "VC" / "Bin")
        + ";"
        + str(MSVC / "Common7" / "IDE")
        + ";"
        + str(RC.parent)
        + ";"
        + os.environ["PATH"],
        INCLUDE=str(MSVC / "SDK" / "Include"),
    )
    r = subprocess.run(
        cmd,
        cwd=str(OUT),
        capture_output=True,
        text=True,
        errors="replace",
        env=env,
        creationflags=NO_WINDOW_LOW,
        check=False,
    )
    if r.returncode:
        raise SystemExit(
            "%s failed (%d):\n%s%s"
            % (Path(cmd[0]).name, r.returncode, r.stdout, r.stderr)
        )
    return r.stdout


def res_entries(data):
    """[(sort key, entry bytes)] of a .res file, its leading empty entry left out."""
    out, p = [], 0
    while p < len(data):
        size, hsize = struct.unpack_from("<II", data, p)
        n = hsize + size + (-size % 4)
        ids = struct.unpack_from("<HHHH", data, p + 8)
        if size or ids[0] != 0xFFFF or ids[1]:
            out.append(
                (
                    (ids[1], ids[3]) if ids[0] == ids[2] == 0xFFFF else (0x10000, 0),
                    data[p : p + n],
                )
            )
        p += n
    return out


def build():
    run([str(RC), "/fo", "rc.res", "DAOrigins.rc"])
    # one .res in the exe's order (by type, then name): cvtres lays the data out in its input's order
    entries = res_entries((OUT / "rc.res").read_bytes()) + res_entries(
        (OUT / "icons.res").read_bytes()
    )
    (OUT / "DAOrigins.res").write_bytes(
        res_entry(0, 0, 0, b"", 0) + b"".join(e for _, e in sorted(entries))
    )
    run(
        [
            str(MSVC / "VC" / "Bin" / "cvtres.exe"),
            "/nologo",
            "/machine:x86",
            "/out:DAOrigins.obj",
            "DAOrigins.res",
        ]
    )
    run(
        [
            str(MSVC / "VC" / "Bin" / "link.exe"),
            "/nologo",
            "/dll",
            "/noentry",
            "/machine:x86",
            "/out:rsrc_only.dll",
            "DAOrigins.obj",
        ]
    )
    print("build: rc.exe, cvtres, link -> %s" % (OUT / "rsrc_only.dll"))


def section(pe, name):
    s = next(x for x in pe.sections if x.Name.rstrip(b"\0") == name)
    return s, s.get_data()[: s.Misc_VirtualSize]


def write_resources(target):
    """Every resource of DAOrigins.res written into the image `target` with the Windows UpdateResource API (all old
    ones deleted first): the exe's .rsrc layout (directory version 4.0, the build machine's ANSI code page in the
    data entries, data aligned to 4) is this writer's, not cvtres's."""
    import ctypes
    from ctypes import wintypes

    k = ctypes.WinDLL("kernel32", use_last_error=True)
    k.BeginUpdateResourceW.restype = wintypes.HANDLE
    k.BeginUpdateResourceW.argtypes = [wintypes.LPCWSTR, wintypes.BOOL]
    k.UpdateResourceW.argtypes = [
        wintypes.HANDLE,
        ctypes.c_void_p,
        ctypes.c_void_p,
        wintypes.WORD,
        ctypes.c_void_p,
        wintypes.DWORD,
    ]
    k.EndUpdateResourceW.argtypes = [wintypes.HANDLE, wintypes.BOOL]
    h = k.BeginUpdateResourceW(str(target), True)
    if not h:
        raise SystemExit("BeginUpdateResource failed: %d" % ctypes.get_last_error())
    for _, e in res_entries((OUT / "DAOrigins.res").read_bytes()):
        size, hsize = struct.unpack_from("<II", e, 0)
        _, typ, _, name = struct.unpack_from("<HHHH", e, 8)
        (lang,) = struct.unpack_from("<H", e, hsize - 10)
        data = ctypes.create_string_buffer(e[hsize : hsize + size], size)
        if not k.UpdateResourceW(h, typ, name, lang, data, size):
            raise SystemExit("UpdateResource failed: %d" % ctypes.get_last_error())
    if not k.EndUpdateResourceW(h, False):
        raise SystemExit("EndUpdateResource failed: %d" % ctypes.get_last_error())


def update():
    """The same resources written into a copy of the resource-only DLL (rsrc_updated.dll)."""
    import shutil

    target = OUT / "rsrc_updated.dll"
    shutil.copyfile(OUT / "rsrc_only.dll", target)
    write_resources(target)
    print("update: UpdateResource -> %s" % target)


def compare_one(exe, path):
    import pefile

    ours = pefile.PE(str(path))
    xt, ot = tree(exe), tree(ours)
    key = lambda r: (r["type"], r["name"], r["language"])  # noqa: E731
    xk, ok = {key(r): r for r in xt}, {key(r): r for r in ot}
    tree_diffs = []
    for k in sorted(xk.keys() | ok.keys(), key=str):
        a, b = xk.get(k), ok.get(k)
        if not a or not b:
            tree_diffs.append(dict(resource=k, exe=bool(a), ours=bool(b)))
            continue
        d = {f: (a[f], b[f]) for f in ("size", "codepage", "sha1") if a[f] != b[f]}
        if d:
            tree_diffs.append(dict(resource=k, **d))
    xs, xb = section(exe, b".rsrc")
    os_, ob = section(ours, b".rsrc")
    delta = xs.VirtualAddress - os_.VirtualAddress
    ob = bytearray(ob)
    for (
        r
    ) in ot:  # the data entries' RVAs, as they would be at the exe's section address
        off = r["entry_offset"] - os_.PointerToRawData
        ob[off : off + 4] = (r["rva"] + delta).to_bytes(4, "little")
    n = min(len(xb), len(ob))
    diff = [i for i in range(n) if xb[i] != ob[i]]
    first_data = min(r["rva"] for r in xt) - xs.VirtualAddress
    out = dict(
        resources=dict(exe=len(xt), ours=len(ot)),
        order_same=[key(r) for r in xt] == [key(r) for r in ot],
        data_identical=sum(1 for k in xk if k in ok and xk[k]["sha1"] == ok[k]["sha1"]),
        tree_differences=tree_diffs,
        size=dict(exe=len(xb), ours=len(ob)),
        rva=dict(exe=xs.VirtualAddress, ours=os_.VirtualAddress),
        bytes_differ=len(diff) + abs(len(xb) - len(ob)),
        differ_in_directory=sum(1 for i in diff if i < first_data),
        first_differences=[
            "+0x%x exe %02x ours %02x" % (i, xb[i], ob[i]) for i in diff[:12]
        ],
    )
    print(
        "%s: %d resources (ours %d), %d with identical data, same order: %s, tree differences: %d; .rsrc %d bytes "
        "(ours %d), %d differ (%d in the directory)"
        % (
            path.name,
            len(xt),
            len(ot),
            out["data_identical"],
            out["order_same"],
            len(tree_diffs),
            len(xb),
            len(ob),
            out["bytes_differ"],
            out["differ_in_directory"],
        )
    )
    for d in tree_diffs[:4]:
        print("  ", d)
    for d in out["first_differences"][:4]:
        print("  ", d)
    return out


def compare():
    import pefile

    exe = pefile.PE(str(daodb.EXE))
    out = {
        p: compare_one(exe, OUT / p)
        for p in ("rsrc_only.dll", "rsrc_updated.dll")
        if (OUT / p).exists()
    }
    (OUT / "compare.json").write_text(
        json.dumps(out, indent=1, default=str), encoding="utf-8"
    )


def main():
    all_steps = ("extract", "build", "update", "compare")
    steps = [a for a in sys.argv[1:] if a in all_steps] or list(all_steps)
    OUT.mkdir(parents=True, exist_ok=True)
    for s in steps:
        globals()[s]()


if __name__ == "__main__":
    main()
