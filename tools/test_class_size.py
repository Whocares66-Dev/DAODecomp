"""PE size witnesses and near-miss controls. Run with python tools/test_class_size.py."""

import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import alloc_index
import classcheck
import class_size as sizes
import daodb


def code(*ops):
    out = []
    for i, instruction in enumerate(ops):
        op, _, args = instruction.partition(" ")
        if op == "rep":
            operation, _, args = args.partition(" ")
            op += " " + operation
        out.append((i + 1, op, args))
    return out


class AllocationTraceTests(unittest.TestCase):
    def test_final_vftable_after_base_initialization(self):
        # All six allocations call the reference-count constructor first.
        # GFxLog also initializes its secondary vptr before its primary one.
        for site, vftable in (
            (0x0041BAC7, 0x00AE0B04),
            (0x0041BBB0, 0x00AE0B04),
            (0x0041BC4B, 0x00AE0B04),
            (0x0090C818, 0x00B47F84),
            (0x00915908, 0x00AF53B0),
            (0x00915975, 0x00AF5320),
        ):
            with self.subTest(site=site):
                self.assertEqual(
                    alloc_index.trace(site + 5, {"eax"}),
                    (0x00418F90, vftable, vftable),
                )

    def test_stores_must_immediately_follow_the_call(self):
        trace = alloc_index.Code(b"", 0, alloc_index.is_vftable)
        body = alloc_index.insns(0x0090C81D, 16)
        call = next(i for i, ins in enumerate(body) if ins.address == 0x0090C849)
        # A branch or register change breaks the sequence of initializer stores.
        for stop in (0x0090C821, 0x0090C823):
            with self.subTest(stop=stop):
                sequence = (
                    body[: call + 1] + alloc_index.insns(stop, 1) + body[call + 1 :]
                )
                with patch.object(trace, "insns", return_value=sequence):
                    self.assertEqual(
                        trace.trace(0x0090C81D, {"eax"}),
                        (0x00418F90, 0x00AF5318, 0x00AF5318),
                    )


class SizeEvidence(unittest.TestCase):
    def test_argument_provenance(self):
        ins = code("push 0x20", "mov esi, ecx", "call 0x100")
        self.assertEqual(sizes.pushed_arguments(ins, 2, 1, set()), ["0x20"])
        self.assertEqual(sizes.pushed_arguments(ins, 2, 1, {3}), [])
        ins[1] = (2, "mov", "dword ptr [esp], ebx")
        self.assertEqual(sizes.pushed_arguments(ins, 2, 1, set()), [])

    def test_typed_pointer_result(self):
        ins = code(
            "mov eax, dword ptr [esp + 8]",
            "lea eax, [eax + eax*2]",
            "shl eax, 4",
            "mov ecx, dword ptr [esp + 4]",
            "add eax, ecx",
            "ret",
        )
        self.assertEqual(sizes.scaled_return(ins)[1], 48)
        ins[1] = (2, "imul", "eax, eax, 3")
        self.assertEqual(sizes.scaled_return(ins)[1], 48)
        ins[3] = (4, "mov", "ecx, dword ptr [esp + 8]")
        self.assertIsNone(sizes.scaled_return(ins))
        accessor = code(
            "mov edx, dword ptr [ecx + 4]",
            "mov eax, dword ptr [esp + 4]",
            "lea eax, [edx + eax*8]",
            "ret 4",
        )
        self.assertEqual(sizes.scaled_return(accessor, container=True)[1], 8)

    def test_copy_and_clear(self):
        clear = code(
            "push edi",
            "mov edi, ecx",
            "mov ecx, 3",
            "xor eax, eax",
            "rep stosd dword ptr es:[edi], eax",
            "stosb byte ptr es:[edi], al",
            "pop edi",
            "ret",
        )
        self.assertEqual(sizes.memory_count(clear, "memset"), (5, 13, True))
        copy = code(
            "push esi",
            "push edi",
            "mov edi, ecx",
            "mov esi, dword ptr [esp + 0xc]",
            "mov ecx, 6",
            "rep movsd dword ptr es:[edi], dword ptr [esi]",
            "pop edi",
            "pop esi",
            "ret",
        )
        self.assertEqual(sizes.memory_count(copy, "memcpy"), (6, 24, True))
        copy[2] = (3, "lea", "edi, [ecx + 4]")
        self.assertIsNone(sizes.memory_count(copy, "memcpy"))
        call = code("push 0x18", "push 0", "push ecx", "call 0x100")
        with patch.object(daodb, "table", return_value={0x100: {"name": "_memset"}}):
            self.assertEqual(sizes.memory_count(call, "memset"), (4, 24, True))
            call[2] = (3, "push", "eax")
            self.assertIsNone(sizes.memory_count(call, "memset"))

    def test_member_buffer_is_not_whole_object(self):
        with patch.object(daodb, "table", return_value={1: {"name": "T::T"}}):
            for stmt in (
                "memset(&buf,0,sizeof(*this))",
                "memset(this,0,sizeof(buf))",
                "memset(this,0,24)",
                "if (flag) memset(this,0,sizeof(*this))",
            ):
                self.assertEqual(
                    sizes.matched_operations(
                        "T", None, [(1, "T::T() { " + stmt + "; }")], 24
                    ),
                    {},
                )

    def test_containing_class_offsets(self):
        def field(t, name, offset, width):
            return dict(
                type=t,
                field=name,
                offset=hex(offset),
                size=hex(width),
                evidence="fixture offset",
            )

        rows = {
            "Inner": [field("int", "last", 4, 4)],
            "Outer": [field("Inner", "value", 4, 8), field("int", "next", 12, 4)],
        }
        with (
            tempfile.TemporaryDirectory(dir=daodb.REPO / "scratch") as tmp,
            patch.object(daodb, "REPO", Path(tmp)),
            patch.object(daodb, "structs", return_value=rows),
        ):
            hdr = Path(tmp) / "Outer.h"
            hdr.write_text("struct Outer { int prefix; Inner value; int next; };")
            report = Path(tmp) / "build/consolidate/Outer/classcheck.json"
            report.parent.mkdir(parents=True)
            report.write_text(
                json.dumps(dict(class_name="Outer", verified=True, header="Outer.h"))
            )
            h = {"Inner": {}, "Outer": {"bases": []}}
            self.assertEqual(
                list(sizes.contained_sizes("Inner", h, None).values()), [8]
            )
            rows["Outer"][1]["offset"] = "0x10"  # Unknown bytes or alignment padding.
            self.assertFalse(sizes.contained_sizes("Inner", h, None))
            rows["Outer"][1]["offset"] = "0xc"
            hdr.write_text("struct Outer { int prefix; Inner* value; int next; };")
            self.assertFalse(sizes.contained_sizes("Inner", h, None))
            hdr.write_text("struct Outer : Inner { int next; };")
            h["Outer"]["bases"] = [
                dict(direct=True, offset=4, virtual=False, **{"class": "Inner"})
            ]
            self.assertEqual(
                list(sizes.contained_sizes("Inner", h, None).values()), [8]
            )
            h["Outer"]["bases"][0]["virtual"] = True
            self.assertFalse(sizes.contained_sizes("Inner", h, None))

    def test_placement_type_and_cursor(self):
        s = "// FUNCTION: 0x00000001\nvoid f(){ void* b=operator_new(sizeof(A)); new(b) A; }"
        self.assertTrue(sizes.allocation_contract(s, 1, "A"))
        unrelated = "// FUNCTION: 0x00000001\nvoid f(){}\n" + s.split("\n", 1)[1]
        self.assertFalse(sizes.allocation_contract(unrelated, 1, "A"))
        self.assertFalse(
            sizes.allocation_contract(s.replace("sizeof(A)", "sizeof(A*)"), 1, "A")
        )
        ins = code(
            "mov eax, dword ptr [esi]",
            "push ebx",
            "push edi",
            "push eax",
            "call 0x100",
            "add dword ptr [esi], 0x20",
        )
        self.assertEqual(list(sizes.cursor_steps(ins, 0x100)), [(5, 6, 32)])
        ins[-1] = (6, "add", "dword ptr [edi], 0x20")
        self.assertFalse(list(sizes.cursor_steps(ins, 0x100)))

    def test_disagreeing_sources_remain_visible(self):
        ev = {"stride at A": 4, "placement at B": 8}
        with (
            tempfile.TemporaryDirectory(dir=daodb.REPO / "scratch") as tmp,
            patch.object(classcheck, "size_evidence", return_value=ev),
        ):
            work = Path(tmp)
            src = work / "unit.cpp"
            src.write_text("struct T { int value; };")
            result, _ = classcheck.size_probe(src, {"T": {"vftables": [1]}}, None, work)
            self.assertEqual(result["classes"]["T"]["actual"], 4)
            self.assertEqual(result["status"], "fail")
            self.assertEqual(result["evidence"], {"T": ev})

    def test_retired_container_needs_matching_type_and_measured_stride(self):
        method = (0x100, "std::vector<T>::size", "size")
        key = (method[0], method[1], "T")
        with (
            patch.object(sizes, "container_methods", return_value={"T": [method]}),
            patch.object(sizes, "published_definitions", return_value={}),
            patch.object(sizes, "body", return_value=[]),
            patch.object(sizes, "retired_stl_sizes", return_value={key: 12}) as archive,
            patch.object(sizes, "vector_count") as measure,
        ):
            measure.return_value = None
            self.assertEqual(sizes.container_sizes("T", None, {}), {})
            measure.return_value = (0x108, 16)
            self.assertEqual(sizes.container_sizes("T", None, {}), {})
            measure.return_value = (0x108, 12)
            self.assertEqual(list(sizes.container_sizes("T", None, {}).values()), [12])
            archive.return_value = {(method[0], method[1], "Other"): 12}
            self.assertEqual(sizes.container_sizes("T", None, {}), {})

    def test_executable_witnesses(self):
        pe = classcheck.Pe(daodb.EXE)
        classes = json.loads(classcheck.hierarchy.OUT.read_bytes())
        for cls, value, family in [
            ("LodBand", 60, "array stride"),
            ("NxMat34", 48, "container stride"),
            ("Elem16", 16, "container stride"),
            ("GraphicsStructures::ObjectNodeCrust", 400, "placement cursor"),
        ]:
            with self.subTest(cls=cls):
                ev = classcheck.size_evidence(cls, pe, classes)
                self.assertIn(
                    value, [n for key, n in ev.items() if key.startswith(family)]
                )


if __name__ == "__main__":
    unittest.main()
