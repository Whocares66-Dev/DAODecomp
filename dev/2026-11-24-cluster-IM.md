# Cluster IM: IMemoryFootprint's destructor; Resources.h (2026-11-24)

## IMemoryFootprint's destructor is inline (done)

Evidence from the exe:

- `Graphics::IMemoryFootprint::vftable` is 0x00AF26D4. 70 derived destructors store it themselves (e.g. ~MaterialObjectInstance
  0x004F53CD, ~Material 0x005038C7, ~Texture 0x0053C2EF, ~Object 0x0054F5CA): the base destructor is inlined into them.
- The out-of-line copy 0x00815870 is `mov dword ptr [ecx],0x00AF26D4; ret`. It has 2 calls and 78 jumps: 74 from the
  constructors' unwind funclets (0x00A6xxxx-0x00A7xxxx), 4 from TemplateShaderParam<T>'s destructors (0x0050FBB0, 0x0050FD00,
  0x0050FDD0, 0x0050FEA0), and calls from the scalar deleting destructors of MaterialTextureParam 0x00510710 and
  PhysicsControllerCapsule 0x008386E0.
- RTTI: TemplateShaderParam<float> (0x00AF50E8) and MaterialTextureParam (0x00AF52A0) derive from MaterialParam :
  IMemoryFootprint. MaterialParam's destructor is out of line (Graphics/MaterialParam.h); with the inline base destructor
  and an empty body it compiles to the same `mov [ecx],0x00AF26D4; ret`, so 0x00815870 is one body for
  ~MaterialParam and the out-of-line copy of ~IMemoryFootprint (identical-code folding). VC8 drops a class's own vptr store
  at the start of an empty destructor when nothing observable follows (probe: an implicit TemplateShaderParam<float>
  destructor compiles to only the base store).

Changes:

- include/Graphics/IMemoryFootprint.h: `virtual ~IMemoryFootprint() {}` in the class.
- 57 one-line `inline [Graphics::]IMemoryFootprint::~IMemoryFootprint() {}` workarounds removed (55 src units,
  Graphics/MaterialShader.h, GraphicsStructures/MeshChunk.h).
- src/Rendering/IMemoryFootprint.cpp: a COMDAT note for 0x00815870 (no body; it comes with the link), like
  0x00451B30 and 0x0055DD40.
- The four TemplateShaderParam<T> destructors are now `template<> TemplateShaderParam<T>::~TemplateShaderParam() {}` on the
  real Graphics/TemplateShaderParam.h (MaterialParam base), instead of a private class with an explicit base-destructor
  call. All four MATCH; the checker reports 0x00815870 as Graphics::MaterialParam::~MaterialParam (library:
  ~IMemoryFootprint), a fold for addr-lib.

Left: seven units still declare their own `class IMemoryFootprint` (ObjectNodeEmitterGroup x2, ObjectNodeVFXMesh x2,
ObjectNodeWeapontrail x2, LightState.cpp, two StringMap constructors, ObjectNodeTerrain): private views of several classes
each, their own cluster.

## Resources.h (not done)

Resources.h's `#ifndef DAO_ADOPT_AREA_LOAD_TYPES` block is Resources.cpp's private view of a dozen classes (Resource,
ResourceSource, ResMan, Stub, CClientExoApp, AddInsManager, EclipseGame, Aliases, ...). Tried:

- CClientExoApp: the real header gains `GetGameMode()` 0x005D5E70 (kept). Forward-declaring the class in Resources.h makes
  Resources.cpp include CClientExoApp.h, which brings SmartData/IAttribute.h's `class Stub` against Resources.h's own
  `class Stub` (C2011). 14 headers define their own `Stub` (the library's folded tiny functions): a shared Stub header has
  to come first. Reverted.
- ECResMan::ResourceSource: the real ECResMan/ResourceSource.h also defines a second private `class Resource` (name +0,
  refCount +0x38) beside Resources.h's (name +0, source +0x1C, size +0x30), and carries an ECString/std::wstring macro
  hack; its `name` is std::wstring while Resources::GetSourceName returns ECString. A real include/Resource.h (one Resource,
  both views' fields are compatible) and a settled ResourceSource::name type come first. Not attempted.

## Measurement

674 units (every unit reaching IMemoryFootprint.h, MaterialShader.h, MeshChunk.h or CClientExoApp.h, plus every changed
file) against an export of master 08315afee checked the same way (scratch/im/measure.py): master 1350 of 1440 MATCH,
branch 1349 of 1439; the one difference is 0x00815870, now a COMDAT set-aside. Nothing worse, everything compiles, no
stand-ins added.
