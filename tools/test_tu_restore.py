"""Regression tests for tools/tu_restore.py: pragmas, initializers, new-file refusal, no-op restores.

The src files are in-memory (tu_restore.PENDING), nothing is read from or written to the repository."""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tu_restore as R

A = """#include <cstdio>

// FUNCTION: 0x00401000
#pragma inline_depth(0)

void a1()
{
    puts("a");
}

#pragma inline_depth()

// FUNCTION: 0x00401200
void a2()
{
    puts("a2");
}
"""

B = """#include <cstdio>

// FUNCTION: 0x00401100
#pragma inline_depth(0)

void b1()
{
    puts("b");
}

#pragma inline_depth()
"""


def seed(files):
    R.PENDING.clear()
    R.PENDING.update(files)
    idx = {}
    for f, t in files.items():
        for a in R.FUNC.findall(t):
            idx[int(a, 16)] = f
    return idx


def plan_for(idx, start, end, target, obj=None):
    pl = R.plan_object(start, end, idx, obj or {"keys": ["X"]})
    return pl


class Pragmas(unittest.TestCase):
    def tearDown(self):
        R.PENDING.clear()

    def test_annotation_then_pragma_is_one_function(self):
        seed({"src/Test/A.cpp": A})
        kinds = [
            (k, a) for k, _s, _t, a in R.parse(R.REPO / "src/Test/A.cpp") if k == "func"
        ]
        self.assertEqual([a for _k, a in kinds], [[0x401000], [0x401200]])
        func = [t for k, _s, t, a in R.parse(R.REPO / "src/Test/A.cpp") if k == "func"][
            0
        ]
        self.assertIn("#pragma inline_depth(0)", func)
        self.assertIn(
            "#pragma inline_depth()", func
        )  # the closing pragma travels with it

    def test_merge_keeps_every_pragma_in_place(self):
        idx = seed({"src/Test/A.cpp": A, "src/Test/B.cpp": B})
        pl = plan_for(idx, 0x401000, 0x402000, "src/Test/A.cpp")
        text, _rest, problems = R.merge(pl, "src/Test/A.cpp")
        self.assertEqual(problems, [])
        self.assertEqual(text.count("#pragma inline_depth(0)"), 2)
        self.assertEqual(text.count("#pragma inline_depth()"), 2)
        order = [text.index(x) for x in ("void a1", "void b1", "void a2")]
        self.assertEqual(order, sorted(order))
        # each function sits between its own pragma pair
        for name in ("a1", "b1"):
            i = text.index("void %s" % name)
            self.assertEqual(
                text.rfind("#pragma inline_depth(0)", 0, i), text.rfind("#pragma", 0, i)
            )
            self.assertTrue(text[i:].lstrip().find("#pragma inline_depth()") > 0)

    def test_pragma_glue_between_functions_is_not_deduplicated(self):
        a = (
            '// FUNCTION: 0x00401000\nvoid a1()\n{\n}\n\n#pragma optimize("", off)\n'
            '// FUNCTION: 0x00401200\nvoid a2()\n{\n}\n\n#pragma optimize("", on)\n'
            '#pragma optimize("", off)\n// FUNCTION: 0x00401400\nvoid a3()\n{\n}\n'
        )
        idx = seed({"src/Test/A.cpp": a, "src/Test/B.cpp": B})
        pl = plan_for(idx, 0x401000, 0x402000, "src/Test/A.cpp")
        text, _rest, problems = R.merge(pl, "src/Test/A.cpp")
        self.assertEqual(problems, [])
        self.assertEqual(text.count('#pragma optimize("", off)'), 2)
        self.assertEqual(text.count('#pragma optimize("", on)'), 1)

    def test_conflicting_preamble_pragma_refuses(self):
        a = "#pragma inline_depth(8)\n#include <cstdio>\n" + A.split("\n", 1)[1]
        idx = seed({"src/Test/A.cpp": a, "src/Test/B.cpp": B})
        pl = plan_for(idx, 0x401000, 0x402000, "src/Test/A.cpp")
        _text, _rest, problems = R.merge(pl, "src/Test/A.cpp")
        self.assertTrue(any("#pragma states differ" in p for p in problems), problems)

    def test_barrier_intrinsics_are_no_conflict(self):
        a = "#pragma intrinsic(_ReadWriteBarrier)\n" + A
        idx = seed({"src/Test/A.cpp": a, "src/Test/B.cpp": B})
        pl = plan_for(idx, 0x401000, 0x402000, "src/Test/A.cpp")
        _text, _rest, problems = R.merge(pl, "src/Test/A.cpp")
        self.assertEqual(problems, [])


INIT = """// FUNCTION: 0x00401000
void f()
{
}

// FUNCTION: 0x00AD5D60 `dynamic initializer for 'g''
// FUNCTION: 0x00AD5D70 `dynamic atexit destructor for 'g''
"""


class Initializers(unittest.TestCase):
    def tearDown(self):
        R.PENDING.clear()

    def test_initializers_travel_with_their_file(self):
        idx = seed({"src/Test/C.cpp": INIT})
        pl = plan_for(idx, 0x401000, 0x402000, "src/Test/C.cpp")
        moved = sorted(int(m["address"], 16) for m in pl["move"])
        self.assertEqual(
            moved, [0x401000, 0xAD5D60]
        )  # one piece holds both annotations

    def test_no_object_in_the_initializer_region(self):
        idx = seed({"src/Test/C.cpp": INIT})
        objects = [(0x401000, 0x402000, {}), (0xAD5D50, 0xAD89C0, {})]
        self.assertIsNone(R.object_at(objects, 0xAD5D60))
        pl = plan_for(idx, 0xAD5D50, 0xAD89C0, "src/Test/C.cpp")
        self.assertEqual(pl["move"], [])

    def test_displaced_initializer_is_not_sent_elsewhere(self):
        # C.cpp holds the object's function and the initializer; D.cpp holds another object's function
        d = "// FUNCTION: 0x00402000\nvoid d()\n{\n}\n"
        c = INIT + "\n// FUNCTION: 0x00402100\nvoid d2()\n{\n}\n"
        idx = seed({"src/Test/C.cpp": c, "src/Test/D.cpp": d})
        objects = [
            (0x401000, 0x402000, {"keys": ["C"]}),
            (0x402000, 0x403000, {"keys": ["D"], "confidence": "high", "functions": 5}),
            (0xAD5D50, 0xAD89C0, {}),
        ]
        rep = R.restore_object(objects[0], idx, objects, name="src/Test/C.cpp")
        self.assertEqual(rep["problems"], [])
        text = R.PENDING["src/Test/C.cpp"]
        self.assertIn("0x00AD5D60", text)
        self.assertNotIn("0x00AD5D60", R.PENDING.get("src/Test/D.cpp") or "")


class NewFile(unittest.TestCase):
    def tearDown(self):
        R.PENDING.clear()

    def test_single_function_object_gets_no_new_file(self):
        idx = seed({"src/Test/C.cpp": INIT})
        why = []
        ob = (
            0x402000,
            0x402020,
            {"keys": ["PartyTactics"], "confidence": "high", "functions": 1},
        )
        self.assertIsNone(R.home_of(ob, idx, set(), "src/Test", why))
        self.assertTrue(why and "refused" in why[0])

    def test_low_confidence_object_gets_no_new_file(self):
        idx = seed({"src/Test/C.cpp": INIT})
        why = []
        ob = (
            0x402000,
            0x402400,
            {"keys": ["PartyTactics"], "confidence": "medium", "functions": 6},
        )
        self.assertIsNone(R.home_of(ob, idx, set(), "src/Test", why))
        self.assertTrue(why)

    def test_confident_object_still_gets_its_file(self):
        idx = seed({"src/Test/C.cpp": INIT})
        why = []
        ob = (
            0x402000,
            0x402400,
            {"keys": ["PartyTactics"], "confidence": "high", "functions": 6},
        )
        self.assertEqual(
            R.home_of(ob, idx, set(), "src/Test", why), "src/Test/PartyTactics.cpp"
        )
        self.assertEqual(why, [])


class NoOp(unittest.TestCase):
    def tearDown(self):
        R.PENDING.clear()

    def test_one_file_in_address_order_writes_nothing(self):
        text = A.replace(
            "#pragma inline_depth()\n\n// FUNCTION: 0x00401200",
            "#pragma inline_depth()\n\n\n// FUNCTION: 0x00401200",
        )
        idx = seed({"src/Test/A.cpp": text})
        ob = (0x401000, 0x402000, {"keys": ["A"]})
        rep = R.restore_object(ob, idx, [ob])
        self.assertEqual(rep["problems"], [])
        self.assertEqual(R.PENDING, {"src/Test/A.cpp": text})
        self.assertTrue(any("nothing to write" in n for n in rep["notes"]))

    def test_blank_line_only_changes_are_dropped(self):
        self.assertEqual(R.code_lines("a\n\n\nb  \n"), R.code_lines("a\nb\n"))
        self.assertEqual(
            R.code_lines(
                "// The original translation unit of the object 0x1..0x2 (tools/tu_map.py), x\na\n"
            ),
            ["a"],
        )


if __name__ == "__main__":
    unittest.main()
