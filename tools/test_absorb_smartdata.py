import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import absorb_smartdata as A

NAME = (
    "SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>,SmartData::IndexedPointerMemberLookup,"
    "SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName"
)


class T(unittest.TestCase):
    def test_targs(self):
        a = A.targs(NAME, "SmartData::Attribute")
        self.assertEqual(
            a,
            [
                "ECBase::ECDynArray<PRCInstalledContent*>",
                "SmartData::IndexedPointerMemberLookup",
                "SmartData::InternalStorage",
                "SmartData::ObserverNotification",
            ],
        )
        self.assertIsNone(A.targs("Foo::Bar", "SmartData::Attribute"))

    def test_strip_blocks(self):
        t = "a\nnamespace SmartData {\nclass X { int a; };\n}\nb\nnamespace Other {\n}\n"
        self.assertEqual(A.strip_namespace_blocks(t), "a\n\nb\nnamespace Other {\n}\n")

    def test_ecbase_standins(self):
        t = "namespace ECBase {\ntemplate<class K> struct ECHashParams { };\n}\nnamespace ECBase { class ECString {}; }\n"
        self.assertEqual(
            A.strip_ecbase_standins(t),
            '#include "ECBase/ECHashMap.h"\n#include "ECBase/ECString.h"\n\n\n',
        )
        self.assertEqual(
            A.strip_ecbase_standins("namespace Mine { class X {}; }\n"),
            "namespace Mine { class X {}; }\n",
        )

    def test_private_stub(self):
        t = "class Stub {\npublic:\n    int a();\n};\nint x;\n"
        self.assertEqual(A.strip_private_stub(t), '#include "Stub.h"\nint x;\n')

    def test_tidy(self):
        self.assertEqual(A.tidy("A<B<C>>"), "A<B<C> >")

    def test_strip_builder(self):
        t = (
            "namespace SmartData {\nclass Attribute {\npublic:\n    int Get();\n};\n}\n"
            "// FUNCTION: 0x00401000\nint f(SmartData::Attribute* a) { return a->Get(); }\n"
        )
        self.assertIsNone(A.build_strip("int x;\n", "x"))
        out, kind = A.build_strip(
            t,
            "retype",
            (
                "int",
                "SmartData::NoMemberLookup",
                "SmartData::InternalStorage",
                "SmartData::ObserverNotification",
            ),
        )
        self.assertIn('#include "SmartData/Attribute.h"', out)
        self.assertIn("SmartData::Attribute<int, SmartData::NoMemberLookup", out)
        self.assertNotIn("class Attribute {", out)

    def test_candidate(self):
        self.assertTrue(A.candidate("namespace SmartData {\n}\n"))
        self.assertFalse(
            A.candidate('#include "SmartData/Attribute.h"\nnamespace SmartData {\n}\n')
        )


if __name__ == "__main__":
    unittest.main()
