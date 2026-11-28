#include "Physics/PointOnLineJoint.h"

void __cdecl operator delete(void *) throw();

// From
// src/Physics/0x00832080_Physics_PointOnLineJoint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x00832080
PointOnLineJoint *PointOnLineJoint::ScalarDelete(unsigned char flags)
{
    this->PointOnLineJoint::~PointOnLineJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics
