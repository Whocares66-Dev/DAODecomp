"""consolidate_class: the real-header path (use include/<Class>.h as it is, build only the class .cpp) and the
outstanding-work message. Offline except the integration test, which needs the VC8 toolchain."""

import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import consolidate_class as cc

TOOLS = Path(__file__).resolve().parent
REPO = TOOLS.parent

HEADER = "#pragma once\nclass Widget {\npublic:\n    int Get();\n    int Set(int);\n    int v;\n};\n"
OTHER_HEADER = "#pragma once\nclass Gadget {\npublic:\n    int g;\n};\n"
LATE = (
    '#include "Widget.h"\n// FLAGS: /O2 /Ob1\nstatic int helper(int x) { return x + 1; }\n'
    "// FUNCTION: 0x00500100\nint Widget::Set(int a) { return v = helper(a); }\n"
)
EARLY = (
    '#include "Widget.h"\nstatic int helper(int x) { return x + 1; }\n'
    "// FUNCTION: 0x00500000\nint Widget::Get() { return v; }\n"
)
COPY = (
    'class Gadget { public: int g; };\n#include "Widget.h"\n'
    "// FUNCTION: 0x00500200\nint Widget::Set(int a) { return v = a; }\n"
)


class RealHeaderPath(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory(dir=REPO / "scratch")
        self.addCleanup(tmp.cleanup)
        self.repo = Path(tmp.name)
        (self.repo / "include").mkdir()
        (self.repo / "src/Sub").mkdir(parents=True)
        (self.repo / "include/Widget.h").write_text(HEADER)
        (self.repo / "include/Gadget.h").write_text(OTHER_HEADER)
        self.enterContext(patch.object(cc, "ROOT", self.repo))

    def put(self, name, text):
        rel = Path("src/Sub") / name
        (self.repo / rel).write_text(text)
        return rel

    def build(self, files):
        work = self.repo / "work"
        return cc.generate_real(
            "Widget", files, Path("include/Widget.h"), Path("src/Sub/Widget.cpp"), work
        ), work

    def test_orders_by_address_and_keeps_helpers_once(self):
        late = self.put("0x00500100_Widget_Set.cpp", LATE)
        early = self.put("0x00500000_Widget_Get.cpp", EARLY)
        (source, header, files, hashes, conflicts), work = self.build([late, early])
        text = (work / source).read_text()
        self.assertTrue(text.startswith("// FLAGS: /O2 /Ob1\n#include <Widget.h>\n"))
        self.assertEqual(text.count("static int helper"), 1)
        self.assertLess(text.index("Widget::Get"), text.index("Widget::Set"))
        self.assertNotIn('#include "Widget.h"', text)
        self.assertEqual(header, Path("include/Widget.h"))
        self.assertFalse((work / header).exists())  # the real header is not regenerated
        self.assertEqual(set(hashes), {late, early})

    def test_private_copy_is_outstanding_not_a_failure(self):
        ok = self.put("0x00500000_Widget_Get.cpp", EARLY)
        bad = self.put("0x00500200_Widget_Set.cpp", COPY)
        with self.assertRaises(ValueError) as e:
            self.build([ok, bad])
        msg = str(e.exception)
        self.assertIn("outstanding", msg)
        self.assertIn("0x00500200_Widget_Set.cpp: private copy of Gadget", msg)
        self.assertNotIn("0x00500000", msg)

    def test_outstanding_message_names_functions(self):
        opened = [
            dict(address="0x00A301B0", name="C::B"),
            dict(address="0x00A2D1E0", name="C::A"),
        ]
        msg = cc.outstanding_message("C", [dict(address="0x1")], opened)
        self.assertLess(msg.index("0x00A2D1E0 C::A"), msg.index("0x00A301B0 C::B"))
        self.assertIn("2 function(s) not yet matched", msg)
        self.assertIn(
            "no function of the class has a matched file",
            cc.outstanding_message("C", [], []),
        )

    def test_dirty_header_or_second_definition_is_rejected(self):
        (self.repo / "include/Dup.h").write_text(
            "#pragma once\nclass Widget { public: int w; };\n"
        )
        cc._HEADER_STATE.clear()
        self.addCleanup(cc._HEADER_STATE.clear)
        self.assertIn(
            "defined by 2 headers",
            cc.real_header_problem("Widget", Path("include/Widget.h")),
        )
        (self.repo / "include/Dup.h").unlink()
        (self.repo / "include/Widget.h").write_text(
            "#pragma once\nnamespace std { class wstring {}; }\n" + HEADER
        )
        cc._HEADER_STATE.clear()
        self.assertIn(
            "dirty", cc.real_header_problem("Widget", Path("include/Widget.h"))
        )
        (self.repo / "include/Widget.h").write_text(HEADER)
        cc._HEADER_STATE.clear()
        self.assertIsNone(cc.real_header_problem("Widget", Path("include/Widget.h")))


class Integration(unittest.TestCase):
    """CCTriggerAreaTransition: a real header, six clean function files; the class check must compile the result."""

    def test_dry_real_header_compiles(self):
        if not (REPO / "include/CCTriggerAreaTransition.h").is_file():
            self.skipTest("class header not present")
        run = subprocess.run(
            [
                sys.executable,
                str(TOOLS / "consolidate_class.py"),
                "--dry",
                "CCTriggerAreaTransition",
            ],
            capture_output=True,
            text=True,
            creationflags=0x08000000 | 0x4000,
            check=False,
        )
        if "compile" not in run.stdout:
            self.skipTest("toolchain unavailable: " + (run.stdout + run.stderr)[-200:])
        self.assertIn("compile pass", run.stdout)
        report = json.loads(
            (
                REPO / "build/consolidate/CCTriggerAreaTransition/classcheck.json"
            ).read_text()
        )
        self.assertEqual(report["header"], "include/CCTriggerAreaTransition.h")


if __name__ == "__main__":
    unittest.main()
