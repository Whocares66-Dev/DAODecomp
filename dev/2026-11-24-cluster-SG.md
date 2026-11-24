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

Master merged: 252f05e3d, exported and checked by its own tools. The reach is 915 units: every unit reaching a
changed header (including gfx/GRefCount.h and gfx/GTypes.h), plus every changed source.

- **Master:** 1804 functions MATCH. Four of them are the GStandardBlockAllocator functions, which now match in
  GStandardAllocator_sys_unit.cpp.
- **Branch:** 1801 functions MATCH. Counting the 4 that moved, 10 functions are lost and none gained.
- **Stand-ins:** 0 added. About 255 private class copies and 5 renaming defines are removed.

Fixed since the first report (10 of 21):

- **3 prototype-registration units:** the held pointer is now plain, and the lookup holds a real pointer.
- **GFxASMouseListener (2) and the 2 GFxMeshSet users:** SDK include, and a global placement new.
- **GFxFontResource's destructor:** the GPtr member now releases the font.
- **0x0090BC40:** retyped to GFxResource.
- **0x00953A30:** its release object is now based on GRefCountBaseImpl.
- **0x009C79E0 and 0x009A8470:** a cast for `InitNewRefCountMem`.

0x009A20C0 now matches. Its two allocations are the SDK's plain `new` (class operator new, which writes the keys), and the unit carries the SDK flags without /EHsc.

Still lost (10 functions, 9 units). None of these is proven impossible yet:

| Unit | What is left |
|---|---|
| GFxFontResource constructors 0x00960270 and 0x00960330 | The original stores the derived vftable and pFont=0 before reading the argument. On the real GPtr both stores sink below the argument test, so the code is the same length but scheduled differently. The private GPtr's volatile store held them in place. The SDK form of this constructor is not found yet. |
| GUI 0x00517C50 and 0x0051A5D0 | GPtr temporaries over GFxMovieView and GImageInfoBase need the complete types. Those come from the SDK player headers, which conflict with the root GFxState.h and GFxResource.h until those move. |
| 0x0095B200 | GPtr over a private pair type that has no Release. |
| 0x00981B70 | A private RetainedSlot with `Set`. |
| 0x009B8570 | A private two-argument GPtr constructor. |
| 0x00985B50 | GetImageDesc returns through a GPtr temporary (66 bytes in the exe; the plain form is 19). |
| 0x0098BC90 | 10 bytes short. |
| 0x009256D0 | A jump label is off by 2. |

Tools used (in `scratch/sg/`, not committed): `sg.py` (survey, reach, parallel check), `fwd.py` (forwarders),
`strip.py` (removes private copies), `ren.py` with `rules*.py` (rewrites), `noeh.py`, `fnset.py` (function-level
comparison), `final_reach.py`.

## SG2 (2026-11-24): the lost functions

Six of the ten are fixed on the real SDK types:

| Function | Fix |
|---|---|
| 0x0095B200 | The movie root's "pair" is `GPtr<GFxCharacterHandle>`: RefCount at +0 (non-atomic, `<= 0` deletes), pCharacter at +4, two GASStrings at +8 and +0xC. 0x0097B320 is its out-of-line destructor: it releases the two string nodes, NamePath first. The sprite's id argument is the SDK's `GFxResourceId()` (InvalidId = 0x40000), and the resource AddRef is `GFxResource::AddRef`. SDK flags, no /EHsc. |
| 0x00981B70 | The private `Ref`/`RefOps` were `GRefCountBaseImpl` and its `GRefCountImpl` table: thiscall add and fastcall release with one argument in ecx are the SDK's GFASTCALL pAddRef/pRelease. `Node`'s old `unkC` is pWeakProxy. The RetainedSlot helpers are back on `.p`, which an earlier scripted rewrite had turned into GPtr calls. |
| 0x00985B50 | The SDK's conditional form `return set ? pImageDesc : GPtr<...>();` with the conversion to a raw pointer. It matches only without /EHsc, which also fixes the order of the temporary's flag store. |
| 0x0098BC90 | The file's `GFxTextParagraphFormat::Release()` (an out-of-line guess) hid the inherited inline `GRefCountBaseImpl::Release`. The three calls now name the inherited one. |
| 0x009256D0 | FontResource is a GFxResource, so the call is `r->AddRef()`: `GFxResource::AddRef` 0x00419120. |
| 0x009B8570 | `Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_Array))`. The environment's inline GetPrototype returns `GASGlobalContext::GetPrototype(type)`, which is out of line in the game at 0x00939640: by value, with a hidden result pointer and the NRVO flag in bl. That form is now declared in GASGlobalContext.h. Inlined, the caller reads the temporary from its frame slot, as the exe does; called directly, it reads it through eax. It needs the SDK flags: with /EHsc the wrapper is not inlined. |

Still lost (4), each with its exe evidence:

- **GFxFontResource constructors 0x00960270 and 0x00960330.** The exe stores GFxResource's pLib=0, the GFxFontResource vftable and pFont=0 (+8, +0, +0xC) before it loads the first argument (0x00960270+0x17..0x20). With the real `GPtr` default constructor, and with the root GFxResource.h base, all three sink below the argument test: the same instructions, in a different order. These were tried:
  - the SDK-shaped body: pBinding in the init list, then `pFont = pfont` through GPtr::operator=, then pTGData;
  - without /EHsc;
  - a volatile null store;
  - dropping the body's volatile store.

  All were the same or worse. The likely cause is the root GFxResource.h base constructor, which is not the SDK's (its count store and weak-library store differ), so these wait for GFxResource.h to move.
- **GUI 0x00517C50 and 0x0051A5D0.** They need the complete GFxMovieView and GImageInfoBase from the SDK player headers. Those conflict with the root GFxResource.h (reach 153 units, included by 17 headers) and GFxState.h (reach 56, 14 headers). Moving those two is the next SG step, too large for this round.

### SG2: the units the first measurement missed

SG's reach script did not resolve `#include "../../include/X.h"`, so 8 SDK units that include their headers that way were never measured. Against master 66c023b3d, 30 more functions in them had stopped compiling. They are fixed on the real types:

| Unit | Fix |
|---|---|
| GAllocator.cpp | The real `AllocAligned` and `FreeAligned`. The default allocator instance `static GStandardAllocator` at 0x00C1D430 (its GLock is at +0x550) is now declared. Its atexit destructor 0x00AD52E0 and GAllocator's scalar deleting destructor 0x00419160 come out of that declaration and are annotated by name, so no hand-written member is needed. SDK flags. Both belong to the GMemory unit (0x00419160..0x00419240) when it is restored. |
| GFile.cpp | `SetRefCountMode(GFC_REFCOUNT_THREADSAFE)`. |
| GFxFontManager.cpp, GFxFontCacheManager.cpp, GFxTextDocView.cpp | Their private GMemory and placement-new copies are removed. GFxFontCacheManager matches only without /EHsc: the old `throw()` declarations had stood in for that. |
| GFxResource.cpp | `::new`, because the class operator new hides the global one. |
| GFxRenderConfig.cpp, GImageInfo.cpp | The real `AddRef` and `Release`, and `RefCount`. |
| GetMovieDef 0x005146E0, ScaleformManager constructor 0x00517790 | Objects created at count 1 go into the owning `GPtr(C&)`, the SDK's `*new X` / `*loader.CreateMovie(...)`, where the private GPtr had taken the pointer without an AddRef. The movie definition's AddRef is `GFxResource::AddRef`. GetMovieDef is back to master's score: 4, with 0 bytes different. |

Measurement: one pass over the whole reach, 620 units. That is every unit reaching a changed header (including gfx/GTypes.h and gfx/GRefCount.h), plus every changed source. Each was checked in this tree and in an export of master 66c023b3d.

| | MATCH | No-compile |
|---|---|---|
| Master | 1319 of 1323 | 0 |
| Branch | 1315 of 1321 | 2 |

The four GStandardBlockAllocator functions are counted in GStandardAllocator_sys_unit.cpp. **Lost: 4. Worse: 1. Gained: 0.**

What is left:

- **GFxFontResource constructors 0x00960270 and 0x00960330 (scores 19 and 16).** They have the same instructions as the exe; the evidence is above. They wait for GFxResource.h.
- **GUI 0x00517C50 and 0x0051A5D0 (no longer compile).** They wait for GFxResource.h (153 units) and GFxState.h (56).
- **ScaleformManager constructor 0x00517790 (score 16 on master with 0 bytes different; now 903).**
  - In the exe each registration's std::wstring has its own stack slot, so the frame is 0xA4. VC8 now shares one slot between them, so the frame is 0x34. The code is otherwise the same.
  - Master's frame came from its private `GPtr` with a `T* volatile` member: volatile locals keep VC8 from sharing slots.
  - Writing the registrations as plain blocks gives the same result.
  - What in the original kept the slots apart is not found.

## SG3 (2026-11-24): the root GFxResource.h / GFxState.h move, sized; three of the five

Branch `worktree-agent-adfa5dcc3d5de3984`: SG2's branch with master e0aa39c4e merged in.

**Fixed:**
- **GuiMovie::BindRenderTargetImage 0x0051A5D0** compiles again and matches. Its TextureReference helper (already on
  master) now decrements GTexture's real `RefCount`.
- **GFxFontResource constructors 0x00960270 / 0x00960330:** from 19/16 to 16/16. The first constructor's
  `Font* volatile` parameter (as on master) is back, so pLib's store is early again. Still lost; see below.

**The move itself, sized and not done.**

Trial: root GFxResource.h forwarded to gfx/GFxResource.h, and private SDK-class copies stripped from its includers
by script. It is kept on branch `sg3-trial-gfxresource-flip` (d7e96090a), not for merge. Over the two headers' reach
(169 units, 208 functions), **62 functions were lost** after the mechanical pass. They are the bodies of the SDK's
resource units (GFxResource, GFxResourceLib, GFxResourceWeakLib, GFxImageResource, GFxLoader, ~30 FUN_009xxxxx
units), written against private layouts:
- the old slot names vf08/vfunction2 for GetResourceTypeCode/GetKey;
- the private RefCount and pLib written directly;
- hand-rolled hash sets standing in for the SDK's GTL hash templates.

Moving the header means re-decompiling those units on the real classes: a cluster of its own, not a header switch.

**The loader layer cannot simply forward to include/gfx.** The exe's `GFxLoader::GFxLoader` 0x0090C7A0 ends
`ret 0xC`. The copy constructor 0x00517C50 passes three `GPtr` references (file opener, zlib support, jpeg support:
0x00517D55..0x00517D6C). include/gfx/GFxLoader.h declares `GFxLoader(GFxFileOpener*, UByte)` and has no
GFxZlibSupport/GFxJpegSupport classes at all. So include/gfx is a different SDK version from the game's for the
loader layer. Root GFxState.h and the GFxLoader.h family must be settled from the exe; forwarding them to
gfx/GFxLoader.h would be wrong.

**Still left (measured over the whole reach, 620 units, against master e0aa39c4e's own results):**

| | MATCH | No-compile |
|---|---|---|
| Master | 1319 of 1323 | 0 |
| Branch | 1316 of 1322 | 1 |

Lost 3, worse 1, gained 0. Stand-ins added: 0.

- **ScaleformManager copy constructor 0x00517C50: does not compile.**
  - Its by-value `GPtr<GFxMovieView>()` argument to GuiMovieViewCache (exe: `push ecx; mov [esp],0` at 0x00517DCB)
    needs a complete GFxMovieView for the temporary's destructor.
  - The only real declaration is gfx/GFxPlayer.h. It includes gfx/GFxLoader.h, which conflicts with root GFxState.h
    and with this unit's GFxFileOpener/GFxZlibSupport/GFxJpegSupport, and has the wrong GFxLoader (above).
  - Ten other GUI units carry their own private GFxMovieView; this one used master's private GPtr instead.
  - Blocked by settling the loader/player layer from the exe.
- **GFxFontResource constructors 0x00960270 / 0x00960330 (16/16, same length).**
  - The exe stores the derived vftable and pFont=0 (+0, +0xC) before it loads the font argument
    (0x0096028A, 0x00960290).
  - On the real `GPtr`, whose default constructor stores a plain 0, both sink below the argument test.
  - Master kept them in place only with its private GPtr's volatile zero store.
  - A volatile zero store of pFont in the body is worse (112/173): a double store.
- **ScaleformManager constructor 0x00517790 (name-only on master, now 903; 989 bytes against 1109).** Two shapes are
  in play:
  - The exe destroys the three loader-argument GPtrs with three separate `pRelease` sequences and EH states 8, 9 and
    10 (0x005178C1..0x0051790D). VC8 now tail-merges two of them and drops state 9. Master kept them apart only
    through its private GPtr's `T* volatile`.
  - The four registration names are ECString temporaries (`ECString(const wchar_t*)` 0x004C2480), each in its own
    slot: +0x2C, +0x68, +0x48, +0x84. The unit's fake std::wstring helpers share one slot. Passing the names as
    temporaries through `const std::wstring&` helpers did not change the size.
  - The real fix is the unit on the real ECString and the real ScaleformManager header: an engine-unit rewrite, not
    a Scaleform one.

## SL (2026-11-24): the loader/player layer from the exe; the copy constructor fixed

Branch `worktree-agent-a8670a6196084293a`: SG3's branch (bd8fa938d) with master 607bb715e.

**Version gap: include/gfx against the exe** (RTTI type descriptors, complete object locators and vftables; ret sizes):

| Class | Exe | include/gfx | Same version? |
|---|---|---|---|
| GFxState | vftable 0x00AF5318, 1 slot (destructor); ctor 0x00510E10 `ret 4` (state type) | GFxState(StateType), virtual dtor | Layout yes. The StateType list is longer in the game (zlib support state = 0x1D; the SDK copy ends at IMEManager = 26) |
| GFxSharedState | 0x00B47F50, 5 slots: GetSharedImpl (returns 0), dtor, SetState 0x0090C2C0, GetStateAddRef 0x0090C2E0, GetStatesAddRef 0x0090C300; GFxFileConstants at +4 | same 5 virtuals | Yes |
| GFxLoader | 0x00B47F68, 6 slots (adds CheckTagLoader 0x0090C440); ctor 0x0090C7A0 `ret 0xC`, three GPtr references (file opener, zlib, jpeg) | `GFxLoader(GFxFileOpener*, UByte)` (`ret 8`) | **No**: constructor differs |
| GFxFileOpener | 0x00AF54E0, 4 slots: dtor, OpenFile 0x0090CF40, GetFileModifyTime 0x0090CF80, a third virtual 0x0090CFC0 (OpenFileEx with a log); base GFxFileOpenerBase (state 10) | 3 virtual slots (OpenFileEx not virtual), no GFxFileOpenerBase | **No** |
| GFxZlibSupport / GFxZlibSupportBase | 0x00AF5348, 3 slots; state 0x1D | absent | **No** (newer) |
| GFxJpegSupport / GFxJpegSupportBase | 0x00AF532C, 6 slots | absent | **No** (newer) |
| GFxResource | 0x00B481D4, 3 slots: dtor, GetKey 0x00910080, GetResourceTypeCode (returns 0); GNewOverrideBase at +4; size 12 | same 3 virtuals, RefCount + pLib | Yes |
| GFxFontResource | 0x00B4CD98, 3 slots; ctors 0x00960270 / 0x00960330 `ret 8`; fields +0xC pFont, +0x10 pTGData, +0x14 pBinding, +0x18 FontKey (8), +0x20 flag, +0x24 handler union, +0x28/+0x2A tops | (GFxFont*, GFxResourceBinding*) / (GFxFont*, const GFxResourceKey&); same fields | Yes |
| GFxMovieView / GFxMovie | no own RTTI; GFxMovieRoot: GFxMovieView@0, GFxMovie@0 (GRefCountBase<GFxMovie>), GFxSharedState@16, GFxActionPriority; main vftable 0x00B4CA6C, 52 slots | GFxMovieView : GFxMovie, GFxSharedState | Bases yes; slot lists not compared |
| GFxMovieDef | GFxMovieDefImpl: GFxMovieDef@0 : GFxResource, GFxSharedState@12; vftable 0x00B48FEC, 22 slots | GFxMovieDef : GFxResource, GFxSharedState | Bases yes; slot lists not compared |
| GFxLoaderImpl | GRefCountBase<GFxLoaderImpl>, GFxSharedState@16, GFxLogBase@24 | not in include/gfx | (project root header only) |

So the foundation and resource classes agree with include/gfx, but the loader layer (GFxLoader's constructor,
GFxFileOpener's slots, the zlib and jpeg support classes, the longer StateType list) is a newer SDK version than
include/gfx. That layer is settled from the exe in root headers, never by forwarding to include/gfx:

- **New `include/GFxSharedState.h`:** the game's GFxSharedState (5 slots, names as above). The state type is an int
  until root GFxState.h declares the game's StateType. Root GFxLoader.h, GFxLoaderImpl.h, GFxFontManagerStates.h and
  GFxSharedStateImpl.h still carry their own copies with placeholder slot names; moving them is the next step.
- **New `include/GFxMovieView.h`:** GFxMovie (GRefCountBase<GFxMovie>) and GFxMovieView (GFxMovie, GFxSharedState at
  +16), from GFxMovieRoot's RTTI. No slots declared yet (the 52-slot table belongs to GFxMovieRoot).

**Fixed: ScaleformManager copy constructor 0x00517C50**, no-compile → MATCH. It includes GFxMovieView.h for the
`GPtr<GFxMovieView>()` temporary, and takes ownership of the three new states the SDK way, `*new GFxFileOpener`
(the `GPtr(C&)` constructor: no AddRef, as the exe). `#undef GetClassInfo/RegisterClass` after windows.h (through
root GFxResource.h), as other units do.

**Still left (exe evidence):**
- **GFxFontResource constructors 0x00960270 / 0x00960330 (16/16).** The real GPtr<GFxFont> at +0xC is right (the SDK
  layout matches the exe), but the store order is not: the exe stores the derived vftable and pFont=0 before it loads
  the font argument (0x0096028A, 0x00960290), and it stores pTGData=0 (+0x10) after the load. Tried: a non-volatile
  parameter (19), non-volatile pTGData store (26), member-init form (26). The unit is still on root GFxResource.h's
  stand-in base (volatile pLib); with the real SDK GFxResource base the scheduling may follow, which waits for the
  root GFxResource.h move (SG3's trial: 62 SDK resource functions to re-decompile).
- **ScaleformManager constructor 0x00517790 (name-only on master; 903 here, 989 bytes against 1109).** The 0x70-byte
  frame difference is exactly four 28-byte string temporaries: the exe gives each registration name its own slot
  (+0x2C, +0x68, +0x48, +0x84); VC8 packs them into one. A volatile touch of each name (an experiment only, not
  committed) restores the separate slots (1121 bytes, score 393), so what is missing is whatever kept the original's
  temporaries unpackable. The unit is all private stand-ins (fake std::wstring/vector/set, private SmartData,
  GuiMovieDefCache, GuiCommands...); the fix is that unit rewritten on the real ECString, SmartData and a real
  ScaleformManager header: an engine cluster of its own.

**Measured over the whole reach** (620 units: every unit reaching a changed header plus gfx/GTypes.h and
gfx/GRefCount.h, plus every changed source), each checked in this tree and in an export of master 607bb715e:

| | MATCH | No-compile |
|---|---|---|
| Master | 1319 of 1323 | 0 |
| Branch | 1317 of 1323 | 0 |

Lost 2 (the two GFxFontResource constructors), worse 1 (0x00517790), no-compile 0, gained 0. Stand-ins added: 0
(the two new headers are real declarations from the exe).

**SL follow-up (coordinator's gate):** `src/GUI/ScaleformMemoryAllocator.cpp` stopped compiling (C2259: abstract,
`GAllocator::Realloc` pure). No version gap: the game's GAllocator vftable 0x00AE096C has the SDK's 7 slots (dtor,
Alloc, Free, Realloc pure, GetStats returning 0, AllocAligned 0x0041A9E0, FreeAligned 0x0041AA30).
GUI::ScaleformMemoryAllocator's 0x00AF5360 overrides slot 3 with 0x008192C0 (one body with
Physics::PhysicsAllocator::realloc) and slot 6 with 0x00510F00 (folded with its Free). Its header still used the old
root placeholder name `realloc`; it now declares `Realloc`. Its 3 functions match as on master. My reach missed the
unit because the measurement resolved `#include "../GAllocator.h"` neither as a path relative to the including
header nor by its basename (root GAllocator.h and gfx/GAllocator.h share it); the script now normalizes relative
paths. Re-measured against master 2c47c23bf: 625 units, master 1326 of 1330, branch 1324 of 1330; lost 2 (the
GFxFontResource constructors), worse 1 (0x00517790), no-compile 0, stand-ins added 0.
