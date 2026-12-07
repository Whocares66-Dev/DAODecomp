"""Run after build_objs.py --set plain. Includes the GOG/COFF regression cases."""

import json
import unittest
from pathlib import Path

import tu_evidence as tu


class EvidenceTest(unittest.TestCase):
    def test_comdat_inside_class_run(self):
        class Image:
            def b(self, va, n):
                return b"\xcc" * n

        bodies = {16: tu.Body("A", "first", "C", 26), 48: tu.Body("B", "last", "C", 58)}
        starts = [16, 32, 48]
        self.assertEqual(
            list(tu.class_runs(starts, bodies, {32: 42}, Image())), [[16, 48]]
        )
        self.assertEqual(list(tu.class_runs(starts, bodies, {}, Image())), [[16], [48]])

    def test_known_units(self):
        plain = tu.layout.L.LINK / "plain"
        manifest = json.loads((plain / "manifest.json").read_text(encoding="utf-8"))
        objects = {
            s: plain / "objs" / (s + ".obj") for s, row in manifest.items() if row["ok"]
        }
        scores, _ = tu.evaluate(
            manifest, objects, pch_objects=tu.pch_build.collect_pch_objects()
        )
        known = {
            "MessageFactories",
            "ScriptCommand",
            "DragonAgeGUISystem",
            "Cutscene",
            "OnlineFeatures",
            "PhysicsScene",
            "PartyTacticEntry",
            "CCCreature",
            "GUIMain",
            "GUITooltips",
        }
        cases = {
            Path(src).stem: s for src, s in scores.items() if Path(src).stem in known
        }
        self.assertEqual(set(cases), known)
        for name, score in cases.items():
            with self.subTest(name=name):
                self.assertEqual(score.kind, "clean", score.evidence)
                self.assertTrue(score.evidence)

    def test_original_filenames_and_folded_outlier(self):
        def body(src, va, original=""):
            return tu.Body(src, "method", "", va + 5, original, packaged=True)

        bodies = {
            10: body("A.cpp", 10, r".\a.cpp"),
            20: body("B.cpp", 20, r".\b.cpp"),
            30: body("A.cpp", 30, r".\b.cpp"),
            40: body("B.cpp", 40),
        }
        anchors = {tu.Anchor(".text", va, b.src, b.symbol) for va, b in bodies.items()}
        scores = tu.classify(("A.cpp", "B.cpp"), anchors, bodies, [], [], [])
        self.assertEqual(scores["A.cpp"].kind, "stray")
        self.assertEqual(scores["B.cpp"].kind, "fragment")
        self.assertEqual(scores["A.cpp"].peers, {"B.cpp"})
        # The foreign definition has no single named home after renaming B.
        bodies[20].src = bodies[40].src = "other.cpp"
        anchors = {tu.Anchor(".text", va, b.src, b.symbol) for va, b in bodies.items()}
        scores = tu.classify(("A.cpp", "other.cpp"), anchors, bodies, [], [], [])
        self.assertEqual(scores["A.cpp"].kind, "merged")

    def test_initializer_inversion_and_data_cut(self):
        anchors = {
            tu.Anchor(".bss", 30, "A", "x"),
            tu.Anchor(".bss", 40, "B", "y"),
            tu.Anchor(".CRT$XCU", 20, "A", "init_x", 100, 30),
            tu.Anchor(".CRT$XCU", 10, "B", "init_y", 200, 40),
        }
        scores = tu.classify(("A", "B"), anchors, {}, [], [], [])
        self.assertEqual(scores["A"].peers, {"B"})
        self.assertEqual(scores["B"].kind, "fragment")
        anchors = {
            tu.Anchor(".data", 30, "A", "x"),
            tu.Anchor(".data", 40, "A", "y"),
            tu.Anchor(".CRT$XCU", 10, "A", "init_x", 100, 30),
            tu.Anchor(".CRT$XCU", 20, "A", "init_y", 200, 40),
        }
        self.assertEqual(
            tu.classify(("A",), anchors, {}, [], [36], [])["A"].kind, "merged"
        )


if __name__ == "__main__":
    unittest.main()
