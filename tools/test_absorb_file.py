import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import absorb_file as A

SRC = """#include <windows.h>
namespace std {
class wstring { public: int pad[7]; };
}
namespace Foo {
class Bar { public: int x; };
}
class Real {
public:
    int unk4;
    void* GetIt(unsigned id);
};
template<class T> class Arr { public: T* p; };
template<> class Arr<int> { public: int q; };
// FUNCTION: 0x00401000
void* Real::GetIt(unsigned id)
{
    return 0;
}
"""


class T(unittest.TestCase):
    def test_scan(self):
        items = A.scan(SRC)
        kinds = [(i[0], i[1]) for i in items]
        self.assertIn(("ns", "std"), kinds)
        self.assertIn(("ns", "Foo"), kinds)
        self.assertIn(("class", "Real"), kinds)
        arr = [i for i in items if i[0] == "class" and i[1] == "Arr"]
        self.assertEqual([a[5] for a in arr], ["primary"])

    def test_std_block(self):
        self.assertFalse(A.only_template_decls("class wstring { };"))
        self.assertTrue(A.only_template_decls("template<> void vector<int>::_Tidy();"))
        self.assertEqual(
            A.std_includes("class wstring {}; class vector {};"),
            {"<string>", "<vector>"},
        )

    def test_apply_plan_dedups_includes(self):
        text = '#include "X.h"\nclass A {\n};\nclass B {\n};\n'
        spans = [(15, 28, ["X.h"]), (28, 41, ["Y.h"])]
        out = A.apply_plan(text, spans)
        self.assertEqual(out, '#include "Y.h"\n#include "X.h"\n')

    def test_signature_rewrite(self):
        hdr = "class Real { public: CCItem* GetIt(unsigned int id); };"
        methods = A.header_methods(hdr, "Real")
        self.assertEqual(methods["GetIt"], [("CCItem*", "unsigned int id")])
        out, notes = A.rewrite_signatures(SRC, "Real", methods)
        self.assertIn("CCItem* Real::GetIt(unsigned int id)", out)
        self.assertIn("return (CCItem*)(0);", out)

    def test_rename_clash_only_in_bodies(self):
        text = "void A::f() { unk4 = 1; }\nvoid B::g() { unk4 = 2; }\nint unk4;\n"
        out = A.rename_members(
            text, [], {"A": {"unk4": "alpha"}, "B": {"unk4": "beta"}}
        )
        self.assertIn("alpha = 1", out)
        self.assertIn("beta = 2", out)
        self.assertIn("int unk4;", out)

    def test_cast_repair_init_and_call(self):
        line = A.cast_fix_line(
            "    AnimModel* m = GetModel(3);",
            "C2440",
            "'initializing' : cannot convert from 'Graphics::IBaseObject *' to 'AnimModel *'",
        )
        self.assertEqual(line, "    AnimModel* m = (AnimModel *)(GetModel(3));")
        line = A.cast_fix_line(
            "    obj->Find(a, b);",
            "C2664",
            "'AnimBase::Find' : cannot convert parameter 2 from 'void *' to 'const X *'",
        )
        self.assertEqual(line, "    obj->Find(a, (const X *)(b));")
        self.assertIsNone(
            A.cast_fix_line(
                "    f(x);",
                "C2664",
                "'f' : cannot convert parameter 1 from 'int' to 'X &'",
            )
        )

    def test_force_flag(self):
        import subprocess

        out = subprocess.run(
            [sys.executable, str(Path(A.__file__)), "--help"],
            capture_output=True,
            text=True,
            check=False,
        ).stdout
        self.assertIn("--force", out)


if __name__ == "__main__":
    unittest.main()
