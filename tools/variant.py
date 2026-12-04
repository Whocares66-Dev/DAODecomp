# usage: variant.py file addr startmarker endmarker variantfile...
# Replaces the text from the line holding startmarker up to the line holding endmarker with each
# variant body, daochecks, keeps the best. Markers may lose leading slashes under MSYS, so they are
# matched anywhere in a line and widened to the line start.
import sys
import subprocess
import re

f, addr, a_m, b_m = sys.argv[1:5]
s0 = open(f, "rb").read().decode("utf-8")
NL = chr(10)
a = s0.index(a_m)
b = s0.index(b_m, a)
a = s0.rfind(NL, 0, a) + 1
b = s0.rfind(NL, 0, b) + 1
crlf = (chr(13) + NL) in s0
best = None
for vf in sys.argv[5:]:
    body = open(vf, "rb").read().decode("utf-8").replace(chr(13), "")
    if crlf:
        body = body.replace(NL, chr(13) + NL)
    s = s0[:a] + body + s0[b:]
    open(f, "wb").write(s.encode("utf-8"))
    r = subprocess.run(
        [sys.executable, "tools/daocheck.py", f],
        capture_output=True,
        text=True,
        check=False,
    )
    out = r.stdout + r.stderr
    m = re.search(
        r"^(MATCH|DIFFERS)\s+0x%s.*\n(?:.*score (\d+))?" % addr.lower(), out, re.M
    )
    sc = (
        0
        if m and m.group(1) == "MATCH"
        else (int(m.group(2)) if m and m.group(2) else 99999)
    )
    if "error C" in out:
        sc = 99999
        print(vf, "COMPILE", re.findall(r"error C.*", out)[:2])
    print(vf, sc, flush=True)
    if best is None or sc < best[0]:
        best = (sc, s)
    if sc == 0:
        break
open(f, "wb").write(best[1].encode("utf-8"))
print("best", best[0])
