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
class LinkedObjectPrototype
{
  public:
    virtual ~LinkedObjectPrototype();
    virtual void *Create(PhysicsActor *actor,
                         void *nxActor); // slot 1, called by PhysicsActor::CreateLinkedObjects
    // the footprint interface follows the 4-byte linked-object base
    // (GetMemoryFootprint 0x0081BE20 adds 4)
    Graphics::IMemoryFootprint *Footprint()
    {
        return reinterpret_cast<Graphics::IMemoryFootprint *>(this + 1);
    }
};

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
