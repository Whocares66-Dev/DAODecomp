#!/usr/bin/env python3
"""Fetch and unpack what the game was built with beyond the VC8 SP1 compiler: the VC8 SP1 security updates' runtime
libraries and the NVIDIA PhysX SDK 2.8.1. Nothing is installed; everything lands outside the repo, under C:\\toolchains.

usage: python tools/third_party/fetch_toolchain_extras.py [--only kb971090|kb2538218|physx281|psdk2003sp1]

Each download is checked against the sha256 recorded here (BUILD.md §2 has the same table and what
each item was shown to do). Needs curl and 7z on PATH; the PhysX MSI is unpacked with `msiexec /a` (an administrative
image: files only, no install), after its Authenticode signature is checked (NVIDIA Corporation).
"""

import argparse
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(r"C:\toolchains")
DL = ROOT / "dl"
ITEMS = {
    # VC8 SP1 ATL security update, 8.0.50727.4053: the game's CRT is this one or later (27 stdio internals match
    # only it, not SP1 as shipped)
    "kb971090": dict(
        url="https://download.microsoft.com/download/d/2/3/d23f9f62-3dee-4ec0-b3b9-d64e9f573d1f/VS80sp1-KB971090-X86-INTL.exe",
        sha256="38494dccecaa3fec1fd7b1cd9b93df5f77bee7305971513364e8fcf9339d3618",
        out=ROOT / "msvc8-kb971090" / "VC" / "LIB",
    ),
    # VC8 SP1 MFC security update, 8.0.50727.6195
    "kb2538218": dict(
        url="https://download.microsoft.com/download/6/e/d/6ed5f16d-2584-43b0-98c5-b9ecb66dcf23/VS80sp1-KB2538218-v2-X86-INTL.exe",
        sha256="353c714bd36976afac1bfe6327c525bb2a9ce4ac9d5f3421b24ea841ad2d1ead",
        out=ROOT / "msvc8-kb2538218" / "VC" / "LIB",
    ),
    # Windows Server 2003 SP1 Platform SDK 5.2.3790.1830: its import libraries (kernel32, user32, gdi32, advapi32, shell32,
    # winmm, version, netapi32, psapi, ole32) carry the hints the exe's import tables have (kernel32
    # QueryPerformanceCounter 675); the Vista SDK's do not (852). Only Lib\*.lib is taken, from a data image.
    "psdk2003sp1": dict(
        url="https://download.microsoft.com/download/7/5/e/75ec7f04-4c8c-4f38-b582-966e76602643/5.2.3790.1830.15.PlatformSDK_Svr2003SP1_rtm.img",
        sha256="7ef138b07a8ed2e008371d8602900eb68e86ac2a832d16b53f462a9e64f24d53",
        out=ROOT / "psdk-2003sp1" / "Lib",
    ),
    # the game passes NX_PHYSICS_SDK_VERSION 0x02080100; NxuStream2 (the NXU:: classes) is in Tools\
    "physx281": dict(
        url="https://developer.download.nvidia.com/PhysX/2.8.1/PhysX_2.8.1_SDK_Core.msi",
        sha256="d9fd474efc602c1428420759d31be4ced6c027bbbe5b76fc83fda6372d17b501",
        out=ROOT / "physx281",
    ),
}
LIBS = ("libcmt", "libcpmt", "oldnames", "RunTmChk")


def fetch(name, it):
    d = DL / name
    d.mkdir(parents=True, exist_ok=True)
    f = d / it["url"].rsplit("/", 1)[1]
    if not f.exists():
        subprocess.run(["curl", "-sSL", "-o", str(f), it["url"]], check=True)
    h = hashlib.sha256(f.read_bytes()).hexdigest()
    if h != it["sha256"]:
        sys.exit("%s: sha256 %s, expected %s" % (f, h, it["sha256"]))
    return f


def machine_i386(path):
    """True if most of the archive's object members are x86 (machine 0x14C), not x64 (0x8664) or IA64 (0x200)."""
    from collections import Counter

    d = path.read_bytes()
    seen, p = Counter(), 8
    while p + 60 <= len(d):
        size = int(d[p + 48 : p + 58].strip() or 0)
        body = d[p + 60 : p + 62]
        if body != b"\x00\x00":  # import and anonymous objects start 0x0000
            seen[body] += 1
        p += 60 + size + (size & 1)
    return bool(seen) and seen.most_common(1)[0][0] == b"\x4c\x01"


def update_libs(name, it):
    exe = fetch(name, it)
    x = DL / name / "x"
    cab = DL / name / "cab"
    for p in (x, cab):
        shutil.rmtree(p, ignore_errors=True)
        p.mkdir()
    subprocess.run(
        ["7z", "x", "-y", "-o" + str(x), str(exe)], check=True, capture_output=True
    )
    msp = next(x.glob("*.msp"))
    subprocess.run(
        ["7z", "x", "-y", "-o" + str(x / "msp"), str(msp)],
        check=True,
        capture_output=True,
    )
    payload = max(
        (p for p in (x / "msp").iterdir() if p.is_file()),
        key=lambda p: p.stat().st_size,
    )
    subprocess.run(
        ["7z", "x", "-y", "-o" + str(cab), str(payload)],
        check=True,
        capture_output=True,
    )
    it["out"].mkdir(parents=True, exist_ok=True)
    for lib in LIBS:
        # the payload holds x86, x64 and IA64 copies under similar names: take the x86 one
        # (x86 is the one with no number, FL_<lib>_lib_____X86.*; checked by machine where the members show one)
        x86 = [
            p
            for p in cab.iterdir()
            if p.name.lower().startswith("fl_%s_lib_____x86" % lib.lower())
        ]
        if lib in ("libcmt", "libcpmt"):
            x86 = [p for p in x86 if machine_i386(p)]
        if len(x86) != 1:
            sys.exit("%s: %d x86 candidates for %s" % (name, len(x86), lib))
        shutil.copyfile(x86[0], it["out"] / (lib + ".lib"))
        print("%s: %s.lib -> %s" % (name, lib, it["out"]))


def psdk(name, it):
    img = fetch(name, it)
    x = DL / name / "x"
    shutil.rmtree(x, ignore_errors=True)
    x.mkdir()
    cab = "PSDK-SDK_Core_BLD-common.1.cab"
    subprocess.run(
        ["7z", "e", "-y", "-o" + str(x), str(img), "Setup\\" + cab],
        check=True,
        capture_output=True,
    )
    subprocess.run(
        ["7z", "e", "-y", "-o" + str(x / "libs"), str(x / cab), "*_Lib.*", "*_lib.*"],
        check=True,
        capture_output=True,
    )
    it["out"].mkdir(parents=True, exist_ok=True)
    for p in (x / "libs").iterdir():  # Kernel32_Lib.<guid> -> Kernel32.lib
        shutil.copyfile(p, it["out"] / (p.name.lower().split("_lib.")[0] + ".lib"))
    print("%s -> %s" % (name, it["out"]))


def physx(name, it):
    msi = fetch(name, it)
    sig = subprocess.run(
        [
            "powershell",
            "-NoProfile",
            "-Command",
            "$s=Get-AuthenticodeSignature '%s'; $s.Status.ToString() + '|' + $s.SignerCertificate.Subject"
            % msi,
        ],
        capture_output=True,
        text=True,
        check=False,
    ).stdout.strip()
    if not sig.startswith("Valid|CN=NVIDIA Corporation"):
        sys.exit("%s: signature %s" % (msi, sig))
    it["out"].mkdir(parents=True, exist_ok=True)
    subprocess.run(
        ["msiexec", "/a", str(msi), "/qn", "TARGETDIR=" + str(it["out"])], check=True
    )
    print("%s -> %s" % (name, it["out"]))


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("--only", choices=sorted(ITEMS))
    a = ap.parse_args()
    for name, it in ITEMS.items():
        if a.only and name != a.only:
            continue
        {"physx281": physx, "psdk2003sp1": psdk}.get(name, update_libs)(name, it)


if __name__ == "__main__":
    main()
