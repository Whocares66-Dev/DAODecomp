"""Regression tests for grouping local variables in the stand-in check."""
import unittest

import frame_kinds


class LocalAggregateTests(unittest.TestCase):
    def groups(self, source):
        return frame_kinds.check_file(source, "sample.cpp")["frame-layout struct"]

    def test_initializer_does_not_hide_group(self):
        for init in ("", " = {0, 1}", " = {First(1, 2),\n Second()}"):
            with self.subTest(init=init):
                source = "void f() { struct { int a, b; } pair" + init + "; use(pair.a, pair.b); }"
                self.assertEqual(self.groups(source), ["sample.cpp:1 <anonymous> pair"])

    def test_named_group_with_references(self):
        source = "void f() { struct Cursor { int pos; bool &flag; } c = {0, enabled}; c.flag = c.pos > 0; }"
        self.assertEqual(self.groups(source), ["sample.cpp:1 Cursor c"])

    def test_whole_objects_and_nonlocals_stay_excluded(self):
        for source in (
            "void f() { struct { int a, b; } p = {1, 2}; use(p.a); consume(p); }",
            "void f() { static struct { int a, b; } p = {1, 2}; use(p.a); }",
            "void f() { struct { int a, b; } p[1] = {{1, 2}}; use(p[0].a); }",
            "struct { int a, b; } p = {1, 2}; void f() { use(p.a); }",
        ):
            with self.subTest(source=source):
                self.assertEqual(self.groups(source), [])


if __name__ == "__main__":
    unittest.main()
