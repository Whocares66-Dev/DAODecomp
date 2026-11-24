# Cluster RH: retiring ResourceHandle (2026-11-24)

`include/ResourceHandle.h` is our invention ({void* target; bool weak;} with operator=); the library has renamed every
ResourceHandle to `Multithreading::SynchSafePointer<?>` (no string or RTTI supports the name). This pass moved the
foundation onto the real class; the header itself stays, for the reasons below.

## Done (measured over 183 units: every unit reaching ResourceHandle.h, SynchSafePointer.h, LightState.h,
MeshBuilderGFF.h, CommandCreateCreature.h, MaterialManager.h, MaterialStateManager.h, TextureParameterMap.h and
PHYToBlueprintBuilder.h, plus the CO-owned units, unedited): 386 -> 386 MATCH of 412, none worse, all compile.

- `include/Multithreading/SynchSafePointer.h` gains the members the exe shows, each out of line per T:
  MakeWeak 0x004FA0E0 (sets the weak byte, releases the strong count), CommitReference 0x00572810 (weak -> strong,
  acquires the count), Get 0x004621C0 (folded `mov eax,[ecx]`), operator== 0x00569130, an inline IsValid, the
  CopyFrom address 0x004F71A0 (the inline copy constructor's callee; 0x0054EB00 is that constructor's out-of-line
  copy), Release 0x00538F30, and a null default for the constructor 0x00534A70.
- `src/Rendering/ResourceHandle.cpp`: 0x004F4710 is now defined as `SynchSafePointer<T>::operator=` on the real class
  (explicitly instantiated for Graphics::Texture, its first user FBTextureResource's texture), MATCH.
- `include/Renderer/LightState.h`: its private `SynchSafePointer : public ResourceHandle` is gone; envMapHandle is
  `SynchSafePointer<Graphics::Texture>` (TextureManager::Load's result, the probe's env map). LightState.cpp 12/12
  (its private `class Graphics` holding nested interfaces became `namespace Graphics`; Fill keeps the two-statement
  probe-handle form the exe's call order needs).

## Why ResourceHandle.h can't go yet, by cause

1. **Per-T member families.** SynchSafePointer's members exist as separate, non-folded bodies for different T
   (constructor 0x00534A70 vs 0x004D7420, Release 0x00538F30 vs 0x004D7310 vs 0x00569ED0, operator= 0x004F4710 vs
   0x004D74A0). Our files encode this with a second private template (`TemporarySynchSafePointer` in
   MeshBuilderGFF.cpp: a temporary built by 0x004D7420 and assigned into a member built by 0x00534A70). So each
   handle's T must be settled from which family its members call, not from names; one real template with one T
   per use reproduces it only once those T are known. That is the next step's input: group the call sites by
   family (ctor/Release/operator= address) and map each family to its SynchSafePointerList<T> (the library names
   eleven: AnimationTree, ModelAnimation, Material, MaterialObject, MaterialPixelShader, MaterialState,
   MaterialVertexShader, Texture, Mesh, Morph, ObjectBlueprint).
2. **About 236 src files define their own SynchSafePointer** (templates deriving from ResourceHandle, a non-template
   class in PHYToBlueprintBuilder.h with an out-of-line copy constructor, a specialization in MaterialManager.h, a
   template with a default constructor in MaterialStateManager.h). ResourceHandle is their base; retiring it is
   the SynchSafePointer consolidation, not a rename.
3. **"ResourceHandle" names other things in several files:** Scaleform's GFxResourceHandle (0x0095E300 defines
   GFxResourceHandle::operator= as ResourceHandle::operator=; 0x0091BC00, 0x0091EBA0, 0x00960450 use it as a GFx
   handle: they belong on gfx/GFxResourceHandle.h), General::SafePointer subclasses (FrameBufferEffects.h,
   EclipseUmbraCommander.h, CommandCreateMorph.h; CommandCreateCreature's s_pendingHeadMorph is cleared through
   General::SafePointer::Assign), and AnimationTree.h's own 8-byte handle.
4. **CO-owned units include it directly** (Object_SetMorph, InstantiateAsCrust), so the header can't be deleted while
   cluster CO is open.

No struct-field T was settled this pass beyond Renderer::LightState +0x114 envMapHandle =
SynchSafePointer<Graphics::Texture> (0x0046B1E0 assigns it TexManager::TextureManager::Load's result).
