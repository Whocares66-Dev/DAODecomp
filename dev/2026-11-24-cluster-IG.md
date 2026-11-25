# IG: Eclipse::IGraphicsInternal consolidation (2026-11-24)

Header: include/Eclipse/IGraphicsInternal.h (size 0x188, vftable 0x00AF6D2C, 65 virtual slots + dtor at slot 65),
base include/Eclipse/IGraphics.h (slots 0..33 only).

Evidence for the base split: slot 32 CreateModelNode (0x527EF0), slot 33 CreateModelNodeFromNames (0x528170), slot 34
CreateModelNode (0x5275C0). MSVC groups same-name overloads of one class next to each other, so the two CreateModelNode
cannot be in the same class: IGraphics ends at slot 33, IGraphicsInternal adds slot 34 on. ~IGraphics (0x005272A0) is
non-virtual (called directly from the constructor's EH funclet).

Field layout: constructor 0x0052AC20 (matches on the real header: ECDynArray, Mutex, Event, ECString, DefaultSet<GuiMovieEntry>).
+0x15C and +0x174 are both ECDynArray<unsigned>; DeferDelete 0x529C00 pushes onto +0x174 (deferredDeletes).
+0x94 is the screenshot sequence string, +0xD0 the string SetString_0xD0 assigns.

Graphics.h: `class Graphics` is now `namespace Graphics`; its statics are free functions. SetMaterialOpacity 0x4F4900 is
Graphics::MaterialStateOverride::SetMaterialOpacity (src/Rendering/0x004F4900_...); SetMaterialGlobalFlag(int) 0x572610
is `__stdcall` (ret 4, ecx unused, calls the cdecl bool overload without a tail jump). Graphics.h still carries a private
Graphics::IRenderableNode (virtuals + flags + SyncUmbraProperties) until include/Graphics/IRenderableNode.h lands.

Issue found: a class named Renderer::Renderer makes every `Renderer::X` inside namespace Renderer resolve to the class;
units that use `Renderer::Foo` in a member body of a Renderer-namespace class now write `::Renderer::Foo`.

Name evidence for the address library (not sent):
- slot 24 (0x60) Stub::GetDword_0x5C returns [this+0x5C] = the Renderer; callers use it as the renderer getter (vf60).
- slot 15 `GraphicsStructures::StreamDataXMLBuilder::GetFrequency` (0x587390) and slot 16 Stub::GetDword_0x50: IGraphicsInternal
  returns +0x54 / +0x50 (height / width; the constructor sets 0x300 / 0x400); the names read as the display size, not a frequency.
- 0x5275C0 and 0x527EF0 both named CreateModelNode; the vftable order above says they are not same-name overloads of one class.

Left (private views kept, recorded):
- GetDisplayEnumerator/GetScaleformRenderer/EndPillarbox/SetLoadingScreenRendering users (src/App/0x005E3980,
  src/GUI/0x0051A5D0, src/GameModes/0x006910D0, 0x006C76F0, 0x006C8EF0) carry their own std/ECBase stand-ins and cannot
  take the real header yet.
- The movie cluster (DisplayMovies 0x528640, DrawGuiMovies 0x5287B0, RemoveGuiMovie 0x529B10, AddGuiMovie 0x52B490,
  MarkMixGuiMoviesDirty 0x52BBA0) still use private std::set/GPtr stand-ins (their private IGraphicsInternal copies remain).
- include/Renderer/EclipseUmbraCommander.h keeps its private IGraphicsInternal stub (its two users carry std/ECString stand-ins).
- Units CreateTriangleMeshPrimitive 0x559620, SpeedTreeInstance.cpp, ReloadTextures 0x846E50 keep private views.
- ~55 callers still declare g_graphics as a private GraphicsDevice/GfxDevice class.
- Not done: GraphicsDriver::SetRenderState, the D3D*/Renderer*/FrameBuffer* families, consolidate_class.py run.

Update: slot 24 (0x60) is named GetRenderer in IGraphics.h/IGraphicsInternal.h (returns [this+0x5C]; folded stub, name not
compared). GraphicsDriver::SetRenderState(unsigned, unsigned) added to include/Graphics/GraphicsDriver.h (slot 0x9C, measured
over 139 files, no new failures). include/Renderer/IPartitionUmbraCommander.h still carries its private IRenderableNode,
std::vector and Stub0: its two users (src/World/IPartitionUmbraCommander.cpp, src/Rendering/0x00455580) use
`#define vector PartitionUmbraVector` / `#define Stub PartitionUmbraStub` and read IRenderableNode +4/+8/+0xC as
unk4/unk8/stamp, which must be mapped onto the real header's fields (+4 dword, +0xC stamp, +0x10 ECDynArray) first.
Also left on private IGraphicsInternal views (compile errors against the real header, each file has std/ECBase stand-ins):
DestroyScene 0x4068C0, ApplyChangedOptions 0x5E1370, CutscenePlayer ctor 0x7E10A0 and Update 0x7E3D30,
RebuildDragSelection 0x7121E0, GuiMovie::Reset 0x51A2F0, GUIPaperdoll Teardown 0x7B8D10, PHYToBlueprintBuilder.cpp,
UpdateUmbraCamera 0x466A20 (its vtable slots 0x3C/0x40 take 3 and 1 stack arguments, which GetFrequency/vf40 of the
IGraphicsInternal vftable do not; the global at 0x00C31650 may not be the graphics object there).
consolidate_class.py was not run: the movie cluster and the files above still define private copies.
