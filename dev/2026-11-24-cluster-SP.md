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

## SP5 (fifth pass: MaterialObject, Map's constructor form, the remaining chain)

| | After SP4 | After SP5 |
|---|---:|---:|
| src files with a private `SynchSafePointer` (`class` or `struct SynchSafePointer`, this pass's pattern; the survey's older one gave 51) | 83 | 83 |
| include/ headers with a private `SynchSafePointer` (same pattern) | 11 | 11 |
| files with a private `SynchSafePointerList(Base)` outside the two list headers | 4 | 4 (LoadVertexShader, AnimationTree.h, Texture.h, Mesh.h) |
| units on the legacy branch (`DAO_SSPL_LEGACY`) | 7 | 6 (MaterialObject's constructor left) |
| MaterialObject files on a private view of the class | 44 | 30 |

- **Map's constructor form, settled from the exe.** `Graphics::MaterialObject`'s two maps are built by out-of-line
  constructors that take the default **by value** (ret 0x10): 0x00501F00 (`Map<unsigned int, ECDynArray<Float4>>`:
  `ECDynArray(0)` at 0x00501F61, then `ECDynArray::operator=` 0x004F3CE0 on the argument, the argument destroyed with
  0x0046C760) and 0x005010F0 (`Map<unsigned int, Float4>`: the copy constructor 0x00933D70 on the member at +0x10).
  The float, uint and pointer maps are inline there (`fldz; fstp [edi+0x10]`, `mov [edi+0x10],ebp`). include/Map.h's
  `explicit Map(const V&)` is now `explicit Map(V value) { defaultValue = value; }`, and MaterialObject.h declares the
  two out-of-line forms as explicit specializations (declared only, so the calls stay calls). The caller builds the
  argument in the pushed slot (`sub esp,0x10; ... call 0x0046C3B0`), as the by-value form does.
  Reach of the Map.h change (every unit reaching Map.h, MaterialObject.h or MaterialParameterNames.h: 92 units, against
  an export of master 552921890 checked the same way): MATCH 245 -> 246 (the constructor 0x00502220), nothing worse,
  nothing newly failing. Map.h also gained `ValuePtr(const Iterator&)` (an inline checked dereference; unused so far, the
  Find* functions below tried it).
- **The vector map's element type is `Math::Float4`, not `VectorUA4f`.** The by-value argument of 0x005010F0 is pushed
  (`sub esp,0x10` at 0x00502314) with no constructor call; `VectorUA4f()` is the out-of-line 0x004621A0, so the type is
  the trivially constructed 16-byte `Float4` (the library already names 0x0046C3B0 `ECDynArray<Math::Float4>`'s
  constructor, which the array default and the declared-texture array share).
- **New include/Graphics/MaterialObject.h** (0x158, fields as in structs.csv; plus `serial` +0x11C, `field10/14/18`,
  `semantic` +0x74): SynchSafePointerList<MaterialObject> and IMemoryFootprint bases as before. Its constructor
  0x00502220 is on it with the real ECString, ECDynArray, SynchSafePointer, TextureParameterMap and Map: **MATCH**
  (master: DIFFERS, score 4, a name complaint on the fake vector). Declared out of line as the exe calls them:
  `ECDynArray<MaterialTextureDeclaration>::ECDynArray(unsigned)` 0x00500BB0, `::Clear(bool)`,
  `std::vector<MaterialTextureDeclaration>::_Tidy()` 0x004FFE60, with `~ECDynArray` inline (as D3DPixelShader.h does).
- **13 member files converted to the header, all MATCH:** GetResourceContext 0x004FE900, GetDeclaredTextures
  0x004FE910, SetOverride 0x004FE930, SetSemantic 0x004FE940, HasVector4Parameter 0x004FF370, HasVector4ArrayParameter
  0x004FF3B0, HasFloatParameter 0x004FF3F0, HasMatrixParameter 0x004FF430, SetFloatParameter 0x00500FD0,
  SetSoundTypeParameter 0x00501010, SetVector4ArrayParameter 0x00502770, ClearParameters 0x00501A50 (the real Map's
  Begin/Value/Next walks), ApplyParamDefaults 0x005028C0. The id lookup keeps the original's reuse of the parameter slot:
  `names = Get(); name = (void*)names->GetOrAddId(name);` as two statements (one expression hoists the argument load
  before the call). `MaterialParameterNames::FindId` 0x005067A0 is declared in its header now.
- **Tried, not moved (file kept as on master):**
  - FindFloatParameter 0x004FF250 (score 27), FindVector4Parameter 0x004FF2C0 and FindVector4ArrayParameter 0x004FF730
    (score 47): on the real Map everything up to the iterator check matches; the exe's checked dereference loads the
    iterator's container into edi and the node into esi (`push edi` before the loads) where ours loads esi first; four
    source shapes (`*it`, `->`, a pointer local, early return) and `Map::ValuePtr` give the same order. Master's files
    match through a volatile-read private iterator.
  - SetVector4Parameter 0x005015D0: 0 bytes differ with `vector4Defaults.entries[id].Math::Float4::Float4(v)` (the copy
    constructor 0x00933D70 on the `operator[]` result), but the name check fails: the library names 0x00500B20
    `std::map<unsigned int,Math::VectorUA4f>::operator[]`.
  - ~MaterialObject 0x00502430 on the real header: **0 bytes differ**, only the name check fails (score 4): 0x00501610
    is the `std::_Tree` `erase(first,last)` called from the map's inline destructor, which the library names
    `Map<unsigned int,ECDynArray<VectorUA4f>>::erase(first,last)`. Master matches through a fake Map with a
    hand-written destructor, so the file stays on master (and on the legacy branch) until that name is fixed. The real
    version, ready to flip: `#include "Graphics/MaterialObject.h"`, `int Graphics::MaterialObject::s_instanceCount;`,
    `// FUNCTION: 0x00502430` `Graphics::MaterialObject::~MaterialObject() { ClearParameters(); --s_instanceCount; }`.
  - Texture.h onto the real list and SynchSafePointer headers (14 includers): 7 fail to compile because each carries its
    own private `SynchSafePointer` template (LockMaskTextures, MakeTextureHandle, GetMemoryFootprint,
    LoadTextureResource, CreateRenderTarget, QueueLoad, TextureLoadTask.cpp; TextureLoadTask.h declares a non-template
    one). Reverted (MATCH 27 -> 18 over the 14 units): the private copies go file by file with their classes.
- **Not done (listed):** the shader manager's per-function files (GetVertexShader 0x004FE7F0 / GetPixelShader 0x004FE680)
  and MaterialStateManager.h (five includers, four fake `std::vector` specializations, its own MaterialState and
  MaterialSamplerState with a 0x40-byte MaterialStateEntry where the real sampler state is 0x44); the real
  `Graphics::GraphicsDriver` header (97 slots); AnimationManager::GetTree (AnimationTree.h has a fake `std::vector` and a
  private list; 12 includers), BuildPrimitiveBlueprint (Mesh.h and MeshChunk.h carry a private list and ECDynArray; the
  file stacks four macro renames), ~Morph (private std::list/pair/wstring in the file; SP2's list::clear inlining
  question), PendingLoads::QueueLoad (private SynchSafePointer/ResourceHandle, a fake hash_map and a copy of
  TextureLoadTask in the file; Texture.h above). The other ObjectBlueprint users and the 17 MaterialObject files not
  converted (Find*, SetVector4Parameter, SetMatrixParameter, SetMaterial, texture parameters, ProvideParameter,
  CollectResourceFootprint) keep their views. CCCreature's AcquireItemMessage handler 0x006A70E0 (the game-object
  agent's area) keeps `DAO_SSPL_LEGACY`: listed. The legacy branch of the list headers stays until the six units
  (GetTree, AcquireItem, ~MaterialObject, BuildPrimitiveBlueprint, ~Morph, QueueLoad) move.

Measured: every unit reaching Map.h, MaterialObject.h, MaterialParameterNames.h (92 units, including the 14 changed
files): MATCH 245 -> 246 against master 552921890 checked the same way, nothing worse.

structs.csv evidence (for the address library):

| Struct | Offset | Type | Field | Evidence |
|---|---|---|---|---|
| Graphics::MaterialObject | 0x10 | unsigned char | field10 | 0x005023E6 mov byte ptr [esi+0x10],1 (constructor) |
| Graphics::MaterialObject | 0x14 | unsigned int | field14 | 0x005022B0 mov [esi+0x14],ebp (0) |
| Graphics::MaterialObject | 0x18 | int | field18 | 0x005022B3 mov [esi+0x18],0xFFFFFFFF |
| Graphics::MaterialObject | 0x90 | Map<unsigned int,ECDynArray<Math::Float4>> | vector4ArrayDefaults | 0x005022F5 sub esp,0x10; 0x00502304 call 0x0046C3B0; 0x0050230F call 0x00501F00 (by value, ret 0x10) |
| Graphics::MaterialObject | 0xB0 | Map<unsigned int,Math::Float4> | vector4Defaults | 0x00502314 sub esp,0x10 (no constructor call); 0x0050232A call 0x005010F0; 0x00501146 call 0x00933D70 on [esi+0x10]; VectorUA4f() would be 0x004621A0 |
| Graphics::MaterialObject | 0x11C | unsigned int | serial | 0x005023EA mov eax,[0x00C310BC]; 0x005023EF mov [esi+0x11C],eax; 0x005023FA add [0x00C310BC],1 |
| Graphics::MaterialObject | 0x120 | SynchSafePointerListBase (virtual) | list base | 0x00502259 lea ecx,[esi+0x120]; 0x00502266 call 0x004FA3D0; 0x0050225F mov [esi+4],0x00AF9CB0 |

Names for the address library (exe evidence above):

1. 0x00501610 `Map<unsigned int,ECBase::ECDynArray<Math::VectorUA4f>>::erase(first,last)`: the tree's `erase(first,last)`
   of `std::map<unsigned int,ECBase::ECDynArray<Math::Float4>>`, called with (begin, end) from the inline Map destructor
   at 0x00502430+0x15D after `~vector` of the default at +0x10 (0x0046C760). Renaming it to the std::map name flips
   ~MaterialObject to MATCH on the real header.
2. 0x00501F00 / 0x005010F0 (`Map<unsigned int,...>::Map`): the second's element is `Math::Float4`, not `Math::VectorUA4f`.
3. 0x00500B20 `std::map<unsigned int,Math::VectorUA4f>::operator[]`, 0x004FF140 `Map<unsigned int,Math::VectorUA4f>::Find`,
   0x004FF9A0 / 0x005001D0 erase: the same Float4 correction (`vector4Defaults` +0xB0 is a Map<unsigned int,Float4>).
4. 0x00500BB0 `ECDynArray<Graphics::MaterialTextureRequest>::ECDynArray(unsigned int)` is
   `ECDynArray<Graphics::MaterialTextureDeclaration>`'s (declaredTextures +0x10C, element 0x40 as structs.csv has it).

## HD: the base's holders are ECDynArray<SynchSafePointer<void>*>

`SynchSafePointerListBase::holders` (+4) was `ECDynArray<unsigned int>`. The address library shows the real element: its
default 0x00C309B0 is read only by Back 0x004FA180, which every `SynchSafePointerList<T>` destructor calls on its base's
holders and nulls through `SynchSafePointer::operator=(T*)`. Now `ECDynArray<SynchSafePointer<void>*>` (any family member
compiles the same; `void` is the neutral one, and names read `ECDynArray<SynchSafePointer<void>*>::Back`).

- `SynchSafePointerListBase.h`: the member type, a forward declaration of `SynchSafePointer`. `RemoveHolder`/`Remove` keep
  `unsigned int` ids (every caller passes `(unsigned int)this`); they compare `(unsigned int)*p == id`, `AddHolder` pushes
  the holder as a `SynchSafePointer<void>*`.
- `0x004FA180` is the `<SynchSafePointer<void>*>` specialization (was `<void*>`, the name of 0x00C2C10C); `SynchSafePointerList.cpp`
  and `SynchSafePointerListBase.cpp` use the real element (out-of-line `empty`/`push_back` declarations follow).
- `0x00557590 BuildPrimitiveBlueprint` swaps two instructions when the new vector instantiation comes after the unit's
  other templates (temporaries shift by ~360); including the list base first restores the match. Noted in the file.
- Reach: 89 units include the two list headers (transitively); 282 functions, master 276 MATCH, now 276 MATCH, every
  entry's result identical. Name check: one WRONG gone (0x00823430 `fill_n<unsigned int*...>`). The checker's demangler
  (`tools/daodb.py` `_names`) cannot read a namespace-qualified template argument, so Back, s_default, push_back, RemoveAt
  references of these units read `Multithreading::ECDynArray<>::...` and show as "unnamed" instead of "ok" (not WRONG).
  That is a tool gap, not a naming conflict; left alone while the pipeline uses the tool.
