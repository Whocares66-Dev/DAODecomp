"""Member evidence from the exe: for each class, every access to [this+offset] in its own functions (the address
library's Class::method names), with the access width and the instruction address. The accesses are the comparison's
own (header_gen.Evidence.facts_for: `this` followed from entry through register moves and adjusted subobject addresses),
so a header member that this tool shows is a member the comparison sees.
usage: python member_witness.py <Ns::Class> [...]            prints offset, widths, reads/writes, instruction addresses
       python member_witness.py --tsv <classes.txt> <out.tsv>  one row per (class, offset, width)
Use: a header member at +N of width W is proven by a witness (class, N, W); a draft member without one is not."""

import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import header_gen  # noqa: E402

WIDTH = {1: "byte", 2: "word", 4: "dword", 8: "qword", 10: "tbyte", 16: "xmm"}
WRITERS = (
    "mov",
    "and",
    "or",
    "add",
    "sub",
    "inc",
    "dec",
    "fst",
    "movss",
    "movaps",
    "movups",
)


def accesses(cls):
    """[(offset, width, type, source, instruction address, text, function address, class)]: the comparison's accesses
    to [this+offset] in the class's own library functions (width 0: a constructor's vftable store or subobject call)"""
    model = header_gen.Model(cls)
    header_gen.exe_evidence().facts_for(cls, model)
    return model.accesses


def kind(text, width):
    """read or write of an access (by its instruction text), `object` for a constructor's store of a vftable/subobject"""
    if not width:
        return "object"
    op, _, args = text.partition(" ")
    dest = args.partition(", ")[0]
    return "write" if header_gen.MEM.search(dest) and op.startswith(WRITERS) else "read"


def witnesses(cls):
    w = collections.defaultdict(lambda: {"widths": set(), "kinds": set(), "at": []})
    for off, width, _typ, _source, pc, text, _func, _owner in accesses(cls):
        e = w[off]
        if width:
            e["widths"].add(width)
        e["kinds"].add(kind(text, width))
        if len(e["at"]) < 4:
            e["at"].append("%s %s" % (pc, text.split(" ")[0]))
    return w


if __name__ == "__main__":
    if sys.argv[1] == "--tsv":
        names = [line.strip() for line in open(sys.argv[2]) if line.strip()]
        with open(sys.argv[3], "w", encoding="utf-8") as f:
            f.write("class\toffset\twidths\tkinds\tinstructions\n")
            for c in names:
                for off, e in sorted(witnesses(c).items()):
                    f.write(
                        "%s\t%#x\t%s\t%s\t%s\n"
                        % (
                            c,
                            off,
                            ",".join(str(x) for x in sorted(e["widths"])),
                            ",".join(sorted(e["kinds"])),
                            "; ".join(e["at"]),
                        )
                    )
        print("written", sys.argv[3])
    else:
        ev = header_gen.exe_evidence()
        for c in sys.argv[1:]:
            print("%s: %d library functions" % (c, len(ev.methods.get(c, []))))
            for off, e in sorted(witnesses(c).items()):
                print(
                    "  +%#06x %-10s %-18s %s"
                    % (
                        off,
                        "/".join(WIDTH.get(x, str(x)) for x in sorted(e["widths"]))
                        or "-",
                        ",".join(sorted(e["kinds"])),
                        "; ".join(e["at"]),
                    )
                )
