# Duplicate definitions across translation units (2026-11-24)

The final build is a plain link (no unit was compiled /GL: dev/2026-11-24-gl-subset.md), so every external name
must be defined once. This note counts the names defined in more than one plain object, removes the duplicates
that can go without changing any function's code, and records why the rest can't.

## Method

- Objects: `tools/link/build_objs.py --set plain` on master 04cd730dd (17,863 of 17,867 units).
- `scratch/dups/dups.py`: a name collides when an object defines it strong (a non-COMDAT section, or a COMDAT with
  selection NODUPLICATES, an out-of-line function under /Gy) and any other object defines it too. Code and data.
  This counts by real name, as the final link sees them (the measuring link renames annotated functions by address,
  so its LNK4006 count is a different measure).
- Classes:
  - a: an annotated (decompiled) definition exists, plus copies;
  - b: no annotation, defined strong in several files;
  - c: strong in one file, inline (shared) in others;
  - d: other (none found).
- Fixes were applied only outside the files the running forks own (build/out/busy-now.json, wss-free.json), and each
  touched file was checked before and after (`scratch/dups/check.py`); any file with a function worse was reverted.

## Numbers

| | Colliding names | a | of which a: same name annotated at several addresses | b | c |
|---|---:|---:|---:|---:|---:|
| before | 813 | 689 | 164 | 95 | 29 |
| after | 737 | 677 | 164 | 31 | 29 |

- The plain measuring link (`tools/link/measure_link.py plain`), which renames annotated functions by address:
  - on master c6607f44e (dev/2026-11-23-ltcg-link.md): 382 duplicate symbols, LNK4006 ×538, 23,002 identical;
  - after this branch: 312 duplicate symbols, LNK4006 ×385, 23,007 of 23,022 identical, the link still exiting 0.
- Data: 106 files no longer define data another file defines: out-of-class static members (`s_classInfo`,
  `s_allocatedBytes`, ...) deleted where the class declares them, globals made `extern`, and the checker harness's
  unnamed-struct objects (`} instance;`, `} feslObject;`) made `static`. Every function in them checks as before.
  - Four files kept their definitions:
    - `CreatureProperties::s_def` is `const`-initialised and folded into the code (three files);
    - `CCArea::GetClassInfo` binds a stand-in name.
- Code: 14 files declare a function another file defines (a copy of an annotated function, or a helper defined in
  several files); every function in them compiles to the same bytes.

## Why most code duplicates stay (the finding)

Removing the non-owner copy was tried in 188 files. In 173 a function got worse.

| What changed in the caller | Functions |
|---|---:|
| Its size changed: the callee was inlined into it, as in the exe | 139 |
| Same size, scheduling or registers differ: the same-unit effect of the gl-subset note | 28 |

So these copies are not stand-ins to delete. The original had the callee's body visible to the caller: an `inline`
function of a shared class header (inlined into callers, and also emitted out of line where it wasn't inlined, at the
address our "owner" file annotates), or a same-unit partner. The real fix is the class phase:
- define such members inline in the class's real header;
- treat the annotated out-of-line copy as a COMDAT copy of an inline member, emitted by whichever unit doesn't
  inline it (like `Vector4f::operator=` 0x00461FA0 in group 0);
- for the 28 scheduling cases, regroup by SAMEUNIT.

## What's left, by cause

1. **Inline members defined as out-of-line copies in several files** (class a, most of the 677): class-phase headers.
2. **The same symbol annotated at several addresses** (164 names, e.g. `SmartData::Attribute<int,...>::Attribute`
   at 9 addresses): different exe functions that our source gives one C++ name. The template arguments, or the
   overloads, are wrong or incomplete. Each address needs its true signature (SmartData attribute templates above
   all).
3. **c (29): a member strong in its class file, inline in private copies elsewhere**
   (ECString constructors in ECString.cpp, ADMultiPassAffinity, FreeLODMemoryTask, GDelegatedFile, GFxFont, ...):
   the private copies go with the class phase. ECString.h is frozen this round.
4. **In busy files:** 110 non-owner definitions sit in files the running forks own; not touched.
5. **Skipped by the locator:** 19 code definitions it couldn't find uniquely (15 not found, 4 ambiguous), and
   three data definitions (`GetClassInfo::s_guard` statics written as nested-struct members).
6. **Scaleform `_unit.cpp` ports:** these port whole source files, and GStandardAllocator_sys_unit.cpp defines
   functions other files annotate. Which copy is right is the Scaleform owner's question; left as is.

Scripts: scratch/dups/ (dups.py, fixdata.py, fixcode.py, check.py, revert_worse.py, reverted_kinds.py).
Outputs: build/link/dups-{before,after}.json, code-{before,after}.jsonl, revert.json.
