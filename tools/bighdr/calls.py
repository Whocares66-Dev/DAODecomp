"""List the calls a function in the exe makes, with the address library's names.
usage: python tools/bighdr/calls.py <address> [max bytes]
"""

import sys
from pathlib import Path

import capstone
import pefile

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import daodb  # noqa: E402

a = int(sys.argv[1], 16)
n = int(sys.argv[2]) if len(sys.argv) > 2 else 0x200
pe = pefile.PE(str(daodb.EXE), fast_load=True)
t = daodb.table()
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
b = pe.get_data(a - pe.OPTIONAL_HEADER.ImageBase, n)
print(hex(a), (t.get(a) or {}).get("name"))
for i in md.disasm(b, a):
    if i.mnemonic == "call" and i.op_str.startswith("0x"):
        c = int(i.op_str, 16)
        print("  %x call %s %s" % (i.address, i.op_str, (t.get(c) or {}).get("name")))
    if i.mnemonic.startswith("ret") and i.address > a + 4:
        break
