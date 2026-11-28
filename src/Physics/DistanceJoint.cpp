#include "Physics/DistanceJoint.h"

void __cdecl operator delete(void *) throw();

// From
// src/Physics/0x00831FF0_Physics_DistanceJoint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x00831FF0
DistanceJoint *DistanceJoint::ScalarDelete(unsigned char flags)
{
    this->DistanceJoint::~DistanceJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics
