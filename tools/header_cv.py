"""Read VC8 CodeView layout records. All offsets and byte counts here are compiler outputs."""

import re
import struct

from header_gen import arguments

U16 = struct.Struct("<H").unpack_from
U32 = struct.Struct("<I").unpack_from


def numeric(data, pos):
    (value,) = U16(data, pos)
    if value < 0x8000:
        return value, pos + 2
    formats = {
        0x8000: "b",
        0x8001: "h",
        0x8002: "H",
        0x8003: "i",
        0x8004: "I",
        0x8009: "q",
        0x800A: "Q",
    }
    fmt = "<" + formats[value]
    return struct.unpack_from(fmt, data, pos + 2)[0], pos + 2 + struct.calcsize(fmt)


def string(data, pos):
    end = data.index(0, pos)
    return data[pos:end].decode("utf8", "replace"), end + 1


# CV's built-in x86 types. Near32 pointer types encode the pointee in their low byte.
SCALARS = {
    0x03: ("void", None),
    0x10: ("signed char", 1),
    0x20: ("unsigned char", 1),
    0x11: ("short", 2),
    0x21: ("unsigned short", 2),
    0x12: ("long", 4),
    0x22: ("unsigned long", 4),
    0x13: ("__int64", 8),
    0x23: ("unsigned __int64", 8),
    0x30: ("bool", 1),
    0x31: ("bool", 2),
    0x32: ("bool", 4),
    0x40: ("float", 4),
    0x41: ("double", 8),
    0x70: ("char", 1),
    0x71: ("wchar_t", 2),
    0x72: ("short", 2),
    0x73: ("unsigned short", 2),
    0x74: ("int", 4),
    0x75: ("unsigned int", 4),
    0x76: ("__int64", 8),
    0x77: ("unsigned __int64", 8),
}


def normalized(name):
    return re.sub(
        r"\s*([<>,*&])\s*", r"\1", re.sub(r"\b(?:class|struct|enum) ", "", name)
    ).strip()


class Types:
    def __init__(self, data):
        self.records = {}
        self.classes = {}
        self.names = {}
        self.polymorphic = set()
        pos = 4  # CV_SIGNATURE_C13
        while pos < len(data):
            size, kind = struct.unpack_from("<HH", data, pos)
            self.records[0x1000 + len(self.records)] = (
                kind,
                data[pos + 4 : pos + 2 + size],
            )
            pos += size + 2
        for idx, (kind, raw) in self.records.items():
            if kind in (0x1504, 0x1505, 0x1506):  # LF_CLASS, LF_STRUCTURE, LF_UNION
                size, end = numeric(raw, 8 if kind == 0x1506 else 16)
                name = normalized(string(raw, end)[0])
                self.names[idx] = name
                if not U16(raw, 2)[0] & 0x80:  # exclude forward references
                    self.classes[name] = size, U32(raw, 4)[0]
                    if kind != 0x1506 and U32(raw, 12)[0]:
                        self.polymorphic.add(name)

    def describe(self, idx):
        if idx < 0x1000:
            name, width = SCALARS.get(idx & 255, ("CV_%04x" % idx, None))
            return (name + "*", 4, width) if idx >> 8 == 4 else (name, width, None)
        kind, raw = self.records[idx]
        if idx in self.names:
            name = self.names[idx]
            width = self.classes.get(name, (None,))[0]
            # sizeof(value_type) for vector<T>; the allocator is a default argument in the RTTI spelling.
            stride = None
            if name.startswith("std::vector<"):
                elem = arguments(name[len("std::vector<") : -1])[0]
                stride = self.named_size(elem)
            return name, width, stride
        if kind == 0x1001:  # LF_MODIFIER
            name, width, stride = self.describe(U32(raw, 0)[0])
            (flags,) = U16(raw, 4)
            return (
                ("const " if flags & 1 else "")
                + ("volatile " if flags & 2 else "")
                + name,
                width,
                stride,
            )
        if kind == 0x1002:  # VC8 uses zero for the ordinary near32 pointer size
            target, attrs = struct.unpack_from("<II", raw)
            mode = (attrs >> 5) & 7
            if mode in (2, 3):
                return "member pointer", (attrs >> 13) & 63 or None, None
            name, width, _ = self.describe(target)
            return name + ("&" if mode == 1 else "*"), 4, width
        if kind == 0x1503:  # LF_ARRAY
            width, _ = numeric(raw, 8)
            name, elem, _ = self.describe(U32(raw, 0)[0])
            return "%s[%s]" % (name, width // elem if elem else ""), width, elem
        if kind == 0x1507:  # LF_ENUM
            width = self.describe(U32(raw, 4)[0])[1]
            return string(raw, 12)[0], width, None
        if kind == 0x1205:
            return "bitfield", None, None
        return "CV_%04x" % kind, None, None

    def named_size(self, name):
        if name.endswith("*"):
            return 4
        if name in self.classes:
            return self.classes[name][0]
        return dict(SCALARS.values()).get(name)

    def layout(self, name):
        size, idx = self.classes[name]
        result = dict(size=size, fields=[], bases=[], complete=True)
        while idx:
            kind, raw = self.records[idx]
            idx = 0
            pos = 0
            while pos < len(raw):
                (kind,) = U16(raw, pos)
                pos += 2
                if kind in (0x150D, 0x1400):  # member / nonvirtual base
                    (typ,) = U32(raw, pos + 2)
                    off, pos = numeric(raw, pos + 6)
                    typename, width, stride = self.describe(typ)
                    if kind == 0x1400:
                        result["bases"].append(dict(name=typename, offset=off))
                    else:
                        member, pos = string(raw, pos)
                        result["fields"].append(
                            dict(
                                name=member,
                                type=typename,
                                offset=off,
                                width=width,
                                stride=stride,
                            )
                        )
                elif kind in (0x1401, 0x1402):  # LF_[I]VBCLASS
                    (typ,) = U32(raw, pos + 2)
                    _, pos = numeric(raw, pos + 10)
                    _, pos = numeric(raw, pos)
                    if kind == 0x1401:
                        result["bases"].append(
                            dict(name=self.names.get(typ), offset=None)
                        )
                elif kind in (0x150E, 0x150F, 0x1510, 0x1511, 0x1512, 0x1403):
                    (attr,) = U16(raw, pos)
                    pos += 6
                    if kind == 0x1511 and (attr >> 2) & 7 in (
                        4,
                        6,
                    ):  # introducing virtual
                        pos += 4
                    _, pos = string(raw, pos)
                elif kind in (
                    0x1404,
                    0x1409,
                    0x140A,
                ):  # continuation, vftable pointer, friend class
                    if kind == 0x1404:
                        (idx,) = U32(raw, pos + 2)
                    pos += 6
                elif kind == 0x1502:  # enumerator
                    _, pos = numeric(raw, pos + 2)
                    _, pos = string(raw, pos)
                else:
                    result["complete"] = False
                    return result
                pos = (pos + 3) & ~3
        return result
