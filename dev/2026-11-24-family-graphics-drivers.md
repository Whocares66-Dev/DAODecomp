# Family graphics, driver half (2026-11-24)

## Done

- include/Graphics/GraphicsDriver.h: all 98 vftable slots of 0x00B2DF1C (it had 70), pure / non-pure as the exe's table,
  abstract return types (SwapChain, IViewport, Batch, RenderTarget, Texture2D ...) forward declared, parameters from the
  `ret N` of the overrides and the matched views. `DisplaySettings` (12 bytes, returned by value) in
  include/Graphics/DisplaySettings.h. Base destructor is inline (`{}`): the Threaded destructor stores the base vftable itself.
- include/Renderer/ThreadedGraphicsDriver.h (size 0xC, 98 slots): the 88 function files moved onto it. A forwarding
  override (`mov ecx,[ecx+4]; mov eax,[ecx]; mov eax,[eax+N]; jmp eax`) is
  `return wrappedDriver->Name(args);` with the real signature: VC8 compiles it to the same jmp (the old views declared
  no parameters to get that). vtable calls are real virtual calls. SetShaderConstants 0x00A23AD0 and
  SetShaderParameterData 0x00A23A40 (jmp thunks in the vftable) are the virtuals forwarding to the overloads taking
  `const void*` at 0x00A23780 / 0x00A236C0.
- include/D3DDriver/D3DGraphicsDriver.h (109 slots, members from the constructor's view: stateCache is a
  D3DDeviceStateCache, parameterCopy a D3DDisplaySettings*), D3DRenderTarget.h (0x58), D3DSwapChain.h (0x28).
  D3DDisplaySettings.h now holds the 0x48-byte block's proven fields. Graphics::RenderTarget is its true 0x20 bytes
  (the D3D members that were padded into it moved to D3DRenderTarget). Graphics::Batch slot 1 returns the flags (unsigned).
- Real D3D9 interface calls replace the raw vtable casts (SetScissorRect, Set*ShaderConstant*, SetRenderTarget, GetDisplayMode ...).
- Files: 57 D3DGraphicsDriver files on the real header; Sweep: 2 onto D3DRenderTarget.h, 4 onto D3DSwapChain.h.
  tools/move_view.py only recognises a class block at column 0 and leaves `namespace X { #include }` for a namespaced
  class: pass `--sub 'namespace D3DDriver \{\s*(#include "D3DDriver/X.h")\s*\}=>\1'`.
- Lesson: copying a pointer parameter into a typed local (`D3DBatch* b = (D3DBatch*)p_`) changed StretchRect's load order;
  cast inline.

## Name evidence (library, not sent)

- Slot 91 (0x16C): Graphics::GraphicsDriver 0x0053A950 is `vfunction91`, ThreadedGraphicsDriver 0x00A22170 is
  `LockTexture` (named from Engine.dll). One virtual, one signature: the base's name should be LockTexture. Until then a
  TU emitting the Threaded vftable fails on the name, so ThreadedGraphicsDriver's constructor 0x00A221E0 and destructor
  0x00A222D0 stay on their private views (they match), and the class is not folded.
- Slot 61: base 0x00868150 `ExtractMeshData`, D3D 0x0086B610 `LoadMeshFromXFile`: header uses LoadMeshFromXFile.
- 0x00A23780 and 0x00A23AD0 share the name SetShaderConstants (same for SetShaderParameterData 0x00A236C0 / 0x00A23A40);
  declared as overloads (`void*` virtual, `const void*` the body).

## Left

- Threaded LockBuffer 0x00A22E60 / UnlockBuffer 0x00A22EA0: the buffer is a RenderStream whose +0xC/+0x10/+0x14 are
  size/offset/flags dwords; Graphics::RenderStream's Triple has a bool at +0x14. Private views stay.
- D3D driver files still private: DrawBatchIndexedRange (needs D3DBatchIndex.h), CreateBatch / CreateIndexedBatch
  (VertexStreams std::vector stand-in), Create{Pixel,Vertex}Shader* (D3DVertexShader.h / D3DPixelShader.h carry `namespace std`
  stand-ins and clash with the real STL), ToggleFullscreen (needs D3DGraphicsDriverManager.h), ResetDevice / Release / Restore /
  Unregister / RegisterResetable (resetables is ECDynArray<D3DResetable*> with std-vector stand-ins, D3DUmbraRenderer.h still
  has its own driver view), PackColor (0x00559620 `#include`s the .cpp), ctor 0x0086BA80 on the real header.
- Not started: IG's movie cluster, g_graphics callers, IRenderableNode, IPartitionUmbraCommander/EclipseUmbraCommander,
  D3DGraphicsDriverManager (needs CD3DEnumeration / D3DDeviceCombo headers), D3DBatchIndex, Renderer::Renderer,
  FrameBuffer* beyond the existing headers. consolidate_class.py cannot run on a class whose header is hand written (it
  regenerates the header from the files' views); scratch/merge_class.py + tools/classcheck.py gave RTTI pass, size pass,
  compile pass and all but the slot-91 name for ThreadedGraphicsDriver.
