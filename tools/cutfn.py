# cutfn.py file 0xADDR... : remove the annotated definitions (annotation through closing brace, plus a directly preceding "// From" line)
import sys

p = sys.argv[1]
s = open(p, "rb").read().decode()
for addr in sys.argv[2:]:
    a = (
        s.index("// FUNCTION: " + addr + "\n")
        if ("// FUNCTION: " + addr + "\n") in s
        else s.index("// FUNCTION: " + addr + "\r\n")
    )
    pf = s.rfind("// From ", 0, a)
    if pf != -1 and s[pf:a].count("\n") == 1:
        a = pf
    i = s.index("{", a)
    d = 0
    j = i
    while True:
        c = s[j]
        if c == "{":
            d += 1
        elif c == "}":
            d -= 1
            if d == 0:
                break
        j += 1
    j = s.index("\n", j) + 1
    s = s[:a] + s[j:]
open(p, "wb").write(s.encode())
