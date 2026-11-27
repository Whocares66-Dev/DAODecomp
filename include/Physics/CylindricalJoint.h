#pragma once
// Physics::CylindricalJoint: a cylindrical joint. Bases from RTTI:
// Physics::Joint, Physics::IPhysicsJoint. No members of its own. sizeof 8:
// CylindricalJointPrototype::CreateJoint (0x8348C0) pushes 8 for the allocator
// 0x00413660 (0x00834C59), calls Joint's constructor 0x0083A6B0 with the owner
// and stores the vftable. vftable 0x00B27424 (3 slots, through RTTI): 0 scalar
// deleting destructor 0x00831F90 (its own), 1 Joint::GetActors 0x0083A620, 2
// Joint::SetProperty 0x0083A760 (both inherited).
#include "Physics/Joint.h"

namespace Physics {
class CylindricalJoint : public Physics::Joint {
public:
  CylindricalJoint(void *owner) : Joint(owner) {}
  virtual ~CylindricalJoint() {} // slot 0, 0x00831F90 (scalar deleting)
};
} // namespace Physics
typedef char
    Physics__CylindricalJoint_size[sizeof(Physics::CylindricalJoint) == 8 ? 1
                                                                          : -1];
