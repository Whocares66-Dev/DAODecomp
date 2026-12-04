"""gen_headers.py: type handling, and drafts of classes that already have hand-written headers.
Run with python tools/test_gen_headers.py (the draft tests need the toolchain and the address library)."""

import tempfile
import unittest
from pathlib import Path

import gen_headers as g


class TypeHandling(unittest.TestCase):
    def test_dimensions_evaluated(self):
        self.assertEqual(g.eval_dim("(0x84 - 0x28) / 4"), 23)
        self.assertEqual(g.eval_dim("0x10"), 16)
        self.assertIsNone(g.eval_dim("N"))
        self.assertEqual(g.norm_type("char[(0x84 - 0x28) / 4]"), "char[23]")
        self.assertEqual(g.norm_type("int32"), "int")
        self.assertEqual(g.norm_type("uint8_t"), "unsigned char")

    def test_junk_types_rejected(self):
        for t in ("int f14c,", "float current, duration", "struct", "int a b"):
            self.assertFalse(g.valid_type(t), t)
        for t in (
            "int",
            "unsigned int",
            "Foo*",
            "ECBase::ECDynArray<unsigned char>",
            "char[8]",
            "Math::Vector4f",
        ):
            self.assertTrue(g.valid_type(t), t)

    def test_include_order_puts_structured_headers_first(self):
        self.assertEqual(
            g.order_includes(
                {
                    "CGameObject.h",
                    "SmartData/SmartObject.h",
                    "ECBase/ECString.h",
                    "Foo/Bar.h",
                }
            ),
            [
                "SmartData/SmartObject.h",
                "ECBase/ECString.h",
                "Foo/Bar.h",
                "CGameObject.h",
            ],
        )

    def test_param_names_stripped(self):
        self.assertEqual(g.strip_param_name("void* outPosition"), "void*")
        self.assertEqual(g.strip_param_name("unsigned int n"), "unsigned int")
        self.assertEqual(g.strip_param_name("unsigned int"), "unsigned int")
        self.assertEqual(g.strip_param_name("const Foo& x"), "const Foo&")
        self.assertEqual(
            g.split_params("int a, std::map<int, int> b, void* c"),
            ["int a", "std::map<int, int> b", "void* c"],
        )

    def test_unknown_by_value_type_is_not_declarable(self):
        needs = g.Needs()
        _, ok = g.scan_type("NoSuchClassAnywhere", needs, [])
        self.assertFalse(ok)
        needs = g.Needs()
        _, ok = g.scan_type("NoSuchClassAnywhere*", needs, [])
        self.assertTrue(ok)
        self.assertIn("NoSuchClassAnywhere", needs.fwd)

    def test_forward_declarations_wrap_namespaces(self):
        self.assertEqual(
            g.fwd_text({"A::B::C", "D"}),
            ["class D;", "namespace A { namespace B { class C; }}"],
        )


class HandWrittenHeaders(unittest.TestCase):
    """The draft of a class whose real header exists must compile, verify its own size and offsets, and carry the real
    header's members at the same offsets under the same names."""

    @classmethod
    def setUpClass(cls):
        cls.work = tempfile.TemporaryDirectory(
            dir=str(g.OUT.parent) if g.OUT.parent.exists() else None
        )

    def draft(self, name):
        return g.generate(name, Path(self.work.name) / name)

    def check(self, name, min_name_share):
        text, rep = self.draft(name)
        self.assertTrue(rep["compiles"], rep["errors"])
        self.assertTrue(rep["size_verified"])
        self.assertTrue(rep["offsets_verified"])
        c = g.compare(name)
        self.assertEqual(
            c["offsets_in_both"], c["real_members"] - len(c["only_real_offsets"])
        )
        self.assertGreaterEqual(
            c["names_equal"] / max(c["offsets_in_both"], 1), min_name_share
        )
        return c

    def test_gamemode(self):
        c = self.check("GameMode", 1.0)
        self.assertEqual(c["types_equal"], c["real_members"])

    def test_cvirtualmachine(self):
        c = self.check("CVirtualMachine", 1.0)
        self.assertGreaterEqual(c["types_equal"], 20)

    def test_ccobject(self):
        c = self.check("CCObject", 0.9)
        self.assertGreaterEqual(c["virtuals_both"], 90)

    def test_cclientexoapp(self):
        c = self.check("CClientExoApp", 0.75)
        self.assertEqual(c["virtuals_both"], c["virtuals_real"])

    def test_nothing_written_to_include(self):
        text, rep = self.draft("GameMode")
        self.assertTrue(rep["path"].replace("\\", "/").startswith("build/genhdr/"))


if __name__ == "__main__":
    unittest.main()
