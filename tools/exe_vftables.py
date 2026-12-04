import sys
import struct

sys.path.insert(0, "tools")
import daodb
import csv

data = open(daodb.EXE, "rb").read()
e = struct.unpack_from("<I", data, 0x3C)[0]
nsec = struct.unpack_from("<H", data, e + 6)[0]
opt = struct.unpack_from("<H", data, e + 20)[0]
ib = struct.unpack_from("<I", data, e + 24 + 28)[0]
secs = []
for i in range(nsec):
    o = e + 24 + opt + i * 40
    va, vs, raw, rs = (
        struct.unpack_from("<IIII", data, o + 8)[0],
        struct.unpack_from("<I", data, o + 8)[0],
        0,
        0,
    )
    vsz, va, rsz, rp = struct.unpack_from("<IIII", data, o + 8)
    secs.append((ib + va, vsz, rp))


def rd(a):
    for va, vs, rp in secs:
        if va <= a < va + vs:
            return struct.unpack_from("<I", data, rp + a - va)[0]


names = {}
for r in csv.reader(
    open(
        str(daodb.ADDRLIB / "data" / "addresses.csv"),
        encoding="utf-8",
        errors="replace",
    )
):
    try:
        names[int(r[4], 16)] = r[2]
    except (ValueError, IndexError):
        pass
a = int(sys.argv[1], 16)
n = int(sys.argv[2])
for i in range(n):
    v = rd(a + 4 * i)
    print(i, hex(i * 4), "0x%08X" % v, names.get(v, ""))
