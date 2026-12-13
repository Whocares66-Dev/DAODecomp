"""Method declaration parsing. Run with python tools/test_method_check.py."""

import unittest
from pathlib import Path

from unittest.mock import patch

from method_check import DECL, IncompleteParameter, check, declared_bytes, param_type


class MethodDeclarationTests(unittest.TestCase):
    def test_return_expression_with_caller_address(self):
        self.assertIsNone(DECL.match("    return &ElementAt(n); // null check in 0x0060FDA0"))
        decl = DECL.match("    T &ElementAt(unsigned int n); // 0x0060FDA0")
        self.assertEqual(decl["name"], "ElementAt")

    def test_static_member_template(self):
        decl = DECL.match(
            "template <class V> static V *RotateVector(V *out, const Quaternion *q, const V *v); // 0x004CB6D0"
        )
        self.assertEqual(decl["pre"].strip(), "static")
        self.assertEqual(decl["ret"].strip(), "V *")
        self.assertEqual(decl["name"], "RotateVector")

    def test_instance_template(self):
        decl = DECL.match("template <class V> V *GetXAxis(V *out) const; // 0x004CBCE0")
        self.assertEqual(decl["pre"], "")
        self.assertEqual(decl["ret"].strip(), "V *")
        self.assertEqual(decl["name"], "GetXAxis")

    def test_templated_return_type(self):
        decl = DECL.match("ECBase::ECDynArray<unsigned int> *GetAbilityVector(int type); // 0x007199D0")
        self.assertEqual(decl["pre"], "")
        self.assertEqual(decl["ret"].strip(), "ECBase::ECDynArray<unsigned int> *")
        self.assertEqual(decl["name"], "GetAbilityVector")


class SpecializationTests(unittest.TestCase):
    def test_nested_type_in_specialization(self):
        import header_spans
        from method_check import returns_in_memory

        text = "namespace Face { template <> class List<Anim::Group> : public Base<int> { Iterator Insert(); }; }"
        pos = text.index("Iterator")
        self.assertTrue(header_spans.in_class_at(text, pos))
        self.assertEqual(header_spans.scope_at(text, pos), ["Face", "List<Anim::Group>"])

        header = "include/OC3Ent/Face/FxActor.h"
        cls = "OC3Ent::Face::FxList<FxAnimGroup>"
        self.assertEqual(declared_bytes(header, cls, ["const FxAnimGroup &", "Iterator"]), 8)
        self.assertTrue(returns_in_memory(header, cls, "Iterator"))


class ParameterSizeTests(unittest.TestCase):
    def test_static_cdecl_counts_explicit_this_pointer(self):
        # ReadFields pushes four arguments at 0x00748E6F and pops 16 bytes at 0x00748E7D.
        header = "include/CAppearance.h"
        lines = Path(header).read_text(encoding="utf-8").splitlines()
        line = next(i for i, text in enumerate(lines, 1) if "ReadFromGff3(" in text)
        for args, failures in (
            ("void *this, void *a, void *b, void *c", 0),
            ("void *self, void *a, void *b, void *c", 0),
            ("void *this, void *a, void *b", 1),
            ("void *this, void *a, void *b, void *c, void *d", 1),
        ):
            with self.subTest(args=args), patch("method_check.F.signature", return_value=f"void * __cdecl f({args})"):
                with patch("builtins.print") as report:
                    self.assertEqual(check(header, [line]), failures)
                report.assert_called_once()

    def test_array_parameters_use_one_pointer_slot(self):
        header = "include/gfx/GFxPoint.h"
        for array in (
            "GASValue params[GFxPoint_NumProperties]",
            "const GASValue params[GFxPoint_NumProperties]",
            "double values[]",
            "float matrix[3][4]",
        ):
            with self.subTest(array=array):
                types = ["GASStringContext *", param_type(array)]
                self.assertEqual(declared_bytes(header, "GASPointObject", types), 8)

    def test_scalar_double_keeps_both_slots(self):
        types = ["GASStringContext *", param_type("double value")]
        self.assertEqual(declared_bytes("include/gfx/GFxPoint.h", "GASPointObject", types), 12)

    def test_namespace_enum_uses_register_return(self):
        from method_check import returns_in_memory

        header = "include/GraphicsStructures/XMLToGff4Converter.h"
        scope = "GraphicsStructures"
        self.assertFalse(returns_in_memory(header, scope, "XMLNodeType", in_class=False))
        self.assertEqual(declared_bytes(header, scope, ["XMLNodeType"], in_class=False), 4)

    def test_forward_declared_payload(self):
        params = ["int", "int", "AIEventPayload", "int", "int"]
        self.assertEqual(declared_bytes("include/CCModule.h", "CCModule", params), 20)

    def test_unresolved_size_is_not_zero(self):
        with patch("method_check.definition_headers", return_value={}):
            with self.assertRaises(IncompleteParameter):
                declared_bytes("include/CCModule.h", "CCModule", ["int", "AIEventPayload"])


if __name__ == "__main__":
    unittest.main()
