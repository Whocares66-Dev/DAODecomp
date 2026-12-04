"""Whole-binary diff of build/pure-exe/DAOrigins.exe directly against DAOrigins_orig.exe.

Unlike measure_link.py (which only compares annotated // FUNCTION: bodies in a renamed
measure.exe), this tool inspects the ACTUAL pure-linked executable and transitively
compares every reachable function — annotated functions, unannotated pick-any COMDATs,
STL/template instances, deleting destructors, and vftable slots — against DAOrigins.exe.

1. Seeds (pure_va, orig_va) from every annotated function (via build/link/plain/manifest.json)
   and from learned vftable bindings.
2. Walks the call graph and vftable references transitively: whenever two paired functions
   match in structure, every direct call/jmp target and vftable imm32 at the same offset
   is paired and queued; every paired vftable pairs all of its slots.
3. Reports:
   - Annotated functions in pure-exe that differ or are absent vs DAOrigins.exe.
   - Unannotated COMDATs / callees whose bytes or callee behavior diverge from DAOrigins.exe
     (especially severe size/callee divergences such as ODR-poisoned COMDATs).
   - Vftable slot mismatches (wrong target, size divergence, or _purecall mismatch).

usage: python tools/link/pure_diff.py [--exe build/pure-exe/DAOrigins.exe]
                                      [--map build/pure-exe/DAOrigins.map]
                                      [--out build/pure-exe/diff.json]
"""

import argparse
import bisect
import json
import re
import struct
import sys
import time
from collections import Counter, defaultdict, deque
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import linklib as L  # noqa: E402


def _load_pe_sections(pe):
    base = pe.OPTIONAL_HEADER.ImageBase
    secs = {}
    img_end = base + pe.OPTIONAL_HEADER.SizeOfImage
    for s in pe.sections:
        name = s.Name.rstrip(b"\0").decode("latin-1")
        va = base + s.VirtualAddress
        data = s.get_data()
        vsize = max(len(data), s.Misc_VirtualSize)
        secs[name] = (va, va + vsize, data)
    return base, img_end, secs


def _read_va(secs, va, size):
    for start, _end, data in secs.values():
        if start <= va < start + len(data):
            off = va - start
            return data[off : off + size]
    return b""


def _in_text(secs, va):
    t = secs.get(".text")
    return t is not None and t[0] <= va < t[1]


def _in_rdata(secs, va):
    r = secs.get(".rdata")
    return r is not None and r[0] <= va < r[1]


def _parse_map(map_path):
    """Returns (syms_by_va, va_by_sym, obj_by_va, code_vas, vftables_by_va)."""
    syms_by_va = defaultdict(list)
    va_by_sym = {}
    obj_by_va = {}
    vftables_by_va = {}
    code_vas = set()

    text = Path(map_path).read_text(encoding="utf-8", errors="replace")
    for line in text.splitlines():
        m = re.match(
            r"^\s+(000[1-4]):([0-9a-fA-F]{8})\s+(\S+)\s+([0-9a-fA-F]{8})\s+(.*)$",
            line,
        )
        if not m:
            continue
        sec, _, sym, va_hex, rest = m.groups()
        va = int(va_hex, 16)
        syms_by_va[va].append(sym)
        va_by_sym.setdefault(sym, va)
        obj_by_va.setdefault(va, rest.strip())
        if sec == "0001":
            code_vas.add(va)
        elif sym.startswith("??_7"):
            vftables_by_va[va] = sym
    return syms_by_va, va_by_sym, obj_by_va, sorted(code_vas), vftables_by_va


def _orig_func_bounds():
    """Sorted exe function start VAs from daodb.table()."""
    tbl = L.daodb.table()
    starts = sorted(a for a, row in tbl.items() if row.get("kind") == "function")
    return starts, tbl


def _func_bytes(secs, va, sorted_starts, max_len=0x10000):
    t = secs[".text"]
    if not (t[0] <= va < t[1]):
        return b""
    k = bisect.bisect_right(sorted_starts, va)
    nxt = sorted_starts[k] if k < len(sorted_starts) else t[1]
    length = min(nxt - va, max_len, t[1] - va)
    raw = t[2][va - t[0] : va - t[0] + length]
    # Trim trailing int3 (0xCC) alignment padding
    end = len(raw)
    while end > 0 and raw[end - 1] == 0xCC:
        end -= 1
    return raw[:end]


def _disasm_summary(md, raw, va, secs):
    """Disassemble a function; return (insns, calls, rdata_refs, total_bytes)."""
    insns = []
    calls = []  # (idx, offset, mnemonic, target_va)
    rdata_refs = []  # (idx, offset, target_va)
    for idx, ins in enumerate(md.disasm(raw, va)):
        insns.append(ins)
        mn = ins.mnemonic
        op = ins.op_str
        if mn in ("call", "jmp") and op.startswith("0x"):
            try:
                tgt = int(op, 16)
                if _in_text(secs, tgt) and not (va <= tgt < va + len(raw)):
                    calls.append((idx, ins.address - va, mn, tgt))
            except ValueError:
                pass
        else:
            # Capture imm32 pointers into .rdata (vftables, strings, etc.)
            for m in re.finditer(r"\b0x([0-9a-fA-F]{6,8})\b", op):
                val = int(m.group(1), 16)
                if _in_rdata(secs, val):
                    rdata_refs.append((idx, ins.address - va, val))
    return insns, calls, rdata_refs


def _mask_op(ins, va, fn_len, secs):
    """Normalize an instruction to (mnemonic, masked_op_str) so relocated addresses match."""
    mn = ins.mnemonic
    op = ins.op_str
    if mn.startswith("j") or mn == "call":
        if op.startswith("0x"):
            try:
                tgt = int(op, 16)
                if va <= tgt < va + fn_len:
                    return (mn, f"REL+0x{tgt - va:x}")
                return (mn, "EXT_CALL")
            except ValueError:
                pass

    # Mask absolute addresses inside image sections
    def _repl(m):
        val = int(m.group(1), 16)
        for s_start, s_end, _ in secs.values():
            if s_start <= val < s_end:
                return "IMG_ADDR"
        return m.group(0)

    masked = re.sub(r"\b0x([0-9a-fA-F]{6,8})\b", _repl, op)
    return (mn, masked)


def _compare_pair(md, pure_raw, pure_va, pure_secs, orig_raw, orig_va, orig_secs):
    """Compare two functions instruction-by-instruction.
    Returns (status, pure_len, orig_len, diff_count, first_diff, paired_calls, paired_rdata).
    """
    p_ins, p_calls, p_rdata = _disasm_summary(md, pure_raw, pure_va, pure_secs)
    o_ins, o_calls, o_rdata = _disasm_summary(md, orig_raw, orig_va, orig_secs)

    # Trim orig to matching length if orig_starts missed an internal boundary and pure ended cleanly
    p_len = (p_ins[-1].address + p_ins[-1].size - pure_va) if p_ins else len(pure_raw)
    o_len = (o_ins[-1].address + o_ins[-1].size - orig_va) if o_ins else len(orig_raw)

    # Check exact prefix match when orig_raw extends past a missing daodb boundary
    if len(p_ins) > 0 and len(o_ins) > len(p_ins):
        p_norm = [_mask_op(i, pure_va, p_len, pure_secs) for i in p_ins]
        o_norm_pref = [
            _mask_op(i, orig_va, p_len, orig_secs) for i in o_ins[: len(p_ins)]
        ]
        if p_norm == o_norm_pref:
            # Verify orig has int3/nop padding or next function right after p_len
            if p_len <= len(orig_raw) and (
                p_len == len(orig_raw)
                or orig_raw[p_len]
                in (0xCC, 0x90, 0x55, 0x56, 0x57, 0x53, 0x51, 0x83, 0x8B, 0x6A, 0xB8)
            ):
                o_ins = o_ins[: len(p_ins)]
                o_len = p_len
                o_calls = [c for c in o_calls if c[0] < len(p_ins)]
                o_rdata = [r for r in o_rdata if r[0] < len(p_ins)]

    p_norm = [_mask_op(i, pure_va, p_len, pure_secs) for i in p_ins]
    o_norm = [_mask_op(i, orig_va, o_len, orig_secs) for i in o_ins]

    n = min(len(p_norm), len(o_norm))
    diffs = 0
    first_diff = None
    for i in range(n):
        if p_norm[i] != o_norm[i]:
            diffs += 1
            if first_diff is None:
                first_diff = f"insn#{i} (+0x{p_ins[i].address - pure_va:x}): ours={p_norm[i]} vs orig={o_norm[i]}"
    diffs += abs(len(p_norm) - len(o_norm))
    if diffs == 0:
        status = "identical"
    else:
        status = "differs"
        if first_diff is None:
            first_diff = f"len ours={len(p_norm)} insns ({p_len}B) vs orig={len(o_norm)} insns ({o_len}B)"

    # Pair calls & rdata refs only when functions are identical (100% trustworthy propagation)
    paired_calls = []
    paired_rdata = []
    if status == "identical":
        p_call_by_idx = {c[0]: c[3] for c in p_calls}
        o_call_by_idx = {c[0]: c[3] for c in o_calls}
        for idx, pt in p_call_by_idx.items():
            ot = o_call_by_idx.get(idx)
            if ot is not None:
                paired_calls.append((pt, ot))
        p_rd_by_idx = {r[0]: r[2] for r in p_rdata}
        o_rd_by_idx = {r[0]: r[2] for r in o_rdata}
        for idx, pr in p_rd_by_idx.items():
            orr = o_rd_by_idx.get(idx)
            if orr is not None:
                paired_rdata.append((pr, orr))

    return (
        status,
        p_len,
        o_len,
        diffs,
        first_diff,
        paired_calls,
        paired_rdata,
        p_calls,
        o_calls,
    )


def _vftable_slots(secs, va, next_rdata_va=None, max_slots=128):
    """Read consecutive .text pointers starting at a vftable VA, stopping at RTTI COL or next symbol."""
    slots = []
    limit_va = next_rdata_va if next_rdata_va is not None else va + max_slots * 4
    for i in range(max_slots):
        cur = va + i * 4
        if cur >= limit_va:
            break
        raw = _read_va(secs, cur, 4)
        if len(raw) < 4:
            break
        (ptr,) = struct.unpack("<I", raw)
        if not _in_text(secs, ptr):
            break
        # Check if the NEXT dword is a COL pointer followed by a vftable (MSVC places ??_R4 4 bytes before each vftable)
        slots.append(ptr)
    return slots


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--exe", type=Path, default=L.ROOT / "build/pure-exe/DAOrigins.exe")
    ap.add_argument("--map", type=Path, default=L.ROOT / "build/pure-exe/DAOrigins.map")
    ap.add_argument(
        "--manifest", type=Path, default=L.ROOT / "build/link/plain/manifest.json"
    )
    ap.add_argument("--out", type=Path, default=L.ROOT / "build/pure-exe/diff.json")
    args = ap.parse_args()

    t0 = time.time()
    import capstone
    import pefile

    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    pe_pure = pefile.PE(str(args.exe), fast_load=True)
    pe_orig = pefile.PE(str(L.daodb.EXE), fast_load=True)
    _, _, pure_secs = _load_pe_sections(pe_pure)
    _, _, orig_secs = _load_pe_sections(pe_orig)

    syms_by_va, va_by_sym, obj_by_va, pure_starts, vftables_by_va = _parse_map(args.map)
    orig_starts, orig_tbl = _orig_func_bounds()
    # Sorted .rdata symbol VAs for accurate vftable bounds (excluding RTTI COLs at vf-4)
    pure_rdata_syms = sorted(va for va in syms_by_va if _in_rdata(pure_secs, va))
    orig_rdata_syms = sorted(a for a in orig_tbl if _in_rdata(orig_secs, a))

    # Load manifest seeds (annotated functions + learned vftable bindings)
    manifest = json.loads(args.manifest.read_text(encoding="utf-8"))
    # Manifest maps unit -> results[]
    queue = deque()
    seen_pairs = {}  # (pure_va, orig_va) -> source
    annotated_orig = set()
    vftable_pairs = {}  # pure_vf_va -> orig_vf_va
    nonmatching = set()

    # Load dev/nonmatching.tsv addresses so we don't noise-flag known EQUIVALENT functions
    nm_path = L.ROOT / "dev/nonmatching.tsv"
    if nm_path.is_file():
        for line in nm_path.read_text(encoding="utf-8", errors="replace").splitlines()[
            1:
        ]:
            parts = line.split("\t")
            if parts and parts[0].startswith("0x"):
                nonmatching.add(int(parts[0], 16))

    results_list = []
    if isinstance(manifest, dict):
        if "units" in manifest and isinstance(manifest["units"], dict):
            for u in manifest["units"].values():
                if isinstance(u, dict):
                    results_list.extend(u.get("results", []))
        elif "results" in manifest:
            results_list = manifest["results"]
        else:
            for v in manifest.values():
                if isinstance(v, dict) and "results" in v:
                    results_list.extend(v["results"])

    seed_annotated = 0
    absent_annotated = []
    for r in results_list:
        addr_s = r.get("address")
        sym = r.get("symbol") or r.get("mangled")
        if not addr_s:
            continue
        orig_va = int(addr_s, 16) if isinstance(addr_s, str) else int(addr_s)
        annotated_orig.add(orig_va)
        if sym and sym in va_by_sym:
            pure_va = va_by_sym[sym]
            key = (pure_va, orig_va)
            if key not in seen_pairs:
                seen_pairs[key] = "annotated"
                queue.append((pure_va, orig_va, "annotated"))
                seed_annotated += 1
        elif sym:
            absent_annotated.append((f"0x{orig_va:08X}", sym))
        # Seed vftables from learned bindings
        for lname, laddr in (r.get("learned") or {}).items():
            if lname.startswith("??_7") and lname in va_by_sym:
                ova = int(laddr, 16) if isinstance(laddr, str) else int(laddr)
                if _in_rdata(orig_secs, ova):
                    vftable_pairs.setdefault(va_by_sym[lname], ova)

    print(
        f"[pure-diff] seeded {seed_annotated} annotated functions "
        f"({len(absent_annotated)} absent from pure map — likely /OPT:REF or folded), "
        f"{len(vftable_pairs)} learned vftables",
        flush=True,
    )

    # Queue vftable slots from seeded vftables
    vf_slot_issues = []
    checked_vftables = set()

    def _next_sym_after(sorted_list, va):
        k = bisect.bisect_right(sorted_list, va)
        return sorted_list[k] if k < len(sorted_list) else None

    def _process_vftable(p_vf, o_vf, why):
        if p_vf in checked_vftables:
            return
        checked_vftables.add(p_vf)
        p_slots = _vftable_slots(
            pure_secs, p_vf, _next_sym_after(pure_rdata_syms, p_vf)
        )
        o_slots = _vftable_slots(
            orig_secs, o_vf, _next_sym_after(orig_rdata_syms, o_vf)
        )
        vf_name = vftables_by_va.get(p_vf, f"vf@0x{p_vf:08X}")
        if len(p_slots) != len(o_slots):
            vf_slot_issues.append(
                dict(
                    kind="slot_count",
                    vftable=vf_name,
                    pure_va=f"0x{p_vf:08X}",
                    orig_va=f"0x{o_vf:08X}",
                    pure_slots=len(p_slots),
                    orig_slots=len(o_slots),
                    why=why,
                )
            )
        for i in range(min(len(p_slots), len(o_slots))):
            key = (p_slots[i], o_slots[i])
            if key not in seen_pairs:
                seen_pairs[key] = f"vftable:{vf_name}[{i}]"
                queue.append((p_slots[i], o_slots[i], f"vftable:{vf_name}[{i}]"))

    for p_vf, o_vf in list(vftable_pairs.items()):
        _process_vftable(p_vf, o_vf, "learned")

    # Transitive BFS comparison
    counts = Counter()
    diffs_annotated = []
    diffs_comdat = []
    diffs_vftable = []
    pure_to_orig_identical = {}  # pure_va -> set(orig_va)

    while queue:
        pure_va, orig_va, src = queue.popleft()
        pure_raw = _func_bytes(pure_secs, pure_va, pure_starts)
        orig_raw = _func_bytes(orig_secs, orig_va, orig_starts)
        if not pure_raw or not orig_raw:
            counts["unreadable"] += 1
            continue

        (
            status,
            p_len,
            o_len,
            diff_cnt,
            first_diff,
            p_calls,
            p_rdata,
            all_p_calls,
            all_o_calls,
        ) = _compare_pair(
            md, pure_raw, pure_va, pure_secs, orig_raw, orig_va, orig_secs
        )
        is_ann = src == "annotated"
        is_vf = src.startswith("vftable:")
        is_nm = orig_va in nonmatching

        if status == "identical":
            counts[
                "identical_annotated"
                if is_ann
                else ("identical_vfslot" if is_vf else "identical_callee")
            ] += 1
            pure_to_orig_identical.setdefault(pure_va, set()).add(orig_va)
            for pt, ot in p_calls:
                key = (pt, ot)
                if key not in seen_pairs:
                    seen_pairs[key] = f"callee_of:0x{orig_va:08X}"
                    queue.append((pt, ot, f"callee_of:0x{orig_va:08X}"))
            for pr, orr in p_rdata:
                if pr in vftables_by_va and pr not in checked_vftables:
                    vftable_pairs[pr] = orr
                    _process_vftable(pr, orr, f"ref_from:0x{orig_va:08X}")
        else:
            if is_nm:
                counts["nonmatching_known"] += 1
                continue
            p_sym = syms_by_va.get(pure_va, ["?"])[0]
            p_obj = obj_by_va.get(pure_va, "?")
            o_name = orig_tbl.get(orig_va, {}).get("name", "")
            # Check if pure calls anything suspicious (DeleteAll, DestroyAll, purecall, different call count)
            p_callee_names = [syms_by_va.get(c[3], ["?"])[0] for c in all_p_calls]
            o_callee_names = [
                orig_tbl.get(c[3], {}).get("name", f"0x{c[3]:08X}") for c in all_o_calls
            ]
            rec = dict(
                source=src,
                pure_va=f"0x{pure_va:08X}",
                orig_va=f"0x{orig_va:08X}",
                pure_sym=p_sym,
                pure_obj=p_obj,
                orig_name=o_name,
                pure_len=p_len,
                orig_len=o_len,
                size_diff=abs(p_len - o_len),
                insn_diffs=diff_cnt,
                first_diff=first_diff,
                pure_call_cnt=len(all_p_calls),
                orig_call_cnt=len(all_o_calls),
                pure_callees=p_callee_names[:8],
                orig_callees=o_callee_names[:8],
            )
            if is_ann:
                counts["diff_annotated"] += 1
                diffs_annotated.append(rec)
            elif is_vf:
                counts["diff_vfslot"] += 1
                diffs_vftable.append(rec)
            else:
                counts["diff_callee"] += 1
                diffs_comdat.append(rec)

    # Filter out CRT / third-party library noise vs our own src/ objects
    def _is_ours(rec):
        obj = rec["pure_obj"]
        return ".cpp.obj" in obj and not any(
            lib in obj
            for lib in (
                "LIBCMT",
                "libcpmt",
                "zlib",
                "expat",
                "libjpeg",
                "tinyxml",
                "nxustream",
            )
        )

    ours_comdat = [r for r in diffs_comdat if _is_ours(r)]
    ours_vf = [r for r in diffs_vftable if _is_ours(r)]

    # Prioritize severe diffs: big size diff OR call-count mismatch OR DeleteAll/purecall
    def _severity(r):
        bad_tok = any(
            t in " ".join(r["pure_callees"])
            for t in ("DeleteAll", "DestroyAll", "purecall")
        )
        return (
            1 if bad_tok else 0,
            abs(r["pure_call_cnt"] - r["orig_call_cnt"]),
            r["size_diff"],
            r["insn_diffs"],
        )

    ours_comdat.sort(key=_severity, reverse=True)
    ours_vf.sort(key=_severity, reverse=True)
    diffs_annotated.sort(key=_severity, reverse=True)

    report = dict(
        seconds=round(time.time() - t0, 1),
        counts=dict(counts),
        vftables_checked=len(checked_vftables),
        vftable_slot_count_mismatches=len(vf_slot_issues),
        annotated_diffs=len(diffs_annotated),
        ours_comdat_diffs=len(ours_comdat),
        ours_vfslot_diffs=len(ours_vf),
        vf_slot_issues=vf_slot_issues[:50],
        top_annotated_diffs=diffs_annotated[:50],
        top_ours_vfslot_diffs=ours_vf[:80],
        top_ours_comdat_diffs=ours_comdat[:80],
    )
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=1), encoding="utf-8")

    print(
        f"[pure-diff] done in {report['seconds']}s | counts={dict(counts)} | "
        f"vftables={len(checked_vftables)} (slot-count mismatches={len(vf_slot_issues)})",
        flush=True,
    )
    print(f"  annotated diffs: {len(diffs_annotated)}")
    for r in diffs_annotated[:15]:
        print(
            f"    ANN {r['orig_va']} {r['pure_sym'][:70]} ({r['pure_len']}B vs {r['orig_len']}B) [{r['pure_obj']}] {r['first_diff']}"
        )

    print(f"  vftable slot-count mismatches: {len(vf_slot_issues)}")
    for v in vf_slot_issues[:15]:
        print(
            f"    VF_CNT {v['vftable']} ours={v['pure_slots']} vs orig={v['orig_slots']} ({v['orig_va']})"
        )

    print(f"  our vftable slot diffs: {len(ours_vf)} (top 25 by severity):")
    for r in ours_vf[:25]:
        print(
            f"    VF {r['source'][:55]}: {r['pure_len']}B vs {r['orig_len']}B "
            f"calls={r['pure_call_cnt']}v{r['orig_call_cnt']} "
            f"ours={r['pure_sym'][:55]} vs orig={r['orig_name'][:45]} [{r['pure_obj']}]"
        )

    print(
        f"  our unannotated COMDAT/callee diffs: {len(ours_comdat)} (top 30 by severity):"
    )
    for r in ours_comdat[:30]:
        print(
            f"    COMDAT {r['orig_va']}: {r['pure_len']}B vs {r['orig_len']}B "
            f"calls={r['pure_call_cnt']}v{r['orig_call_cnt']} "
            f"ours={r['pure_sym'][:60]} vs orig={r['orig_name'][:40]} [{r['pure_obj']}]"
        )


if __name__ == "__main__":
    main()
