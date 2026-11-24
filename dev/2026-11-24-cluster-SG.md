# Cluster SG: root headers that redefine Scaleform SDK classes (2026-11-24)

Branch `worktree-agent-ae4b0f73afc8c49dd`, off master f936acbc2.

## Survey

119 root-level `G*.h` / `EclipseGFx*.h` headers. 38 define only classes that `include/gfx/` also defines; the rest
mix SDK classes with engine-only or stand-in helpers. The full survey is in `scratch/sg/survey.json` (not committed;
`python scratch/sg/sg.py survey` rebuilds it).

**Order.** The narrow headers cannot go first. Every gfx header includes `gfx/GRefCount.h` and `gfx/GMemory.h`.
Any unit that still sees the root `GRefCountBaseImpl.h` or `GMemory.h` copies fails with class redefinitions.
So the foundation moves first, together, and the narrow headers follow it.

## Moved (now forward to include/gfx/)

GTypes.h, GMemory.h, GNewOverrideBase.h, GAllocator.h, GRefCountImpl.h, GRefCountBaseImpl.h, GRefCountBase.h,
GStandardBlockAllocator.h.

The includers were moved unit-first, in scripted batches with one check of the whole reach after each batch:

- Removed about 255 private class, struct and namespace copies of GMemory, GPtr, GRefCountBase and
  GNewOverrideBase, from units and from 33 root headers.
- Removed 5 renaming `#define GMemory ...` / `#define GNewOverrideBase ...` lines.
- Rewrote the hand-expanded table calls `((Ops*)x->unk8)->release(x,0)` as `x->Release()`, and the add-reference
  calls as `x->AddRef()`.
- Rewrote the key writes as `InitNewRefCountMem`.
- Changed placement `new(p)` to `::new(p)`, because the class operator new hides the global one.
- Members now use their real names: `RefCount`, `pRefCountImpl`, `pWeakProxy`.
- Private GPtr uses now go through the real API: `GetRawRef`, `SetPtr`, the owning `operator=(C&)`, and default
  construction.
- `GRefCountBaseImpl.cpp` is rewritten on the real members.
- The GStandardBlockAllocator members are annotated in `GStandardAllocator_sys_unit.cpp`, where the SDK unit
  already had them. The duplicate `GStandardBlockAllocator.cpp` is removed.

## Kept, with reasons

- **GFile.h, GDelegatedFile.h, GSysFile.h:** tried and reverted. 27 per-function GBufferedFile and GDelegatedFile
  files use the private virtual and member names; they need the SDK GFile unit. GSysFile.cpp is on the real GPtr
  already, and all 7 of its functions match.
- **All other survey headers:** not started. They depend on the foundation landing first.
- **GImageInfoBaseImpl.h:** keeps its GTexture copy, retargeted at `RefCount`. The SDK GTexture has its own count
  (as GFxResource does); it moves with GRenderer.h.
- **GRefCountAlloc.h:** kept as a helper, now on `InitNewRefCountMem`. Its 3 users should become a real `new`.

## Findings

- **The Scaleform library was built without /EHsc.**
  - The SDK-faithful `GFxFontMap::GFxFontMap`, on the real headers, matches only without exception handling.
  - The engine-emitted out-of-line `GFxState::GFxState` (0x00510E10) has an unwind frame. So the engine units are
    /EHsc and the SDK units are not.
  - All 30 `*_unit.cpp` files match identically either way.
  - The private `throw()` declarations everywhere in the root copies were standing in for this.
  - 14 units now carry `// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR`. Each was measured to gain from it and lose
    nothing.
  - The `*_unit.cpp` FLAGS lines could drop /EHsc too. That is measured as harmless but has not been done.
- **0x00419120 is the thread-safe AddRef of the reference-count tables.** The tables are at 0xBF0DCC (normal),
  0xBF0DD4 (thread-safe) and 0xBF0DC4 (null). Its body is identical to `GFxResource::AddRef`, so they share one
  address.
  - The 90 direct callers are GFxResource (or GFxMovieDef) users. Those units now call `GFxResource::AddRef`.
  - The real `GRefCountBaseImpl::AddRef` is inline, through the table.
  - For addr-lib-agent: 0x00419120 is named `GRefCountBaseImpl::AddRef`, but it is `GFxResource::AddRef` folded
    with the thread-safe table's AddRef.
- **GImage.cpp mixed two units.** The copy constructors at 0x00407CD0 and 0x00407D90 are engine-emitted (/EHsc),
  and the rest is the SDK's GImage.cpp (no EH). They are split: `0x00407CD0_GImage_GImage.cpp` holds the copy
  constructors.

## Measurement (whole reach against master's own results)

- **Reach:** 604 units. That is every unit reaching a changed header (including `gfx/GRefCount.h` and
  `gfx/GTypes.h`), plus every changed source file.
- **Master f936acbc2 baseline:** 1275 functions MATCH.
- **This branch:** 1254 functions MATCH. 21 functions in 18 units are lost; nothing new matches.
- **Stand-ins:** 0 added. About 255 private class copies and 5 renaming defines are removed. The 3 edited macros
  existed before.

Still lost. In each case the unit's private GPtr or refcount helper semantics are not yet expressed with the real
types:

| Unit | What is left |
|---|---|
| GUI 0x00517C50, GUI 0x0051A5D0 | GPtr over incomplete GFxMovieView / GImageInfoBase; needs the SDK player headers, which come after GFxState.h |
| 0x0090BC40, 0x0095B200, 0x00953A30 | private GPtr / RefOps members |
| 0x00929F30, 0x009A8930, 0x009C49B0 | prototype registration: `GPtr held` released mid-function (the private GPtr had no destructor); needs scoping or the SDK `SetPrototype` form |
| 0x009256D0 | a jump label differs (it compiles) |
| 0x0094A830, 0x0094AA90 | GFxMeshSet users |
| 0x00981B70, 0x009B8570, 0x009A20C0 | GPtr `.object`/`Set`, and a placement new that is ambiguous with the debug operator new |
| 0x00985B50 | GetImageDesc returning through a GPtr temporary |
| 0x0098BC90 | 10 bytes short |
| GFxFontResource.cpp (3) | constructors 17 bytes longer: the SetFonts inline on the real GPtr |
| GFxASMouseListener.cpp (2) | not yet looked at |

Not mergeable until those 21 match. The foundation move is all or nothing: about 300 edited units depend on the
real member names, so a partial revert is not possible. The reverse operation is to drop the branch.

Tools used (in `scratch/sg/`, not committed): `sg.py` (survey, reach, parallel check), `fwd.py` (forwarders),
`strip.py` (removes private copies), `ren.py` with `rules*.py` (rewrites), `noeh.py`, `fnset.py` (function-level
comparison), `final_reach.py`.
