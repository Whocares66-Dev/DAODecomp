# Cluster TX: Graphics::TextureInternal and the texture headers (2026-11-24)

Branch off master f936acbc2. TextureInternal is now settled from its vftable, and each texture class has one declaration.
Over the 38 units that change or reach a changed header, MATCH went from 72 of 72 to 72 of 72. Both trees were checked
the same way: the master side was exported with `git archive`, then both ran `tools/daocheck.py --json`. Per address,
the two sides are identical. No stand-ins were added. Removed from `src`: 26 class copies (D3DTexture2D 14 times, plus
Texture2D, D3DTextureInner, Stub, IDirect3DTexture9, D3DTexture2DMemoryView) and 5 `#define`s (the TextureInternal and
LockSystemCopy renames in 0x00A22170, `throw()`, and TextureInternal.cpp's `source`/`emb24`).

## The class, from the exe

The tables were read from the exe: TextureInternal 0x00AF8A8C, TextureCubeMap 0x00AF8AF4, TextureVolume 0x00AF8B64,
Texture2D 0x00AF8BD4, D3DTextureCubeMap 0x00B2E88C, D3DTexture2D 0x00B2E91C and D3DTextureVolume 0x00B2E9AC. The
secondary tables are IMemoryFootprint's at +4, D3DTextureMixIn's at 0x00B2E84C (and per class), and D3DResetable's at
0x00B2E32C (and per class).

- **TextureInternal**: 0x24 bytes, from Token + IMemoryFootprint, with 21 slots. The fields are levels +8, kind +0xC
  (1 2-D, 2 cube, 3 volume), format +0x10 (the engine index), nativeTexture +0x14, registeredMemory +0x18, flag1C +0x1C
  and mutex +0x20. The slots were named from how the derived tables fill them:
  - 1 GetKind: +0xC, folded at 0x0053CC40.
  - 2 BindToStageIfValid and 3 BindToStage: pure.
  - 4 GetWidth, 5 GetHeight, 6 GetDepth, 7 GetEdgeLength and 9 GetPool: -1 in the base. The 2-D texture returns
    +0x44/+0x48/+0x5C, the cube +0x3C/+0x50, and the volume +0x3C/+0x40/+0x44.
  - 8 GetFormat: +0x10.
  - 10 GetBytesPerPixel: pure.
  - 11 vf2C: also +0x10; its use is unknown.
  - 12-17 WriteLevel/ReadRect/WriteRect/CopyRectFrom/LockTopLevel/UnlockTopLevel: `ret 0xC/0x10/0x10/0x14/0x10/0`.
  - 18 GetNativeTexture: +0x14.
  - 19 CollectResourceFootprint and 20 HasDeviceTexture: pure.

  `SetFormat(int)` is the folded setter of +0x10 (Stub::SetDword_0x10) that the three D3D create functions call.
- **Texture2D / TextureCubeMap / TextureVolume**: each adds slots 21-22 (LockLevel/UnlockLevel, LockFace/UnlockFace,
  Lock/Unlock), and each makes its own dimension slots pure. Texture2D's fields are systemCopy +0x24 and lockedSpan +0x28
  (0x2C bytes). `GetDynamicData(int, int*, LockedRect*)` fills the LockedRect and is no longer written over `int*`.
- **D3DTextureMixIn**: 12 bytes. Its slot 0 is GetBaseTexture (the device texture). Slot 1 is the destructor, declared
  pure but with a body at 0x008749C0. Fields: driver +4, and stateCache +8 (the driver + 0x1AC).
- **D3DTexture2D**, a new header: 0x68 bytes. width +0x44, height +0x48, deviceTexture +0x4C, usage +0x50, format +0x54
  (the D3DFORMAT), bytesPerPixel +0x58, pool +0x5C, +0x60 (0) and +0x64 (false). These were read from the constructor
  0x00874D60.
- **D3DTextureCubeMap / D3DTextureVolume**: 0x54 bytes each. Both override ReleaseForReset with a no-op (0x00455850).
  D3DResetable's own slot 1, 0x00868040, tail-calls OnDeviceLost.

## Headers

- Rewritten: Graphics/TextureInternal.h, Texture2D.h, TextureCubeMap.h, TextureVolume.h, D3DDriver/D3DTextureMixIn.h,
  D3DTextureCubeMap.h and D3DTextureVolume.h.
- New: D3DDriver/D3DTexture2D.h.
- Renderer/RenderCommandProcessorTask.h now includes Graphics/Texture2D.h in place of its TextureInternal/Texture2D copy.
- Removed from the D3D headers: copies of TextureInternal, TextureCubeMap/TextureVolume, D3DTextureMixIn,
  MemoryFootprintTally and ComReleaser. Their units now use Graphics/MemoryFootprintTally.h, whose `Add` takes an
  unsigned key, as D3DTexture2D's unit already did.
- Graphics/Shader.h and D3DVertexShader.h are not touched. Neither holds a TextureInternal copy. Their remaining
  copies are the shader cluster's (Graphics::Shader in D3DVertexShader.h and D3DPixelShader.h) plus Shader.h's dirty
  MemoryFootprintTally.h, so they are a separate step.

## Units moved

- 0x00874A00 and 0x00874A60 moved from TextureInternal.cpp to D3DTextureCubeMap.cpp, as D3DTextureCubeMap::BindToStage
  and BindToStageIfValid. D3DTextureVolume.cpp carries the volume's identical pair, unannotated. The linker kept one
  copy of each for both tables.
- Unchanged everywhere: the existing pattern for the mix-in destructor. It is inline where the destructors inline it
  (the cube, volume and 2-D destructor units define `inline ~D3DTextureMixIn() {}`), and it keeps its out-of-line copy
  in D3DTextureMixIn.cpp (0x008749C0). In the exe, 0x008749C0 is the COMDAT copy the constructors' unwind reaches. It
  belongs with the D3D texture translation unit when that is restored.
- Texture2D.cpp's `~Texture2D() throw()` became `~Texture2D()` with `<new>`. The nothrow `operator delete` is what keeps
  the destructor frameless.

## Left for later (not added, still there)

- Texture2D.cpp, TextureCubeMap.cpp and TextureVolume.cpp each define `TextureInternal::TextureInternal()` again,
  noinline, so that the derived constructors see its body (Texture2D's constructor keeps edx across the call).
  0x00554440..0x00554D50 is one original translation unit: TextureInternal, Texture2D, TextureCubeMap, TextureVolume and
  their deleting destructors. Merging the four files into it removes the three copies. That is the next step for this
  cluster, a TU restoration.
- The D3D textures (0x008749C0..0x008754C0 and 0x008760E0..0x00876530) look like one translation unit as well.
- Texture2D.cpp still has its file-local `std::wstring` stand-in (ReadRect's unused local).
- LockFace's rect and locked parameters are still `unsigned`, as the matched cube code and the DDS loader use them.

## For addr-lib-agent (checked in the exe)

- 0x00874A00 is named `Graphics::TextureInternal::BindToStage`, but it is `D3DDriver::D3DTextureCubeMap::BindToStage`,
  folded with `D3DDriver::D3DTextureVolume::BindToStage`. TextureInternal's slot 3 (0x00AF8A8C + 0xC) is `_purecall`.
  0x00874A00 fills slot 3 of D3DTextureCubeMap 0x00B2E88C and D3DTextureVolume 0x00B2E9AC. Its body calls slot 0 of the
  D3DTextureMixIn at +0x24 and reads that mix-in's stateCache at +0x2C, and TextureInternal is only 0x24 bytes. The same
  holds for 0x00874A60 (`...::BindToStageIfValid`, slot 2).
- Folds to record:
  - 0x008A4B30 (`NxConvexForceFieldShapeDesc::isValid`) is also D3DTextureCubeMap::HasDeviceTexture (slot 20; `cmp
    [ecx+0x40],0; setne al`, which matches 0x00874E50/0x00875230 at +0x4C/+0x48).
  - 0x0052AE60 (`Eclipse::IGraphicsInternal::GetCurrentScene`) is also D3DTexture2D slot 10, bytesPerPixel +0x58.
  - 0x004F6A80 (`Graphics::MaterialSemantic::GetTechnique`) is also D3DTextureVolume's mix-in slot 0, the device texture
    +0x48.
  - 0x0053CC40 (`SmartData::Attribute::Get`) is also TextureInternal slot 1, kind +0xC.

  The slot names (GetBytesPerPixel, GetBaseTexture, GetKind, ...) are inferred from the fields, not read from a string.
