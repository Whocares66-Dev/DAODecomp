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
