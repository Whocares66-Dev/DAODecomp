"""Merge one-object source files into one translation unit in the exe's address order.

usage: python tools/tu_merge.py OUT.cpp IN1.cpp IN2.cpp ...
Each input is split into a preamble (everything before its first function block) and blocks. A block starts at the
comment run directly above a `// FUNCTION:` line (or at a `// From ` line) and runs to the next block's start; it is
keyed by the lowest address it annotates. Preambles are merged line by line in input order, dropping repeats;
#include lines are normalised to the include/ form so the same header is not listed twice.
"""

import re
import sys
from pathlib import Path

FUNC = re.compile(r"^\s*//\s*FUNCTION:\s*(0x[0-9A-Fa-f]+)")


def split(text):
    lines = text.splitlines()
    starts = []
    i = 0
    while i < len(lines):
        if FUNC.match(lines[i]):
            j = i
            while (
                j > 0
                and lines[j - 1].lstrip().startswith("//")
                and not FUNC.match(lines[j - 1])
            ):
                j -= 1
            if not starts or j > starts[-1]:
                starts.append(j)
            # skip the rest of this FUNCTION run (several annotations on one block)
            while i + 1 < len(lines) and FUNC.match(lines[i + 1]):
                i += 1
        i += 1
    if not starts:
        return lines, []
    pre = lines[: starts[0]]
    blocks = []
    for k, s in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else len(lines)
        body = lines[s:e]
        while body and not body[-1].strip():
            body.pop()
        addrs = [int(m.group(1), 16) for m in (FUNC.match(line) for line in body) if m]
        blocks.append((min(addrs), body))
    return pre, blocks


def norm_include(line):
    m = re.match(r'^\s*#\s*include\s*"(?:\.\./)*(?:include/)?([^"]+)"', line)
    return ('#include "%s"' % m.group(1)) if m else None


def main(out, inputs):
    pre_out, seen, blocks = [], set(), []
    for p in inputs:
        pre, bl = split(Path(p).read_text(encoding="utf-8"))
        for line in pre:
            inc = norm_include(line)
            key = inc or line.strip()
            out_line = inc or line
            if key and key in seen:
                continue
            if key:
                seen.add(key)
            pre_out.append(out_line)
        blocks += bl
    blocks.sort(key=lambda b: b[0])
    while pre_out and not pre_out[-1].strip():
        pre_out.pop()
    text = (
        "\n".join(pre_out)
        + "\n\n"
        + "\n\n".join("\n".join(b) for _, b in blocks)
        + "\n"
    )
    Path(out).write_text(text, encoding="utf-8", newline="\n")
    print("wrote", out, len(blocks), "blocks")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2:])
