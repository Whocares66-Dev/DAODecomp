#pragma once
// Physics::RevoluteJoint: a revolute joint. Bases from RTTI: Physics::Joint,
// Physics::IPhysicsJoint. No members of its own. sizeof 8:
// RevoluteJointPrototype::CreateJoint (0x834230) pushes 8 for the allocator
// 0x00413660 (0x0083486D), calls Joint's constructor 0x0083A6B0 with the owner
// and stores the vftable. vftable 0x00B274A4 (3 slots, through RTTI): 0 scalar
// deleting destructor 0x00832110 (its own), 1 Joint::GetActors 0x0083A620, 2
// Joint::SetProperty 0x0083A760 (both inherited).
#include "Physics/Joint.h"

namespace Physics
{
class RevoluteJoint : public Physics::Joint
{
  public:
    explicit RevoluteJoint(NxJoint *owner) : Joint(owner)
    {
    }
    virtual ~RevoluteJoint()
    {
    } // slot 0, 0x00832110 (scalar deleting)
};
} // namespace Physics
typedef char Physics__RevoluteJoint_size[sizeof(Physics::RevoluteJoint) == 8 ? 1 : -1];
