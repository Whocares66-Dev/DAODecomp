import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import move_view as M

REPORT = """class Foo\tsize(16):
\t+---
 0\t| {vfptr}
 4\t| pad0
 8\t| int unk8
12\t| void* guiSystem
\t+---
"""


class T(unittest.TestCase):
    def test_parse_layout(self):
        rows, seen = M.parse_layout(REPORT, "Foo")
        self.assertTrue(seen)
        self.assertEqual(rows, [(4, "pad0"), (8, "unk8"), (12, "guiSystem")])

    def test_block(self):
        text = "a\nclass Foo {\npublic:\n    int x;\n};\nextern Foo* g;\n"
        m = M.private_block(text, "Foo")
        self.assertEqual(
            text[m.start() : m.end()], "class Foo {\npublic:\n    int x;\n};"
        )
        self.assertIsNone(M.private_block("class Foobar {\n};\n", "Foo"))


if __name__ == "__main__":
    unittest.main()
