"""Shared loaders for the .rdata/.data/.bss closure ledger (GOG exe vs our pure link)."""

import bisect
import csv
import json
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "link"))
import daodb  # noqa: E402
import pefile  # noqa: E402


class Image:
    def __init__(self, path):
        self.path = str(path)
        self.pe = pefile.PE(self.path, fast_load=True)
        self.pe.parse_data_directories(
            directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]]
        )
        self.ib = self.pe.OPTIONAL_HEADER.ImageBase
        self.img = self.pe.get_memory_mapped_image()
        self.sec = {}
        for s in self.pe.sections:
            n = s.Name.rstrip(b"\0").decode()
            self.sec[n] = (
                self.ib + s.VirtualAddress,
                s.Misc_VirtualSize,
                s.SizeOfRawData,
            )
        self.relocs = set()
        for b in getattr(self.pe, "DIRECTORY_ENTRY_BASERELOC", []):
            for e in b.entries:
                if e.type == 3:
                    self.relocs.add(e.rva + self.ib)
        self.dirs = {
            d.name: (d.VirtualAddress + self.ib if d.VirtualAddress else 0, d.Size)
            for d in self.pe.OPTIONAL_HEADER.DATA_DIRECTORY
        }

    def d(self, va):
        return struct.unpack_from("<I", self.img, va - self.ib)[0]

    def b(self, va, n):
        return bytes(self.img[va - self.ib : va - self.ib + n])

    def section_of(self, va):
        for n, (s, vs, _r) in self.sec.items():
            if s <= va < s + vs:
                return n
        return None


def gog():
    return Image(daodb.EXE)


MAP_SEC = re.compile(r"^ (\d{4}):([0-9a-f]{8}) ([0-9a-f]{8})H (\S+)\s+(\S+)")
MAP_SYM = re.compile(
    r"^ (\d{4}):([0-9a-f]{8})\s+(\S+)\s+([0-9a-f]{8})( f)?( i)?\s+(\S.*)?$"
)


class MapFile:
    def __init__(self, path):
        self.groups = []  # (secno, off, len, name)
        self.syms = []  # (va, name, obj, is_func, static)
        static = False
        started = False
        for line in Path(path).read_text(encoding="latin-1").splitlines():
            line = line.rstrip("\r")
            m = MAP_SEC.match(line)
            if m and not started:
                self.groups.append(
                    (
                        int(m.group(1)),
                        int(m.group(2), 16),
                        int(m.group(3), 16),
                        m.group(4),
                    )
                )
                continue
            if "Publics by Value" in line:
                started = True
                continue
            if line.startswith(" Static symbols"):
                static = True
                continue
            if started:
                m = MAP_SYM.match(line)
                if m and m.group(1) != "0000":
                    obj = (m.group(7) or "").strip()
                    self.syms.append(
                        (int(m.group(4), 16), m.group(3), obj, bool(m.group(5)), static)
                    )
        self.syms.sort()
        self.vas = [s[0] for s in self.syms]
        self.by_name = defaultdict(list)
        for s in self.syms:
            self.by_name[s[1]].append(s)

    def group_va(self, ib, sec_starts):
        """[(va, len, name)] of the section groups."""
        return [(sec_starts[g[0]] + g[1], g[2], g[3]) for g in self.groups]

    def at_or_before(self, va):
        i = bisect.bisect_right(self.vas, va) - 1
        return self.syms[i] if i >= 0 else None

    def in_range(self, lo, hi):
        i = bisect.bisect_left(self.vas, lo)
        j = bisect.bisect_left(self.vas, hi)
        return self.syms[i:j]


def addrlib_functions():
    """sorted GOG function start addresses from the address library (functions only)."""
    out = []
    with open(daodb.ADDRLIB / "data" / "addresses.csv", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["kind"] == "function" and r["gog-1.05"]:
                out.append((int(r["gog-1.05"], 16), r["name"], int(r["id"])))
    out.sort()
    return out


def addrlib_all():
    out = {}
    with open(daodb.ADDRLIB / "data" / "addresses.csv", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["gog-1.05"]:
                out.setdefault(
                    int(r["gog-1.05"], 16), (r["kind"], r["name"], int(r["id"]))
                )
    return out


def load_manifest(root):
    return json.loads(
        (Path(root) / "build" / "link" / "plain" / "manifest.json").read_text(
            encoding="utf-8"
        )
    )


def annotated(manifest):
    """{exe address: src} of annotated functions, {src: [addresses]}."""
    at, by = {}, defaultdict(list)
    for src, row in manifest.items():
        for r in row.get("results") or []:
            a = r.get("address")
            if a and a != "?":
                v = int(a, 16)
                at.setdefault(v, src)
                by[src].append(v)
    return at, by


def learned(manifest):
    """name -> {exe address: [srcs]} from every unit's learned bindings (plus the annotated symbols)."""
    out = defaultdict(lambda: defaultdict(list))
    for src, row in manifest.items():
        for r in row.get("results") or []:
            for n, a in (r.get("learned") or {}).items():
                out[n][int(a, 16)].append(src)
            if r.get("symbol") and r.get("address", "?") != "?":
                out[r["symbol"]][int(r["address"], 16)].append(src)
    return out
