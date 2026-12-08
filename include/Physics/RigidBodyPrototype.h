#pragma once
// Physics::RigidBodyPrototype: a body description (vftable 0x00B26CF8, RTTI
// 0x00C12750). Evidence (dev/2026-11-24-cluster-PO.md):
// - The three arrays are ECBase::ECDynArray: GetMemoryFootprint 0x0081BE20 and
// SplitByShape 0x0081C300 read
//   ECDynArray<ShapePrototype*>::s_default 0x00C319B0 for an out-of-range
//   index, and the destructor 0x0081C080 calls DeleteAll(false) on each; the
//   joint array's default is ECDynArray<JointPrototype*>::s_default 0x00C39898.
// - The name at +0x64 is an ECBase::ECString: SetName 0x0081B2D0 is `add ecx,
// 0x64; jmp ECString::operator=`.
// - The position at +0x40 is a Vector3f built from reinterpret_cast<const Vector3 &>(Vector3f::Zero()): the
// constructor 0x0081BFA0 inlines the guarded
//   static and copies x, y, z with fld/fstp, as Vector3f(const Vector3&) does.
#include <stddef.h>
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
#include <vector>

namespace Physics
{
class ShapePrototype;
struct JointPrototype;
class PhysicsActor;
// The linked-object interface at +0 of a LinkedObjectPrototype: slot 0 the destructor (DeleteAll in
// RigidBodyPrototype::~RigidBodyPrototype 0x0081C080), slot 1 Create (PhysicsActor::CreateLinkedObjects 0x0081FF00).
// No class in the exe implements it, so its name is neutral. The destructor is inline and empty like
// IMemoryFootprint's (an out-of-line declaration moves SpeedTreeModel::BuildGeometry 0x005339E0's registers).
class ILinkedObjectPrototype
{
  public:
    virtual ~ILinkedObjectPrototype()
    {
    }
    virtual void *Create(PhysicsActor *actor, void *nxActor); // slot 1
};

// The footprint interface follows at +4 (GetMemoryFootprint 0x0081BE20 calls its slot 1 with ecx = element + 4 and
// no null test), then the name of the node the object links to (+8: CreateLinkedObjects 0x0081FF00 passes it to
// FindActorBySimulatableNodeName, as it does JointPrototype::name).
class LinkedObjectPrototype : public ILinkedObjectPrototype, public Graphics::IMemoryFootprint
{
  public:
    ECBase::ECString name; // +0x08
};
typedef char Physics__LinkedObjectPrototype_off_name[offsetof(LinkedObjectPrototype, name) == 0x8 ? 1 : -1];

class RigidBodyPrototype : public Graphics::IMemoryFootprint
{
  public:
    ECBase::ECDynArray<ShapePrototype *> shapes;        // +0x04
    ECBase::ECDynArray<JointPrototype *> joints;        // +0x14
    ECBase::ECDynArray<LinkedObjectPrototype *> linked; // +0x24
    int unk34[3];                                       // +0x34
    Vector3f position;                                  // +0x40, 16 bytes, 16-aligned
    int bodyType;                                       // +0x50, -1 at construction (PhysicsObject reads it)
    bool collisionResponseEnabled;                      // +0x54, true at construction
    float density;                                      // +0x58, 10.0 at construction
    float volume;                                       // +0x5C
    int collisionGroup;                                 // +0x60
    ECBase::ECString name;                              // +0x64

    RigidBodyPrototype();
    virtual ~RigidBodyPrototype();
    virtual void GetMemoryFootprint(int *, int *);
    void SetName(const ECBase::ECString &name);
    // the name at +0x64, out of line: PhysicsParticleActor::Create 0x0081AD50
    // calls the folded Stub::GetAddress_0x64
    const ECBase::ECString &GetName() const;
    void AddJoint(JointPrototype *joint);
    // shapes.push_back(shape), out of line (ret 4; ecx = this, +4 inside): folded
    // with Eclipse::IGraphicsInternal::RegisterObject 0x00529510;
    // PhysicsSpriteParticle::CreatePhysicsActor 0x00554170 calls it on its local
    // prototype
    void AddShape(ShapePrototype *shape);
    bool SplitByShape(std::vector<RigidBodyPrototype *> &out);
};
} // namespace Physics
