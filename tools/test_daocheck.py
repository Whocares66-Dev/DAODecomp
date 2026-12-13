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
from unittest.mock import Mock, patch

import daocheck as dc


# These functions failed the old checker with score 4 and zero byte differences.
RECOVERED = {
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


class ComparisonExtentTests(unittest.TestCase):
    def test_vc8_loop_padding(self):
        pe = dc.Pe(dc.daodb.EXE)
        for addr, first, whole in (
            (0x0041C940, 45, 272),  # ends exactly at the following function
            (0x0057D940, 648, 2717),  # four gaps
            (0x00583F80, 937, 1875),
            (0x006048B0, 938, 1397),
        ):
            with self.subTest(address=hex(addr)):
                self.assertEqual(dc.comparison_extent(pe, addr), (first, whole))

    def test_short_jump_over_loop_padding(self):
        pe = dc.Pe(dc.daodb.EXE)
        addr = 0x004D5230
        # EB 03 skips LEA ECX,[ECX] to 0x004D5260, also reached by JLE at 0x004D529A.
        self.assertEqual(dc.comparison_extent(pe, addr), (43, 128))
        facts = {**dc.daodb.facts(addr), "branches": []}
        with patch.object(dc.daodb, "facts", return_value=facts):
            self.assertEqual(dc.comparison_extent(pe, addr), (43, 43))

        real = pe.read
        for gap in (b"\xeb\x02\x8d\x49\0", b"\xeb\x03\x8d\x49\x01"):
            def read(va, size):
                return gap if (va, size) == (0x004D525B, 5) else real(va, size)

            with self.subTest(gap=gap), patch.object(pe, "read", side_effect=read):
                self.assertEqual(dc.comparison_extent(pe, addr), (43, 43))

    def test_switch_table_after_aligned_blocks(self):
        pe = dc.Pe(dc.daodb.EXE)
        # At 0x00505BF7 a NOP and a switch table follow the final Ghidra block.
        addr = 0x00505150
        self.assertEqual(dc.comparison_extent(pe, addr), (904, 2748))
        # Keep the first-range fallback without proof of the entire table.
        real = pe.read
        for site, value in (
            (0x00505BF7, b"\x40"),  # non-padding before the table
            (0x0050587B, b"\x03"),  # shortened bound leaves data before INT3 fill
            (0x0050587D, b"\x01"),  # default branch into an instruction
            (0x00505BF8, struct.pack("<I", 0x005054D8)),  # case in the loop padding
        ):
            def read(va, size):
                data = real(va, size)
                if va <= site and site + len(value) <= va + size:
                    offset = site - va
                    return data[:offset] + value + data[offset + len(value):]
                return data

            with self.subTest(site=hex(site)), patch.object(pe, "read", side_effect=read):
                self.assertEqual(dc.comparison_extent(pe, addr), (904, 904))

        # Two dispatches can describe a shared or larger table.
        first = dc.daodb.extent(0x006B6290)
        self.assertEqual(dc.comparison_extent(pe, 0x006B6290), (first, first))

    def test_unproven_gaps_and_boundaries(self):
        addr = 0x1000
        gaps = b"\x8d\x49\0"
        image = (b"\x90" * 13 + gaps) * 2 + b"\xc3" + b"\xcc" * 15
        ranges = [(addr, 0x100D), (0x1010, 0x101D), (0x1020, 0x1021)]
        table = {addr: {"kind": "function"}, 0x1030: {"kind": "function"}}

        def extent(data=image, blocks=ranges, symbols=table):
            pe = Mock()
            pe.read.side_effect = lambda va, n: data[va - addr : va - addr + n]
            facts = {"ranges": [(hex(lo), hex(hi - 1)) for lo, hi in blocks]}
            with (
                patch.object(dc.daodb, "table", return_value=symbols),
                patch.object(dc.daodb, "facts", return_value=facts),
            ):
                return dc.comparison_extent(pe, addr)

        self.assertEqual(extent(), (13, 33))
        for offset, byte in ((15, 1), (29, 0xEB), (31, 1), (33, 0x90), (47, 0)):
            with self.subTest(offset=offset):
                altered = bytearray(image)
                altered[offset] = byte
                self.assertEqual(extent(bytes(altered)), (13, 13))
        for blocks in (
            [ranges[0], (0x1011, 0x101D), ranges[2]],
            [ranges[0], (0x1010, 0x1010), ranges[2]],
            [ranges[0], ranges[2], ranges[1]],
            [ranges[1], ranges[0], ranges[2]],
        ):
            with self.subTest(blocks=blocks):
                self.assertEqual(extent(blocks=blocks), (13, 13))
        self.assertEqual(extent(symbols={}), (13, 13))
        self.assertEqual(extent(symbols={0x1030: {"kind": "data"}}), (13, 13))
        self.assertEqual(extent(symbols={**table, 0x1010: {"kind": "function"}}), (13, 13))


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

    def test_store_offer_calls(self):
        # The archived attempt predates the ECString and ECDynArray bindings.
        # The consolidated caller uses both the direct call and its jump thunk.
        work = self.work / "store_offer"
        rc, results = self.check(dc.daodb.REPO / "src" / "Online" / "DADM.cpp", work)
        self.assertEqual(rc, 0)
        (offer,) = [r for r in results if int(r["address"], 16) == 0x004A8C30]
        self.assertEqual((offer["match"], offer["score"], offer["original_size"]), (True, 0, 546))
        direct = "?Get@EclipseGame@@SAPAV1@XZ"
        thunk = "?GetEclipseGame@@YAPAVEclipseGame@@XZ"
        self.assertEqual(offer["learned"][direct], "0x00401f30")
        self.assertEqual(offer["learned"][thunk], "0x00402ca0")
        # A fully matching unit shares its learned map across all results.
        # Check the two direct calls and one thunk in this function itself.
        targets = dc.reloc_targets(
            dc.Coff(work / "unit.obj"), self.pe, offer["symbol"], 0x004A8C30
        )
        self.assertCountEqual(
            [(sym, va) for sym, va in targets if va in (0x00401F30, 0x00402CA0)],
            [(direct, 0x00401F30), (thunk, 0x00402CA0), (direct, 0x00401F30)],
        )

    def test_near_misses(self):
        for suffix in NEAR_MISSES:
            with self.subTest(address=suffix):
                source = self.attempt("0x" + suffix)
                if suffix == "0073D780":
                    # SEffectsHolder.h now brings in the engine array. Replace the
                    # archived one-line copy without changing the attempted body.
                    lines = source.read_text(encoding="utf-8").splitlines(keepends=True)
                    for i, line in enumerate(lines):
                        if line.startswith("namespace ECBase { template<class T> struct ECDynArray "):
                            lines[i] = '#include "ECBase/ECDynArray.h"\n'
                            source = self.work / source.name
                            source.write_text("".join(lines), encoding="utf-8")
                            break
                rc, (result,) = self.check(source)
                self.assertEqual(int(result["address"], 16), int(suffix, 16))
                self.assertEqual((rc, result["match"]), (1, False))
                self.assertGreater(result["byte_diffs"], 0)

    def test_src_sample(self):
        # Compile fragments through the unity owner that supplies their declarations.
        sources = {
            dc.daodb.unity_owner(src) or src
            for src in dc.daodb.src_files()
            if dc.ANNOT.search(src.read_text(encoding="utf-8"))
        }
        registry, problems = dc.nonmatching.registry()
        self.assertFalse(problems)
        sample = set(random.Random(20261122).sample(sorted(sources), 300))
        sample.update(dc.daodb.REPO / row["file"] for row in registry.values())
        for src in sorted(sample):
            with self.subTest(source=src.name):
                rc, results = self.check(src)
                self.assertEqual(rc, 0, [r["address"] for r in results if not r["match"]])
                expected = dc.ANNOT.findall("\n".join(dc.daodb.unity_expand(src)[0]))
                self.assertCountEqual(
                    [int(r["address"], 16) for r in results],
                    [int(a, 16) for a, _ in expected],
                )
                for r in results:
                    row = registry.get(int(r["address"], 16))
                    if row is None:
                        self.assertTrue(r["match"], r)
                        continue
                    self.assertEqual(row["file"], src.relative_to(dc.daodb.REPO).as_posix())
                    self.assertTrue(r.get("nonmatching"), r)
                    self.assertEqual(r["byte_diffs"], int(row["diff_bytes"]))
                    self.assertFalse(r["errors"], r)
                    if row["size_exact"] == "yes":
                        self.assertEqual(r["size"], r["original_size"])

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


class MethodOwnerTests(unittest.TestCase):
    def test_stage_owner_corrections_are_address_and_name_specific(self):
        methods = {
            0x00707020: "RestorePreviousActive",
            0x00707040: "ActivateSavingPrevious",
        }
        # Model the old library names even after the library adopts the new owner.
        for address, method in methods.items():
            with self.subTest(method=method):
                old = dict(dc.daodb.table()[address], name="CCArea::" + method)
                symbol = f"?{method}@SharedCharacterStage@@QAEXXZ"
                other = f"?{method}@CCModule@@QAEXXZ"
                rows = dict.fromkeys(methods, old)
                with patch.object(dc.daodb, "table", return_value=rows):
                    self.assertIs(dc.daodb.names_agree(symbol, address), True)
                    self.assertIs(dc.daodb.names_agree(other, address), False)
                    for wrong_address in methods.keys() - {address}:
                        self.assertIs(dc.daodb.names_agree(symbol, wrong_address), False)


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
