# Dirty headers, half D2 (Graphics/, Renderer/, D3DDriver/, GraphicsStructures/, gfx/, GFx*, *Scaleform*)

Workgraph dirty count (whole tree): 113 before, 109 after (this branch).

## Done (each checked over its whole reach, no MATCH lost against master-db)

- Graphics/MaterialStateOverride.h: now only the override class over ECDynArray, MaterialPassStateArray/PassBinding.
  MaterialObjectInstance/MaterialSemantic are forward-declared only (the three MaterialObjectInstance units keep their
  own partial views of that class, so including the real one would collide). Members the exe calls were added to
  MaterialPass (GetStateBlockRef, FindStateBlockEntry, SetStateOverride), MaterialState, MaterialPassStateArray
  (const Clear, GetDword_0x0), ResourceHandle (GetDword_0x0). 14 units.
- GraphicsStructures/ConstructObjectTask.h: real Multithreading/Task.h and ECString. ConstructLightmapForExistingModelTask.h
  and two consumers lost their `#define std` isolation.
- Graphics/MaterialStateManager.h: real MaterialState (gained CreateDeviceStates, SetMaterialObject, GetAddress_0x38,
  FUN_00423DF0, GetDword_0x4C, IsValid) and SynchSafePointer; General::SafePointer::Assign was `sp = 0`.
- Side effects: CExteriorChunk::~CExteriorChunk now MATCHes (was name-only 4), ChunkTile.h lost its std::vector<unsigned> copy.

## Findings worth keeping

- The exe's `vector<X>::_Tidy`-only destructors need `template<> __declspec(nothrow) void std::vector<X>::_Tidy();` plus
  `template<> inline ECBase::ECDynArray<X>::~ECDynArray() {}`; a plain declaration adds an unwind-state store.
- 0x005C91F0 (library: std::vector<?>::begin) returns the first element or 0 (checked &front()): call it through a
  pointer-to-member cast of an explicit specialization declaration of vector<MaterialPass*>::begin.
- 0x0053CC40 `Attribute::Get` folded getter is MaterialObjectInstance::GetSemantic here (field +0xC).
- Name for the library: 0x00577310 is ECDynArray<MeshLightmapRecord>::Clear(bool) (byte arg, like 0x004F3BA0), not
  std::vector::_Tidy; ConstructObjectTaskTypes::vector in ConstructObjectTask.h stays until it is renamed.
- Mutex.h pulls intrin.h: a unit must include MaterialState.h (or anything with Mutex.h) before MaterialTechnique.h (windows.h).

## Not done, and why

- GFxLoaderImpl.h / GFxFont.h / GFxTextureGlyphData.h (root): the root GFx family and include/gfx/ are two parallel
  declarations of the same classes (GFxLoaderTask, GFxTask, GFxResourceData ...). Forwarding the root header to
  gfx/GFxLoaderImpl.h breaks 3 of 16 units with redefinitions. Needs the root family migrated to gfx/ as one job.
- Graphics/MaterialObjectBuilderXML2.h, MaterialStateBuilderXML2.h: stand-in ECString/wstring/vector whose out-of-line
  call shapes the 2+7 matched bodies depend on; each needs its bodies re-matched on ECString/ECDynArray.
- D3DDriver/D3DVertexShader.h (and D3DPixelShader.h): Graphics::Shader is declared twice (Token-based vs Graphics/Shader.h);
  needs real Graphics/VertexShader.h and PixelShader.h first.
- GraphicsStructures/PHYToBlueprintBuilder.h: stand-in non-template SynchSafePointer and a PHYBuilder whose 78 slots
  differ in signature from GraphicsStructures/PHYBuilder.h; 790-line unit.
- GUI/ScaleformAtlas.h, ScaleformAtlasReader.h, Renderer/FrameBufferEffects.h, GraphicsStructures/Font.h: not started.
