# For header consolidation

Matched files whose declarations should change when classes move into shared headers. The bytes are already right;
these are about the source telling the truth.

- Stand-in types that are SDK types (addr-lib-agent, 2026-11-19, from PhysX 2.8.1's headers and the engine's calls):
  - 0x0081C970: `ActorRef*` is an `NxActor*`.
  - 0x0081C770, 0x0081C790: `Shape*` is an `NxShape*`.
  - 0x00837D60: `IPhysicsControllerShape*` is an `NxCapsuleController*`.
- Return types: `CClientExoApp::GetObjectById`, `GetCreatureById`, `GetItemById` return `CCObject*`, `CCCreature*`
  and `CCItem*`; matched files declaring them as returning `int` compile to the same bytes but should use the classes.
- `std::wstring`: 40 different stand-ins before the LocString prototype (include/StdWString.h); files using the
  real `<string>` vs a stand-in need one choice (see the LocString prototype report in git history, 2026-11-19).
- `ScriptBackend` does not exist (addr-lib issue #16, 2026-11-19): its 104 functions belong to ScriptVariableTable, CCParty, CCCreatureStats and others, by what their callers put in ecx. 270 matched files mention it; the upstream sync sends back those whose names went stale, and the rest (a `ScriptBackend` stand-in struct used to make offsets line up) need the real classes when consolidated.

## The target is the original source files, not one file per class (the user, 2026-11-24)

"We need to restore the original source files, not necessarily one per class." No unit was compiled /GL
(dev/2026-11-24-gl-subset.md): every custom register convention and register reliance in the exe is a same-file
effect, made when caller and callee were in one translation unit. So consolidation is translation-unit
reconstruction, and it is also what matches the functions once set aside as `LTCG:` (`SAMEUNIT:` give-ups).
- Group by the original object file: the linker kept each object's functions contiguous and in source order, so
  contiguous address ranges (with the class and the file's statics/strings as cross-checks) give the grouping and
  the order. One original .cpp can hold several classes, or a class and free helpers (GRenderer_Cxform.cpp,
  SoundManager.cpp: AppendTableCellPath with GetStringByRowId, misfiled under CRules); a class can span files.
- Each function lives in exactly one file (one definition); inline members belong in the class header (the
  duplicate-definitions pass, dev/2026-11-24-duplicates.md, found most remaining duplicates are such members).
- Prerequisite per group: real headers for the classes involved (the header/class work), so the grouped file
  includes them instead of private copies.
- Inputs: tools/link/conventions.py and gl_evidence.py (pairs that must share a file), the SAMEUNIT notes,
  addr-lib's address ranges and names.

## Plan when consolidation resumes (user, 2026-11-19: decompile first, consolidate later unless needed)

Pilot (4 classes, 418 files, commit a4c15d74): tools/classhdr.py + tools/consolidate.py moved 265 files (63%) to shared
headers, all still matching. Its headers are flat (bases folded in) with 214 per-file DAOH_* switches: not the form to
scale. Do it in dependency order instead:
1. Leaf types first: SmartData::Attribute (987 files, 409 shapes), ECString, std::wstring, ClassInfo.
2. Base classes with real inheritance: CCObject.h, then CCPlaceable : CCObject.
3. Then leaf classes, mostly as plain headers.
Pause the pipeline while converting (its auto-commit sweeps half-converted files), and once a class has a header, tell
agents to #include it.
- Members that never read `this` should be `static` (addr-lib-agent, 2026-11-19: 680 non-virtual matched members, e.g. `EclipseGame::Get` = `mov eax,[global]; ret`). It writes them as static functions in Ghidra already. The full list (691 at 2026-11-19, with a readers_row_stands column) is DAOAddressLibrary build/for-decomp/members-that-never-read-this.tsv; regenerated from our proven-definitions.tsv.

## Adoption agents: after the decompilation queue is drained (the user, 2026-11-21: "alright on both")

tools/adopt.py replaces a matched file's stand-in of a verified class with `#include` of its header, guided by MSVC's
redefinition errors, and keeps the change only if the file still matches: 2,247 files adopted. The ~4,200 left need
code changes, not just removing a duplicate: placeholder virtuals (`vf18`) with signatures unlike the header's, other
stand-ins overriding the class's virtuals with other return types, code written against a stand-in standard type.
Plan: one GPT job per (file, class), Terra first then Sol, like the consolidation agent pass: "include this header,
fix the code so it compiles, keep the bytes" (the checker decides; the file is restored otherwise). Run it once the
decompilation queue is drained, since it competes for GPT quota. First, the header cleanup
(scratch/headers_std_brief.md, 2026-11-21: verified headers use the real <string>/<vector> where layouts fit).

## Order after the decompilation queue (the user, 2026-11-22: "after the queue, before the set-asides, consolidate as much as possible, then try to fix the set-asides that are close")

1. Queue empty: run `tools/consolidate_drive.py cycle` at once (not at the hourly mark), and again until a pass verifies
   no new class; its agent steps may use both machines' Codex capacity.
2. Then the close set-asides: functions in build/triage/ whose best attempt is within a small score (start at <= 50),
   not LTCG or compiler-generated: one deep retry each (Sol, xhigh, 40 checks) with the gathered notes of all earlier
   attempts and the verified headers of their classes. Then one more consolidation pass (a fixed set-aside can make
   its class complete).
3. Classes with a set-aside function stay unconsolidated until it is fixed; LTCG and compiler-generated wait for the
   whole-program build.

Revised order (the user, 2026-11-22 ~01:15: "the consolidation pass should come first in whole, then the adoption"):
1. queue empty -> `work: classes` on both machines until a full pass verifies no new class;
2. only then `work: adopt` (one file per agent, its own file only), so every adoption job sees every verified header;
3. then the close set-asides (deep retry), then one more consolidation pass and its adoption.
Never run classes and adopt at the same time.

## Set-aside round: order by what it unlocks (the user, 2026-11-22 09:40)

"which functions correspond to classes that are very close to being done. So if we do those functions first, we can
consolidate and adopt those classes, which may help with the later ones."
Counted 09:40: 290 classes blocked by a single set-aside function, 89 by two (not LTCG/compiler-generated); 159 of them
have every blocker within score 50; 13 blockers already match (8 tool problems, 5 name problems).
Order: (1) no agents: recheck matching tool problems, send class-blocking name problems to addr-lib-agent first;
(2) deep retries: sole blockers, then two-blocker classes, then the other close ones, guided by
build/out/setaside-analysis.tsv's cause per function; (3) after each wave: consolidation pass, then adoption.
