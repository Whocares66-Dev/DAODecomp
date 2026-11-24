# Cluster SP: the SynchSafePointer chain (2026-11-24)

Target: Multithreading/SynchSafePointer.h, SynchSafePointerList.h and SynchSafePointerListBase.h with no legacy/real
modes and no private copies in src. **Not reached in this pass**; what was done, and the chain that remains.

## The chain (survey: scratch/sp/survey.py)

| | Before (master 0fe577dc5) | After |
|---|---:|---:|
| src files with a private `SynchSafePointer` | 187 (196 files incl. headers) | 64 |
| ... of which define SynchSafePointer members (the 0x004D74xx / 0x0053xxxx / 0x004FDxxx bodies, src/Core) | 12 | 12 |
| include/ headers with a private SynchSafePointer / list / SafePointer copy | 18 | 18 |
| files with a private `General::SafePointer` | 39 | 39 |
| legacy-mode includers of the list headers (renames around the include) | 11 (+1: ~MaterialState) | same |

## Done

- **123 files off their private SynchSafePointer** onto the real header, scripted (scratch/sp/convert*.py, batch.py):
  drop the private class, include Multithreading/SynchSafePointer.h; a plain private class becomes
  `SynchSafePointer<void>`; library-name calls `GetDword_0x0()` become `Get()`; private field names `ptr`/`object`
  become `target`. Private copies derived from a handle view (ResourceHandle, ResourceHandleBase,
  General::SafePointer, SynchSafePointer<void>) are the same class under other names (the address library names
  0x004F4710 SynchSafePointer<?>::operator=(const&), which our private ResourceHandle copies call ResourceHandle::
  operator=). Every file was kept only where each function is no worse than master's own result.
- SynchSafePointer.h declares `MakeStrong` 0x004FD450 (the MaterialShader family).

Measured: every unit reaching SynchSafePointer.h, the two list headers, General/SafePointer(List).h and the 18 chain
headers, plus every chain file: 562 units against an export of master 0fe577dc5, MATCH 1154 -> 1154 of 1227, nothing
worse, nothing newly failing to compile. No stand-ins added (only private classes removed).

## Why the modes did not go (tried, reverted)

Making both list headers unconditionally real breaks 12 units: the 11 legacy files and ~MaterialState 0x004FB7E0.
Each is a constructor/destructor (or user) of a *target* class that has no real header and whose own view is built on
fake std containers that cannot sit beside the real <vector>/<string>:

| Unit | Needs first |
|---|---|
| MaterialState ctor 0x004FB6B0, dtor 0x004FB7E0 | a real Graphics/MaterialState.h (MaterialStateManager.h carries its own MaterialState view and `template<> class vector<...>` specializations of std::vector) |
| MaterialObject ctors 0x00502220, 0x00502430 | a real MaterialObject.h (39 units carry private MaterialObject views, MT notes) |
| ObjectBlueprint 0x00567E90, BuildPrimitiveBlueprint 0x00557590 | a real ObjectBlueprint.h |
| Morph 0x0056EB00, 0x0056EC40 | Morph.h exists (CO6); these files' fake std::pair/wstring |
| AnimationManager::GetTree 0x0080F980 | AnimationTree.h (it declares its own ResourceHandle) |
| CCCreature AcquireItemMessage 0x006A70E0 | its own ItemLocation renames |
| PendingLoads::QueueLoad 0x0084ACC0 | TexManager's private ResourceHandle view |

The honest rewrites also hit library names (exe-checked here; for addr-lib):
- **0x00458420** `General::SafePointer::Assign` is `Multithreading::SynchSafePointer<?>::operator=(T*)` (the family whose
  target's vbptr is at +4; 0x004D7450 is the same body for the +0x30 family). MaterialState's constructor calls it as
  `sp5c = this` at 0x004FB7A4.
- ECDynArray members named as std::vector: **0x004FB520** `std::vector<Graphics::MaterialSamplerState>::vector` (pushed 0,
  the count constructor: ECDynArray<MaterialSamplerState>::ECDynArray(unsigned int)), **0x004FB5A0** `...::Clear` and
  **0x004FB030** `...::_Tidy` (the array's Clear and its folded destructor), **0x004F3BA0** `Core::VectorClear<std::pair<
  int,int>>` (ECDynArray<pair<int,int>>::Clear, called on +0x28 in ~MaterialState).

## Still open (64 src files with a private SynchSafePointer)

- 12 define SynchSafePointer members (the per-family bodies in src/Core and four others). The original is most likely
  the class template with out-of-class, non-inline member bodies in the header (one COMDAT per target type, folded
  per vbase-offset family; RI's rule makes the body's visibility matter to callers). That needs the target classes
  complete where each member is instantiated, and the checker cannot annotate an explicit instantiation yet.
- 15 got worse on the real header: private views sized 1 or 4 bytes (`char v`, `int pad`) where the class layout around
  them depends on it, and `throw()` on the constructor (GetTreeHandle 0x00814FD0) changing the unwind states.
- 18 + 17 did not compile: they call target-class members through the pointer (`GetNodesWithClips`, `EqualsNoCase`),
  use `operator!=`, or sit on the target classes' own private views (MaterialShaderManager, TextureManager, ObjectNode
  Terrain, GuiMovie, MeshBuilderXML2).
- The 18 include/ headers with private copies (AnimModelLod.h, Animation/AnimationTree.h, General/SafePointer.h,
  MaterialPixelShader.h, MaterialStateBuilderXML2.h, MaterialStateManager.h, MaterialVertexShader.h, Texture.h,
  ConstructMorphMergeObjectTask.h, Mesh.h, PHYToBlueprintBuilder.h, ComposeMorphTask.h, CommandApplyMorph.h,
  CommandCreateMorph.h, EclipseUmbraCommander.h, FrameBufferEffects.h, LightSlot.h, TextureLoadTask.h).
- General::SafePointer: a real separate family exists (`General::SafePointer<Renderer::ObjectNodeLightReference>` with
  its own SafePointerList and RTTI 0x00BF2738), so not every General::SafePointer copy is a SynchSafePointer; the
  non-template uses are (0x00458420).

The order that finishes the chain: the target classes' real headers (MaterialState, MaterialObject, ObjectBlueprint,
AnimationTree; Morph exists), each with its legacy-mode files; then the list headers lose their modes; then the
member-definition files become the header template's bodies.

## SP2 (second pass)

| | After SP | After SP2 |
|---|---:|---:|
| src files with a private `SynchSafePointer` | 64 | 59 |
| ... of which define SynchSafePointer members | 12 | 6 (the +0x30 family) |
| include/ headers with a private copy | 18 | 18 |
| files with a private `General::SafePointer` | 39 | 39 |
| units on the list headers' legacy branch | 23 (by include order) | 10 (explicit `DAO_SSPL_LEGACY`) |
| include-order switch in the list headers | yes | gone |

- **The include-order switch is gone.** SynchSafePointerList.h and SynchSafePointerListBase.h are real unless the unit
  defines `DAO_SSPL_LEGACY` before its first include. A probe (syntax-only compile with a marker in the legacy branch,
  scratch/sp2/probe.py) found 23 units on the legacy branch; 12 of them took it only because nothing had included
  <vector> first and all 12 MATCH on the real headers (the six src/Core member files, ModelAnimation x3,
  ObjectBlueprint::GetMemoryFootprint, Morph::VisitResources, Morph::GetMemoryFootprint). Morph's constructor moved
  (below). The other ten define `DAO_SSPL_LEGACY` and keep the old stand-ins until their target-class views leave fake
  std: AnimationManager::GetTree 0x0080F980 (AnimationTree.h's own ResourceHandle), CCCreature AcquireItemMessage
  0x006A70E0 (ItemMove.h is a full stand-in header: private ECDynArray/vector), MaterialState 0x004FB6B0/~ 0x004FB7E0,
  MaterialObject 0x00502220/0x00502430, BuildPrimitiveBlueprint 0x00557590, ObjectBlueprint 0x00567E90, ~Morph
  0x0056EC40, PendingLoads::QueueLoad 0x0084ACC0. Each is a cluster of its own (MaterialState, MaterialObject,
  ObjectBlueprint, AnimationTree, ItemMove, TexManager).
- **Morph's constructor 0x0056EB00 on the real Morph.h** (name-only on master, MATCH now):
  - NodeInfo's +4..+0xC is a `Vector3` with its own constructor: only a class-type member makes VC8 keep both vftable
    stores before the three float stores (fldz; fst; fst; fstp), as the exe does. Three plain floats (init list or
    body) schedule the base vftable store after the first float store (score 31). That also explains the `volatile
    float unk4, unk8` in MorphNodeXMLBuilder.h's NodeInfo copy (not touched).
  - `StringMap(T defaultValue = T())`: the targets map's pair constructor 0x0056C690 builds its StringMap<?> with a
    pushed 0.
- **~Morph 0x0056EC40 tried, not moved:** with StringMap given ECHashMap's cursor walk (First/GetValue/Next, added to
  StringMap.h) the node walk matches the exe exactly; what remains is the inline choice in `targets.map.clear()`: the
  exe calls list::clear out of line (0x0056CBC0, the element destructor inlined into it) and inlines
  vector::assign/_Assign_n; ours inlines list::clear (its element destructor called out of line) and calls _Assign_n.
  The same inline-budget question SH recorded; it keeps the legacy route for now.
- **The member bodies are templates now** (new include/Multithreading/SynchSafePointerBodies.h): each reaches the
  target's SynchSafePointerListBase through the target (`target->AddHolder(this, weak)`; `target->RemoveHolder(...)`),
  never a hand-computed vbase offset. Only the units that instantiate a family include it, so callers keep seeing the
  declarations only (every call in the exe is a call). The +4 family's five members (constructor 0x00534A70, CopyFrom
  0x004F71A0, Release 0x00538F30, MakeWeak 0x004FA0E0, CommitReference 0x00572810) are explicit instantiations on
  GraphicsStructures::Morph (vbptr at +4), named annotations, all MATCH. Calling through `static_cast<base*>(target)`
  instead pushes the arguments after computing the base (score 9); calling the inherited member through the target
  gives the exe's order.
- **Still open:** the +0x30 family's six (0x004D7420, 0x004D7450, 0x004D7310, 0x004FD430, 0x004FD450, 0x004FD610)
  need a complete +0x30 target: Graphics::MaterialVertexShader / MaterialPixelShader (MaterialShader is 0x30 bytes:
  vftable 0x00AF404C, ECString name +4 (copied with 0x004C2510), +0x20 the driver's slot-7 value, +0x28 a byte set to
  1, +0x2C the serial; the list's vbtable at +0x30, constructor 0x004FD340). MaterialShader.h still carries a fake
  std::wstring of the wrong size, and MaterialVertexShader.h / MaterialPixelShader.h carry private list copies: that
  shader cluster (7 units) is the next step and also takes two of the 18 include/ copies off the list. Then the ten
  legacy units' clusters, then the remaining 53 private copies and the General::SafePointer family.

Measured: every unit reaching SynchSafePointerList(Base).h, Morph.h, StringMap.h and SynchSafePointerBodies.h plus
every changed file, 55 units against an export of master e56d6259b checked the same way: MATCH 173 -> 174 of 180
(Morph's constructor), nothing worse, nothing newly failing to compile. No stand-ins added; five private copies gone.

## SP3 (third pass: the material runtime classes)

| | After SP2 | After SP3 |
|---|---:|---:|
| src files with a private `SynchSafePointer` | 59 | 51 (the six +0x30 member files, MaterialState x2) |
| ... of which define SynchSafePointer members | 6 (the +0x30 family) | 0 |
| include/ headers with a private copy | 18 | 16 (MaterialVertexShader.h, MaterialPixelShader.h) |
| units on the list headers' legacy branch (`DAO_SSPL_LEGACY`) | 10 | 8 (MaterialState x2 moved) |

- **The shaders, settled from the exe.** MaterialShader 0x30 bytes (vftable 0x00AF404C: scalar deleting destructor
  0x004FCD40, GetMemoryFootprint/Bind/IsValid pure, GetTechnique 0x004F6A80 = `mov eax,[ecx+0x24]`); MaterialVertexShader
  / MaterialPixelShader 0x74 bytes (RTTI: MaterialShader at 0, SynchSafePointerList<T> at 48, its base virtual at
  +0x3C; vbtable 0x00AF40C8; vftables 0x00AF40B0 / 0x00AF407C; GetMemoryFootprint 0x004FD110 and IsValid 0x004FCCA0 are
  one body for both). The three headers are real; their fake std::wstring, private SynchSafePointerList(Base),
  ResourceOwner/ResourceHolder (the driver) and Graphics::Resources copies are gone (Create takes the real ::Resources;
  the driver at +0x20 is a forward-declared Graphics::GraphicsDriver, which has no real header yet: the shader files
  keep their file-local driver views). GetMemoryFootprint is `GetListByteSize() + sizeof(MaterialPixelShader)` plus
  `name.size() * 2`. VisitShaders and the two manager lookups lost their #define renames.
- **The +0x30 family on the real bodies:** 0x004D7420 (constructor), 0x004D7450 (operator=(T*)), 0x004D7310 (Release),
  0x004FD430 (MakeWeak), 0x004FD450 (MakeStrong), 0x004FD610 (copy) are explicit instantiations of
  SynchSafePointerBodies.h on MaterialVertexShader, all MATCH; operator=(T*) and MakeStrong got bodies there.
  0x004FD450 (MakeStrong) and the +4 family's 0x00572810 (CommitReference) are the same instructions: one member, two
  library names. The +4 family's operator=/Release call SynchSafePointerListBase::Remove 0x00538C90 and AddHolder
  0x004F45B0 where the +0x30 family calls RemoveHolder 0x004D7220 and AddHolder 0x004D7360: two copies of each list
  member, not yet explained.
- **MaterialState** (new include/Graphics/MaterialState.h): IMemoryFootprint at 0, SynchSafePointerList<MaterialState>
  at +4 (base virtual at +0x64). Its constructor 0x004FB6B0 (name-only on master) and destructor 0x004FB7E0 MATCH on it,
  off DAO_SSPL_LEGACY. MaterialSamplerState (new header) has a real destructor: a std::map at +0x14 and a std::string at
  +0x28 (the element loop 0x004FAB00), which is what puts EH state 3 around the array's destruction in ~MaterialState.
- **BinkVideo::CreateDrawResources** keeps its own fake std and the old MaterialShader view, moved from the header into
  the file; it needs a rewrite on real types.
- **Not done:** MaterialObject (0x00502220, 0x00502430): 0x158 bytes, its fields are in structs.csv (handle +8,
  three ECStrings +0x1C/+0x38/+0x54, materialId +0x70, TextureParameterMap +0x78, Map<uint,ECDynArray<VectorUA4f>> +0x90,
  Map<uint,VectorUA4f> +0xB0, Map<uint,float> +0xD0, Map<uint,uint> +0xE4, Map<uint,void*> +0xF8, ECDynArray +0x10C,
  serial +0x11C, list base +0x120); its files use private Map specializations whose real Map.h forms exist now. Also
  MaterialStateManager.h's own MaterialState/MaterialSamplerState and fake vector specializations, the shader manager's
  ~10 per-function files, and a real Graphics::GraphicsDriver header (vftable 0x00B2DF1C, 97 slots).

structs.csv evidence (for addr-lib):

| Struct | Offset | Type | Field | Evidence |
|---|---|---|---|---|
| Graphics::MaterialShader | 0x04 | ECBase::ECString | name | 0x0050D91D lea ecx,[esi+4]; 0x0050D92E call 0x004C2510 (copy) |
| Graphics::MaterialShader | 0x24 | int | technique | 0x004F6A80 mov eax,[ecx+0x24] (vftable 0x00AF404C slot 4) |
| Graphics::MaterialVertexShader | sizeof 0x74 | | | GetMemoryFootprint 0x004FD110 adds 0x74; RTTI list base at +0x3C |
| Graphics::MaterialVertexShader | 0x34 | void* | deviceShader | 0x004FD3CA mov dword ptr [esi+0x34],0 (constructor) |
| Graphics::MaterialVertexShader | 0x38 | unsigned int | byteSize | 0x004FD0A1 mov [esi+0x38],eax (Create, Resources::Size) |
| Graphics::MaterialState | 0x08 | ECBase::ECString | name | 0x004FB729 lea ecx,[esi+8]; call 0x004C0D90 |
| Graphics::MaterialState | 0x24 | bool | valid | 0x004FB78E mov byte ptr [esi+0x24],1 |
| Graphics::MaterialState | 0x54 | SynchSafePointer (+0x30 family) | shader | 0x004FB763 call 0x004D7420; SetMaterialObject's MakeWeak 0x004FD430 |
| Graphics::MaterialState | 0x5C | SynchSafePointer<MaterialState> | self | 0x004FB774 call 0x00534A70; 0x004FB7A4 operator=(this) 0x00458420 |
| Graphics::MaterialSamplerState | 0x14 | std::map | values | 0x004FAB3B lea ecx,[esi-0x2c] (esi = element+0x40); erase 0x0050B9A0 |
| Graphics::MaterialSamplerState | 0x28 | std::string | name | 0x004FAB18 cmp [esi],0x10 (capacity +0x40), buffer +0x2C, size +0x3C |

## SP4 (fourth pass: ObjectBlueprint)

| | After SP3 | After SP4 |
|---|---:|---:|
| src files with a private `SynchSafePointer` | 51 (53 by the survey's pattern) | unchanged |
| src/include files with a private `SynchSafePointerList` / `...ListBase` | 4 / 5 | 3 / 4 |
| include/ headers with a private copy | 16 | 16 |
| units on the legacy branch (`DAO_SSPL_LEGACY`) | 8 | 7 |

- **New include/GraphicsStructures/ObjectBlueprint.h** from structs.csv (every field there has its instruction):
  0x160 bytes (0x00595EF0 push 0x160), IMemoryFootprint at +0 (vftable 0x00AF9CA8), SynchSafePointerList at +4
  (vbtable 0x00AF9CB0), list base at +0x120; ECString name +8, ECDynArray<ECString> meshNames +0x24,
  ECDynArray<SynchSafePointer<Mesh>> meshes +0x34, ... ECDynArray<ModelExport> exports +0x80, Vector4f tint/boxMin/
  boxMax +0xA0/+0xE0/+0xF0, Core::ListQueue<int> +0x104 (its destructor is the list's 0x005744E0). Layout checked by a
  probe (offsets and sizeof). **New ModelExport.h** (0x28: ECString name, controllerType +0x1C, variableType +0x20,
  valueIndex +0x24).
- **On it, all MATCH:** the destructor 0x00567E90 (off `DAO_SSPL_LEGACY`: its private list stand-ins, fake wstring/list,
  Tail7 and ListHolder are gone; the members' destructors come from the real types), the constructor 0x00568A30 (its
  private SynchSafePointerList(Base), vector, list, ECDynArray and Vector4f copies gone; boxMin/boxMax are
  Vector4f(0,0,0,0)), FindNodeByName 0x00567BE0 (on ObjectNodeBlueprint.h's children and GetAddress_0xC0, push_back
  declared out of line as the exe calls 0x0054B3E0).
- **GetMesh 0x00565F10 tried, kept:** on the real ECDynArray the in-range path matches; the fallback (`count != 0`, then
  the checked first element) reuses the count register in the exe and four forms (CheckedAt, front, ElementAt, a local
  count) score 46-61. Its declaration is in the header; the file keeps master's view.
- **Not reached:** the other ObjectBlueprint users (GetMemoryFootprint, ExpandObjectBounds, InstantiateAsCrust, the
  ObjectNodeMesh lock/unlock files, the GraphicsStructuresManager creators, CreatePolygonPrimitive,
  PHYToBlueprintBuilder.h) keep their views; MaterialObject (its two out-of-line Map constructors take the default by
  value, 0x00501F00/0x005010F0, while Map.h has only an inline `explicit Map(const V&)`: a Map.h decision with its whole
  reach), MaterialState::Clone (its callees are library-named std::vector<...>::operator=/assign_return_this and
  MaterialBuilderTemp::SetName: renames first), MaterialStateManager.h, GraphicsDriver, BuildPrimitiveBlueprint (needs
  real Mesh.h/MeshChunk.h), GetTree (AnimationTree.h), QueueLoad (TextureLoadTask.h), ~Morph (list::clear inlining),
  and CCCreature's AcquireItemMessage handler (ItemMove.h, the game-object forks' area).

Measured: the three changed files (the new headers' only includers) against master's own results: MATCH before
(through private views) and MATCH after; nothing else includes the new headers, no stand-ins added.
