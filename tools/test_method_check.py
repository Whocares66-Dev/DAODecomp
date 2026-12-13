"""Method declaration parsing. Run with python tools/test_method_check.py."""

import unittest

from unittest.mock import patch

from method_check import DECL, IncompleteParameter, declared_bytes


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


class ParameterSizeTests(unittest.TestCase):
    def test_forward_declared_payload(self):
        params = ["int", "int", "AIEventPayload", "int", "int"]
        self.assertEqual(declared_bytes("include/CCModule.h", "CCModule", params), 20)

    def test_unresolved_size_is_not_zero(self):
        with patch("method_check.definition_headers", return_value={}):
            with self.assertRaises(IncompleteParameter):
                declared_bytes("include/CCModule.h", "CCModule", ["int", "AIEventPayload"])


if __name__ == "__main__":
    unittest.main()
