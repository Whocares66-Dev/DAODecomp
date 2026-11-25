# Family graphics, non-driver half (IG1)

## Done: the emitter node classes

New real headers (include/GraphicsStructures/): ObjectNodeEmitter.h, ObjectNodeEmitterBlueprint.h, ObjectNodeEmitterGroup.h,
ObjectNodeEmitterSprite.h (template over the particle type), ObjectNodeEmitterSpriteLinked.h (template), EmitterParameters.h.
The private emitter stub (pad-and-macro `ObjectNodeEmitter` plus `ObjectNodeEmitterBlueprint` in ObjectNode.h) is gone; units that
extended it with `#define emitterBlueprint ...` now use the real classes.

- ObjectNodeEmitter (0x500): ObjectNode + IRenderableNode at +0x180; AABB at +0x1B0, bounds +0x2F0/+0x300, blueprint +0x310,
  text +0x314, `params` (EmitterParameters, 0xE0) at +0x330, +0x410.. flags/target/sphere (real Math::Sphere +0x420), four
  Vector4f and three Quaternion at +0x450..+0x4C0, `shapes` ECDynArray of a 12-byte element at +0x4C4 (its constructor
  0x00541A10 and _Tidy are out-of-line specialisations declared in the header), splat object +0x4D8, update task +0x4E8,
  fade +0x4F4. Slots 33-39: InitializeDrawBatch, Update, RegisterPhysics, UnregisterPhysics, vf94 (NoOp), SpawnParticle,
  GetParticleCount, declared pure/virtual as the exe's table has them (the +0x180 table's UpdateBonePalette and RenderPasses are
  pure in the emitter, which the aux vftable check proves).
- The +0x180-table overrides that the exe compiles with the subobject `this` (GetOwnerObject 0x00541610, GetUserParamName
  0x0053EE90) are plain members of the emitter: VC8 folds the adjustment, so `return owner;` and `*out = emitterBlueprint->wsD`
  match. Both call for real blueprint members.
- EmitterParameters: flags0..3 (the blueprint's flags130..132 are memcpy'd in), dwords as floats, three 16-byte vectors
  v90/vC0/vD0 and the 16-byte `v50` (the target position) as Math::Vector4f. The flat `unk33C..unk400` fields the old units
  used are `params.unk0C..`.
- IRenderableNode.h: `Data` became `Head` (+4, clears through Stub::ClearDword_0x0) with `unk8` and `stamp` flat: with the nested
  struct the inline constructor kept a pointer to it in edi and stored the stamp through it; the exe stores it from esi. `Render`
  takes the context (ret 4 in every override). ObjectNodeBlueprint::vf80 returns the blueprint (the emitter blueprint's slot 32
  returns `this`; the ribbon constructors test `unk203` on it).
- Units now on the real headers, all MATCH: Emitter ctor/dtor, FadeIn/FadeOut, GetExportValue, GetOwnerObject, GetUserParamName,
  CollectResourceFootprint, BuildUpdateContext, LoadLiveParametersFromBlueprint, UpdateDistanceFade, UpdateParentTransform,
  EmitterParameters ctor, Sprite Render/RenderPasses/both constructors/both destructors, SpriteLinked both constructors and
  destructors, Group ctor/dtor/GetMemoryFootprint/Render/UpdateBonePalette/AddEmitter, Blueprint::CreateStandardEmitter
  (1059 bytes). Measured over the 169 units reaching IRenderableNode.h, ObjectNode.h, ObjectNodeBlueprint.h and ObjectNodeMesh.h
  against HEAD exported with git archive (6 jobs): no MATCH lost.

## Left, with causes

| Unit | Cause |
|---|---|
| Emitter::Lock/UnlockSplatBuffer, SubmitSplats | `SplatObject.h` lays +0..+0x10 differently from SubmitSplats' view (renderer/data/unk10); SplatObjectVertexPool has no header (14 members, a std::map at +0x4C). The destructor deletes it as EmitterRenderData: the library names 0x00540010 `EmitterRenderData::~EmitterRenderData` and the constructor `SplatObject::SplatObject`; one object, so the emitter deletes through a reinterpret_cast (name issue for addr-lib: one of the two names is wrong) |
| Emitter::Birth, ResolveAttachPose | Birth needs the Matrix/Vector3 statics under `FUN_` alternatenames and a 16-byte `EmitterVector`; ResolveAttachPose copies the dependency array with a private ECDynArray |
| Emitter::UpdateMotionFrames | with real members the compiler hoists `emitterBlueprint`/`targetNode` loads and inlines the vector copies; the old unit reproduces the exe with `volatile` members. Needs the evidence for why the exe reloads |
| Group::RenderPasses, SetEmitterCutoffOpacity | RenderPasses: the exe's per-iteration access is `*(it + i)` with a checked-iterator copy (`mov eax,ecx; lea eax,[eax+esi*4]`), ECDynArray::operator[] compiles to `mov edx,ecx; lea eax,[edx+esi*4]`; SetEmitterCutoffOpacity calls `std::vector<?>::end` 0x00599D50 out of line returning a pointer (real VC8 end() returns a checked iterator object) |
| Sprite/Linked/Mesh remaining units (UpdateParticles, Clear, SpawnParticle, Fill, CreateDrawBatch, RemoveParticleSwapLast...) | still on private copies via PhysicsSpriteParticle.h (its own `ObjectNodeEmitter`/`ObjectNodeEmitterBlueprint` stubs and `#define` renames). Move PhysicsSpriteParticle.h onto ObjectNodeEmitter.h next (needs `GetPhysicsMaterial`, `GetBlueprint`, `gravity` = `params.unk28`), then those units; ObjectNodeEmitterMesh and Weapontrail/Terrain/Cloth/VFXMesh headers are not started |
| Phase 3 (consolidate_class) | not run for any of these classes: each still has function files on private copies |

## Not reached

GraphicsStructures::Object (needs MaterialObjectInstance members), PHYToBlueprintBuilder, the Material* builders,
Construct*Task, CSpeedTreeWind::SetStrengthAndDirection and the rest of the half were not started.
