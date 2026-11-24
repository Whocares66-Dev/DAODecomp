# Cluster MT: the Graphics/Material* headers (2026-11-24)

Branch `worktree-agent-adc6b3223b431789c`, off master d3b172d80. Measured with `scratch/mt/measure.py` (every unit
reaching a Graphics/Material* header or a changed header, plus changed files; master exported with `git archive` and
checked the same way; compared by address across files): **559 -> 572 MATCH of 628, 14 better, 1 worse (StartElement
no longer compiles, see "Not done")**. No stand-ins added.

## Done

### The art parameters: one source file restored, one header per class
The exe interleaves MaterialArtParameter, Texture, Float, Vector4f and Matrix4x4f functions by kind over
0x0050F070..0x0050F670, and the subclass constructors keep `this` in edx across the call to the base constructor
0x0050F250 (its body visible): one original source file. Restored as `src/Rendering/MaterialArtParameter.cpp`
(31 functions, all MATCH except SetDefault 0x0050F540, name only, see below); the four split files and their three
private `MaterialArtParameter` constructor copies are gone. 0x00920030 (`lea eax,[ecx+0x14]`, far away in Scaleform's
range, the library's MaterialArtVector4f::GetValuePointer) is its own file.

| Class | Evidence | Header |
|---|---|---|
| MaterialArtParameter | vftable 0x00AF4FD8 (9 slots: GetType pure, five no-op setters, Validate 0x0050F2A0); ctor 0x0050F250: flag4/nameId/valid, 0x10 bytes | MaterialArtParameter.h (+ HasDefault, folded at 0x004ECF60) |
| MaterialArtTexture | vftable 0x00AF5060; 0x34 bytes; samplerName at +0x14 is a pool char string (assign 0x004C1670 of ECString::ToNarrow) | MaterialArtTexture.h (its MaterialArtParameter copy gone) |
| MaterialArtVector4f | vftable 0x00AF508C; values = ECDynArray<Math::Float4> (ctor 0x0046C3B0, Clear 0x00507F00, push_back 0x00507D70) | MaterialArtVector4f.h (its MaterialArtParameter copy and fake vector gone) |
| MaterialArtFloat | vftable 0x00AF5000, slot 9 min (folded 0x00977C30), 10 GetMax, 11 value address | MaterialArtFloat.h |
| MaterialArtMatrix4x4f | vftable 0x00AF5034, slot 9 matrix address | MaterialArtMatrix4x4f.h |
| MaterialArtEffectTexture | vftable 0x00AF44F4; names are ECStrings (operator= 0x004C2AB0) | MaterialArtEffectTexture.h (4/4 MATCH, was 3) |

New `Graphics/MaterialParameterNames.h`: the three members the art parameters call (Get 0x00506CD0, GetOrAddId
0x00506D40, GetName 0x00506870); its fields are not declared yet (its own units 0x005067A0.. carry layouts).

The art TU defines `inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}` like 48 other units: the interface's
destructor is empty and inline in the original (every derived destructor ends with the vftable store, no call).
IMemoryFootprint.h declares it out of line; fixing the header reaches ~225 units (a separate, measured step).

### Users moved onto the real art headers
- MaterialObject::ApplyParamDefaults 0x005028C0: MATCH (was name only): the parameter list is
  ECDynArray<MaterialArtParameter*>, the vector values ECDynArray<Math::Float4>, the per-class value pointers called
  through their own slots; its renames and private vector/ECDynArray gone (its private MaterialObject stays: 39 units
  carry one, a cluster of its own).
- EditorCommands::PasteFromClipboard 0x00998AF0 includes the real header (no namespace-wrapped copy).

### Two builder classes on the real ECString
- MaterialParamTemp (0xD8 bytes, ctor 0x0050AA90 kind 0x20): 12/12 MATCH (was 7).
- MaterialEffectParamTemp (0xC0 bytes, ctor 0x00509DD0 kind 0x800): 8/8 MATCH (was 3).
  Their name (+0x24) and default/effect-name (+0x40) setters are folded with MaterialPassTemp's SetVertexShader
  0x00509610 / SetPixelShader 0x005093A0; the units now call their own setters (the checker accepts the fold) instead
  of casting `this` to MaterialPassTemp.
- MaterialBuilderXML2::EndElement 0x0050C7E0 (MATCH) and MaterialParamSetTemp.cpp (6/6) include them plainly;
  EndElement's private std::vector/wstring/ECDynArray are gone (real ECDynArray; the parameter lists are iterated
  through const views, which is what the exe's const_iterator calls show).
- MaterialTechniqueTemp.h: its `std::wstring` forward declaration is skipped once the real <xstring> is in.

## Not done (blocks the merge)
- **MaterialBuilderXML2::StartElement 0x0050D090 no longer compiles.** It includes every builder header plainly;
  the converted two bring the real <string>, the others still declare legacy std::wstring/vector/ECString/
  ECDynArray/SynchSafePointer in the real namespaces. Fix: convert the remaining builder headers (MaterialTemp,
  MaterialSemanticTemp, MaterialLogicTemp, MaterialLogicTestTemp, MaterialTechniqueTemp, MaterialPassTemp (its fake
  _Tree/Map), MaterialInternalParamTemp, MaterialParamSetTemp, MaterialRequiredStreamTemp, MaterialEffectStageTemp,
  MaterialParamSetRef, and Material.h) the way MaterialParamTemp went. Better still, restore the builder's source file:
  0x00508D50..0x0050D8xx is one unit (every Temp class's ReadAttributes, setters, constructors and Build interleaved
  with MaterialBuilderXML2's own functions), i.e. MaterialBuilderXML2.cpp; that removes both hubs' rename blocks.
- Material / MaterialSemantic / MaterialTechnique / MaterialLogicBlock (Material.cpp's 9 name-only failures are its
  private vector), MaterialStateOverride, MaterialPassStateArray, the shader headers: not started.

## Names (for addr-lib-agent, via the coordinator)
- 0x004D4DD0 (Math::VectorUA4f::VectorUA4f(x,y,z,w)) is also Math::Float4::Float4(float,float,float,float):
  MaterialArtVector4f::SetDefault 0x0050F540 is byte-identical with a Float4 local (no destructor runs, so it is not a
  VectorUA4f) and fails only on that name. Float4.h already records the fold.
- 0x00920030 (`lea eax,[ecx+0x14]; ret`), named MaterialArtVector4f::GetValuePointer, sits in Scaleform's range and
  EditorCommands::PasteFromClipboard 0x00998AF0 calls it on a Scaleform object: a Scaleform getter folded with the
  vector parameter's slot 9; its own name is unknown.
- 0x004ECF60 (G2DA::IsLoaded) is also MaterialArtParameter's default flag getter (`mov al,[ecx+4]`), called by
  ApplyParamDefaults (it matches with the fold already).
