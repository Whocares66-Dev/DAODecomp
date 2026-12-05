#!/usr/bin/env python3
"""Audit and sort annotated functions in src/**/*.cpp into ascending exe VA order.

VC8 emits non-COMDAT `.text` functions in the order their definitions appear in a translation
unit. Out-of-order definitions within a `.cpp` file create adjacent within-file inversions that
block clean No-`/ORDER` linking. Dynamic initializers and atexit destructors (`>= 0x00A6E9A0`)
go to `.text$yc`/`.text$yd` regardless of source order and are left in place.

Usage:
  python tools/sort_tu_funcs.py --audit [--dir src/AI] [--top 25] [--json]
  python tools/sort_tu_funcs.py --sort src/Camera/CCameraFixedPolicy.cpp --check
  python tools/sort_tu_funcs.py --dir src/AI --check --dry-run [--jobs 8] [-v]
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import dataclasses
import json
import os
import re
import subprocess
import sys
import threading
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
SRC = REPO / "src"

sys.path.insert(0, str(HERE))
from consolidate import mask  # noqa: E402

# First VA of `.text$yc`/`.text$yd` dynamic initializers & atexit destructors in GOG 1.05.
CUTOFF_VA = 0x00A6E9A0

FUNC_RE = re.compile(
    r"^[ \t]*//[ \t]*FUNCTION:[ \t]*(?:DAO[ \t]+)?(0x[0-9A-Fa-f]+)[ \t]*([^\r\n]*)",
    re.M,
)
NONMATCHING_RE = re.compile(r"^[ \t]*//[ \t]*NONMATCHING\b", re.M)
PP_IF_RE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef)\b")
PP_ELSE_RE = re.compile(r"^[ \t]*#[ \t]*(else|elif)\b")
PP_ENDIF_RE = re.compile(r"^[ \t]*#[ \t]*endif\b")
NOWIN = (0x08000000 | 0x00004000) if os.name == "nt" else 0

_CLANG_FORMAT_LOCK = threading.Lock()
_CLANG_FORMAT_CACHE: dict[str, str | None] = {}


class ParseError(Exception):
    pass


# ---------------------------------------------------------------------------
# Low-level text helpers
# ---------------------------------------------------------------------------


def _line_start(text: str, idx: int) -> int:
    return text.rfind("\n", 0, idx) + 1


def _line_end(text: str, idx: int) -> int:
    j = text.find("\n", idx)
    return len(text) if j < 0 else j + 1


def _pp_directive_end(text: str, start: int) -> int:
    """End offset (past newline) of a preprocessor line, following backslash continuations."""
    e = _line_end(text, start)
    while e < len(text) and text[start:e].rstrip("\r\n").endswith("\\"):
        e = _line_end(text, e)
    return e


def _match_delim(masked: str, idx: int) -> int:
    """Index right after the closing delimiter matching masked[idx] ('{' or '(')."""
    op = masked[idx]
    cl = {"{": "}", "(": ")"}[op]
    depth = 0
    for k in range(idx, len(masked)):
        c = masked[k]
        if c == op:
            depth += 1
        elif c == cl:
            depth -= 1
            if depth == 0:
                return k + 1
    raise ParseError(f"unbalanced {op!r} at offset {idx}")


def _def_end(text: str, masked: str, start: int) -> int:
    """End offset of a definition starting at `start`: after its `{...}` (and optional `;`), or `;`."""
    mac = re.match(
        r"\s*(?:(?:inline|static|__forceinline|extern)\s+)*[A-Z][A-Z0-9_]*\s*\(",
        masked[start:],
    )
    if mac:
        e = _match_delim(masked, start + mac.end() - 1)
        tail = masked[e : _line_end(masked, e)].strip()
        if not tail.startswith(("{", ":")):
            return _line_end(text, e)
    depth = 0
    k = start
    n = len(masked)
    while k < n:
        c = masked[k]
        if c == "#" and masked[_line_start(masked, k) : k].strip() == "":
            k = _pp_directive_end(masked, k)
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and c == ";":
            return _line_end(text, k)
        elif depth == 0 and c == "{":
            e = _match_delim(masked, k)
            rest = masked[e : _line_end(masked, e)].strip()
            if rest in ("", ";"):
                e = _line_end(text, e)
            return e
        k += 1
    raise ParseError(f"no end for definition at line {text.count(chr(10), 0, start) + 1}")


def _strip_declspec(code: str) -> str:
    while True:
        mm = re.match(r"__declspec\s*\(", code)
        if not mm:
            return code
        depth = 0
        k = mm.end() - 1
        while k < len(code):
            if code[k] == "(":
                depth += 1
            elif code[k] == ")":
                depth -= 1
                if depth == 0:
                    k += 1
                    break
            k += 1
        code = code[k:].lstrip()


def _split_glue_units(text: str) -> list[str]:
    """Split a glue chunk into individual declarations/directives (comments stay with what follows)."""
    m = mask(text)
    res: list[str] = []
    k = 0
    s = 0
    depth = 0
    n = len(text)
    while k < n:
        ls = _line_start(text, k)
        if k == ls and depth == 0:
            line = text[k : _line_end(text, k)]
            if line.lstrip().startswith("#"):
                e = _pp_directive_end(text, k)
                if PP_IF_RE.match(line):
                    nest = 1
                    while e < n and nest > 0:
                        ln = text[e : _line_end(text, e)]
                        if PP_IF_RE.match(ln):
                            nest += 1
                        elif PP_ENDIF_RE.match(ln):
                            nest -= 1
                        e = _pp_directive_end(text, e)
                if text[s:k].strip():
                    res.append(text[s:k])
                res.append(text[k:e])
                s = k = e
                continue
        c = m[k]
        if c in "({":
            depth += 1
        elif c in ")}":
            depth -= 1
            if depth == 0 and c == "}":
                rest = m[k + 1 : _line_end(m, k + 1)]
                if not rest.strip().startswith(";") and not re.match(r"\s*\w", rest):
                    e = _line_end(text, k)
                    res.append(text[s:e])
                    s = k = e
                    continue
        elif c == ";" and depth == 0:
            e = _line_end(text, k)
            res.append(text[s:e])
            s = k = e
            continue
        k += 1
    if text[s:].strip():
        res.append(text[s:])
    merged: list[str] = []
    carry = ""
    for u in res:
        if not mask(u).strip():
            carry += u
            continue
        merged.append(carry + u)
        carry = ""
    if carry.strip():
        merged.append(carry)
    return merged


# ---------------------------------------------------------------------------
# Pragma state machine
# ---------------------------------------------------------------------------


@dataclasses.dataclass(frozen=True)
class PragmaState:
    """Active stateful VC8 `#pragma` settings at a point in the TU."""

    inline_depth: str | None = None
    optimize: tuple[tuple[str, str], ...] = ()
    strict_gs_check: str | None = None
    auto_inline: str | None = None
    warning_stack: tuple[tuple[str, ...], ...] = ()
    pack_stack: tuple[str, ...] = ()
    seg_stack: tuple[tuple[str, str], ...] = ()  # (seg_kind, arg)
    macro_stack: tuple[str, ...] = ()


_PRAGMA_LINE_RE = re.compile(r"^[ \t]*#[ \t]*pragma[ \t]+(.+?)[ \t]*$")


def _strip_pragma_comment(line: str) -> str:
    """Strip trailing `//` or `/* ... */` comments from a `#pragma` line without clobbering strings."""
    out: list[str] = []
    i = 0
    n = len(line)
    in_str = False
    while i < n:
        c = line[i]
        if in_str:
            out.append(c)
            if c == "\\" and i + 1 < n:
                out.append(line[i + 1])
                i += 2
                continue
            if c == '"':
                in_str = False
            i += 1
            continue
        if c == '"':
            in_str = True
            out.append(c)
            i += 1
            continue
        if c == "/" and i + 1 < n and line[i + 1] == "/":
            break
        if c == "/" and i + 1 < n and line[i + 1] == "*":
            end = line.find("*/", i + 2)
            if end < 0:
                break
            out.append(" ")
            i = end + 2
            continue
        out.append(c)
        i += 1
    return "".join(out).strip()


def _pragma_weight(state: PragmaState) -> int:
    """Count of active non-default pragma settings / pushed stack frames."""
    return (
        (1 if state.inline_depth is not None else 0)
        + len(state.optimize)
        + (1 if state.strict_gs_check is not None else 0)
        + (1 if state.auto_inline is not None else 0)
        + len(state.warning_stack)
        + len(state.pack_stack)
        + len(state.seg_stack)
        + len(state.macro_stack)
    )


def _format_pragma_state(state: PragmaState) -> str:
    parts: list[str] = []
    if state.inline_depth is not None:
        parts.append(f"inline_depth({state.inline_depth})")
    if state.optimize:
        parts.extend(f'optimize("{f}", {m})' for f, m in state.optimize)
    if state.strict_gs_check is not None:
        parts.append(f"strict_gs_check({state.strict_gs_check})")
    if state.auto_inline is not None:
        parts.append(f"auto_inline({state.auto_inline})")
    if state.warning_stack:
        parts.append(f"warning_stack(depth={len(state.warning_stack)})")
    if state.pack_stack:
        parts.append(f"pack_stack({list(state.pack_stack)})")
    if state.seg_stack:
        parts.append(f"seg_stack({list(state.seg_stack)})")
    if state.macro_stack:
        parts.append(f"macro_stack({list(state.macro_stack)})")
    return ", ".join(parts) or "clean"


def _apply_pragma_line(state: PragmaState, line: str) -> tuple[PragmaState, bool]:
    """If `line` is a stateful `#pragma` directive we track, return (new_state, True)."""
    cleaned = _strip_pragma_comment(line)
    m = _PRAGMA_LINE_RE.match(cleaned)
    if not m:
        return state, False
    body = " ".join(m.group(1).split())

    # inline_depth(...)
    mm = re.match(r"^inline_depth\s*\(\s*([^)]*)\s*\)$", body)
    if mm:
        val = mm.group(1).strip() or None
        return dataclasses.replace(state, inline_depth=val), True

    # optimize("...", on/off)
    mm = re.match(r'^optimize\s*\(\s*"([^"]*)"\s*,\s*(on|off)\s*\)$', body)
    if mm:
        flags, mode = mm.group(1), mm.group(2)
        if flags == "" and mode == "on":
            return dataclasses.replace(state, optimize=()), True
        opts = list(state.optimize)
        opp = "off" if mode == "on" else "on"
        if (flags, opp) in opts:
            opts.remove((flags, opp))
        elif (flags, mode) not in opts:
            opts.append((flags, mode))
        return dataclasses.replace(state, optimize=tuple(opts)), True

    # strict_gs_check(on/off)
    mm = re.match(r"^strict_gs_check\s*\(\s*(on|off)\s*\)$", body)
    if mm:
        mode = mm.group(1)
        val = None if mode == "off" else mode
        return dataclasses.replace(state, strict_gs_check=val), True

    # auto_inline(on/off)  (VC8 default is `on`, represented as None)
    mm = re.match(r"^auto_inline\s*\(\s*(on|off)\s*\)$", body)
    if mm:
        mode = mm.group(1)
        val = None if mode == "on" else mode
        return dataclasses.replace(state, auto_inline=val), True

    # warning(push) / warning(pop) / warning(disable|default|error: ...) inside push
    if re.match(r"^warning\s*\(\s*push\s*\)$", body):
        return dataclasses.replace(state, warning_stack=state.warning_stack + ((),)), True
    if re.match(r"^warning\s*\(\s*pop\s*\)$", body):
        if state.warning_stack:
            return dataclasses.replace(state, warning_stack=state.warning_stack[:-1]), True
        return state, False
    if state.warning_stack and re.match(r"^warning\s*\(", body):
        top = state.warning_stack[-1] + (body,)
        return (
            dataclasses.replace(state, warning_stack=state.warning_stack[:-1] + (top,)),
            True,
        )

    # pack(push, ...) / pack(pop)
    mm = re.match(r"^pack\s*\(\s*push(?:\s*,\s*(.+))?\s*\)$", body)
    if mm:
        arg = (mm.group(1) or "").strip()
        return dataclasses.replace(state, pack_stack=state.pack_stack + (arg,)), True
    if re.match(r"^pack\s*\(\s*pop\s*\)$", body):
        if state.pack_stack:
            return dataclasses.replace(state, pack_stack=state.pack_stack[:-1]), True
        return state, False

    # bss_seg / data_seg / const_seg / code_seg (push / pop)
    mm = re.match(r"^(bss_seg|data_seg|const_seg|code_seg)\s*\(\s*push(?:\s*,\s*(.+))?\s*\)$", body)
    if mm:
        return (
            dataclasses.replace(
                state, seg_stack=state.seg_stack + ((mm.group(1), (mm.group(2) or "").strip()),)
            ),
            True,
        )
    mm = re.match(r"^(bss_seg|data_seg|const_seg|code_seg)\s*\(\s*pop\s*\)$", body)
    if mm:
        if state.seg_stack and state.seg_stack[-1][0] == mm.group(1):
            return dataclasses.replace(state, seg_stack=state.seg_stack[:-1]), True
        return state, False

    # push_macro / pop_macro
    mm = re.match(r'^push_macro\s*\(\s*"([^"]+)"\s*\)$', body)
    if mm:
        return dataclasses.replace(state, macro_stack=state.macro_stack + (mm.group(1),)), True
    mm = re.match(r'^pop_macro\s*\(\s*"([^"]+)"\s*\)$', body)
    if mm:
        if state.macro_stack and state.macro_stack[-1] == mm.group(1):
            return dataclasses.replace(state, macro_stack=state.macro_stack[:-1]), True
        return state, False

    return state, False


def _emit_pragma_transition(cur: PragmaState, want: PragmaState) -> list[str]:
    """Emit `#pragma` lines needed to transition from `cur` to `want`."""
    lines: list[str] = []

    if cur.inline_depth != want.inline_depth:
        if want.inline_depth is None:
            lines.append("#pragma inline_depth()\n")
        else:
            lines.append(f"#pragma inline_depth({want.inline_depth})\n")

    if cur.optimize != want.optimize:
        if cur.optimize:
            lines.append('#pragma optimize("", on)\n')
        for flags, mode in want.optimize:
            lines.append(f'#pragma optimize("{flags}", {mode})\n')

    if cur.strict_gs_check != want.strict_gs_check:
        mode = want.strict_gs_check or "off"
        lines.append(f"#pragma strict_gs_check({mode})\n")

    if cur.auto_inline != want.auto_inline:
        mode = want.auto_inline or "on"
        lines.append(f"#pragma auto_inline({mode})\n")

    # warning push/pop stack
    if cur.warning_stack != want.warning_stack:
        common = 0
        while (
            common < min(len(cur.warning_stack), len(want.warning_stack))
            and cur.warning_stack[common] == want.warning_stack[common]
        ):
            common += 1
        lines.extend(["#pragma warning(pop)\n"] * (len(cur.warning_stack) - common))
        for frame in want.warning_stack[common:]:
            lines.append("#pragma warning(push)\n")
            lines.extend(f"#pragma {w}\n" for w in frame)

    # pack stack
    if cur.pack_stack != want.pack_stack:
        common = 0
        while (
            common < min(len(cur.pack_stack), len(want.pack_stack))
            and cur.pack_stack[common] == want.pack_stack[common]
        ):
            common += 1
        lines.extend(["#pragma pack(pop)\n"] * (len(cur.pack_stack) - common))
        lines.extend(
            f"#pragma pack(push, {arg})\n" if arg else "#pragma pack(push)\n"
            for arg in want.pack_stack[common:]
        )

    # segment stack
    if cur.seg_stack != want.seg_stack:
        common = 0
        while (
            common < min(len(cur.seg_stack), len(want.seg_stack))
            and cur.seg_stack[common] == want.seg_stack[common]
        ):
            common += 1
        lines.extend(f"#pragma {seg}(pop)\n" for seg, _ in reversed(cur.seg_stack[common:]))
        lines.extend(
            f"#pragma {seg}(push, {arg})\n" if arg else f"#pragma {seg}(push)\n"
            for seg, arg in want.seg_stack[common:]
        )

    # push_macro / pop_macro stack
    if cur.macro_stack != want.macro_stack:
        common = 0
        while (
            common < min(len(cur.macro_stack), len(want.macro_stack))
            and cur.macro_stack[common] == want.macro_stack[common]
        ):
            common += 1
        lines.extend(f'#pragma pop_macro("{name}")\n' for name in reversed(cur.macro_stack[common:]))
        lines.extend(f'#pragma push_macro("{name}")\n' for name in want.macro_stack[common:])

    return lines


def _is_pure_pragma_unit(unit: str) -> list[str] | None:
    """If `unit` consists solely of `#pragma` directive line(s) (plus blank/comment), return them."""
    raw_lines = unit.splitlines()
    masked_lines = mask(unit).splitlines()
    pragmas: list[str] = []
    for raw, mline in zip(raw_lines, masked_lines, strict=False):
        s = mline.strip()
        if not s:
            continue
        if _PRAGMA_LINE_RE.match(s):
            pragmas.append(raw.strip())
        else:
            return None
    return pragmas if pragmas else None


def check_eof_pragma_balance(text: str) -> PragmaState:
    """Walk the full file text and return the active stateful `PragmaState` at EOF.

    A clean file returns `PragmaState()` (all fields default / stacks empty). Any non-default
    state means an unclosed `#pragma` (such as `inline_depth(0)`, `auto_inline(off)`,
    `optimize(...)`, or `bss_seg(push, ...)`) leaks to EOF and can corrupt implicit COMDATs.
    """
    text = text.replace("\r\n", "\n")
    raw_lines = text.splitlines()
    masked_lines = mask(text).splitlines()
    state = PragmaState()
    for raw, mline in zip(raw_lines, masked_lines, strict=False):
        s = mline.strip()
        if not s or not s.startswith("#"):
            continue
        if _PRAGMA_LINE_RE.match(s):
            state, _ = _apply_pragma_line(state, raw.strip())
    return state


# ---------------------------------------------------------------------------
# TU item model & parser
# ---------------------------------------------------------------------------


@dataclasses.dataclass
class Item:
    kind: str  # 'func' | 'glue'
    ctx: tuple[tuple[str, str], ...]  # enclosing ('ns', name) and ('pp', cond_line)
    text: str
    orig_idx: int
    pragma: PragmaState = dataclasses.field(default_factory=PragmaState)
    sort_key: int | None = None  # primary VA < CUTOFF_VA, or None (pinned)
    all_addrs: tuple[int, ...] = ()  # all // FUNCTION: addrs inside this item (incl. nested)
    is_standalone: bool = False
    is_synthetic_decl: bool = False


def _find_top_level_if_else_spans(text: str, masked: str) -> list[tuple[int, int]]:
    """Find top-level `#if...#else/#elif...#endif` spans (at brace depth 0) that contain `// FUNCTION:`."""
    spans: list[tuple[int, int]] = []
    stack: list[list] = []  # [start_off, has_else]
    brace_depth = 0
    k = 0
    n = len(text)
    while k < n:
        ls = _line_start(text, k)
        if k == ls:
            line = text[k : _line_end(text, k)]
            if brace_depth == 0 and line.lstrip().startswith("#"):
                e = _pp_directive_end(text, k)
                if PP_IF_RE.match(line):
                    stack.append([k, False])
                elif PP_ELSE_RE.match(line) and stack:
                    stack[-1][1] = True
                elif PP_ENDIF_RE.match(line) and stack:
                    start_off, has_else = stack.pop()
                    if has_else and not stack:
                        chunk = text[start_off:e]
                        if FUNC_RE.search(chunk):
                            spans.append((start_off, e))
                k = e
                continue
        c = masked[k]
        if c == "{":
            brace_depth += 1
        elif c == "}" and brace_depth > 0:
            brace_depth -= 1
        k += 1
    return spans


def _collect_func_blocks(text: str, masked: str) -> list[tuple[int, int, int | None, tuple[int, ...], bool]]:
    """Return sorted non-overlapping top-level annotated function blocks:
    (start, end, sort_key, all_addrs, is_standalone).
    """
    if_else_spans = _find_top_level_if_else_spans(text, masked)

    def enclosing_if_else(pos: int) -> tuple[int, int] | None:
        for s0, e0 in if_else_spans:
            if s0 <= pos < e0:
                return (s0, e0)
        return None

    blocks: list[tuple[int, int, int | None, tuple[int, ...], bool]] = []
    ann_matches = list(FUNC_RE.finditer(text))
    last_end = 0
    idx = 0
    while idx < len(ann_matches):
        m = ann_matches[idx]
        a = m.start()
        if a < last_end:
            # Nested annotation inside an already-captured outer function (e.g., local struct method).
            idx += 1
            continue

        # If this annotation is inside a top-level #if...#else...#endif block, keep that block atomic.
        ie = enclosing_if_else(a)
        if ie is not None:
            s0, e0 = ie
            chunk = text[s0:e0]
            found = [(int(x.group(1), 16), x.group(2).strip()) for x in FUNC_RE.finditer(chunk)]
            lt_unnamed = [va for va, nm in found if va < CUTOFF_VA and not nm]
            lt_any = [va for va, _ in found if va < CUTOFF_VA]
            sort_key = lt_unnamed[-1] if lt_unnamed else (lt_any[-1] if lt_any else None)
            all_addrs = tuple(va for va, _ in found)
            blocks.append((s0, e0, sort_key, all_addrs, False))
            last_end = e0
            idx += 1
            continue

        # Walk upward over contiguous `//` comment lines above this annotation.
        s = a
        while s > 0:
            p = _line_start(text, s - 1)
            if p < last_end:
                break
            if text[p:s].lstrip().startswith("//"):
                s = p
            else:
                break

        # Walk downward over contiguous `//` comment lines.
        e = a
        while e < len(text) and text[e : _line_end(text, e)].lstrip().startswith("//"):
            e = _line_end(text, e)

        e2 = e
        while e2 < len(text) and text[e2 : _line_end(text, e2)].strip() == "":
            e2 = _line_end(text, e2)

        next_line = text[e2 : _line_end(text, e2)] if e2 < len(text) else ""
        next_l = next_line.lstrip()
        header_ann = [
            (int(x.group(1), 16), x.group(2).strip()) for x in FUNC_RE.finditer(text[s:e])
        ]
        all_named = bool(header_ann) and all(bool(nm) for _, nm in header_ann)
        # A blank line after a named annotation followed by a non-template declaration ending in `;`
        # (e.g. a function prototype) means the annotation is standalone, not attached to that decl.
        next_is_non_template_proto = False
        if all_named and e2 > e and e2 < len(text):
            if not re.match(r"template\b", next_l):
                try:
                    probe_end = _def_end(text, masked, e2)
                    probe_m = masked[e2:probe_end]
                    if "{" not in probe_m and probe_m.rstrip().endswith(";"):
                        next_is_non_template_proto = True
                except ParseError:
                    pass
        is_standalone = (
            e2 >= len(text)
            or next_l.startswith(("//", "/*", "#"))
            or next_l.startswith("}")
            or (
                all_named
                and (
                    bool(re.match(r'(?:namespace\b|extern\s*"C"\s*\{)', next_l))
                    or bool(re.match(r"(?:typedef|using|struct|class|union|enum)\b", next_l))
                    or next_is_non_template_proto
                )
            )
        )

        if is_standalone:
            # Split multi-annotation standalone comment runs into one block per `// FUNCTION:`,
            # keeping any non-FUNCTION comments (including `// NONMATCHING:`) glued to the next one.
            run_lines = text[s:e].splitlines(keepends=True)
            cur_start = s
            cur_buf: list[str] = []
            offset = s
            for ln in run_lines:
                cur_buf.append(ln)
                offset += len(ln)
                if FUNC_RE.match(ln):
                    chunk = "".join(cur_buf)
                    found = [int(x.group(1), 16) for x in FUNC_RE.finditer(chunk)]
                    lt = [va for va in found if va < CUTOFF_VA]
                    sk = lt[-1] if lt else None
                    blocks.append((cur_start, offset, sk, tuple(found), True))
                    cur_start = offset
                    cur_buf = []
            # Any trailing non-FUNCTION comment lines after the last FUNCTION line stay with the last block.
            if cur_buf and blocks:
                bs, _be, bsk, baddrs, bstand = blocks[-1]
                blocks[-1] = (bs, offset, bsk, baddrs, bstand)
            last_end = e
            idx += 1
            continue

        # Regular definition block: extends to end of definition body.
        end = _def_end(text, masked, e2)
        header_run = text[s:e]
        header_found = [
            (int(x.group(1), 16), x.group(2).strip()) for x in FUNC_RE.finditer(header_run)
        ]
        lt_unnamed = [va for va, nm in header_found if va < CUTOFF_VA and not nm]
        lt_any = [va for va, _ in header_found if va < CUTOFF_VA]
        sort_key = lt_unnamed[-1] if lt_unnamed else (lt_any[-1] if lt_any else None)
        all_addrs = tuple(int(x.group(1), 16) for x in FUNC_RE.finditer(text[s:end]))
        blocks.append((s, end, sort_key, all_addrs, False))
        last_end = end
        idx += 1

    blocks.sort(key=lambda b: b[0])
    for (_s1, e1, *_), (s2, _e2, *_) in zip(blocks, blocks[1:], strict=False):
        if s2 < e1:
            raise ParseError(
                f"overlapping function blocks at line {text.count(chr(10), 0, s2) + 1}"
            )
    return blocks


def parse_tu(text: str) -> tuple[list[Item], list[Item], PragmaState]:
    """Parse a `.cpp` file into `(preamble_items, body_items, preamble_end_pragma)`.

    - `preamble_items` contains all glue before the first annotated function (preserving exact order).
    - `body_items` contains all annotated functions and interleaved/trailing C++ glue units, each
      tagged with its enclosing `ctx` (namespaces, `extern "C"`, simple `#if` guards) and active
      `PragmaState`.
    """
    text = text.replace("\r\n", "\n")
    masked = mask(text)
    blocks = _collect_func_blocks(text, masked)
    starts = {b[0]: b for b in blocks}

    # Walk the file top-to-bottom tracking ctx = (('ns', name) | ('pp', cond_line), ...)
    raw_events: list[tuple[str, tuple[tuple[str, str], ...], str, tuple | None]] = []
    ctx: list[tuple[str, str]] = []
    cur = 0
    k = 0
    n = len(text)

    def emit_glue(upto: int) -> None:
        if upto > cur and text[cur:upto].strip():
            raw_events.append(("glue", tuple(ctx), text[cur:upto], None))

    while k < n:
        if k in starts:
            s, e, sort_key, all_addrs, is_standalone = starts[k]
            emit_glue(s)
            raw_events.append(
                ("func", tuple(ctx), text[s:e], (sort_key, all_addrs, is_standalone))
            )
            cur = k = e
            continue

        c = masked[k]
        if c == "#" and masked[_line_start(masked, k) : k].strip() == "":
            e = _pp_directive_end(text, k)
            line = text[k:e]
            if PP_IF_RE.match(line):
                # Look ahead to find the matching #endif; if no func block is inside it, keep it as glue!
                nest = 1
                scan = e
                has_else = False
                while scan < n and nest > 0:
                    ln = text[scan : _line_end(text, scan)]
                    nxt = _pp_directive_end(text, scan)
                    if PP_IF_RE.match(ln):
                        nest += 1
                    elif PP_ELSE_RE.match(ln) and nest == 1:
                        has_else = True
                    elif PP_ENDIF_RE.match(ln):
                        nest -= 1
                    scan = nxt
                has_func_inside = any(k < bs < scan for bs in starts)
                if has_func_inside and not has_else:
                    emit_glue(k)
                    ctx.append(("pp", line.strip()))
                    cur = k = e
                    continue
                if has_func_inside and has_else:
                    raise ParseError(
                        f"unsupported #if/#else block wrapping multiple functions at line "
                        f"{text.count(chr(10), 0, k) + 1}"
                    )
                # No func inside: skip entire #if...#endif block as glue
                k = scan
                continue
            if PP_ENDIF_RE.match(line):
                if ctx and ctx[-1][0] == "pp":
                    emit_glue(k)
                    ctx.pop()
                    cur = k = e
                    continue
            k = e
            continue

        if c == "{":
            head = masked[max(0, k - 200) : k]
            raw_head = text[max(0, k - 200) : k]
            ns = re.search(r"(?:^|[;{}\s])namespace(\s+\w+)?\s*$", head)
            ex = re.search(r'extern\s*"C"\s*$', raw_head)
            if ns or ex:
                if ns:
                    kw = k - (
                        len(head)
                        - (ns.start() + (1 if head[ns.start()] in ";{} \t\n" else 0))
                    )
                    ns_name = (ns.group(1) or "").strip()
                else:
                    kw = k - (len(raw_head) - ex.start())
                    ns_name = 'extern "C"'
                emit_glue(kw)
                ctx.append(("ns", ns_name))
                cur = k = (
                    _line_end(text, k)
                    if text[k + 1 : _line_end(text, k)].strip() == ""
                    else k + 1
                )
                continue
            e = _match_delim(masked, k)
            inner = [bs for bs in starts if k < bs < e]
            if inner:
                raise ParseError(
                    f"annotated definition inside a class/struct body at line "
                    f"{text.count(chr(10), 0, min(inner)) + 1}"
                )
            k = e
            continue

        if c == "}":
            # Pop the nearest enclosing namespace/extern "C" scope
            if not ctx or ctx[-1][0] != "ns":
                raise ParseError(
                    f"unbalanced '}}' at line {text.count(chr(10), 0, k) + 1}"
                )
            emit_glue(k)
            ctx.pop()
            cur = k = _line_end(text, k)
            continue

        k += 1

    emit_glue(n)

    # Split into preamble_items (before first 'func') and body_items (from first 'func' onward).
    preamble_items: list[Item] = []
    body_items: list[Item] = []
    pstate = PragmaState()
    preamble_end_pragma = PragmaState()
    seen_func = False
    orig_counter = 0

    for kind, ev_ctx, ev_text, meta in raw_events:
        if not seen_func and kind == "glue":
            units = _split_glue_units(ev_text)
            for u in units:
                # Track preamble pragma state so we know the baseline state entering body_items.
                p_lines = _is_pure_pragma_unit(u)
                if p_lines:
                    for pl in p_lines:
                        pstate, _ = _apply_pragma_line(pstate, pl)
                preamble_items.append(
                    Item(
                        kind="glue",
                        ctx=ev_ctx,
                        text=u,
                        orig_idx=orig_counter,
                        pragma=pstate,
                    )
                )
                orig_counter += 1
            continue

        if not seen_func and kind == "func":
            seen_func = True
            # If the preamble ends with a non-default stateful pragma right before the first
            # function (e.g. `#pragma inline_depth(0)` wrapping only the first function), lift
            # those trailing opening pragma unit(s) into `pstate` so another function sorted into
            # slot 0 does not inherit them. NEVER lift a closing pragma (e.g. `#pragma inline_depth()`
            # closing an earlier preamble block), because that would leave `preamble_end_pragma`
            # unbalanced! Only pop a trailing unit while doing so strictly reduces pragma weight.
            lifted_units: list[Item] = []
            cur_end = preamble_items[-1].pragma if preamble_items else PragmaState()
            while preamble_items and _pragma_weight(cur_end) > 0:
                last = preamble_items[-1]
                p_lines = _is_pure_pragma_unit(last.text)
                if not p_lines:
                    break
                prev_state = preamble_items[-2].pragma if len(preamble_items) >= 2 else PragmaState()
                sim = prev_state
                all_handled = True
                for pl in p_lines:
                    sim, handled = _apply_pragma_line(sim, pl)
                    if not handled:
                        all_handled = False
                        break
                if all_handled and _pragma_weight(prev_state) < _pragma_weight(cur_end):
                    lifted_units.append(preamble_items.pop())
                    cur_end = prev_state
                else:
                    break
            preamble_end_pragma = cur_end
            # Re-apply lifted units to pstate so the first function inherits them!
            pstate = cur_end
            for it in reversed(lifted_units):
                for pl in _is_pure_pragma_unit(it.text) or ():
                    pstate, _ = _apply_pragma_line(pstate, pl)

        if kind == "func":
            assert meta is not None
            sort_key, all_addrs, is_standalone = meta
            body_items.append(
                Item(
                    kind="func",
                    ctx=ev_ctx,
                    text=ev_text,
                    orig_idx=orig_counter,
                    pragma=pstate,
                    sort_key=sort_key,
                    all_addrs=all_addrs,
                    is_standalone=is_standalone,
                )
            )
            orig_counter += 1
        else:
            # Glue after the first function: absorb pure stateful pragmas into pstate, keep C++ glue.
            for u in _split_glue_units(ev_text):
                p_lines = _is_pure_pragma_unit(u)
                if p_lines:
                    new_state = pstate
                    all_handled = True
                    for pl in p_lines:
                        new_state, handled = _apply_pragma_line(new_state, pl)
                        if not handled:
                            all_handled = False
                            break
                    if all_handled:
                        pstate = new_state
                        continue
                body_items.append(
                    Item(
                        kind="glue",
                        ctx=ev_ctx,
                        text=u,
                        orig_idx=orig_counter,
                        pragma=pstate,
                    )
                )
                orig_counter += 1

    return preamble_items, body_items, preamble_end_pragma


# ---------------------------------------------------------------------------
# Dependency analysis (glue hoisting & on-demand forward declarations)
# ---------------------------------------------------------------------------

_C_KEYWORDS = frozenset(
    {
        "alignas",
        "alignof",
        "and",
        "asm",
        "auto",
        "bool",
        "break",
        "case",
        "catch",
        "char",
        "class",
        "const",
        "const_cast",
        "continue",
        "default",
        "delete",
        "do",
        "double",
        "dynamic_cast",
        "else",
        "enum",
        "explicit",
        "extern",
        "false",
        "float",
        "for",
        "friend",
        "goto",
        "if",
        "inline",
        "int",
        "long",
        "mutable",
        "namespace",
        "new",
        "noexcept",
        "NULL",
        "nullptr",
        "operator",
        "private",
        "protected",
        "public",
        "register",
        "reinterpret_cast",
        "return",
        "short",
        "signed",
        "sizeof",
        "static",
        "static_cast",
        "struct",
        "switch",
        "template",
        "this",
        "throw",
        "true",
        "try",
        "typedef",
        "typeid",
        "typename",
        "union",
        "unsigned",
        "using",
        "virtual",
        "void",
        "volatile",
        "wchar_t",
        "while",
        "__cdecl",
        "__stdcall",
        "__fastcall",
        "__thiscall",
        "__forceinline",
        "__declspec",
        "__int8",
        "__int16",
        "__int32",
        "__int64",
        "__restrict",
    }
)


def _defined_names(unit: str) -> set[str]:
    """Names defined/introduced by a glue unit (types, macros, helpers, variables, enum values)."""
    names: set[str] = set()
    m = mask(unit)

    # Preprocessor #define MACRO
    for mm in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)", unit, re.M):
        names.add(mm.group(1))

    code = _strip_declspec(" ".join(m.split()))
    if not code or code.startswith("#"):
        return names - _C_KEYWORDS

    # using X::Y;
    mm = re.match(r"using\s+(?!namespace\b)(?:[\w:]+::)?(\w+)\s*;", code)
    if mm:
        names.add(mm.group(1))
        return names - _C_KEYWORDS

    # class / struct / union / enum definition (allow __declspec(...) between keyword and name)
    mm = re.match(
        r"(?:template\s*<[^>]*>\s*)?(class|struct|union|enum)\s+"
        r"(?:__declspec\s*\([^()]*(?:\([^()]*\)[^()]*)*\)\s+)*(\w+)\s*(?::[^{;]*)?\{",
        code,
    )
    if mm:
        names.add(mm.group(2))
        if mm.group(1) == "enum":
            body = code[mm.end() : code.rfind("}")]
            for entry in body.split(","):
                em = re.match(r"\s*(\w+)", entry)
                if em:
                    names.add(em.group(1))
        return names - _C_KEYWORDS

    # anonymous enum { A, B, C };
    mm = re.match(r"enum\s*\{", code)
    if mm:
        body = code[mm.end() : code.rfind("}")]
        for entry in body.split(","):
            em = re.match(r"\s*(\w+)", entry)
            if em:
                names.add(em.group(1))
        return names - _C_KEYWORDS

    # typedef ... Name;  or  typedef R (*Name)(...);
    if code.startswith("typedef "):
        mm = re.search(r"\(\s*(?:[\w:]+\s*::\s*)?\*\s*(\w+)\s*\)\s*\(", code)
        if mm:
            names.add(mm.group(1))
        else:
            mm = re.match(r"typedef\b.*?(\w+)\s*(?:\[[^\]]*\])?\s*;$", code)
            if mm:
                names.add(mm.group(1))
        return names - _C_KEYWORDS

    # Function definition (including static, inline, template<...>, member specialization)
    if "{" in code:
        head = code.split("{", 1)[0]
        # Strip initializer list after ')'
        rp = head.rfind(")")
        if rp >= 0:
            lp = head.rfind("(", 0, rp)
            # Walk back matching parens to find function name right before '('
            depth = 0
            k = rp
            while k >= 0:
                if head[k] == ")":
                    depth += 1
                elif head[k] == "(":
                    depth -= 1
                    if depth == 0:
                        lp = k
                        break
                k -= 1
            before_lp = re.sub(r"\s*::\s*", "::", head[:lp].strip())
            # Strip trailing template arguments `<...>` on the function name if any
            if before_lp.endswith(">"):
                d = 0
                j = len(before_lp) - 1
                while j >= 0:
                    if before_lp[j] == ">":
                        d += 1
                    elif before_lp[j] == "<":
                        d -= 1
                        if d == 0:
                            before_lp = before_lp[:j].strip()
                            break
                    j -= 1
            fm = re.search(r"([A-Za-z_]\w*)$", before_lp)
            if fm:
                names.add(fm.group(1))
            return names - _C_KEYWORDS

    # Variable / array / pointer declaration or definition
    head = code.split("=", 1)[0].rstrip(" ;")
    # Strip trailing array dims `[...]`
    head = re.sub(r"(?:\s*\[[^\]]*\])+\s*$", "", head)
    # Strip ctor args `Foo x(1, 2)`
    if "(" in head and head.endswith(")"):
        head = head[: head.find("(")].strip()
    vm = re.search(r"([A-Za-z_]\w*)$", head)
    if vm:
        names.add(vm.group(1))

    return names - _C_KEYWORDS


def _is_using_namespace(unit: str) -> bool:
    code = " ".join(mask(unit).split())
    return bool(re.match(r"using\s+namespace\b", code))


def _is_include_unit(unit: str) -> bool:
    return bool(re.search(r"^[ \t]*#[ \t]*include\b", unit, re.M))


def _is_explicit_template_spec(unit: str) -> bool:
    code = " ".join(mask(unit).split())
    return bool(re.match(r"template\s*<\s*>", code))


def _is_explicit_template_inst(unit: str) -> bool:
    """True for `template Ret Cls<T>::Fn(...);` (explicit instantiation, NOT `template <...>`)."""
    code = " ".join(mask(unit).split())
    return bool(re.match(r"template\b(?!\s*<)", code)) and "{" not in code and code.endswith(";")


def _is_unannotated_func_def(unit: str) -> bool:
    code = _strip_declspec(" ".join(mask(unit).split()))
    if not code or code.startswith(("#", "class ", "struct ", "union ", "enum ", "namespace")):
        return False
    if _is_explicit_template_spec(unit) or re.match(r"template\s*<", code):
        return False
    return "{" in code and "(" in code.split("{", 1)[0]


def _find_func_param_parens(masked_head: str) -> tuple[int, int] | None:
    """Find `(lp, rp)` of a function signature's parameter list, skipping `__declspec(...)`
    and NOT matching calls inside a constructor's `: member(args)` initializer list.
    """
    n = len(masked_head)
    k = 0
    while k < n:
        mm = re.match(r"\s*__declspec\s*\(", masked_head[k:])
        if mm:
            # Skip balanced __declspec(...)
            d = 0
            p = k + mm.end() - 1
            while p < n:
                if masked_head[p] == "(":
                    d += 1
                elif masked_head[p] == ")":
                    d -= 1
                    if d == 0:
                        k = p + 1
                        break
                p += 1
            else:
                return None
            continue
        c = masked_head[k]
        if c == "<":
            # Skip template argument list `<...>`
            d = 1
            k += 1
            while k < n and d > 0:
                if masked_head[k] == "<":
                    d += 1
                elif masked_head[k] == ">":
                    d -= 1
                k += 1
            continue
        if c == "(":
            # Match parameter list `(...)`
            d = 0
            p = k
            while p < n:
                if masked_head[p] == "(":
                    d += 1
                elif masked_head[p] == ")":
                    d -= 1
                    if d == 0:
                        # Check if this is a function-pointer return type `(*name)(args)` or calling conv
                        rest = masked_head[p + 1 :].lstrip()
                        if rest.startswith("("):
                            k = p + 1
                            break
                        return (k, p)
                p += 1
            else:
                return None
            continue
        k += 1
    return None


def _strip_leading_comments(text: str) -> str:
    lines = text.splitlines(keepends=True)
    i = 0
    while i < len(lines) and (not lines[i].strip() or lines[i].lstrip().startswith("//")):
        i += 1
    return "".join(lines[i:])


def _extract_free_func_decl(item: Item) -> tuple[str, str] | None:
    """If `item` defines a free or `static` function (no `::` in its name, not a template,
    not an operator, has a `{` body), return `(func_name, forward_decl_text)`.
    """
    if item.kind != "func" or item.is_standalone:
        return None
    body_text = _strip_leading_comments(item.text)
    m = mask(body_text)
    if "{" not in m:
        return None
    brace = m.find("{")
    raw_head = body_text[:brace]
    masked_head = m[:brace]
    compact = _strip_declspec(" ".join(masked_head.split()))
    if not compact:
        return None
    if compact.startswith(("template", "namespace", "class ", "struct ", "union ", "enum ")):
        return None
    if re.search(r"\boperator\b", compact):
        return None
    parens = _find_func_param_parens(masked_head)
    if parens is None:
        return None
    lp, rp = parens
    # Reject anything with a member initializer list (`: member(...)` after `)`)
    after_rp = masked_head[rp + 1 :].strip()
    if after_rp.startswith(":"):
        return None
    before_lp = re.sub(r"\s*::\s*", "::", masked_head[:lp].strip())
    nm_match = re.search(r"([~\w:]+)$", before_lp)
    if not nm_match:
        return None
    qname = nm_match.group(1)
    if "::" in qname or "~" in qname or qname in _C_KEYWORDS:
        return None
    decl = raw_head.rstrip() + ";\n"
    return qname, decl


def _extract_template_spec_decl(item: Item) -> str | None:
    """If `item` is an annotated `template <> ... { ... }` explicit specialization definition,
    return a clean forward explicit specialization declaration `template <> ...;\\n`.
    """
    if item.kind != "func" or item.is_standalone:
        return None
    body_text = _strip_leading_comments(item.text)
    m = mask(body_text)
    if "{" not in m:
        return None
    brace = m.find("{")
    raw_head = body_text[:brace]
    masked_head = m[:brace]
    if not _is_explicit_template_spec(masked_head):
        return None
    parens = _find_func_param_parens(masked_head)
    if parens is None:
        return None
    _lp, rp = parens
    # Keep trailing `const`, `volatile`, `throw(...)` after `)`, but strip constructor `: init(...)`
    tail = masked_head[rp + 1 :]
    cut = len(raw_head)
    colon_m = re.search(r"(?<!:):(?!:)", tail)
    if colon_m:
        cut = rp + 1 + colon_m.start()
    sig = raw_head[:cut].rstrip()
    # Strip `inline` / `__forceinline` / `__declspec(noinline)` from the forward declaration
    sig = re.sub(r"\b__declspec\s*\(\s*noinline\s*\)\s*", "", sig)
    sig = re.sub(r"\b(?:inline|__forceinline)\b\s*", "", sig)
    return sig.rstrip() + ";\n"


def _is_declared_in(name: str, items: list[Item], mask_cache: dict[int, str]) -> bool:
    """True if `name` appears as a function declaration/definition in `items`."""
    pat = re.compile(r"(?<![\w:~.])" + re.escape(name) + r"\s*\(")
    for it in items:
        key = id(it)
        mc = mask_cache.get(key)
        if mc is None:
            mc = mask_cache[key] = mask(it.text)
        if pat.search(mc) and (it.kind == "glue" or it.is_synthetic_decl):
            return True
    return False


def _reorder_items(
    preamble_items: list[Item], body_items: list[Item]
) -> tuple[list[Item], bool]:
    """Sort `< CUTOFF_VA` function items into ascending VA order, hoisting needed glue,
    sinking unreferenced emitter glue below moved template specializations, and adding
    on-demand forward declarations for moved free/static functions and explicit specializations.

    Returns `(sorted_body_items, changed)`.
    """
    sortable_slots = [
        i for i, it in enumerate(body_items) if it.kind == "func" and it.sort_key is not None
    ]
    orig_keys = [body_items[i].sort_key for i in sortable_slots]
    if all(a <= b for a, b in zip(orig_keys, orig_keys[1:], strict=False)):
        return body_items, False

    items = list(body_items)
    sorted_funcs = sorted(
        (body_items[i] for i in sortable_slots),
        key=lambda it: (it.sort_key, it.orig_idx),  # type: ignore[arg-type]
    )
    for slot, fn in zip(sortable_slots, sorted_funcs, strict=True):
        items[slot] = fn

    # Cache masked texts for fast dependency scanning
    mask_cache: dict[int, str] = {}

    def get_mask(it: Item) -> str:
        key = id(it)
        r = mask_cache.get(key)
        if r is None:
            r = mask_cache[key] = mask(it.text)
        return r

    # Pass 0: Sink unreferenced emitter glue functions & unannotated explicit template
    # instantiations (`template ...;`) that ended up BEFORE an annotated `template <>`
    # specialization that originally preceded them (`fn.orig_idx < g.orig_idx`).
    spec_funcs = {
        id(it)
        for it in items
        if it.kind == "func" and not it.is_standalone and _is_explicit_template_spec(it.text)
    }
    if spec_funcs:
        for _ in range(16):
            sunk = False
            for j in range(len(items)):
                g = items[j]
                if g.kind != "glue":
                    continue
                is_inst = _is_explicit_template_inst(g.text)
                is_unannot_fn = _is_unannotated_func_def(g.text)
                if not (is_inst or is_unannot_fn):
                    continue
                # Find the latest annotated `template <>` after j that originally preceded g
                last_spec = -1
                for k in range(j + 1, len(items)):
                    if id(items[k]) in spec_funcs and items[k].orig_idx < g.orig_idx:
                        last_spec = k
                if last_spec < 0:
                    continue
                if is_unannot_fn:
                    # Only sink if nothing between j+1..last_spec references the glue function's name
                    gnames = _defined_names(g.text)
                    if gnames:
                        gpat = re.compile(
                            r"(?<![\w.])(?:" + "|".join(re.escape(d) for d in gnames) + r")\b"
                        )
                        if any(gpat.search(get_mask(items[m])) for m in range(j + 1, last_spec + 1)):
                            continue
                moved_item = items.pop(j)
                items.insert(last_spec, moved_item)
                sunk = True
                break
            if not sunk:
                break

    def hoist_glue_pass() -> None:
        glue_defs: dict[int, set[str]] = {}
        glue_hoist_all: dict[int, bool] = {}
        glue_using_ns: dict[int, bool] = {}
        for it in items:
            if it.kind == "glue" and not it.is_synthetic_decl:
                glue_defs[id(it)] = _defined_names(it.text)
                glue_using_ns[id(it)] = _is_using_namespace(it.text)
                # `#include` and unannotated `template <>` explicit specializations must precede
                # EVERY item that originally came after them (types/members can trigger implicit
                # instantiation from headers without spelling the template name in the `.cpp` body).
                glue_hoist_all[id(it)] = _is_include_unit(it.text) or _is_explicit_template_spec(
                    it.text
                )

        for _ in range(48):
            moved = False
            for k in range(len(items)):
                g = items[k]
                if g.kind != "glue" or g.is_synthetic_decl:
                    continue
                target_j: int | None = None
                if glue_hoist_all.get(id(g)):
                    for j in range(k):
                        if items[j].orig_idx > g.orig_idx:
                            target_j = j
                            break
                elif glue_using_ns.get(id(g)):
                    for j in range(k):
                        if (
                            items[j].orig_idx > g.orig_idx
                            and items[j].ctx[: len(g.ctx)] == g.ctx
                        ):
                            target_j = j
                            break
                else:
                    defs = glue_defs.get(id(g))
                    if not defs:
                        continue
                    pat = re.compile(
                        r"(?<![\w.])(?:" + "|".join(re.escape(d) for d in sorted(defs)) + r")\b"
                    )
                    for j in range(k):
                        if items[j].orig_idx > g.orig_idx and pat.search(get_mask(items[j])):
                            target_j = j
                            break
                if target_j is not None:
                    items.insert(target_j, items.pop(k))
                    moved = True
                    break
            if not moved:
                break

    # Pass 1: Hoist needed glue above moved functions
    hoist_glue_pass()

    # Pass 2: On-demand forward declarations for:
    # (a) free / static annotated functions whose callers moved above them (`orig_idx > fn.orig_idx`)
    # (b) annotated `template <>` definitions when any item with `orig_idx > fn.orig_idx` moved above them
    inserts: list[tuple[int, Item]] = []
    seen_synth: set[str] = set()
    pre_norm = " ".join(mask("\n".join(it.text for it in preamble_items)).split())

    for k, fn in enumerate(items):
        if fn.kind != "func":
            continue
        # (a) Free / static function forward declaration
        extracted = _extract_free_func_decl(fn)
        if extracted:
            fname, fdecl = extracted
            if not _is_declared_in(fname, preamble_items, mask_cache):
                pat = re.compile(r"(?<![\w:~.>])" + re.escape(fname) + r"\b")
                earliest_j: int | None = None
                for j in range(k):
                    if items[j].orig_idx > fn.orig_idx and pat.search(get_mask(items[j])):
                        earliest_j = j
                        break
                if earliest_j is not None and not _is_declared_in(
                    fname, items[:earliest_j], mask_cache
                ):
                    norm_decl = " ".join(fdecl.split())
                    if norm_decl not in seen_synth:
                        seen_synth.add(norm_decl)
                        inserts.append(
                            (
                                earliest_j,
                                Item(
                                    kind="glue",
                                    ctx=fn.ctx,
                                    text=fdecl,
                                    orig_idx=fn.orig_idx,
                                    pragma=items[earliest_j].pragma,
                                    is_synthetic_decl=True,
                                ),
                            )
                        )
            continue

        # (b) Annotated `template <>` explicit specialization forward declaration
        tdecl = _extract_template_spec_decl(fn)
        if tdecl:
            earliest_j = None
            for j in range(k):
                if items[j].orig_idx > fn.orig_idx:
                    earliest_j = j
                    break
            if earliest_j is not None:
                norm_decl = " ".join(mask(tdecl).split())
                if norm_decl not in seen_synth and norm_decl not in pre_norm:
                    seen_synth.add(norm_decl)
                    inserts.append(
                        (
                            earliest_j,
                            Item(
                                kind="glue",
                                ctx=fn.ctx,
                                text=tdecl,
                                orig_idx=fn.orig_idx,
                                pragma=items[earliest_j].pragma,
                                is_synthetic_decl=True,
                            ),
                        )
                    )

    if inserts:
        for pos, decl_item in sorted(inserts, key=lambda pair: pair[0], reverse=True):
            items.insert(pos, decl_item)
        # Pass 3: Re-run glue hoisting so any typedef/struct/#include used by a forward decl hoists too
        hoist_glue_pass()

    return items, True


# ---------------------------------------------------------------------------
# Code emission & formatting
# ---------------------------------------------------------------------------


def _emit_ctx_close(entry: tuple[str, str]) -> str:
    kind, name = entry
    if kind == "pp":
        return "#endif\n"
    if name == 'extern "C"':
        return "}\n"
    if name:
        return f"}} // namespace {name}\n"
    return "}\n"


def _emit_ctx_open(entry: tuple[str, str]) -> str:
    kind, name = entry
    if kind == "pp":
        return f"{name}\n"
    if name == 'extern "C"':
        return 'extern "C"\n{\n'
    if name:
        return f"namespace {name}\n{{\n"
    return "namespace\n{\n"


def emit_tu(
    preamble_items: list[Item],
    body_items: list[Item],
    preamble_end_pragma: PragmaState,
) -> str:
    """Reassemble a parsed & sorted TU with clean scope and `#pragma` transitions."""
    out: list[str] = []
    cur_ctx: tuple[tuple[str, str], ...] = ()
    prev_pp = False

    def transition_ctx(target_ctx: tuple[tuple[str, str], ...], is_pp: bool) -> None:
        nonlocal cur_ctx, prev_pp
        common = 0
        while common < min(len(cur_ctx), len(target_ctx)) and cur_ctx[common] == target_ctx[common]:
            common += 1
        if out and (not (is_pp and prev_pp) or common < len(cur_ctx) or common < len(target_ctx)):
            out.append("\n")
        out.extend(_emit_ctx_close(entry) for entry in reversed(cur_ctx[common:]))
        if common < len(cur_ctx) and common < len(target_ctx):
            out.append("\n")
        out.extend(_emit_ctx_open(entry) for entry in target_ctx[common:])
        cur_ctx = target_ctx
        prev_pp = is_pp

    # Emit preamble verbatim (with ctx transitions)
    for it in preamble_items:
        is_pp = mask(it.text).strip().startswith("#")
        transition_ctx(it.ctx, is_pp)
        out.append(it.text.strip("\n") + "\n")

    # Emit body items with pragma state & ctx transitions
    cur_pragma = preamble_end_pragma
    for it in body_items:
        is_pp = mask(it.text).strip().startswith("#")
        # Close any non-matching pragmas BEFORE closing ctx if needed, or emit right before item
        p_lines = _emit_pragma_transition(cur_pragma, it.pragma)
        transition_ctx(it.ctx, is_pp and not p_lines)
        if p_lines:
            out.extend(p_lines)
            cur_pragma = it.pragma
        out.append(it.text.strip("\n") + "\n")

    # Always reset any active non-default pragmas to clean default state at EOF so implicit
    # COMDATs emitted at EOF are never compiled under an unclosed pragma.
    end_lines = _emit_pragma_transition(cur_pragma, PragmaState())
    if end_lines:
        out.append("\n")
        out.extend(end_lines)

    if cur_ctx:
        out.append("\n")
        out.extend(_emit_ctx_close(entry) for entry in reversed(cur_ctx))

    result = "".join(out)
    result = re.sub(r"\n{3,}", "\n\n", result).lstrip("\n")
    if not result.endswith("\n"):
        result += "\n"
    return result


def _find_clang_format() -> str | None:
    with _CLANG_FORMAT_LOCK:
        if "path" not in _CLANG_FORMAT_CACHE:
            try:
                import lint

                _CLANG_FORMAT_CACHE["path"] = lint.find_clang_format()
            except Exception:
                _CLANG_FORMAT_CACHE["path"] = None
        return _CLANG_FORMAT_CACHE["path"]


def clang_format_text(text: str, assume_path: Path) -> str:
    """Format C++ text using repo's `.clang-format` without touching `assume_path`."""
    cf = _find_clang_format()
    if not cf:
        return text
    r = subprocess.run(
        [cf, "--style=file", f"--assume-filename={assume_path}"],
        input=text.encode("utf-8"),
        cwd=str(REPO),
        capture_output=True,
        creationflags=NOWIN,
        check=False,
    )
    if r.returncode == 0 and r.stdout:
        return r.stdout.decode("utf-8").replace("\r\n", "\n")
    return text


# ---------------------------------------------------------------------------
# Verification helpers
# ---------------------------------------------------------------------------


def _addr_multiset(text: str) -> collections.Counter[int]:
    return collections.Counter(int(m.group(1), 16) for m in FUNC_RE.finditer(text))


def _nonmatching_count(text: str) -> int:
    return len(NONMATCHING_RE.findall(text))


def run_daocheck(path: Path) -> tuple[bool, str, list[dict] | None]:
    """Run `tools/daocheck.py <path> --json`. Returns `(ok, detail, results)`."""
    r = subprocess.run(
        [sys.executable, str(HERE / "daocheck.py"), str(path), "--json"],
        cwd=str(REPO),
        capture_output=True,
        text=True,
        errors="replace",
        creationflags=NOWIN,
        check=False,
    )
    out = r.stdout or ""
    err = r.stderr or ""
    combined = (out + "\n" + err).strip()
    results = None
    if "[" in out:
        try:
            data = json.loads(out[out.index("[") :])
            if isinstance(data, list):
                results = data
        except ValueError:
            pass
    if r.returncode == 0:
        return True, "ok", results

    # Classify failure concisely
    compile_errs = re.findall(r"error (C\d{4}|LNK\d{4}):[^\r\n]*", combined)
    if compile_errs:
        first_line = next(
            (ln.strip() for ln in combined.splitlines() if " error C" in ln or ": error " in ln),
            compile_errs[0],
        )
        return False, f"compile_error: {first_line[:220]}", results
    if results is not None:
        bad = [
            f"{x.get('address')}({x.get('byte_diffs', '?')}B)"
            for x in results
            if not (x.get("match") or x.get("nonmatching"))
        ]
        if bad:
            return (
                False,
                f"daocheck_diff: {', '.join(bad[:6])}" + (" ..." if len(bad) > 6 else ""),
                results,
            )
        not_found = [ln.strip() for ln in combined.splitlines() if "NOT FOUND" in ln]
        if not_found:
            return False, f"not_found: {not_found[0][:220]}", results
    first_line = next((ln.strip() for ln in combined.splitlines() if ln.strip()), f"exit {r.returncode}")
    return False, f"daocheck_error: {first_line[:220]}", results


# ---------------------------------------------------------------------------
# Audit & Sort operations
# ---------------------------------------------------------------------------


@dataclasses.dataclass
class AuditEntry:
    file: str
    def_inversions: int
    raw_inversions: int
    sortable_funcs: int
    pinned_funcs: int
    parse_error: str | None = None


def audit_file(path: Path) -> AuditEntry:
    rel = path.relative_to(REPO).as_posix()
    text = path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")
    all_raw = [int(m.group(1), 16) for m in FUNC_RE.finditer(text)]
    lt_raw = [a for a in all_raw if a < CUTOFF_VA]
    raw_inv = sum(1 for a, b in zip(lt_raw, lt_raw[1:], strict=False) if a > b)
    pinned_raw = sum(1 for a in all_raw if a >= CUTOFF_VA)
    try:
        _pre, body, _pstate = parse_tu(text)
    except ParseError as exc:
        return AuditEntry(
            file=rel,
            def_inversions=raw_inv,
            raw_inversions=raw_inv,
            sortable_funcs=len(lt_raw),
            pinned_funcs=pinned_raw,
            parse_error=str(exc),
        )
    keys = [it.sort_key for it in body if it.kind == "func" and it.sort_key is not None]
    pinned = sum(1 for it in body if it.kind == "func" and it.sort_key is None)
    def_inv = sum(1 for a, b in zip(keys, keys[1:], strict=False) if a > b)
    return AuditEntry(
        file=rel,
        def_inversions=def_inv,
        raw_inversions=raw_inv,
        sortable_funcs=len(keys),
        pinned_funcs=pinned,
    )


@dataclasses.dataclass
class SortResult:
    file: str
    status: str  # 'already_sorted' | 'sorted' | 'dry_ok' | 'reverted' | 'parse_error' | 'verify_error'
    def_inversions_before: int = 0
    def_inversions_after: int = 0
    reason: str = ""
    elapsed_s: float = 0.0


def sort_one_file(
    path: Path,
    *,
    check: bool,
    dry_run: bool,
    do_format: bool,
    trial_id: int,
) -> SortResult:
    t0 = time.monotonic()
    rel = path.relative_to(REPO).as_posix()
    orig_bytes = path.read_bytes()
    orig_text = orig_bytes.decode("utf-8", errors="replace").replace("\r\n", "\n")

    try:
        preamble_items, body_items, preamble_end_pragma = parse_tu(orig_text)
    except ParseError as exc:
        return SortResult(
            file=rel,
            status="parse_error",
            reason=str(exc),
            elapsed_s=time.monotonic() - t0,
        )

    keys_before = [it.sort_key for it in body_items if it.kind == "func" and it.sort_key is not None]
    inv_before = sum(1 for a, b in zip(keys_before, keys_before[1:], strict=False) if a > b)
    if inv_before == 0:
        return SortResult(
            file=rel,
            status="already_sorted",
            def_inversions_before=0,
            def_inversions_after=0,
            elapsed_s=time.monotonic() - t0,
        )

    sorted_body, changed = _reorder_items(preamble_items, body_items)
    if not changed:
        return SortResult(
            file=rel,
            status="already_sorted",
            def_inversions_before=0,
            def_inversions_after=0,
            elapsed_s=time.monotonic() - t0,
        )

    new_text = emit_tu(preamble_items, sorted_body, preamble_end_pragma)
    if do_format:
        new_text = clang_format_text(new_text, path)

    # Hard safety invariant 1: exact // FUNCTION: 0x... multiset equality
    before_ms = _addr_multiset(orig_text)
    after_ms = _addr_multiset(new_text)
    if before_ms != after_ms:
        lost = list((before_ms - after_ms).elements())
        gained = list((after_ms - before_ms).elements())
        return SortResult(
            file=rel,
            status="verify_error",
            def_inversions_before=inv_before,
            reason=f"annotation multiset changed (lost={[hex(x) for x in lost]}, gained={[hex(x) for x in gained]})",
            elapsed_s=time.monotonic() - t0,
        )

    # Hard safety invariant 2: exact // NONMATCHING: count equality
    if _nonmatching_count(orig_text) != _nonmatching_count(new_text):
        return SortResult(
            file=rel,
            status="verify_error",
            def_inversions_before=inv_before,
            reason="NONMATCHING marker count changed",
            elapsed_s=time.monotonic() - t0,
        )

    # Hard safety invariant 3: zero unclosed stateful #pragmas at EOF
    eof_pragma = check_eof_pragma_balance(new_text)
    if eof_pragma != PragmaState():
        return SortResult(
            file=rel,
            status="verify_error",
            def_inversions_before=inv_before,
            reason=f"unclosed #pragma state at EOF: {_format_pragma_state(eof_pragma)}",
            elapsed_s=time.monotonic() - t0,
        )

    # Verify post-sort inversions
    try:
        _p2, body2, _ps2 = parse_tu(new_text)
        keys_after = [it.sort_key for it in body2 if it.kind == "func" and it.sort_key is not None]
        inv_after = sum(1 for a, b in zip(keys_after, keys_after[1:], strict=False) if a > b)
    except ParseError as exc:
        return SortResult(
            file=rel,
            status="verify_error",
            def_inversions_before=inv_before,
            reason=f"re-parse failed after sort: {exc}",
            elapsed_s=time.monotonic() - t0,
        )

    if check:
        # Always verify on a sibling temp file first so original file is never left dirty on failure
        # or interruption (and relative `#include "..."` resolves identically to `path`).
        tmp = path.parent / f"__sort_trial_{os.getpid()}_{trial_id}_{path.name}"
        try:
            tmp.write_bytes(new_text.encode("utf-8"))
            ok, detail, results = run_daocheck(tmp)
        finally:
            if tmp.exists():
                try:
                    tmp.unlink()
                except OSError:
                    pass
        if not ok:
            return SortResult(
                file=rel,
                status="reverted",
                def_inversions_before=inv_before,
                def_inversions_after=inv_after,
                reason=f"REVERTED (daocheck failed: {detail})",
                elapsed_s=time.monotonic() - t0,
            )
        if results is not None and len(results) < sum(before_ms.values()):
            return SortResult(
                file=rel,
                status="reverted",
                def_inversions_before=inv_before,
                def_inversions_after=inv_after,
                reason=f"REVERTED (daocheck checked {len(results)} funcs, expected {sum(before_ms.values())})",
                elapsed_s=time.monotonic() - t0,
            )

    if dry_run:
        return SortResult(
            file=rel,
            status="dry_ok",
            def_inversions_before=inv_before,
            def_inversions_after=inv_after,
            elapsed_s=time.monotonic() - t0,
        )

    # Apply atomically (LF line endings per .gitattributes)
    path.write_bytes(new_text.encode("utf-8"))
    return SortResult(
        file=rel,
        status="sorted",
        def_inversions_before=inv_before,
        def_inversions_after=inv_after,
        elapsed_s=time.monotonic() - t0,
    )


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------


def _collect_targets(files: list[str], dirs: list[str], default_all: bool) -> list[Path]:
    out: list[Path] = []
    seen: set[Path] = set()

    def add(p: Path) -> None:
        rp = p.resolve()
        if rp.name.startswith(("__sort_trial_", "__tu_")):
            return
        if rp not in seen:
            seen.add(rp)
            out.append(rp)

    for f in files:
        p = Path(f)
        if not p.is_absolute():
            p = REPO / p
        if p.is_dir():
            for c in sorted(p.rglob("*.cpp")):
                add(c)
        elif p.is_file():
            add(p)
        else:
            sys.exit(f"path not found: {f}")

    for d in dirs:
        p = Path(d)
        if not p.is_absolute():
            p = REPO / p
        if not p.is_dir():
            sys.exit(f"directory not found: {d}")
        for c in sorted(p.rglob("*.cpp")):
            add(c)

    if not out and default_all:
        for c in sorted(SRC.rglob("*.cpp")):
            add(c)

    return out


def cmd_audit(args: argparse.Namespace) -> int:
    targets = _collect_targets(args.sort or [], args.dir or [], default_all=True)
    entries = [audit_file(p) for p in targets]

    def_inverted = [e for e in entries if e.def_inversions > 0]
    raw_inverted = [e for e in entries if e.raw_inversions > 0]
    parse_errs = [e for e in entries if e.parse_error]

    total_def_inv = sum(e.def_inversions for e in entries)
    total_raw_inv = sum(e.raw_inversions for e in entries)
    total_sortable = sum(e.sortable_funcs for e in entries)
    total_pinned = sum(e.pinned_funcs for e in entries)

    if args.json:
        payload = {
            "files_scanned": len(entries),
            "cutoff_va": f"0x{CUTOFF_VA:08X}",
            "def_inverted_files": len(def_inverted),
            "def_inversions": total_def_inv,
            "raw_inverted_files": len(raw_inverted),
            "raw_inversions": total_raw_inv,
            "sortable_funcs": total_sortable,
            "pinned_funcs": total_pinned,
            "parse_errors": [{"file": e.file, "error": e.parse_error} for e in parse_errs],
            "offenders": [
                dataclasses.asdict(e)
                for e in sorted(
                    raw_inverted,
                    key=lambda e: (-e.def_inversions, -e.raw_inversions, e.file),
                )[: args.top]
            ],
        }
        print(json.dumps(payload, indent=2))
        return 0

    print(f"Scanned {len(entries)} .cpp files (cutoff < 0x{CUTOFF_VA:08X}):")
    print(
        f"  Definition-order inversions: {len(def_inverted)} files, {total_def_inv} adjacent inversions "
        f"({total_sortable} sortable funcs, {total_pinned} pinned >= 0x{CUTOFF_VA:08X})"
    )
    print(
        f"  Raw // FUNCTION: inversions: {len(raw_inverted)} files, {total_raw_inv} adjacent inversions "
        f"(includes intra-block COMDAT & nested local-class annotations)"
    )
    if parse_errs:
        print(f"  Parse errors: {len(parse_errs)}")
        for e in parse_errs:
            print(f"    {e.file}: {e.parse_error}")

    top = sorted(
        raw_inverted,
        key=lambda e: (-e.def_inversions, -e.raw_inversions, e.file),
    )[: args.top]
    if top:
        print(f"\nTop {len(top)} offenders:")
        print(f"  {'DefInv':>6s}  {'RawInv':>6s}  {'Funcs':>5s}  File")
        for e in top:
            print(f"  {e.def_inversions:6d}  {e.raw_inversions:6d}  {e.sortable_funcs:5d}  {e.file}")
    return 0


def cmd_sort(args: argparse.Namespace) -> int:
    targets = _collect_targets(args.sort or [], args.dir or [], default_all=False)
    if not targets:
        sys.exit("specify --sort <files...> and/or --dir <subdir>")

    jobs = max(1, args.jobs)
    results: list[SortResult] = []
    t_start = time.monotonic()

    if jobs == 1 or len(targets) == 1:
        for i, p in enumerate(targets):
            results.append(
                sort_one_file(
                    p,
                    check=args.check,
                    dry_run=args.dry_run,
                    do_format=not args.no_format,
                    trial_id=i,
                )
            )
    else:
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            futs = [
                pool.submit(
                    sort_one_file,
                    p,
                    check=args.check,
                    dry_run=args.dry_run,
                    do_format=not args.no_format,
                    trial_id=i,
                )
                for i, p in enumerate(targets)
            ]
            results.extend(fut.result() for fut in concurrent.futures.as_completed(futs))

    results.sort(key=lambda r: r.file)
    attempted = [r for r in results if r.status != "already_sorted"]
    passed = [r for r in results if r.status in ("sorted", "dry_ok")]
    reverted = [r for r in results if r.status == "reverted"]
    errors = [r for r in results if r.status in ("parse_error", "verify_error")]
    already = [r for r in results if r.status == "already_sorted"]

    inv_eliminated = sum(r.def_inversions_before - r.def_inversions_after for r in passed)
    inv_attempted = sum(r.def_inversions_before for r in attempted)
    pass_rate = (100.0 * len(passed) / len(attempted)) if attempted else 100.0

    if args.json:
        payload = {
            "dry_run": args.dry_run,
            "checked": args.check,
            "total_files": len(results),
            "already_sorted": len(already),
            "attempted": len(attempted),
            "passed": len(passed),
            "reverted": len(reverted),
            "errors": len(errors),
            "pass_rate_pct": round(pass_rate, 2),
            "inversions_attempted": inv_attempted,
            "inversions_eliminated": inv_eliminated,
            "elapsed_s": round(time.monotonic() - t_start, 2),
            "results": [dataclasses.asdict(r) for r in attempted],
        }
        print(json.dumps(payload, indent=2))
        return 0 if not errors else 1

    mode = "DRY-RUN" if args.dry_run else "SORT"
    for r in attempted:
        tag = {
            "sorted": "OK      ",
            "dry_ok": "DRY-OK  ",
            "reverted": "REVERTED",
            "parse_error": "PARSEERR",
            "verify_error": "VERIFYER",
        }[r.status]
        extra = f"  {r.reason}" if r.reason else ""
        if args.verbose or r.status not in ("sorted", "dry_ok"):
            print(
                f"[{tag}] {r.file} ({r.def_inversions_before}->{r.def_inversions_after} inv, "
                f"{r.elapsed_s:.1f}s){extra}"
            )
        else:
            print(
                f"[{tag}] {r.file} ({r.def_inversions_before}->{r.def_inversions_after} inv, "
                f"{r.elapsed_s:.1f}s)"
            )

    print(
        f"\n{mode} summary ({time.monotonic() - t_start:.1f}s): "
        f"{len(results)} scanned, {len(already)} already sorted, {len(attempted)} inverted"
    )
    if attempted:
        print(
            f"  Passed: {len(passed)}/{len(attempted)} ({pass_rate:.1f}%), "
            f"Reverted: {len(reverted)}, Errors: {len(errors)}"
        )
        print(f"  Definition inversions eliminated: {inv_eliminated}/{inv_attempted}")
    return 0 if not errors else 1


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument(
        "--audit",
        action="store_true",
        help="Scan src/ (or --dir / --sort targets) and report function-order inversions",
    )
    ap.add_argument(
        "--sort",
        nargs="+",
        metavar="FILE",
        help="Specific .cpp file(s) to sort",
    )
    ap.add_argument(
        "--dir",
        action="append",
        metavar="SUBDIR",
        help="Subdirectory under repo (e.g. src/Audio); may be given multiple times",
    )
    ap.add_argument(
        "--check",
        action="store_true",
        help="Verify each rewritten file with tools/daocheck.py (auto-revert on failure)",
    )
    ap.add_argument(
        "--dry-run",
        action="store_true",
        help="Do not modify files on disk; test via sibling temp files and report pass rate",
    )
    ap.add_argument(
        "--jobs",
        type=int,
        default=min(8, os.cpu_count() or 4),
        help="Parallel worker count (default: %(default)s)",
    )
    ap.add_argument(
        "--no-format",
        action="store_true",
        help="Skip clang-format --style=file",
    )
    ap.add_argument(
        "--top",
        type=int,
        default=20,
        help="Number of top offenders to print in --audit (default: %(default)s)",
    )
    ap.add_argument("--json", action="store_true", help="Emit JSON summary")
    ap.add_argument("-v", "--verbose", action="store_true", help="Verbose per-file output")
    args = ap.parse_args(argv)

    if args.audit:
        return cmd_audit(args)
    if args.sort or args.dir:
        return cmd_sort(args)
    ap.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
