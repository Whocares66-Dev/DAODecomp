"""VC8/DAOrigins regression suite. Run from the root with python tools/test_daocheck.py."""

import contextlib
import io
import json
import os
import random
import struct
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import daocheck as dc


# Each archived source failed the old checker with score 4 and zero byte differences.
RECOVERED = {
    "0x004A8C30": 546,
    "0x0086F030": 1008,
    "0x008E410B": 197,
    "0x008EF39A": 41,
    "0x008F798C": 688,
    "0x00A4AB80": 448,
}
# Archived attempts with independently reproduced instruction differences and scores 1..20.
NEAR_MISSES = """
00440E60 0044A770 004A2960 0052A370 0056A640 005AFF30 005B0010 00629DC0
00639070 0067C750 0073D780 007675B0 0089B2C0 00910350 009619F0 00964BA0
009999A0 009BEE80 009FCA30 00A3A3B0
""".split()


class CheckerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.pe = dc.Pe(dc.daodb.EXE)
        root = dc.daodb.REPO / "scratch"
        cls.temp = tempfile.TemporaryDirectory(dir=root)
        cls.addClassCleanup(cls.temp.cleanup)
        cls.work = Path(cls.temp.name)
        cls.enterClassContext(patch.dict(os.environ, DAO_CHECK_WORK=str(cls.work)))

    def check(self, source, work=None):
        args = ["daocheck", str(source), "--json"]
        if work:
            args += ["--keep", str(work)]
        out = io.StringIO()
        with (
            patch.object(sys, "argv", args),
            patch.object(dc, "Pe", return_value=self.pe),
            contextlib.redirect_stdout(out),
        ):
            rc = dc.main()
        self.assertIn(rc, (0, 1), out.getvalue())
        self.assertTrue(out.getvalue().startswith("["), out.getvalue())
        results = json.loads(out.getvalue())
        self.assertTrue(results, source)
        return rc, results

    def attempt(self, address):
        return dc.daodb.REPO / "build" / "attempts" / (address + ".cpp")

    def test_recovered(self):
        for address, size in RECOVERED.items():
            with self.subTest(address=address):
                rc, (result,) = self.check(self.attempt(address))
                self.assertEqual(rc, 0, result)
                self.assertEqual(int(result["address"], 16), int(address, 16))
                self.assertEqual(
                    (result["match"], result["score"], result["original_size"]),
                    (True, 0, size),
                )
                if address == "0x004A8C30":
                    self.assertEqual(
                        result["learned"]["?Get@EclipseGame@@SAPAV1@XZ"], "0x00401f30"
                    )

    def test_near_misses(self):
        for suffix in NEAR_MISSES:
            with self.subTest(address=suffix):
                rc, (result,) = self.check(self.attempt("0x" + suffix))
                self.assertEqual(int(result["address"], 16), int(suffix, 16))
                self.assertEqual((rc, result["match"]), (1, False))
                self.assertGreater(result["byte_diffs"], 0)

    def test_src_sample(self):
        for src in random.Random(20261122).sample(dc.daodb.src_files(), 300):
            with self.subTest(source=src.name):
                rc, results = self.check(src)
                self.assertEqual(rc, 0, results)
                self.assertTrue(all(r["match"] for r in results), results)

    def test_corrupt_or_incomplete_tail(self):
        # Change only bytes outside the first range. Exercise the production CLI,
        # substituting a modified COFF object after compiling the genuine source.
        for address, off in [
            ("0x0086F030", 941),
            ("0x008E410B", 195),
            ("0x008EF39A", 38),
            ("0x008F798C", 636),
            ("0x00A4AB80", 444),
        ]:
            src = self.attempt(address)
            work = self.work / address
            _, (good,) = self.check(src, work)
            obj, asm = work / "unit.obj", work / "unit.asm"
            changes = ["byte", "prefix", "short", "long"]
            if address == "0x008E410B":
                changes.append("wrong cleanup call")
            for change in changes:
                with self.subTest(address=address, change=change):
                    coff = dc.Coff(obj)
                    section = coff.sections[coff.defined(good["symbol"])["section"]]
                    body = bytearray(section["data"])
                    if change == "byte":
                        body[off] ^= (
                            1  # for a table slot this changes the relocation addend
                        )
                    elif change == "prefix":
                        del body[dc.daodb.extent(int(address, 16)) :]
                    elif change == "short":
                        del body[-1:]
                    elif change == "wrong cleanup call":
                        lock = coff.by_name["__lock_file"][0]["index"]
                        section["relocs"] = [
                            (o, lock if o == 191 else i, k)
                            for o, i, k in section["relocs"]
                        ]
                    else:
                        body += self.pe.read(int(address, 16) + len(body), 1)
                    section["data"] = bytes(body)
                    with (
                        patch.object(
                            dc, "compile_unit", return_value=(0, "", obj, asm)
                        ),
                        patch.object(dc, "Coff", return_value=coff),
                    ):
                        rc, (result,) = self.check(src, work)
                    self.assertEqual((rc, result["match"]), (1, False), result)

    def test_thunk_identity(self):
        # Feed actual COFF call relocations to compare(), varying only the site
        # bytes in a small PE overlay. The image's function bytes/facts stay real.
        address = 0x004A8C30
        direct, thunk = 0x00401F30, 0x00402CA0
        work = self.work / "calls"
        _, (good,) = self.check(self.attempt("0x004A8C30"), work)
        coff = dc.Coff(work / "unit.obj")
        index = coff.defined(good["symbol"])["section"]
        section = coff.sections[index]
        symbol = coff.by_name["?Get@EclipseGame@@SAPAV1@XZ"][0]
        original_read = self.pe.read

        def compare(checker, observed, opcode=0xE8, kind=dc.REL32, addend=0, site=0x34):
            section["relocs"] = [(site + 1, symbol["index"], kind)]
            value = (observed - address - site - 5) if kind == dc.REL32 else observed
            prefix = original_read(address, site) + bytes([opcode])
            linked = prefix + struct.pack("<I", value & 0xFFFFFFFF)

            def read(a, n):
                return (
                    linked if (a, n) == (address, len(linked)) else original_read(a, n)
                )

            with patch.object(self.pe, "read", side_effect=read):
                rep = checker.compare(
                    index, address, prefix + struct.pack("<I", addend), "call"
                )
            return rep["errors"] + rep["diffs"] + checker.problems

        for seq in ((direct, thunk), (thunk, direct)):
            ck = dc.Checker(coff, self.pe, [], {})
            for target in seq:
                self.assertFalse(compare(ck, target))
            self.assertEqual(ck.learned[symbol["name"]], direct)
        for annotated, bound in (
            ([], {symbol["name"]: direct}),
            ([(direct, (symbol["name"], "", 0))], {}),
        ):
            ck = dc.Checker(coff, self.pe, annotated, bound)
            self.assertFalse(compare(ck, thunk))
            self.assertFalse(compare(ck, direct))
        for opcode, kind, addend in (
            (0xE9, dc.REL32, 0),
            (0x68, dc.DIR32, 0),
            (0xE8, dc.REL32, 1),
        ):
            ck = dc.Checker(coff, self.pe, [], {symbol["name"]: direct})
            self.assertTrue(compare(ck, thunk, opcode, kind, addend))
        for targets in ((thunk, direct), (direct, thunk)):
            ck = dc.Checker(coff, self.pe, [], {})
            self.assertFalse(compare(ck, targets[0], 0x68, dc.DIR32))
            self.assertTrue(compare(ck, targets[1], 0x68, dc.DIR32))
        ck = dc.Checker(coff, self.pe, [], {})
        self.assertFalse(compare(ck, thunk))
        self.assertFalse(compare(ck, thunk, 0x68, dc.DIR32))
        self.assertTrue(compare(ck, direct))
        for ranges in (
            [["0x00402CA0", "0x00402CA5"]],
            [["0x00402CA0", "0x00402CA4"], ["0x00402CB0", "0x00402CB1"]],
        ):
            ck = dc.Checker(coff, self.pe, [], {symbol["name"]: direct})
            with patch.object(dc.daodb, "facts", return_value={"ranges": ranges}):
                self.assertTrue(compare(ck, thunk))
        ck = dc.Checker(coff, self.pe, [], {symbol["name"]: direct + 1})
        self.assertTrue(compare(ck, thunk))
        ck = dc.Checker(coff, self.pe, [], {symbol["name"]: direct})
        self.assertTrue(
            compare(ck, address)
        )  # real code whose first instruction is not E9
        self.assertTrue(
            compare(ck, thunk, site=1)
        )  # E8 in an immediate, outside any call site


if __name__ == "__main__":
    unittest.main()
