# Cluster GA: Gff4/File.h, RootMotion.h, Action.h (2026-11-24)

Off master d3b172d80. Measurement: scratch/ga/measure.py (whole reach of the changed headers, relative includes
resolved, plus every changed src file), this tree against `git archive d3b172d80` checked the same way.

## Gff4/File.h

The header itself is clean: its only `namespace std {` block is the `template<>` declaration of the template array's
out-of-line `vector<Template>::operator=` 0x004DDC80 (the pattern master uses for every out-of-line std member), which
the work graph's pattern counts as dirty. Its 32 "blocked" functions were stale (most fixed by FF); the real failures
in its reach were includers carrying a private save-template:

- CCTrigger, CCTriggerAreaTransition, CCTriggerAudioReverb, CCTriggerAudioMusicVolume, CCTriggerAudioVolume
  ::RegisterSaveStruct (0x0079BA40, 0x0079BB60, 0x0079BBF0, 0x0079BC80, 0x0079BD10) and
  Gff4::DefineSaveprofileAchievementStruct 0x00489160: each built a private `{tag, 3 ints, std::vector<void*>}` over a
  fake `std::vector<void*>` specialisation. It is the real `Gff4::Template(id)` (header zeroed, fields through
  ECDynArray's count constructor 0x008676D0, then the id). All six MATCH (master: 4, name-only).
  CCTriggerTrap 0x0079BAD0 already had this form.
- Gff4::File::AddTemplate 0x004DF230 defined itself on a private `File`/`TemplateArg`/fake vector: now on the real
  File.h, `AddBuiltTemplate(&static_cast<const Template&>(BuildTemplate(*(const Template*)arg)))` (the temporary's
  address is BuildTemplate's returned pointer). MATCH.
- AddSortedTemplate 0x0056F010 (File::MakeSortedStruct) is fork N3's; left.

Not done (outside the header's reach, recorded): 99 src files still define their own `Gff4::File`/`RootedFile` class
(the File's own member files `src/Resources/0x004D9*_Gff4_File_*`, the BlockRef setters, OnlineFeatures, ...). That is
the absorption of File.h, one batch of its own.

## RootMotion.h

RootMotion.h carried private `Vector3`, `Quaternion`, `Math::RollVector`, `Math::Vec3Init`, `Math::QuatInit` and
`Math::Vector3f`. Now it includes Quaternion.h (Quaternion, Vector3, Math::Vector4f); RootMotion's members stay
`Math::Vector4f` as structs.csv has them; the identity/zero initialisation is the constructor's init list.

Math header changes, each with its exe evidence (measured over the whole reach of Quaternion.h and Math/Vector3.h):
- `Quaternion::~Quaternion() {}` (user-declared, empty): RootMotion::SetYawScale 0x00A65D10 passes a Quaternion by
  value to Roll 0x004EE420 and the caller stores the argument's address for unwinding (`mov [esp+0x50],esp`,
  0x00A65DA9), which VC8 emits only for a by-value argument whose class has a destructor. Quaternion.cpp's 18
  functions (Roll included) all match with it.
- `Quaternion::Slerp(Quaternion* out, const Quaternion* a, const Quaternion* b, float t)` 0x004CBC10: cdecl, stores the
  identity in out, calls SlerpImpl 0x004CBAA0, returns out (`mov eax,esi`). SyncAlign used it privately.
- `Vector3::Cross(Vector3* out, const Vector3* a, const Vector3* b)` 0x00451AF0: plain ret, eax = out throughout.
- `Vector3::FromAngle` 0x004EAE30 returns `float*` (out): eax holds out at the `ret`; CCCreature::ApplyRootMotion
  0x006A3150 reads through the returned pointer. Its own file returns it and still matches.

Units moved onto the real types: RootMotion.cpp, MovementAnimController.cpp (the clip's end translation is
`AnimClip::endTranslation`, no anonymous x/y/z), SyncAlign.cpp (Slerp), CCCreature::UpdateMovement (its private
`MovementUpdate` holds Math::Vector4f, zeroed in its init list), StopClipTravelLeft, SETPOSITION (its private
`Vector3` and the `#define Vector3 RootMotionVector3` gone).

Kept: AnimBase's constructor 0x00A60B50 keeps its private `Vector3` and the `#define Vector3 RootMotionVector3`: in the
exe it calls Vector3::Zero out of line (0x004D4F10) and copies with fld/fstp, while the real Vector3 inlines Zero
(the compiler's choice) and copies with integer moves (466 on the real type). That is a question for Vector3.h's copy
constructor, not for this cluster. CCCreature::UpdateMovement keeps `#define Vector3 MovementPathVector3` around
MovementPath.h (MovementPath.h's own legacy Vector3).

Open (not changed): Quaternion has two `FromYawPitchRoll` with the same call ABI: the degrees one 0x004EE200 declared
by value, and the radians one 0x0052E6D0 declared out-pointer. RootMotion, UpdateMovement, ApplyRootMotion and
SyncAlign call 0x004EE200 in the exe but compile against the out-pointer (radians) declaration; the checker compares
only the qualified name, so they match, but a whole-program link would bind them to 0x0052E6D0. Needs one of the two
declared differently (as Multiply was, cluster Q).

## EC/Cutscene/Actor/Action.h: not moved

Tried and reverted. With the real ECDynArray, Quaternion, CutscenePlayer and Curve, 16 of its 47 units stopped
compiling (they use the private views: `ECDynArray::_Tidy(char)`, the static `At(values, i)`, `Curve::vertices
.HasKeys()`, `#define Vec4 ...` renames in ActionLinkToActor.h/ActionMoveSpline.h/Advance/Bind, ...), and
Action::GetGroundDelta 0x007DC890 went from MATCH to 2 (the two movaps of the add swap registers with the real
Quaternion::RotateVector; no source form found). It is a cluster of its own: the action headers' renames first.

Kept from it: CutscenePlayer.h gains the fields Action.h's view had, named from structs.csv (area, fps, runTime, clock,
stagePosition +0xA0 Vector4f, stageOrientation +0xB0 Quaternion, playedThrough +0x119, blendtreeName +0x15C
std::wstring, skipped +0x1B4, actors +0x1C8, cameraActor +0x1D8, henchman fields +0x22C..+0x238, conversation +0x23C)
and FindActorJumpedToPlaceAt 0x007D0360, FindActorById 0x007D0470, LoadSoundProject 0x007D8140,
ApplyHenchmanActions 0x007DF120; size checked (0x250).

## Measurement

556 units (the whole reach of Gff4/File.h, RootMotion.h, CutscenePlayer.h, Quaternion.h and Math/Vector3.h, plus
every changed file), against master d3b172d80 exported and checked the same way: MATCH 981 -> 988, 7 better (the six
save templates and File::AddTemplate), none worse, every unit compiles. The destructor made one goto in
ObjectNode::UpdateWorldTransform 0x0055E9D0 skip a Quaternion's initialisation (C2362); its temporary is now block-scoped
and all 46 functions of ObjectNode.cpp match. The PhysicsScene constructor 0x0082D410 reads 8 in both trees (a library
rename landed during the run).
