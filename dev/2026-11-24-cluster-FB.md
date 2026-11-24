# Cluster FB: the frame-buffer effect headers and General::SafePointer (2026-11-24)

## Two families named SafePointer

The 40 src files defining a class `SafePointer` were two different things:

| Family | What it is | Where |
|---|---|---|
| `General::SafePointer<T>` | the real class: {T* target +0, unsigned char weak +4}; T derives from `General::SafePointerList<T>` at offset 0 (every member passes the target itself as the list's `this`). One instantiation, on `Renderer::ObjectNodeLightReference` (list vftable 0x00AE7BE0, RTTI typeinfo 0x00BF2738) | the six `src/Core/0x0046xxxx_General_SafePointer_*` files, the four LightList files, `LightSlot.h` |
| "General::SafePointer::Assign" | not a General class: the address library's old name for 0x00458420, now `Multithreading::SynchSafePointer<?>::operator=(T*)` (ID 2380; its twin 103351 renamed too). Files declared a one-member `General::SafePointer { Assign(void*); }` to call it | about 25 files and 7 headers |

### General::SafePointer<T>, from the exe

| Member | Address | Body |
|---|---|---|
| `SafePointer(T*)` | 0x00462CC0 | target = p, weak = 0, `p->AddReference(this, 0)`; ret 4 |
| `SafePointer(const SafePointer&)` | 0x004629E0 | guards `this != &other`; weak, target, `AddReference(this, weak)` |
| `operator=(const SafePointer&)` | 0x00462A10 | RemoveReference on the old, then as the copy |
| `operator=(T*)` | 0x00462CE0 | RemoveReference on the old, weak = 0, AddReference(this, 0) |
| `Reset()` | 0x00462920 | RemoveReference(this, weak), target = 0 |
| `MakeWeak()` | 0x0046A5E0 | weak = 1, `ReleaseStrongReference()` on a strong target (tail jump) |
| `~SafePointer()` | inline | `Reset()` (LightSlot's destructor 0x0046AC30) |

`include/General/SafePointer.h` now declares that template; `include/General/SafePointerBodies.h` holds the bodies;
the six member files are explicit instantiations on ObjectNodeLightReference (all six MATCH). LightSlot.h's private
`General::SafePointer` + fake `SynchSafePointer : General::SafePointer` are gone: `LightSlot::light` is a
`General::SafePointer<ObjectNodeLightReference>` (LightSlot.cpp 4/4, the LightGroup files match). The four LightList
files include the real header (their private LightList/vector views remain: the LightList cluster, 9 files).

structs.csv rows: General::SafePointer<Renderer::ObjectNodeLightReference> sizeof 8; +0 ObjectNodeLightReference* target
(0x00462CC5 `mov [esi],ecx`); +4 unsigned char weak (0x00462CC9 `mov byte ptr [esi+4],0`; 0x0046A5E0 `cmp byte ptr [ecx+4],0`).

### The misnamed "Assign" callers, onto the real SynchSafePointer

Each file's private `General::SafePointer` (and private `SynchSafePointer` where it had one) is gone; the field or local
is the real `Multithreading::SynchSafePointer<T>` and the call is its `operator=(T*)` (0x00458420):
MaterialObjectManager.cpp (Load), CreateTreeFromXml, GuiMovie's destructor, ~GUIPaperdoll, the GTextureD3D9Impl
constructor and ReleaseTexture, CommandCreateCreature.cpp, GameModeDialog::Leave, ShutdownPrimitives, LoadMorph,
MeshXMLBuilder::TakeModel, MeshBuilderXML2::TakeResult, ModelHierarchyReader::ReadGff4, MakeTextureHandle,
LoadWithD3DX, the TextureManager constructor. All match as on master.

Left (other clusters): 0x00458420's own file (its body belongs in Multithreading/SynchSafePointerBodies.h: SP chain);
the Material runtime files (fork SP3); AnimationTree.cpp (SP's AnimationTree target); CCArea::SetCurrent and
CommandCreateMorph.h/EclipseUmbraCommander.h (their `ResourceHandle : General::SafePointer`, the ResourceHandle
cluster: ResourceHandle.h has 71 includers and 15 private copies); ComposeMorphTask.h, CommandApplyMorph.h,
PHYToBlueprintBuilder.h (private SynchSafePointer copies: SP chain); ClearTextureList1F4 (`vector<General::SafePointer>`,
the library's name for 0x004F7F00).

## Renderer::FrameBufferFilter: done

`include/Renderer/FrameBufferFilter.h` is a plain header (0x38 bytes: enabled +4, ownsMaterial +5, ECString name +8,
ECDynArray<FrameBufferInstruction*> instructions +0x24, MaterialObjectInstance* material +0x34; constructor 0x00460430,
destructor 0x004604E0). Its macro, pragma and fake-vector machinery is gone, and `src/Rendering/FrameBufferFilter.cpp`
(the class's own file, which did not compile on master) is 12/12. Its includers lost their std/ECBase/int renames
around it; FBParseAssignment 0x00460590 now MATCHes on ECString (find, CheckedSubstring; no strict_gs_check pragma) and
FBIAssignEclipseParameter's constructor MATCHes. One carried-over form: FBParseAssignment declares
FBIAssignFloat32ToResource's constructor throw() (the exe sets no cleanup state around that `new`; its body 0x0045D3C0
cannot throw: likely visible in the original unit).

structs.csv rows (Renderer::FrameBufferFilter, sizeof 0x38): vftable +0 (0x0046045F `mov dword ptr [esi],0x00AE7A38`);
ECString name +8 (0x0046045A `lea edi,[esi+8]` then 0x004C0D90); ECDynArray instructions +0x24 (0x0046046D
`lea ecx,[esi+0x24]` then 0x0040D610); bool ownsMaterial +5 (0x00460495 `mov byte ptr [esi+5],bl`); bool enabled +4
(0x00460498 `mov byte ptr [esi+4],bl`); MaterialObjectInstance* material +0x34 (0x0046049B `mov [esi+0x34],ebx`).

## Renderer::FrameBufferEffects.h: the chain that remains

Only its private `Stub` moved (onto Stub.h). Each other private copy has a blocker in its includers:

| Private copy in FrameBufferEffects.h | Real header | Blocker |
|---|---|---|
| General::SafePointer / fake SynchSafePointer / ResourceHandle : General::SafePointer | Multithreading/SynchSafePointer.h | the Renderer constructors (0x0045A7E0, 0x0045A9F0, 0x0045AB20, 0x0045AC70), StopRenderer 0x00527C70, FrameBufferEffects.cpp and CCArea::CCArea each carry their own SynchSafePointer specializations or rename it (FrameBufferSynchSafePointer...): the SP chain's private copies; ResourceHandle (71 includers, 15 copies) is its own cluster |
| Gff4::Field / Gff4::ListReader | Gff4/Field.h, ListReader.h | LoadFBEffectFromGFF and friends use the view's dataPtr/image/elemSize and GetStructElement(void*, unsigned); the real ListReader returns a StructReader |
| Graphics::Driver (68 slots) | none | needs a real driver interface from the exe (D3DDriver's vftable) |
| Graphics::RenderTarget | Graphics/RenderTarget.h | field names differ (f8/fC/flags14 vs the real pads/flags) |
| MaterialObjectInstance (vf08, SetSemanticOverride), MaterialSemantic | Graphics/MaterialObjectInstance.h, MaterialSemantic.h | the real one lacks SetSemanticOverride; slot 2 is Render |
| FixedArray (s_default[5]) | FixedArray.h | s_boundTargets' users read a 5-element default |
| Core (GetVectorRange, VectorRemoveValue, VectorReserveIfLarger) | ECBase/ECDynArray.h | g_autoClearResources is an ECDynArray<void*>; ScreenFade::SetColorFade and LoadFrameBufferEffect already fail on the RemoveValue rename |
| TexManager::TextureManager, SmartData::TokenData/TokenManager, Eclipse::IGraphicsInternal, FrameBufferEffect, FBRenderTargetResource | TokenManager.h, FBRenderTargetResource.h; none for the others | per-class work |


## FB2 (2026-11-24): the merge blocker, and the FrameBufferEffects.h copies that could move

Branch worktree-agent-a3acee1235080056d (merged with origin/master 4f9434068 and the FB branch 8513321a5). Measured on the whole
reach of every changed header (188 files, from the include closures) against `git archive origin/master`, file by file:
master 461 MATCH / 19 other (FrameBufferFilter.cpp did not compile); branch 480 MATCH / 11 other, no function worse, every file compiles.
Gained: FrameBufferFilter.cpp 12 functions (compile), SetColorFade 0x0064C5A0, FrameBufferEffect::Refresh 0x0045F820,
FBParseAssignment 0x00460590, MaterialEffectPass::LoadFrameBufferEffect 0x00505D40, FBIAssignEclipseParameter 0x0045D4E0,
ClearTargets 0x00456D20, RemoveAutoClearTarget 0x00456F70 (all MATCH now); ReadElementAttributes 0x00469E60 score 8 to 4,
CreateTargets 827 to 735, SOFBEffectStage 0x004716A0 16 to 12 (name-only: the ECString constructor is reached as std::wstring's).

### The blocker: FrameBufferEventGroup.h

The three renaming defines are gone. The object is Renderer::FrameBufferStage (RTTI `.?AVFrameBufferStage@Renderer@@`, no base:
COL 0x00B5C064, class hierarchy of one), so FrameBufferStage.h is now a real header (ECString name, ECDynArray<FrameBufferFilter*>
filters; its four members MATCH in FrameBufferStage.cpp on it; the private std::vector and std::wstring stand-ins and their rename
defines are gone from CreateTargets and ReadElementAttributes).
FrameBufferEventGroup.h stays a plain view for the library's names of two stage methods (Run 0x0045FCD0, RunOwnEvent 0x0045FD40):
`own_event` +0x20, `filtersDirty` +0x24, `ECDynArray<FrameBufferFilter*> filters` +0x28. Its includers are rewritten on real types:
ShadowMaps::BlurPartition (unchanged, compiles on the real header), FrameBufferEffect::Run (on the new Renderer/FrameBufferEffect.h; the
out-of-line `std::vector<?>::begin` 0x005C91F0 is an explicit specialization declaration with the member-pointer ABI cast already used by
StoreSpawnVolumeData), MaterialEffectPass::Apply (on Graphics/MaterialEffectPass.h, whose `effectData[0x14]` is now
`FrameBufferEffect* effect` +0x114 and the stage array +0x118).

### New headers

- include/Renderer/FrameBufferEffect.h: virtual dtor, virtual Run(void*) (slot 1), Run(int) 0x004600B0, BroadcastEvent 0x0045F770,
  FindStage 0x0045FA60, GetStageCount 0x0045F4E0; enabled +4, name +8, `ECDynArray<FrameBufferStage*> stages` +0x24, minLod +0x84,
  availability88. The private copy and SOFBEffectStage.cpp's FrameBufferEffectOperations hack are gone.
- include/Graphics/GraphicsDriver.h: the driver interface, slots 0x00 to 0x114 from vftable 0x00B2DF1C (base, mostly _purecall),
  D3DDriver::D3DGraphicsDriver 0x00B2E174 and Renderer::ThreadedGraphicsDriver 0x00B5834C (names are the library's names for the
  overrides). Replaces FrameBufferEffects.h's 68-slot `Driver` and five private `Graphics::GraphicsDriver` copies (the Renderer
  constructor files 0x0045A7E0/0x0045A9F0/0x0045AB20/0x0045AC70, ShadowMaps::Create, FBIBindTarget.cpp). Signatures are declared only
  where code reads them (Clear, SetClearColor, SetClearDepth/Stencil, CreateSwapChain, CreateDefaultSwapChain, GetDisplaySettings,
  CreateVertexStream, CreateBatch, DestroyStream/Batch/Viewport/RenderTarget, CreateBackBufferRenderTarget, GetClearColor,
  SetRenderTargetTexture, vfunction42 returning the capabilities object).

### FrameBufferEffects.h: what moved and what is left (the FB table above, updated)

| Copy | Result |
|---|---|
| Core (GetVectorRange, VectorRemoveValue, VectorReserveIfLarger) | gone: ECDynArray GetRange / RemoveValue / ReserveIfAboveSize; `g_autoClearResources` is an `ECDynArray<void*>` |
| FixedArray | gone: the real FixedArray.h (`s_default` is one element; callers take its address) |
| Gff4::Field, Gff4::ListReader | gone: real Field.h / ListReader.h. LoadFile 0x004582B0 sets the four words through a local forceinline and calls GetStructElement through the out-parameter member-pointer cast its other users have (an overload in ListReader.h breaks those casts: not added) |
| MaterialSemantic, MaterialObjectInstance | gone: real headers; `SetSemanticOverride` 0x004F2810 declared in MaterialObjectInstance.h; Render replaces vf08 |
| Driver | gone (above) |
| General::SafePointer, SynchSafePointer, ResourceHandle | gone: Multithreading/SynchSafePointer.h; TextureManager::Load and the two colour-curve textures are `SynchSafePointer<void>`. The four Renderer constructor files, StopRenderer and CCArea::CCArea lose their renaming defines and private SynchSafePointer specializations. Renderer 0x0045A9F0 keeps a 4-byte `SynchSafePointerRef` for its by-value parameter, which the exe passes by address to the copy constructor 0x004F71A0 (ret 0xC) |
| RenderTarget | STAYS. Real Graphics/RenderTarget.h lumps D3DRenderTarget's members (texture, surfaces, backBufferIndex) into the base: the D3D constructor/destructor files (0x00876A50 and others) put D3DResetable at +0x20 and their members from +0x2C, so the base is 0x20 bytes, which is the private copy. RenderTarget.h needs fixing with its five includers and the D3DRenderTarget files first (swapping it made 0x00876A50 and FBRenderTargetResource.cpp worse) |
| SmartData::TokenManager (+TokenData) | STAYS: SmartData/TokenManager.h pulls SmartData::Attribute into the header, which Renderer 0x0045A9F0 and CCArea::CCArea redeclare privately (both stop compiling). Their private SmartData classes go first; Startup then calls the real inline RegisterToken |
| TexManager::TextureManager | STAYS: FBRenderTargetResource.h declares its own with CreateRenderTarget; one header for the class is the TextureManager cluster's |
| FBRenderTargetResource | STAYS: the real header is on std::basic_string, not ECString, and carries its own TextureManager |
| Eclipse::IGraphicsInternal, ICameraInternal | STAY: no real header yet (StopRenderer, Graphics.cpp, ICameraInternal.cpp use them) |

Overlaps with other agents: none of the forbidden headers touched (ECString.h, SynchSafePointer headers, game-object headers, AddIn*, Input/*).
Shared headers touched: Graphics/MaterialObjectInstance.h (one member declaration), Graphics/MaterialEffectPass.h (fields).
Sources outside Rendering touched: GameModes/0x0064C5A0_ScreenFade_SetColorFade.cpp and World/0x00688CB0_CCArea_CCArea.cpp (only its
`#define Multithreading` / `ResourceHandle` renames around the FrameBufferEffects.h include removed; still MATCH).

### To know

- FrameBufferEventGroup (the library's class) is an alias of FrameBufferStage: its two methods are reached by reinterpret_cast from
  FrameBufferStage* in Run, Apply and SOFBEffectStage::Execute. NAME for the coordinator: the exe's RTTI has only FrameBufferStage, so
  `Renderer::FrameBufferEventGroup::Run` 0x0045FCD0 and `RunOwnEvent` 0x0045FD40 should be `Renderer::FrameBufferStage::Run` and
  `RunOwnEvent` (evidence: every caller passes a stage; the vector at +0x28 of FrameBufferEffect and MaterialEffectPass holds stages;
  the object at s_partitions+0x6A8 is `new FrameBufferStage` in CreateBlurFilters 0x00454510; the library's own
  `ECDynArray<FrameBufferStage*>::s_default` 0x00C1EEB8 is the stage vector's default).
- `Graphics::MaterialPass::Apply` is declared `virtual void Apply()` in MaterialTechnique.h; 0x00504AE0 (the effect pass's slot 3) is
  `bool Apply(int, int, int, void*, int)`, ret 0x14 (RenderPasses 0x004F4AC0 declares it so): the base needs the five-argument signature;
  until then MaterialEffectPass::Apply is non-virtual in its header.
- Names wanted: 0x004621C0 is called with two arguments by Renderer 0x0045A9F0 (folded Stub::GetDword_0x0, returns the first word; the
  library name `SynchSafePointer<T>::Get` is the one-argument reading). Graphics::GraphicsDriver slots 0x1C, 0x20, 0x24, 0xA8, 0xFC have
  only vfunction names (0xA8 returns the capabilities object read by ShadowMaps::Create 0x00455580).

### structs.csv evidence rows (field, instruction)

- Renderer::FrameBufferStage sizeof 0x34; vftable +0 (ctor 0x00454470 stores 0x00AE7138); ECString name +4 (ctor 0x00454470, assign via 0x004C2AD0).
- Renderer::FrameBufferStage int event +0x20 (0x0045FCD0 compares its argument with [this+0x20]); bool filtersDirty +0x24 (0x00460400
  AddFilter sets it after the push_back).
- Renderer::FrameBufferStage ECDynArray<FrameBufferFilter*> filters +0x28: first +0x2C (0x0045F6E0 `mov ecx, [esi+0x2c]`), last +0x30
  (0x0045F6E0 `mov eax, [esi+0x30]`), s_default 0x00C1EEB0 (0x0045F6E0's out-of-range branch).
- Renderer::FrameBufferEffect: bool enabled +4 (0x004600B0 `cmp byte ptr [esi+4], 0`); ECDynArray<FrameBufferStage*> stages +0x24
  (0x004600B0 `add esi, 0x24` then begin 0x005C91F0 on it; first +0x28 read by 0x0045F4E0/0x0045F820); int minLod +0x84 (0x004600B0
  `mov eax, [esi+0x84]` compared with g_graphicsDetailLevel).
- Graphics::MaterialEffectPass: FrameBufferEffect* effect +0x114 (0x00505D40 stores the loaded effect, deletes the old one);
  ECDynArray<FrameBufferStage*> stages +0x118 (0x00504AE0 `mov eax, [ebx+0x11c]` first, `[ebx+0x120]` last; 0x00505D40 reserves it from GetStageCount).
- Graphics::GraphicsDriver vftable 0x00B2DF1C, 71 slots (0x00 to 0x114); offsets as in include/Graphics/GraphicsDriver.h, each the same
  slot in the 0x00B2E174 and 0x00B5834C tables.
