"""Readers for an i386 COFF object (what cl /c writes) and a PE32 image (the game's exe).

Adapted from the FNV decompilation's tools/compare.py (originally CC0 1.0).
This adaptation is licensed under GPL-3.0-only; see the repository LICENSE.
"""

import struct
from pathlib import Path

REL32, DIR32, DIR32NB, SECREL = 0x14, 0x06, 0x07, 0x0B


class Coff:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        machine, count, _, symptr, symcount, opts, _ = struct.unpack_from(
            "<HHIIIHH", self.data
        )
        if machine != 0x14C or opts:
            raise ValueError("expected an i386 COFF object")
        self.sections = [None]
        for i in range(count):
            name, _, _, length, raw, relptr, _, relcount, _, flags = struct.unpack_from(
                "<8sIIIIIIHHI", self.data, 20 + i * 40
            )
            if (flags & 0x01000000) and relcount == 0xFFFF and relptr:
                relcount = struct.unpack_from("<I", self.data, relptr)[0] - 1
                relptr += 10
            self.sections.append(
                dict(
                    index=i + 1,
                    name=name.rstrip(b"\0").decode(errors="replace"),
                    flags=flags,
                    data=bytes(length) if raw == 0 else self.data[raw : raw + length],
                    relocs=[
                        struct.unpack_from("<IIH", self.data, relptr + n * 10)
                        for n in range(relcount)
                    ],
                )
            )
        strptr = symptr + symcount * 18
        strings = self.data[strptr:]
        self.symbols = {}
        self.by_name = {}
        i = 0
        while i < symcount:
            rawname, value, section, typ, storage, aux = struct.unpack_from(
                "<8sIhHBB", self.data, symptr + i * 18
            )
            if rawname[:4] == b"\0\0\0\0":
                (off,) = struct.unpack_from("<I", rawname, 4)
                name = strings[off:].split(b"\0", 1)[0].decode(errors="replace")
            else:
                name = rawname.rstrip(b"\0").decode(errors="replace")
            sym = dict(
                index=i,
                name=name,
                value=value,
                section=section,
                type=typ,
                storage=storage,
            )
            if (
                storage == 105 and aux
            ):  # IMAGE_SYM_CLASS_WEAK_EXTERNAL: aux holds the default symbol's index
                (sym["weak_default"],) = struct.unpack_from(
                    "<I", self.data, symptr + (i + 1) * 18
                )
            self.symbols[i] = sym
            self.by_name.setdefault(name, []).append(sym)
            i += 1 + aux

    def defined(self, name):
        c = [s for s in self.by_name.get(name, []) if s["section"] > 0]
        return c[0] if len(c) == 1 else None

    def section_symbols(self, index):
        return [
            s
            for s in self.symbols.values()
            if s["section"] == index and s["storage"] in (2, 3)
        ]


class Pe:
    def __init__(self, path):
        self.data = Path(path).read_bytes()
        (pe,) = struct.unpack_from("<I", self.data, 0x3C)
        if self.data[pe : pe + 4] != b"PE\0\0":
            raise ValueError("expected a PE executable")
        _, count, self.timestamp, _, _, opts, _ = struct.unpack_from(
            "<HHIIIHH", self.data, pe + 4
        )
        optional = pe + 24
        (self.base,) = struct.unpack_from("<I", self.data, optional + 28)
        self.sections = []
        for i in range(count):
            name, vsize, rva, rawsize, raw = struct.unpack_from(
                "<8sIIII", self.data, optional + opts + i * 40
            )
            self.sections.append(
                (name.rstrip(b"\0").decode(errors="replace"), rva, vsize, rawsize, raw)
            )

    def section_of(self, address):
        rva = address - self.base
        for name, start, vsize, _, _ in self.sections:
            if start <= rva < start + max(vsize, 1):
                return name
        return None

    def read(self, address, size):
        rva = address - self.base
        for _, start, vsize, rawsize, raw in self.sections:
            if start <= rva and rva + size <= start + max(vsize, rawsize):
                out = self.data[
                    raw + rva - start : raw + min(rva - start + size, rawsize)
                ]
                return out + bytes(size - len(out))
        raise ValueError("0x%08x+%d is outside the image" % (address, size))

    def tls_start(self):
        for name, rva, *_ in self.sections:
            if name == ".tls":
                return self.base + rva
        return None
