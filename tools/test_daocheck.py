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


OVERLOAD_UNIT = """// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// FUNCTION: 0x0092FD10 GASEnvironment::CreateString
GASString (GASEnvironment::*WideMaker())(const wchar_t *) const
{
    return &GASEnvironment::CreateString;
}

GASString (GASEnvironment::*NarrowMaker())(const char *) const
{
    return &GASEnvironment::CreateString;
}

// FUNCTION: 0x0092FD40 GASStringContext::CreateString(const char *)
GASString (GASStringContext::*ContextMaker())(const char *) const
{
    return &GASStringContext::CreateString;
}
"""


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

    def test_overload_by_references(self):
        # Two overloads that compile to the same bytes differ only in what they call: the wide
        # GASEnvironment::CreateString (0x0092FD10) calls the wide CreateStringNode (0x009804E0), the narrow one the
        # narrow (0x009804B0, which the unit's other function, bound by its parameters, reaches there)
        source = self.work / "overloads.cpp"
        source.write_text(OVERLOAD_UNIT)
        rc, results = self.check(source)
        self.assertEqual(rc, 0, results)
        got = {int(r["address"], 16): r["symbol"] for r in results}
        self.assertEqual(
            got,
            {
                0x0092FD10: "?CreateString@GASEnvironment@@QBE?AVGASString@@PB_W@Z",
                0x0092FD40: "?CreateString@GASStringContext@@QBE?AVGASString@@PBD@Z",
            },
        )
        self.assertTrue(all(r["match"] for r in results), results)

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


class TemplateArgsTests(unittest.TestCase):
    """daodb.template_args_agree: an annotation's template arguments against the listing's (compiler's) name."""

    CASES = [
        # (annotation, compiled, verdict)
        (
            "ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray",
            "ECBase::ECDynArray<OnlineFeatures::Achievement *>::ECDynArray<OnlineFeatures::Achievement *>",
            False,
        ),
        (
            "ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray",
            "ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray<OnlineFeatures::Achievement>",
            True,
        ),
        (
            "ECBase::ECDynArray<Achievement>::GetCount",
            "ECBase::ECDynArray<OnlineFeatures::Achievement>::GetCount",
            True,
        ),
        (
            "std::vector<Foo>::erase",
            "std::vector<Foo,std::allocator<Foo> >::erase",
            True,
        ),
        (
            "std::vector<Foo>::erase",
            "std::vector<Foo *,std::allocator<Foo *> >::erase",
            False,
        ),
        (
            "std::_Uninit_copy<A *,A *,std::allocator<A> >",
            "std::_Uninit_copy<A * *,A * *,std::allocator<A *> >",
            False,
        ),
        (
            "std::pair<const int, X>::pair",
            "std::pair<int const ,X>::pair<int const ,X>",
            True,
        ),
        ("Foo<int>::f", "Foo<unsigned int>::f", False),
        (
            "ECBase::ECDynArray<?>::At",
            "ECBase::ECDynArray<SmartData::SmartObject *>::At",
            True,
        ),
        (
            "ECBase::ECDynArray<?*>::DeleteAll",
            "ECBase::ECDynArray<SmartData::SmartObject>::DeleteAll",
            False,
        ),
        (
            "stdext::_Hash<>::erase",
            "stdext::_Hash<stdext::_Hmap_traits<int,int> >::erase",
            True,
        ),
        (
            "F<void (X::*)(const Foo &)>::g",
            "F<void (__thiscall X::*)(class Foo const &)>::g",
            True,
        ),
        (
            "eastl::insertion_sort<eastl::ListIterator<A, ...>>",
            "eastl::insertion_sort<eastl::ListIterator<A,A *,A &>,bool (__cdecl*)(int)>",
            True,
        ),
        # shorthands: not decided
        (
            "stdext::_Hash<GUI::AtlasEntry>::_Hash",
            "stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,GUI::AtlasEntry,X,Y,0> >::_Hash<stdext::_Hmap_traits<"
            "ECBase::ECString,GUI::AtlasEntry,X,Y,0> >",
            None,
        ),
        (
            "GASGlobalContext::AddBuiltinClassRegistry<GASArrayCtorFunction>",
            "GASGlobalContext::AddBuiltinClassRegistry<2,GASArrayCtorFunction>",
            None,
        ),
        (
            "MessageRegistry::RegisterHandler<GameModeGUI,M,{GameModeGUI::HandleMessage,0}>",
            "MessageRegistry::RegisterHandler<GameModeGUI,M,{GameMode::HandleMessage,0}>",
            None,
        ),
        (
            "std::ghash_set<GASStringNode>::set_raw_capacity",
            "std::ghash_set<GASStringNode *,GASStringNodeHashFunc<GASStringNode *> >::set_raw_capacity",
            False,
        ),
        (
            "`dynamic initializer for 'Foo<A>::s''",
            "`dynamic initializer for 'Foo<A *>::s''",
            None,
        ),
    ]

    def test_cases(self):
        for want, got, verdict in self.CASES:
            with self.subTest(want=want, got=got):
                self.assertIs(dc.daodb.template_args_agree(want, got), verdict)

    def test_binding(self):
        # the annotation binds to its own instance, never to another instance of the template
        procs = [
            [
                "??0?$ECDynArray@PAVAchievement@OnlineFeatures@@@ECBase@@QAE@ABV01@@Z",
                "ECBase::ECDynArray<OnlineFeatures::Achievement *>::ECDynArray<OnlineFeatures::Achievement *>",
                9,
            ],
            [
                "??0?$ECDynArray@VAchievement@OnlineFeatures@@@ECBase@@QAE@ABV01@@Z",
                "ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray<OnlineFeatures::Achievement>",
                9,
            ],
        ]
        lines = [
            "// FUNCTION: 0x0048DEF0 ECBase::ECDynArray<OnlineFeatures::Achievement>::ECDynArray"
        ]
        with patch.object(dc.daodb, "unity_expand", return_value=(lines, None, None)):
            out, errors = dc.map_annotations("unit.cpp", procs)
            self.assertEqual((out, errors), ([(0x0048DEF0, procs[1])], []))
            out, errors = dc.map_annotations("unit.cpp", procs[:1])
            self.assertEqual(out, [])
            self.assertIn("compiled only with other template arguments", errors[0])


class OverloadTests(unittest.TestCase):
    def test_annotation_params(self):
        for named, want in [
            (
                "GASEnvironment::CreateString(const wchar_t *) const",
                ("GASEnvironment::CreateString", "(wchar_t*)"),
            ),
            ("GASEnvironment::CreateString", ("GASEnvironment::CreateString", None)),
            ("Foo::Get(void)", ("Foo::Get", "()")),
            ("X::operator()", ("X::operator()", None)),
            ("X::operator()(int, class Y &)", ("X::operator()", "(int,Y&)")),
            (
                "GASString::operator<(const GASString &)",
                ("GASString::operator<", "(GASString&)"),
            ),
            ("A::operator->()", ("A::operator->", "()")),
            (
                "Map<unsigned int,void (__cdecl*)(void *,int)>::FindValue",
                ("Map<unsigned int,void (__cdecl*)(void *,int)>::FindValue", None),
            ),
            (
                "GAlg::QuickSort<V,bool (__cdecl*)(T const &,T const &)>",
                ("GAlg::QuickSort<V,bool (__cdecl*)(T const &,T const &)>", None),
            ),
        ]:
            with self.subTest(named=named):
                self.assertEqual(dc.daodb.annotation_params(named), want)

    def test_symbol_params(self):
        for symbol, want in [
            ("?CreateString@GASEnvironment@@QBE?AVGASString@@PB_W@Z", "(wchar_t*)"),
            (
                "?CreateString@GASEnvironment@@QBE?AVGASString@@PBDI@Z",
                "(char*,unsignedint)",
            ),
            ("?Get@EclipseGame@@SAPAV1@XZ", "()"),
            ("??MGASString@@QBE_NABV0@@Z", "(GASString&)"),
            ("_strchr", None),
        ]:
            with self.subTest(symbol=symbol):
                self.assertEqual(dc.daodb.symbol_params(symbol), want)

    def test_binding_by_params(self):
        procs = [
            [
                "?CreateString@GASEnvironment@@QBE?AVGASString@@PBD@Z",
                "GASEnvironment::CreateString",
                None,
            ],
            [
                "?CreateString@GASEnvironment@@QBE?AVGASString@@PB_W@Z",
                "GASEnvironment::CreateString",
                None,
            ],
        ]
        for named, want in [
            (
                "GASEnvironment::CreateString(const wchar_t *) const",
                (0x0092FD10, procs[1]),
            ),
            ("GASEnvironment::CreateString(const char *)", (0x0092FD10, procs[0])),
            ("GASEnvironment::CreateString", (0x0092FD10, ("overloads", procs))),
        ]:
            lines = ["// FUNCTION: 0x0092FD10 " + named]
            with (
                self.subTest(named=named),
                patch.object(
                    dc.daodb, "unity_expand", return_value=(lines, None, None)
                ),
            ):
                self.assertEqual(dc.map_annotations("unit.cpp", procs), ([want], []))
        lines = ["// FUNCTION: 0x0092FD10 GASEnvironment::CreateString(size_t)"]
        with patch.object(dc.daodb, "unity_expand", return_value=(lines, None, None)):
            out, errors = dc.map_annotations("unit.cpp", procs)
        self.assertEqual(out, [])
        self.assertIn("takes (size_t); compiled with: (char*); (wchar_t*)", errors[0])


if __name__ == "__main__":
    unittest.main()
