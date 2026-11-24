# 2026-11-24: planning-tool fixes (work graph, translation-unit map) and the LTCG name leniency measured

## 1. tools/workgraph.py: a scope-aware copy rule (tools/header_scopes.py)

The old rule matched class definitions by short name, so a nested `struct Entry` or `Node` counted as a copy of an
unrelated top-level `Entry.h`/`Node.h`, and Scaleform's own SDK headers counted as copies of our root headers that
redefine SDK classes. Its regex also missed one-line and `__declspec(align)` definitions.

New rule (`header_scopes.copies`): definitions are parsed with their namespaces and enclosing classes.
- A header owns the top-level classes named after its file; an SDK header (`gfx/`) owns every top-level class it
  defines and outranks a project header of the same name.
- A definition is a copy when another header owns the same qualified name, or (top-level only) the owner's short
  name with compatible namespaces: the same, or either one global. Nested types match only by exact qualified name.
  `Pathfinding::Block` is not a copy of `Gff4::Block`.
- `--legacy-copies` keeps the old rule for comparison; `--out=FILE` sets the output file.

Measured on master 3c374e431 (check-48ba7a79e.jsonl):

| | old rule | new rule |
|---|---:|---:|
| dirty headers | 581 | 620 |
| ready now | 503 | 489 |
| layers | 9 | 7 |

- Cleared (37): the 33 Scaleform SDK headers under `gfx/` (they are the real home: gfx/GRefCount.h, GFxLoader.h,
  GFxResource.h...), and 4 false positives: Messages/GFxValueDataStream.h (`Entry`), SafePointerNameMap.h (`Node`),
  Renderer/NodePositionDistanceLess.h (`Node`), Pathfinding/MapAbstraction.h (`Pathfinding::Block`).
- Became dirty (76): 71 root headers that redefine Scaleform SDK classes (EclipseGFx*.h, GAS*.h, GFx*.h: R2's
  finding that they should forward to the SDK header), and 5 real copies the old regex missed (spot-checked):
  EclipsePrivate/CContentRenderer.h (`Math::Vector4f`, a `__declspec(align)` copy), Graphics/TextureInternal.h
  (`D3DDriver::D3DStateCache`), GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h
  (`Graphics::MaterialObjectBuilderXML2`), GraphicsStructures/SpeedTreeInstance.h (`CInstancePhysicsNode`, one line;
  its own header is CInstancePhysicsNode.h), Renderer/FBIBindTarget.h (`RenderTarget`, one line).

## 2. tools/tu_map.py: runs of one member kind across classes

Several small classes' constructors (or `Update`, or destructors) side by side were split per class. Two rules,
both medium confidence (`why: member-kind run`):
- adjacent objects whose keyed functions are all one member kind (ctor, dtor, or one name) in one namespace, the
  next one small (<= RUN_SMALL = 6 keyed functions), merge;
- a run straddling objects' edges (the last two keyed functions of one object and the first two of the next share
  kind and namespace across different classes) merges the objects.

| | before (master 3c374e431) | after |
|---|---:|---:|
| engine objects proposed | 2,062 | 1,760 |
| confidence high / medium / low | 1,480 / 563 / 19 | 1,131 / 610 / 19 |
| ready (not yet one file, >1 function) | 5 | 6 |
| already one file | 527 | 523 |

(Both with the old work graph; with the new one the ready count is the same 6 and 'dirty header' blocks 972.)
- The restoration forks' examples: the GUI message constructor run 0x006058C0..0x00605C40 is one object (9
  functions); the cutscene actions' constructor run 0x007DA670..0x007DAD20 is one (11); the Update run joins
  0x007D32F0..0x007D3A10 (16); `ActionSound::Update` stays in the object before it, since only one keyed function
  of the run sits on that side.
- Not a member-kind case, unchanged: the physics trigger run 0x00838CD0..0x00838EB0 is still split at 0x00838E60
  (a gap function). It needs a different rule (a neutral one-function gap between two same-namespace objects).
- 61 objects are formed by member-kind runs, 48 of them in the global namespace (message classes'
  constructors/GetName/Clone side by side: plausible, since message classes are declared and registered in groups,
  but hand-check before restoring); one large run, 0x00572C40..0x00576060 (91 functions, GraphicsStructures tasks),
  also deserves a hand check.
- New ready list: ErrorResultMessage + SetForwardingIdMessage (0x006191A0, 4 fn), the four book messages
  (0x00716A50, 4 fn), AddInDetailsMessage + AddInStatusMessage (0x007228A0, 4 fn), CInstancePhysicsNode (0x0052D5E0,
  3 fn), LockerUploadRequest + LockerDownloadRequest (0x004911E0, 2 fn), Multithreading (0x004E6160, 2 fn).
- The map is in build/tu/map.json (ignored).

## 3. The checker's old LTCG name leniency, measured (no change made)

`daodb.names_agree` accepts a reference when the library gives the callee a `__thiscall` signature, the last name
component agrees, and our name has more components than the library's ("a free function the library knows takes its
first argument in ecx, LTCG's own convention"). No unit was compiled /GL, so the stated premise is gone.

Method: the full check's `learned` symbol->address pairs for every matched function (check-48ba7a79e.jsonl),
compared between the real `names_agree` and a copy with that clause removed (scratch/leniency_offline.py).

**65 matched functions rely on it, through 50 callees.** Without the clause they would fail on a name only (the
bytes are identical either way). By cause:

| cause | callees | callers | who fixes |
|---|---:|---:|---|
| our callee class is a stand-in: base-class stand-ins (`Messages::MessageObserver`/`MessageReceiver`, `SmartData::SmartObject`) for the real class's own Clone/RegisterClass/RegisterMessageHandlers/GetClassInfo/OnNotify; private container stand-ins (`ECDynArray<>::_Tidy` for `std::vector<X>::_Tidy`, `Array::Inner`, `runtime_vector<>`, `Physics::vector<>`); demangling junk (`SmartData::Attribute<>::SmartData::?IIAttribute::`) | 35 | 50 | our side: the class phase (the call should name the real class) |
| STL spelling: the library writes `std::_Tree_const_iterator<?>::_Inc/_Dec`, VC8 nests it as `std::_Tree<>::const_iterator` | 5 | 28 | addr-lib (VC8's spelling), or a names_agree equivalence |
| library free/namespace function, ours a member: the callers load ecx, so the library's __thiscall signature is right and the name needs its class | 7 | 11 | addr-lib, after an exe check of each caller (as with IsFartherThan2D) |
| library pseudo-container name (`Map<unsigned int,?>::TryFind/Find/ValueOrDefault`), ours `std::map<>` members | 3 | 3 | addr-lib (the true container) |

The 7 for addr-lib (each needs the IsFartherThan2D-style check that the callers set ecx to an object of the class):
- 0x004597B0 `Renderer::SetClearColor`: ours `Graphics::IRenderableNode::SetClearColor`
- 0x00467050 `Renderer::ResolveVisibilityAndDraw`: ours `Renderer::EclipseUmbraScene::ResolveVisibilityAndDraw`
- 0x004D4FF0 `TransformPositionInPlace`: ours `Transformable::TransformPositionInPlace`
- 0x004E3030 `PostScreenshotToOnlineFeatures`: ours `ECFileAccess::JPGFileAccess::PostScreenshotToOnlineFeatures`
- 0x00595E90 `GraphicsStructures::ReadObjectBlueprint`: ours `GraphicsStructures::ModelHierarchyReader::ReadObjectBlueprint`
- 0x005C23E0 `ReverbChannelGroup_SetPreset`: ours `ReverbChannelGroup::ReverbChannelGroup_SetPreset`
- 0x006EEB10 `Vector_RemoveValue`: ours `PlotListOperations::Vector_RemoveValue`
Also mixed in the first group but library-free too: 0x00466F10 `PtrVector_AtOrDefault`, 0x00825E90
`Physics::ReserveContactVector` (ours stand-in vector members; probably ECDynArray members).
And the three `Map<unsigned int,...>` names: 0x004F2F00, 0x004FF0E0, 0x0050B4D0 (ours `std::map<>::TryFind/Find/
ValueOrDefault`; 0x005016E0 `Map<...>::_Buynode` ours `Math::_Tree<>::_Buynode`).

Recommendation: the clause is not about LTCG at all; it is a wildcard for a deeper (wrong or richer) class path. Retire
it after (a) the 7 + 3 library renames land, (b) the 5 `_Tree_const_iterator` spellings are reconciled, and (c) the
35 stand-in callers are fixed in the class phase, or accept those 65 as name-only failures until then. Full list:
build/leniency/callees.json and classified.json (ignored).
