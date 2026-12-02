# Fable long-tail wave (2026-12-01)

Continues `dev/2026-11-29-long-tail-handoff.md`. Branch `agy/long-tail`.

## Matched and integrated (18; each owning TU fully matches)

| Address | Function | TU | Key |
|---|---|---|---|
| 0x00A1BE80 | FxCompiledFaceGraph::FUN_00A1BE80 | src/ThirdParty_FaceFX/FxCompiledFaceGraph.cpp | `nodes.Length() + ~0u` index; plain inner `for` |
| 0x00A4D1F0 | Pathfinding::Pathfinder::RunLeg | src/AI/Pathfinder.cpp | second loop entry (labelled latch): no rotation/padding |
| 0x00505150 | Graphics::MaterialPass::ResolveParameters | src/Rendering/MaterialPass.cpp | `#pragma hdrstop`; no copy local; named locals vs temps |
| 0x00944C90 | GFxSwfPathData::PathsIterator::ReadNext | src/ThirdParty_Scaleform/GFxSwfPathData.cpp | stream pointer local for 3 reads; local count |
| 0x007703F0 | CameraControllerExplore::PlayerPan | src/Camera/CameraControllerExplore.cpp | const-ref temporary shares a slot across the EH region |
| 0x007EDC60 | CameraControllerBase::ReadInput | src/Camera/CameraControllerBase.cpp | nested ifs reorder a join block's predecessors (group mode) |
| 0x00666F10 | CVirtualMachineCommands::DescribeGameDefinedStructure | src/Scripting/CVirtualMachineCommands.cpp | checked accessor repeats its range test (deleted after colouring) |
| 0x005D0950 | EC::ChunkManager::ReadLightSubsets | src/World/ChunkManager.cpp | loop counter declared in the `for` |
| 0x00828400 | Physics::RaycastReportAll::onHit | src/Physics/PhysicsScene.cpp | case order BOX, CAPSULE, SPHERE (symbol indices) |
| 0x007FB570 | FilteredGroupedItemView::Refresh | src/GUI/FilteredGroupedItemView.cpp | one location variable; iterator declared in the `for` |
| 0x00809F50 | GUI::GUIPaperdoll::LoadHeadPresetFile | src/GUI/GUIPaperdoll.cpp | `_ReadWriteBarrier()` before loops 1/2; VectorUA4f tag ctor (0x00588A60 kept by including VertexElement.h first: free-list bucket = declaration number mod 64) |
| 0x0044A690, 0x00444430, 0x00446280, 0x00445900, 0x00445660, 0x0044CD90 | DirtySDK (6) | src/ThirdParty_DirtySDK/* | VC8 RTM compiler; SP1-era workarounds removed |
| 0x00A1E3D0 | AMDMultiGPU | src/ThirdParty_AMDMultiGPU/AMDMultiGPU.cpp | RTM; the library's 3 files merged into one TU |

Structure changes that came with them:
- `0x008220D0` moved from `Geometry::AngleToSphereEdgeDegrees` (GeometryQueries.cpp) to the `Physics::RaycastReportAll`
  member it is (both call sites load `ecx = this`); the turn helpers 0x00A4BAA0/0x00A4BB00/0x00A4C140 became
  `Pathfinder` members in Pathfinder.cpp; FindParameterRecord 0x00504660 moved into MaterialPass.cpp (old
  Graphics_MaterialPass_2.cpp removed); reader 0x00944A30 moved into GFxSwfPathData.cpp (GFxStreamContext.cpp removed).
- `FxArray<FxFaceGraphNode*>::Reserve/PushBack` definitions are now `inline __declspec(noinline)` (duplicate symbols
  in the whole-program link otherwise).

## Toolchain: VC8 RTM

DirtySDK and AMDMultiGPU are built with VC8 RTM `14.00.50727.42` (setup in `BUILD.md` §2.1a). `tools/daocheck.py`
honours a `// TOOLCHAIN: rtm` line; all 25 DirtySDK TUs carry it (255/255 match). Fesl is SP1: the exe has SP1-only
peepholes at 0x0041DD20, 0x0043E780, 0x0043E900, and no Fesl function matches only under RTM.

## Compiler rules decoded this wave (c2.dll 14.00.50727.762)

- **Commutative operand order** (x87 and integer): c2's canonicaliser (0x10b26860, comparator 0x10bb6490) sorts the
  operands by key `SU<<24 | count<<16 | hash16`. A named symbol's hash is index×32 mod 2048, a temp's is n mod 1024;
  `[pointer]` keeps only the pointer's index mod 8 (named) / mod 4 (temp); `[pointer+const]` has SU 1. Larger key
  first (gets the `fld`). Symbol indices are handed out in blocks of 32 per record kind from one per-function counter
  (0x10beef50); inline parameters/locals come off a LIFO free list. A struct member used as a scalar is its own
  "piece": early if accessed directly (or offset 0 through an inlined reference), late otherwise. This explains the
  "period 8/32" local-count sensitivity and why helper-vs-direct access flips operand orders.
- **Live-range splitting** (colouring 0x10b13460, regions 0x10b15d50, batch split 0x10b11b20, benefit<=0 0x10b0d690):
  pressure markers where live registers + candidate + temps + max(defs,uses) (call = 3 defs) >= 7 (6 with an ebp
  frame); per-candidate mode below 3 candidates or 100 blocks, else group mode, where a block joins the group of its
  first predecessor that leaves it a free register. The register pick adds a cost for registers that neighbours prefer
  (preferences come from copy and add/lea tuples, in blocks that hold a new piece).
- **Stack packing**: symbols sorted by size, then by IL reference count (taken before scheduling and tail merge); among
  equal counts the one reaching its final count first goes first; buckets joined newest-first; density sort is a
  Lomuto quicksort with a middle pivot. A named address-taken local after an EH region never shares a slot with
  earlier ones; a compiler temporary can.
- Code that is deleted after colouring (a repeated range test, a duplicated latch) still counts in priorities and
  reference counts.

## Still open (11 in scope)

Engine: SpawnSplat 0x005405E0 (16), BuildConstantRanges 0x00504F10 (138, volatile), ChooseFor 0x00463E40 (147),
ReadCifAreaLists 0x006048B0 (250), ApplyPose 0x0084F550 (13), ApplyMorph 0x0057D940 (1248).
Middleware: Fesl 0x00440390 (2), Fesl 0x00420510 (289), Scaleform Execute 0x0093DF70 (4; byte-exact with dead
locals), Scaleform FindOrCreateHandle 0x0099F520 (1395). Per-function forensics are in `scratch/<ADDR>/notes.md`.

User decision: after a genuine attempt, a byte-exact "hack" match is acceptable when every hack line carries
`// HACK(0x<ADDR>): <why>` and a row is added to `dev/hack-matches.tsv`, so they can be revisited after consolidation.

## Address-library proposals

Written to `C:\project\DAOAddressLibrary\dev\from-daodecomp-2026-12-01-pending-names.md` (exe-verified):
0x008220D0 and 0x00A4BAA0/0x00A4C140 as class members; 0x00944C90 (row 28140)
`GFxSwfPathData::PathsIterator::ReadNext`.
