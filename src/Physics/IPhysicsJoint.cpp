#include "Physics/IPhysicsJoint.h"

// Emit the inline destructor for the owner-unit byte and vftable checks.
#pragma inline_depth(0)
namespace Physics
{
void DestroyIPhysicsJointInPlace(IPhysicsJoint *joint)
{
    joint->IPhysicsJoint::~IPhysicsJoint();
}
} // namespace Physics

// From src/Physics/0x0083A680_Physics_IPhysicsJoint_IPhysicsJoint.cpp
// FUNCTION: 0x0083A680 Physics::IPhysicsJoint::~IPhysicsJoint
