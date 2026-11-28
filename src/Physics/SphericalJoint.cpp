#include "Physics/SphericalJoint.h"

void __cdecl operator delete(void *) throw();

// From
// src/Physics/0x00832140_Physics_SphericalJoint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x00832140
SphericalJoint *SphericalJoint::ScalarDelete(unsigned char flags)
{
    this->SphericalJoint::~SphericalJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics
