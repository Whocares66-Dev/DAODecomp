# Cluster HB: Graphics / GraphicsStructures / Physics / Renderer headers

Measured per group over the union reach of the changed headers plus the changed files, against master exported with `git archive`: no MATCH lost, nothing worse, every unit compiling.

## Done

| Header | Evidence |
|---|---|
| GraphicsStructures/SpeedTreeInstance.h | private Quaternion, CInstancePhysicsNode, Math::Vector3f/Matrix4x4f copies replaced by Quaternion.h, CInstancePhysicsNode.h; `SetOrientation(Quaternion*)` |
| GraphicsStructures/SpeedTreeForest/ModelGroup.h | `std::vector<unsigned>` stand-in replaced by `ECDynArray<SpeedTreeInstance*>` (4-byte elements: the count constructor 0x0040D610 is folded) |
| GraphicsStructures/SpeedTreeModel/KindGeometry.h | the `std::_Tree`/Map/FixedArray stand-ins replaced by Map.h and FixedArray.h (`indices.count`) |
| Physics/MaterialPrototype.h, PhysicsWorld.h | real headers (previous agent); `ReleaseScene` takes `IPhysicsScene*` (the delete goes through the scene's own virtual destructor) |
| Graphics/ICamera.h | slots settled from the exe's vftable 0x00AE7C1C: pure 1-5, 8-21; stubs 6 (empty `SetNearFar`), 7 (`GetAspectRatio`, `fld1; ret`), 22-26 (`vf58`, `CreateGuiScene`, `SetScene`, `GetSubmissionQueue` returning a SubmissionQueue*, `vf68` returning 3). Names of 3/17/20/21 (`SetFieldOfView`, `UnprojectScreenPoint`, `GetFrustumCorners`, `GetFrustumPlanes`) come from the PerspectiveCamera overrides. The destructor is inline: ICameraInternal's destructor inlines it, and the out-of-line copy 0x004657A0 is emitted by ICameraInternal.cpp (annotated by name), so ICamera.cpp is gone |
| Renderer/ICameraInternal.h | private ICamera copy removed, includes Graphics/ICamera.h; `GetSubmissionQueue` returns `SubmissionQueue*` |
| Graphics/ISceneInstance.h | copies of ICamera, IAnimatable, PhysicsWorld, ICameraInternal removed (forward declarations; ISceneInstance.cpp includes the real ICameraInternal.h and PhysicsWorld.h; real `Graphics::IAnimatable` slots 6/8/18) |
| Graphics/Shader.h | private `D3DDriver::ShaderConstantTable` replaced by the real header; `GetParameterByName(const std::string&)` (tail jump to 0x0087A0A0) |
| Graphics/MaterialPassStateArray.h | private ResourceHandle replaced by ResourceHandle.h |

Includers fixed because they broke: the SpeedTree units (private ECDynArray/vector copies, `_Count`, `TreeQuaternion`), CastCursorRay, DebugWorldSpaceTextFloaty, PerspectiveCamera, FrameUpdate (their `#define ICamera ...` / `Slot14()` shims removed).

## Left, with causes

| Header | Cause |
|---|---|
| Graphics/MemoryFootprintTally.h (and Shader.h's dependence) | the exe calls `std::set<unsigned>::Contains` 0x008704D0 and `Insert` 0x00870780, which are not std::set members (the real set's find/insert compile inline, 155 bytes against 108); a wrapper type cannot be proven from the exe |
| GraphicsStructures/AgeMapKey.h | `color` is an unaligned (0,0,0,0)-constructed 16-byte value assigned from the unaligned origin static (0x00456320): Math::PointUA4f gets within 6 bytes (the last two scale stores order differently from the stand-in's memcpy assignment); no real type with a zeroing constructor and a memcpy-like copy found |
| Graphics/MaterialStateManager.h | ECDynArray vectors: `ApplyState`'s out-of-line `GetRange` (0x004FBEE0) is named `std::vector<MaterialSamplerState>::GetRange` by the library, which the checker reports WRONG against `ECDynArray<>::GetRange`; Graphics/MaterialSamplerState.h also lays `index` at +0xE and is 0x40 bytes, the exe's element is 0x44 (index +0x10); LoadDefaults 0x004FBBD0 does not match on master either |
| Graphics/MaterialStateOverride.h | built on partial MaterialObjectInstance/MaterialState/MaterialPass/MaterialTechnique/MaterialSemantic/SmartData::Attribute classes (`GetDword_0x0` stubs, a StateBlockRef union); the real headers lack those members |
| Renderer/FrameBufferEffects.h | the real Graphics/RenderTarget.h lays fields past +0x18 that D3DRenderTarget (no header, its own copy) places at +0x20..; replacing the copy moves D3DRenderTarget's destructor; FBRenderTargetResource.h redefines TexManager::TextureManager |
| Renderer/IGenericMeshFrustumCuller.h, CShadowCasterCuller.h, ICuller.h, EclipseUmbraCommander.h | the three culler headers define ICuller/IGenericMeshFrustumCuller incompatibly and the .cpp files rename them with `#define`; ICuller's destructor needs the same inline-plus-annotated-copy treatment as ICamera; IObjectStandIn/IObjectNode/IRenderable are stand-ins for the object interface, not yet settled |
| GraphicsStructures/SceneCamera.h, Renderer/OrthogonalCamera.h | their ICamera/ICameraInternal copies declare `void*` returns (`GetForward` etc.) where the matched ICameraInternal has `void`; the two cannot both override one slot, so the bytes of the SceneCamera overrides have to be re-read first |
| GraphicsStructures/ConstructObjectTask.h, ConstructLightmapForExistingModelTask.h, ConstructMorphMergeObjectTask.h | ObjectParams has three more private copies in .cpp files, Task::RunInline differs (`RunInline(float)` in the copies, none in the real Task), and ChunkTile.h/AnimModelLod.h reach the same classes |
| GraphicsStructures/PHYToXMLBuilder.h, PHYToBlueprintBuilder.h, PHYBuilder.h | the named 78-slot PHYBuilder lives in the two builder headers while PHYBuilder.h has `slotN` names and an out-of-line destructor (0x005ACEC0, would need the inline-plus-annotation treatment); PHYToXMLBuilder.cpp's 47 functions are written against a stand-in `std::vector` with iterators and a stand-in `ECString` (`text.capacity`, `Assign`, `Format`) |
| GraphicsStructures/CSpeedTreeWind.h, CSpeedTreeWind/WindInstance.h | the two headers hold different partial views of CSpeedTreeWind; the first defines a 16-aligned global `Vector3` (a Vector4f-like type with a movaps copy) that clashes with the real 12-byte Vector3, and CSpeedTreeWind.cpp redefines `Vector3::UnitX` |
| Graphics/MaterialObjectBuilderXML2.h, MaterialStateBuilderXML2.h, GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h, MorphNodeXMLBuilder.h, Font.h | not attempted (time): they sit on the same partial Material* classes and XMLBuilder copies as MaterialStateOverride |
| Renderer/EclipseUmbraCommander.h | 25 copies, dependent on FrameBufferEffects.h and the culler headers above |
