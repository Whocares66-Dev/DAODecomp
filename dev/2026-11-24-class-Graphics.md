# Class-first Graphics (C3)

## Group 1: Renderer/ICameraInternal.h onto the real Math::Matrix4x4f

- ICameraInternal.h: private `Math::Matrix4x4f` and `Renderer::Matrix4x4f` removed; includes Math/Matrix4x4f.h.
- Math/Matrix4x4f.h: `ToQuaternion` returns its out parameter (ICameraInternal::GetOrientation 0x004656D0 tail-returns eax from 0x004D33F0); `Inverse` 0x004662D0 is `__thiscall` ret 8 with `this` unused (UpdateUmbraCamera loads ecx before the call), not a static `__stdcall`.
- GetProjectionMatrix 0x00465AA0 builds its return in a local and assigns (operator= is the four-movaps copy); a header copy constructor made Object::UpdateTransforms and ObjectNode::UpdateUmbraObjectBounds lose their rep movsd copies, so none was added.
- UpdateUmbraCamera 0x00466A20 lost its `#define ToQuaternion` declaration shim.
- Measured: 206 units over Matrix4x4f.h and ICameraInternal.h reach, against HEAD exported with git archive; no MATCH lost, none worse.

## Not done (scope grew to the families brief mid-run)

EclipseUmbraCommander (needs a real Graphics::IRenderableNode header: Graphics.h holds a partial `Graphics::IRenderableNode` inside `class Graphics`, ObjectNodeMesh.h, LightManagerDefault.h and the commander header each hold another), PHYBuilder renames/PHYToBlueprintBuilder, MaterialStateOverride and the Material* builders, Construct*Task, CSpeedTreeWind.
