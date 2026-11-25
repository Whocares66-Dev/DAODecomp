# Class-first Graphics (C3)

## Group 1: Renderer/ICameraInternal.h onto the real Math::Matrix4x4f

- ICameraInternal.h: private `Math::Matrix4x4f` and `Renderer::Matrix4x4f` removed; includes Math/Matrix4x4f.h.
- Math/Matrix4x4f.h: `ToQuaternion` returns its out parameter (ICameraInternal::GetOrientation 0x004656D0 tail-returns eax from 0x004D33F0); `Inverse` 0x004662D0 is `__thiscall` ret 8 with `this` unused (UpdateUmbraCamera loads ecx before the call), not a static `__stdcall`.
- GetProjectionMatrix 0x00465AA0 builds its return in a local and assigns (operator= is the four-movaps copy); a header copy constructor made Object::UpdateTransforms and ObjectNode::UpdateUmbraObjectBounds lose their rep movsd copies, so none was added.
- UpdateUmbraCamera 0x00466A20 lost its `#define ToQuaternion` declaration shim.
- Measured: 206 units over Matrix4x4f.h and ICameraInternal.h reach, against HEAD exported with git archive; no MATCH lost, none worse.

## Not done (scope grew to the families brief mid-run)

EclipseUmbraCommander (needs a real Graphics::IRenderableNode header: Graphics.h holds a partial `Graphics::IRenderableNode` inside `class Graphics`, ObjectNodeMesh.h, LightManagerDefault.h and the commander header each hold another), PHYBuilder renames/PHYToBlueprintBuilder, MaterialStateOverride and the Material* builders, Construct*Task, CSpeedTreeWind.

## Group 2: Graphics/IRenderableNode.h

- One header for the renderable-node interface (0x2C bytes): 35 slots read from its own vftable 0x00AF7554 and the derived tables (ObjectNodeMesh +0x180 table 0x00AF8E7C, emitter and emitter-group tables); destructor last (slot 34, 0x88). Pure: GetName 0x10, Render 0x14, GetKind 0x1C. Slots whose library name is `Graphics::IRenderableNode::X` for the mesh's override (GetPrimitiveCount, GetVertexCount, GetWorldMatrix, GetModelWorldMatrix, GetMaterialInstance, GetUserParamName, SetVector4ArrayParameter, SetVectorParameter, SetFloatParameter, SetTextureParameter, RemoveTextureParameter, GetTextureDefaultName, GetRoomId, GetOwnerRenderable) are non-pure so the derived classes inherit those names. The +0x10 and +0x1C slots of the mesh table are adjustor thunks to ObjectNode's GetName/GetKind: ObjectNodeMesh declares both once.
- Layout: +4 `Data` (unk4, unk8, stamp=-1; ClearDword_0x0 then the stamp store), +0x10 ECDynArray<unsigned>, +0x20 umbraBlock, +0x24 flags (0x20000), +0x28 -1. The inline constructor is the one ObjectNodeCloth's file proved.
- Moved: ObjectNodeMesh.h (now declares the overrides; ~ObjectNodeMesh 0x0055B280 MATCHes with all vftable checks), LightManagerDefault.h, 21 function units (flags/SyncUmbraProperties/GetOwnerRenderable/parameter setters, Object node walkers).
- Left on private copies, with cause: units that embed `Graphics::IRenderableNode` by value in a private ObjectNodeEmitter (UpdateDistanceFade, Group Render/UpdateBonePalette/RenderPasses): need the real ObjectNodeEmitter classes; Object::* units that call slots through `void*` or private ECDynArray copies (ApplyTintColor, SetLightmapOnMeshNodes, ApplyRemoteMaterial, ...): need MaterialObjectInstance members; constructor units of Emitter/Sprite/Cloth/Weapontrail/Terrain/VFXMesh: need every override declared per class (the aux vftable check). IPartitionUmbraCommander.h (Renderer, IG's) still has a copy with the same data fields (`IRenderableNode_data` = `Data`).
- EclipseUmbraCommander.h: not converted. It also carries private Graphics::GraphicsDriver, Eclipse::IGraphics (GetRenderer at +0x60), Renderer::Renderer and FBRenderTargetResource copies (IG's classes), and EclipseUmbraScene as a camera-only view (the Scene constructor file redefines the class under a #define). Needs an EclipseUmbraScene.h (14 files) and GraphicsDriver::SetRenderState(unsigned, unsigned) / Eclipse::IGraphics slot 0x60 named by IG first.

## PHYBuilder slot names

Slots 12/29/30/40/41 are EndCollisionObject, AddShape, CancelShape, AddJoint, CancelJoint in PHYBuilder.h and PHYToXMLBuilder (header and cpp); the four units reaching them are unchanged. PHYToBlueprintBuilder.h onto PHYBuilder.h: not done; its base signatures differ from PHYBuilder.h (typed `__m128*` parameters, SynchSafePointer return) and the eight missing joint-prototype headers (only PrismaticJointPrototype.h exists) must be written first.

## Not started

MaterialStateOverride and the Material* builders, Construct*Task / ObjectParams, CSpeedTreeWind SetStrengthAndDirection.
