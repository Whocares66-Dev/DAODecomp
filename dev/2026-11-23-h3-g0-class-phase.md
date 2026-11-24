# Group 0 (helper H3): private class copies left for the class phase

Branch h3-g0. The real headers now hold what group 0 settled:

- `CCObject.h`: position +0x120, orientation +0x130, groundVector +0x1B0, groundHeight +0x1C0, aiLevel +0x2B0.
- `CCCreature.h`: own slots 112-116, physicsController +0x770 .. controllerCenterY +0x784, movementController +0xA30,
  ghost +0xC90.
- `MovementController.h` (new): 0x100 bytes, the fields its constructor 0x00A632D0 sets.
- `AnimBase.h`: rootMotion +0x80, data from 0x10.
- `ObjectNodeBlueprint.h`: translation, scale, bindMatrix, bindInverseMatrix.

Each header has offset and sizeof checks.

Units switched to the real headers, all MATCH:

- ComputeBindMatrices 0x005718A0
- PlayAnimationById 0x00A5E670
- Covers 0x0074DC40

The units below still define a private copy of CCObject, CCCreature, AnimBase, CCPlaceable or ObjectNodeBlueprint.
Each one waits on a blocker that is not the class itself.

## MovementPath.h's own `std::vector`

`include/MovementPath.h` (38 includers) declares `namespace std { template<class T> class vector {...}; }` for its
private `Pathfinding::Path`. Any unit that includes it together with `CCObject.h` or `CCCreature.h` (which bring in
`<vector>`) fails with C2977/C2953. `Path::Reset` calls `resize` on those vectors, so swapping in the real
`std::vector` changes code in its callers. `Pathfinding::Path` needs its real header first (`include/Pathfinding/Path.h`
exists).

- CCCreature::SnapToGround 0x006B1790
- CCCreature::UpdateMovement 0x006BB890
- CCObject::RequestPath 0x0073EA80
- GameModeDialog::Leave 0x006910D0
- PartyFollow::SlotLocation 0x007605B0
- CutscenePlayer::Update 0x007E3D30
- CCCreature::EyesLocal 0x006A1BF0
- CSSubActionHandler::JumpToObject 0x007A3C80
- CSSubActionHandler::ApproachMelee 0x007AA560

## Stand-in STL or containers in the unit

- AnimBase::AnimBase 0x00A60B50: its own `namespace std { template vector }`.
- AnimBase::~AnimBase 0x00A62300: a private `WStringMap`, explicit `std::` tree specialisations and
  `AnimWeightRequests` under `DAO_ANIMBASE_DEFINED`.
- AnimBase::PlayCurrentAnimation 0x00A5F9C0 needs the typed members:

  | Offset | Member | Type |
  |---|---|---|
  | +0x38 | treeRecords | WStringMap |
  | +0x64 | treeNames | std::vector of std::wstring (`StringList` in one copy) |
  | +0xF4 | mutex | Multithreading::Mutex |
  | after mutex | clipSoundHandles | multimap |
  | +0x120 | currentAnimName | std::wstring (`ECBase::ECString` in PlayCurrentAnimation's copy) |
  | +0x1D0 / +0x1EC | previousRootTree / currentRootTree | |

  The copies disagree on these types; settle them against the destructor's bytes.
- ObjectNodeEmitterBlueprint::ObjectNodeEmitterBlueprint 0x00561B10: its own `std::wstring` and `ECBase::ECDynArray`.
- ObjectBlueprint::InstantiateAsCrust 0x00567F80: its own `namespace std`.

## Macro renames around shared headers

- ObjectNodeBlueprint::UpdateNodeTree 0x00571670
- ObjectNodeBoneBlueprint::Instantiate 0x005B09A0 (`#define ObjectNodeBlueprint ObjectNodeBlueprintLayout`,
  `#define Graphics BoneGraphics`)
- PortraitRenderer::Setup 0x007F3E20 (`#define wstring SceneInstanceString` before ISceneInstance.h)
- GUIPaperdoll::Update 0x007B4BB0 (`#define Finish()`, `Negate()`, `NormalizedOrXAxis()`, and its own
  `SmartData::Attribute`)

## Other

- CCCreature::QueueMoveToLocation 0x0069EF30: it MATCHes on CCCreature.h, but needs `CDataArrays::SetFlag`, `SetFloat`
  and `SetVector`. `CDataArrays` is defined in three headers (`CGameEffect.h`, `Command.h`, `SubAction.h`). Declaring
  the setters in `CGameEffect.h` breaks CCCreature::RaiseAbilityImpact (C2666) and CCItem::ApplyProperty (C2535).
  Reconcile `CDataArrays` first.
- CCObject::OnPositionChanged 0x00697AE0 needs worldPositionX/Y (`SmartData::Attribute<float>` +0x88/+0x98) and
  animBase (+0x154) in `CCObject.h`, and `AnimBase::SetPosition`. Not done.
- PlayerSteering: the math fork's unit, left untouched.

## Header members not settled

- `ObjectNodeBlueprint.h` `meshChunk` +0xB8 (from 0x00597B8B) lies inside bindInverseMatrix's last row (0x00571926
  `movaps [esi+0xB0]`). It is removed; the 0x00597B8B object is probably another class.
- The bind matrices are `float[16]`, not `Math::Matrix4x4f`, until `GraphicsStructures/ObjectNode.h` stops defining
  its own `Math::Matrix4x4f`. Including `Math/Matrix4x4f.h` redefines it for ObjectNode.h's 117 includers.
- `MovementController.h` +0x20..+0x70 is raw storage: `MovementParameters` (`MovementParameters.h`) cannot be
  declared while `MovementPath.h` carries another record of that name.
