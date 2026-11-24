# Cluster MH (2026-11-24): mid-size engine headers lose their private class copies

Measured per header against master a233f34ca (git archive in scratch/, same checker, reach of the header in master and
in the branch plus every changed file): no MATCH lost, nothing worse, every file compiling. workgraph copies per header
(header_scopes.copies) is empty for each finished header.

## Finished

| header | what went | units measured | result |
|---|---|---|---|
| CutscenePlayer.h | the BindRecord stand-in include/CutscenePlayer/BindRecord.h (CutscenePlayer as a namespace, its own Vec3/Quaternion/ECDynArray) is deleted; CutscenePlayer::BindRecord is the nested struct (copy ctor 0x007D7080, byte-wise assignment 0x007D7100, size 0x4C). BindRecord.cpp, BindObjectToActor 0x007E30B0, Actor::Bind 0x007E36B0 and Update 0x007E3D30 drop their private CutscenePlayer classes and use the header (members added from the three views: accumulator, lastFrame, ended, scene, savedScene, flags, holdAtEnd, warmUp, animatic, blendtree, henchmanCounter, jumpTarget, henchmanTag ...). | 54 | 95 -> 96 MATCH (ActionSound 0x007DA670 name-only -> MATCH), 0 lost |
| CNetLayerInternal.h | private CNetLayerBufferPool (pad[0x438]) -> CNetLayerBufferPool.h (AllocateId 0x00A431F0 declared there); two #define workarounds removed | 41 | 87 -> 87 |
| Floaty.h | private Vector3 / Math::Vector4f -> Math/Vector3.h, Math/Vector4f.h; the +0x40 point is zeroed with integer stores (ClearUnk40, a float zero is fldz); IconFloaty.h likewise | 26 | 51 -> 51 |
| Math/CollisionOutputParameter.h | Math::Vector3 gone; the hit point/normal are a nested POD CollisionOutputParameter::Point3 (must sit in a union, so it cannot be ::Vector3, whose empty ctor is non-trivial) | 25 | 34 -> 34 |
| RimLoadedMessage.h | private Messages::ClassInfo/Message/GameMessage -> Messages/GameMessage.h; InitType returns void, slot 5 is Read; RimUnloadedMessage.h likewise; one rename #define removed (SharedCharacterStage) | 32 | 73 -> 73 |
| CreatureProperty.h | private DerivedFunctionality and Gff4::Template/FieldType gone (Template is forward declared; CreatureProperty.cpp keeps a file-local 2-class view because Gff4/Template.h cannot coexist with the header's std::wstring/vector layout views). DerivedFunctionality.h loses its stub CreatureProperty, ECDynArray and CreatureProperties; CreatureProperty gets the inline default constructor CreaturePropertySimple 0x0079C660 expands. Three #define dances removed. | 39 | 61 -> 61 |

Evidence rows: BindRecord size 0x4C = operator new 0x4C in BindObjectToActor 0x007E3133; CreatureProperty default ctor =
0x0079C660 inline zeroing of +0x2C..+0x38 and name[20].

## Left

- **MovementPath.h** (private MovementParameters, Pathfinding::Path, PathFollower, World, Vector3). Stalled: the real
  owners are themselves dirty. Pathfinding/World.h defines its own Vector3, Quaternion, Vec4, Path and PathFollower (a
  class Path with only waypointExtra at +0x80), Pathfinding/Path.h defines its own Vector3 and a std::vector<Vector3>
  specialisation, so neither can be included beside Math/Vector3.h or Quaternion.h, and about a dozen includers
  (ISLOCATIONSAFE, OnPositionChanged, UpdateSoundEmitters, SetModelPlace, World.cpp ...) survive on renaming #defines
  (`#define Vector3 MovementVector3`, `#define Path MovementPathPlan`). Needs a Pathfinding cluster first: World.h and
  Path.h onto Math/Vector3.h + Quaternion.h + one Path/PathFollower, then MovementPath.h onto them (its Path view needs
  the route/tailLength/superRoute members moved into PathBase.h).

## Not done / notes

- CreatureProperty.h still carries std::wstring / std::vector layout views and `class String`; they are not class copies
  of another header's class, and removing them breaks CreatureProperty.cpp's matched Create (0x00796230: stack slot order
  changes with the real ECString temporaries).
- Names (exe-instruction evidence only): none new.
