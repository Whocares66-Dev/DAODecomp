# Cluster PO: PhysicsObject.h's private copies, SpeedTreeInstance.h (2026-11-24)

Branch `worktree-agent-a57e42374cc16662e`, off master 607bb715e. Measured once over the whole reach of every changed
header (Math/Vector3.h, Physics/RigidBodyPrototype.h, Physics/PhysicsObject.h, Physics/PhysicsActor.h,
GraphicsStructures/SpeedTreeInstance.h) plus every changed file, against a `git archive` export of 607bb715e checked
the same way: 399 units, MATCH 692 -> 697 of 719, nothing lost, nothing worse, nothing stops compiling. Gained:
RigidBodyPrototype SetName 0x0081B2D0, GetMemoryFootprint 0x0081BE20 and SplitByShape 0x0081C300 (name-only on
master), CreateTriangleMeshPrimitive 0x00559620 (8), CCCreature::CreateCoarseSelectionActor 0x006A1730 (20).

## Physics::RigidBodyPrototype (include/Physics/RigidBodyPrototype.h)

vftable 0x00B26CF8, RTTI 0x00C12750; on Graphics::IMemoryFootprint. The header carried its own `RigidBodyStorage`
vector and wstring, a second `ECBase::ECDynArray` and a `Vector3::Zero` namespace; all gone.
- +0x04 shapes, +0x14 joints, +0x24 linked objects: `ECBase::ECDynArray<T*>`. GetMemoryFootprint and SplitByShape read
  `ECDynArray<ShapePrototype*>::s_default` 0x00C319B0 (the checker named it); the joint default is
  `ECDynArray<JointPrototype*>::s_default` 0x00C39898; the destructor calls DeleteAll(false) on each.
- +0x40 position: a `Vector3f` (16 bytes, 16-aligned) built from `Vector3::Zero()`: the constructor 0x0081BFA0 copies
  x, y, z with fld/fstp (Vector3f(const Vector3&)); with a plain Vector3 member it copies with mov.
- +0x50 (-1), +0x54 (true), +0x58 (10.0), +0x5C (0), +0x60 (0): names unknown, kept as unkNN.
- +0x64 name: `ECBase::ECString`. SetName 0x0081B2D0 is `add ecx, 0x64; jmp ECString::operator=`.
- The scalar deleting destructor 0x0081C450 is the compiler's (named annotation), not a hand-written member.
- push_back of the arrays is out of line and `__declspec(noalias)` (SplitByShape's frame needs it).
RigidBodyPrototype.cpp: 7/7 (master 4/7).

## Physics::PhysicsActor (new include/Physics/PhysicsActor.h)

vftable 0x00B26D2C, 34 slots; RTTI PhysicsActor : IPhysicsActor : Graphics::IMemoryFootprint (single inheritance; no
IPhysicsActor vftable in the exe). Slot names are the library's (each slot address's name); slots 13, 17, 19, 20, 26
are folded stubs (getters/setters of +0x40, `return false`, +0x1C, +0x48) named from that; 32 (0x00424040) and 33
(0x00A11390) are unnamed. Signatures follow each slot's `ret` size and the matched definitions. Fields are not declared
(`unk4[0xC8]`, size 0xCC): PhysicsActor's own units (0x0081CD70..0x00820470) still define private views; moving them
is the next step of this class.

## PhysicsObject.h

Drops its RigidBodyPrototype copy (fields `state` +0x50 / `field60` +0x60 are unk50/unk60) and its PhysicsActor copy.
`CreateActor` slot 3 takes the actor's name as `const ECBase::ECString&` (ObjectNode passes GetName();
CreateCoarseSelectionActor builds it from L"" by implicit conversion, which is the exe's `lea ecx,[esp+N]; push ecx`).
The `PhysicsObjectStorage::vector` view stays (not in scope).

## SpeedTreeInstance.h

Its global `PhysicsScene` was the tree's Physics::PhysicsObject (+0xE0, now `physicsObject`): slot 0 is the deleting
destructor (`delete physicsObject`), slot 3 CreateActor, slot 5 ReleaseActor. AttachToPhysicsScene's argument is the
scene: `IPhysicsScene::IsStaticPhysicsLoaded` (slot 37) and `CreatePhysicsObject(position, this)` (slot 1). Its
`PhysicsActor` copy is gone; UpdateRenderTransform calls `SetGlobalPose` (slot 3). SpeedTreeInstance.cpp 24/24. The
header still has other private copies (Math::Vector3f, Matrix4x4f, Quaternion, CSpeedTreeRT ...).

## Math/Vector3.h: Zero is `inline`, not `__forceinline`

RigidBodyPrototype's constructor expands Zero (its guarded static 0x00C1EF40), while CreateCoarseSelectionActor
0x006A1730 calls the out-of-line copy 0x00465770 in the same build: the compiler's choice under /Ob1, so the original
is a plain inline function. Measured over Vector3.h's whole reach (inside the 399 units above): nothing changed
elsewhere.

## PhysicsActorPairFiltering.h

Its `Physics::PhysicsActor` (22 placeholder slots + GetCollisionGroup at 0x58) was PhysX's NxActor: the pairs are
`NxActorPairFilter`, and slot 0x58 of NxActor is getGroup(). The copy is gone; onActorPairs 0x00821A40 matches; the
other includer (PhysicsScene's constructor 0x0082DA80) scores 12 as on master.

## Not done

- PhysicsSpriteParticle.cpp keeps its private RigidBodyPrototype (and Vector3): on the real header
  CreatePhysicsActor 0x00554080 goes from 4 to 179 (the sphere's name assignment and the body's construction);
  reverted.
- Item 3 (PhysicsScene's container fields and its ~90 units): not started.
- Names for addr-lib: none new. (PhysicsActor slots 32/33, 0x00424040 and 0x00A11390, are unnamed in the library;
  33 returns the actor's name as PhysicsObject.h's callers use it; not verified, not sent.)
