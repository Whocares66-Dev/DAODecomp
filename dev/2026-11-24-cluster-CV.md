# Cluster CV: the private Vector3 copies (2026-11-24)

Goal: move the 13 headers with private `Vector3` copies onto `include/Math/Vector3.h` (or `Vector3f`), unit-first.
Measured against master ace4e0bbf's own tree (exported, same checker): every unit reaching any of the 13 headers,
`Math/Vector3.h`, `Math/Vector3f.h` or `CScriptLocation.h`, plus the Vector3 member files: 494 units,
918 -> 918 MATCH, none worse, none newly broken.

## Done

- **Math/Vector3.h gains the out-of-line members** its own files compile to, each by address: Magnitude 0x00451990,
  FromHomogeneous 0x004CB4D0, FromVector4Homogeneous 0x004D45A0, DivideScalar 0x004D47E0, FromSpherical 0x004D4990,
  FromSphericalVector 0x004D4A10, ToSpherical 0x004D4A40, AngleBetweenUnit 0x004D4B80, AngleBetweenUnitDegrees
  0x004D4BF0, AngleBetweenRadians 0x004D4C20 (const void*), AngleBetween 0x004D4C90, SignedAngleBetweenRadians
  0x004D4CC0, SignedAngleBetween 0x004D4D10, NotEquals 0x004D4EF0, LengthSquared2D 0x004EADB0, FromAngle 0x004EAE30,
  RotateAboutAxis 0x0053DFA0, Lerp 0x005B0DB0, Length2D 0x00679FB0, NotEquals3 0x00764500; an inline Dot.
- **Vector3::Equals returns bool**, not int: NotEquals 0x004D4EF0 negates `al` (`neg al; sbb; add`), and Equals'
  own `mov eax, 1` is what VC8 emits for `return true` in a bool function too.
- **20+ src/Core/0x..._Vector3_*.cpp member files** lost their private `Vector3` (all MATCH as before).
  Kept on their own copies: the out-of-line COMDAT copies of the header's inline members (UnitX 0x00451960, UnitY
  0x004EDE20, UnitZ 0x0057C4F0, Zero 0x00465770/0x004D4F10), both Normalized files (0x00451A30 is proven `void`, the
  header's form returns `Vector3*`), 0x00451950 (Vector3f's constructor), ToSpherical (its file's private type is
  16-aligned with a zeroing constructor), and the two files with no class.
- **CScriptLocation.h:** position/orientation are `Vector3f` (16-aligned, zeroed): the constructor 0x007ABD00 zeroes
  x, y, z of each and nothing at +0xC/+0x1C; GETLOCATION 0x0065B349 and GETEVENTLOCATION copy them with movaps.
  Its private Vector3 (with a zeroing constructor) is gone. CScriptLocation::Equals passes them to Vector3::Equals
  through casts (Vector3f does not convert to Vector3; see "open" below). GETEVENTLOCATION's and
  GETNEARESTOBJECTBYTAG's zeroed, aligned locals are `Vector3f` too.
- **Renderer/SODistanceSort.h** on Math/Vector3.h; **GraphicsStructures/SpawnVolume.h** forward-declares the real
  `struct Vector3` (it said `class`).
- Obsolete member-injection macros removed (CProjectile::StickInTarget/Launch, GameModeFlyCam::Update,
  ActionLinkToActor.h).

## Kept, by cause

- **The open question is how Vector3f relates to Vector3.** Many "Vector3" copies are 16-aligned and are passed
  straight to Vector3's statics: Plane's points (IntersectSegment 0x004D4300 loads them with movaps; its static
  segment direction is built by the guarded zeroing Vector3f constructor), MeleeRing's and CSpeedTreeWind's aligned
  x/y/z/w copies, CScriptLocation's members. With Vector3f a separate type every such call needs a cast. Making
  `Vector3f : Vector3` removes the casts but changed two matched functions (ObjectNode's constructor 0x0055ED20,
  SceneCamera 0x00537A00), so it was reverted. Settle this first; then Plane.h, MeleeRing.h, CSpeedTreeWind.h move.
- **MeleeRing.h, GraphicsStructures/CSpeedTreeWind.h:** aligned x/y/z/w "Vector3" copies with an empty constructor and
  movaps copies (closer to Vector4f); MeleeRing's inline UnitY has its own 16-aligned static, distinct from
  Vector3::UnitY 0x004EDE20's 12-byte one.
- **Math/Plane.h:** forward-declares `Math::Vector3`; its points are 16-aligned (above). Moving them to Vector3f
  broke three includers on Vector3f -> Vector3 conversions; reverted.
- **Pathfinding/World.h:** its Vector3 copy declares UnitY out of line; on the real header, World.cpp's two
  functions inline UnitY and grow (0x00A46CC0, 0x00A46E60). With UnitY plain `inline`, World.cpp matches but
  CCPlaceable::Covers 0x0074DC40 (which the exe inlines it into) gets worse. Both forms exist in the exe; unsettled.
- **MovementPath.h:** its fake one-parameter `std::vector` sits in a union with an `IntVec route` view
  (`union { std::vector<void*> superRoute; struct { ...IntVec route...}; }`); the real vector can't be in a union,
  so the Path class layout has to be rewritten with its 39 includers. Its Vector3 copy itself fits Math/Vector3.h.
- **Pathfinding/Path.h:** its waypoints are an ECDynArray<Vector3> reached through a fake `std::vector` specialization
  and a private `ECBase::ECDynArray` copy (Path.cpp casts between them); a Path class rewrite.
- **Math/CollisionOutputParameter.h:** point/normal are 12-byte Vector3 (+8, +0x14), but sit in unions with
  volatile float aliases (f8/unk8...) that 9 files use for codegen; the real Vector3 can't be a union member.
- **Floaty.h:** +0x40 is compared by Vector3::NotEquals3 but zeroed with integer stores (`mov [ecx+0x40], eax` with
  eax = 0, shared with the bool clears) in Floaty::Init and its subclasses; float stores don't match. Its copy sits
  in a union, which the real Vector3 can't.
- **Umbra/Commander.h:** its `Vector3`/`Vector4` are the Umbra DLL's own `Umbra::Vector3`/`Umbra::Vector4` (import
  `?getLine3D@Commander@Umbra@@IBE?AW4LineType@LibraryDefs@2@AAVVector3@2@0AAVVector4@2@@Z`: references, a LineType
  return, protected const); not Math/Vector3.h. Its two users define their own.
- **RootMotion.h:** left as is (group 0's RootMotion::Update at score 5).

## For addr-lib

- 0x004D4EB0 Vector3::Equals: the signature row says `int`; it returns `bool` (NotEquals 0x004D4EF0 tests `al`).
- CScriptLocation +0x0 and +0x10 are Vector3f (16 bytes each; the constructor zeroes x, y, z of each, nothing at
  +0xC/+0x1C; GETLOCATION copies +0x0 with movaps).
