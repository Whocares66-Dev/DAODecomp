# Cluster AC: the cutscene action headers (2026-11-24)

Off master ff589991b (GA merged). Measurement: scratch/ac/measure.py (GA's script: whole reach of the changed
headers, relative includes resolved, plus every changed src file), this tree against `git archive ff589991b` checked
the same way. Results in the Measurement section.

## Action.h: one Actor, on the real types

EC/Cutscene/Actor/Action.h carried private copies of ECBase::ECDynArray (with `_Tidy(char)`, a static `At`,
`using _Myfirst`), a global `Vec4`, `Quaternion`, `CutscenePlayer` and `EC::Cutscene::Curve`. All five are gone: it
includes ECBase/ECDynArray.h, Math/Vector4f.h, Quaternion.h, CutscenePlayer.h and EC/Cutscene/Curve.h. It still
defines EC::Cutscene::Actor (the only definition of that class) and Actor::Action.

- `Action::curves` (+0x18) is the real `ECDynArray<Curve*>`; `CurveAt(i)` is its operator[] (the private static `At`
  was operator[]'s body). ~Action calls `curves.DeleteAll(false)` directly.
- Actor's position members are `Math::Vector4f` (GetPosition, GetStageLocalPosition, SetStagePlace);
  SetStageLocalOrientation takes `const Quaternion&` (0x007CF6B0: the library's `float*`, same code).
- Declared on Actor (they were injected by `#define SnapToWalkmesh(...)` macros in ActionLinkToActor.h and Advance):
  Advance 0x007DA1E0, UpdateBetweenCategories, GetModelHandle 0x007D0640 (Graphics::IBaseObject*),
  GetStageLocalOrientation 0x007CF6F0, SetModelPlace 0x007CF450, SetOrientation 0x007CDDE0, nested ModelHandle/HookItem.
- Actor::Position (an unaligned 4-float at +0x70, +0x90, +0xE0) stays: it is Actor's own member type, not a copy.

Shared headers touched:
- CutscenePlayer.h: `skipMarkers` +0x190, ECDynArray<float> (structs.csv; ActionSkipMarker::ActionSkipMarker 0x007DCCCD
  adds its start time). The private view called +0x8 `firstSkipTime` (it is `runTime`) and +0x1D8 `activeCamera` (it is
  `cameraActor`): the units use the real names.
- EC/Cutscene/Curve.h: `Curve::HasVertices()` and `CurveListReader::HasKeys()`, inline: ActionSound::Update tests the
  vertex list in place on the reader (0x007D3149 `add eax,4; mov eax,[eax]`: the test is a member of the reader).
- ECBase/ECDynArray.h: `FirstWord()`, the start word as a const reference. Actor::Reset 0x007D8920 and
  ApplyLookAtHeight 0x007DE060 re-read [edi+4] at every count and element read; master expressed that with a volatile
  reference to `_Myfirst` (protected in the real vector). Unused elsewhere; no other unit's code changes.

## Units

On the real members: FindActorJumpedToPlaceAt, HasRealignContAt and Advance (their hand-written count/element helpers
were ECDynArray's size()/operator[]), ActionShake's constructor (RawFirst), Reset (Clear(false); see addr-lib),
ApplyLookAtHeight, ActionSkipMarker, ActionMakeActiveCamera, ActionFrameBufferEffect::Update, ActionAutoAdjustHeight
and ActionSnapToWalkmesh (Math::Vector4f), ActionOrientationFollowsCurve (its private `Vector3` gone; real
Vector3::ToAngle), ActionRotate, ActionMoveSpline (Math::Float4 locals; its header's global `Vec4`, `SplineRotation`
wrapper and `#define SetStagePlace` gone), ActionLinkToActor (its header's `#define Cross`/`#define SnapToWalkmesh`
injections and the Vec4/Quaternion renames gone; its name is an ECString: Update 0x007D3CF0 now matches, the three
std::wstring member declarations gone), ActionSound (~ActionSound 0x007D91A0 now matches: the emitter's instance list
is an ECDynArray<void*> and RemoveValue 0x004E9640 is called by name), Bind (its ECBase/Vec4/Quaternion renames around
Action.h gone; its own Actor/CutscenePlayer renames stay, master's).

### GetGroundDelta 0x007DC890 (item 3)

Matches. The locals are `AxisVector3` (Quaternion.h's 16-aligned plain 3-vector), the add is
`_mm_add_ps(r->v, sp->v)` on the returned Vector4f and the stage position. GA's swap came from Math::Vector4f locals:
with any constructor-bearing type for `place`/`rot` VC8 loads the stage position first (movaps xmm0,[edi]); with a
plain 16-aligned struct it loads the rotated vector first, as the exe does (0x007DC8D5). Tried and equal: the operand
order, `__m128*` pointers, a raw-offset stage position; `__m128` locals are worse (178).

## FromYawPitchRoll (item 4): not changed, evidence below

The exe has two cdecl functions with the same ABI, `(out, a, b, c)`, plain ret, eax = out:
- 0x004EE200, degrees (scales by pi/360, 0x00AF14C0). Every caller in src that calls FromYawPitchRoll reaches it
  (scratch/ac/ypr_callers.py): 34 functions in 27 files, some written with the out-pointer form, some with the
  by-value form; both forms match where they are used (a by-value return is the same hidden out pointer).
- 0x0052E6D0, the other: x, y, z angles (the callers convert degrees with 0.017453279), function-local axis statics
  0x00C31840..0x00C31850 (`s_axisX2`.. `s_guard2`), between SpeedTreeWorld::WindProxy::SetPosition 0x0052E680 and an
  ECDynArray::At in SpeedTreeWorld's object; its only callers are SpeedTreeInstance 0x005313E0 and 0x005317A0.

Quaternion.cpp defines the by-value form as 0x004EE200 and the out-pointer form as 0x0052E6D0, so the 16 out-pointer
callers of 0x004EE200 bind to 0x0052E6D0 in a link. Converting them to the by-value form was tried on all 29 files and
reverted: most of the converted functions get worse or stop compiling (RootMotion 0x00A65D10 127, 0x00A65ED0 771, UpdateMovement 740, FlyCam 478, StampBrush 104,
SyncAlign 555, ...), because the by-value result lands in a named slot where the exe uses the returned eax.
So the original has both forms for the degrees function, identical bodies folded by the linker (ICF), and the radians
function is a third function with its own name (SpeedTreeWorld's file, likely a file-local or SpeedTree helper). The
fix: once addr-lib gives 0x0052E6D0 its own name, Quaternion.cpp's out-pointer overload becomes the degrees body (one
FUNCTION address for two source functions: a fold), and SpeedTreeInstance calls the radians function by its name.
ActionRotate and ActionOrientationFollowsCurve now use the by-value form (they match either way), which already binds
to 0x004EE200.

## Not done (recorded)

- ClipRecord.h: a fake `std::wstring` and `namespace Actor` (not the class); 8 includers (Bind, the Actor constructor,
  RemoveAt and VectorReserveIfLarger instantiations, ...) are written against it. ClipRecord is Actor::ClipRecord (0x44
  bytes); moving it is a cluster of its own with those units.
- ActionAnimateFace.h: private LocString (include/LocString.h exists) and FacialAnimationPlayer
  (FacialAnimation/FacialAnimationPlayer.h exists, its slots 6..11 PlayAnimation/StopAnimation/CancelFadeOut/IsPlaying/
  GetAnimDuration/SeekAnimation map the private Slot6..Slot11); the unit also renames members by #define.
- ActionDrawWeapon.h's CAppearance (no real header; 121 private copies in src), ActionHeadtracking.h's LookAt (no real
  header), ActionSetFog.h's FogVector, ActionSound.h's SoundEventInstance/SoundEmitter (the Audio cluster, fork AU).
- ActionSound's constructor 0x007DA670 and ActionPlayMovie's three functions: as on master.
- Bind 0x007E36B0 and Advance keep their own full Actor views (ActorAdvanceFields, Bind's Actor under
  `#define Actor ActionOwner`): merging those fields into Action.h's Actor needs CAppearance first.

## Names for addr-lib (checked in the exe)

1. 0x007D7820 `std::vector<EC::Cutscene::Actor::ClipRecord>::_Tidy` and 0x007D79C0
   `std::vector<EC::Cutscene::Actor::BlendGadRecord>::_Tidy` are ECDynArray<T>::Clear(bool): `ret 4`, a byte argument;
   when set, erase(begin, end), then the storage handed to a temporary and freed (operator delete); otherwise resize(0).
   The shape of ECDynArray<unsigned int>::Clear 0x00634F20 (erase, delete, resize). Proposed
   ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::Clear and <...BlendGadRecord>::Clear. Actor::Reset 0x007D8920
   is byte-identical and fails only on these two names.
2. 0x0052E6D0: a second Quaternion::FromYawPitchRoll that is not the degrees one (see item 4). It needs its own name.

## Measurement

823 units (the whole reach of Action.h, ActionLinkToActor.h, ActionMoveSpline.h, ActionSound.h, Curve.h,
CutscenePlayer.h and ECDynArray.h, plus every changed file), against master ff589991b exported and checked the same
way: MATCH 1693 -> 1682 as measured, of which 12 are a library rename that landed during the run
(Gff4::RootedFile::GetRootRef 0x004DAAA0: the SaveGame Get*Struct functions, OnlineFeatures::LoadProfileFile,
Gff4::File::Reset fail the same way in the master export when re-checked). Net: 2 better (ActionLinkToActor::Update
0x007D3CF0, ~ActionSound 0x007D91A0), 1 name-only pending addr-lib (Actor::Reset 0x007D8920, bytes identical), every
unit compiles, no class definitions added in src (private Vec4/Quaternion/CutscenePlayer/Curve/ECDynArray/
SplineRotation/InstanceList/Vector3 copies and 9 renaming #defines removed).
