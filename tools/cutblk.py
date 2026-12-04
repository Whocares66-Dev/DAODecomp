# cutblk.py file head... : removes each top-level block starting at a line equal to head (brace matched, through ';')
import sys

p = sys.argv[1]
s = open(p, "rb").read().decode()
for head in sys.argv[2:]:
    a = s.index(head + "\n") if (head + "\n") in s else s.index(head + "\r\n")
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
