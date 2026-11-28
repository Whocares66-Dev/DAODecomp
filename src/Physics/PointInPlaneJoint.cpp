#include "Physics/PointInPlaneJoint.h"

void __cdecl operator delete(void *) throw();

// From
// src/Physics/0x00832050_Physics_PointInPlaneJoint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x00832050
PointInPlaneJoint *PointInPlaneJoint::ScalarDelete(unsigned char flags)
{
    this->PointInPlaneJoint::~PointInPlaneJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics
