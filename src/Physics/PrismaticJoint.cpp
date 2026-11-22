#include "../../include/Physics/PrismaticJoint.h"

void __cdecl operator delete(void*);

// From src/Physics/0x008320B0_Physics_PrismaticJoint_scalardeletingdestructor.cpp
// FUNCTION: 0x008320B0
Physics::PrismaticJoint* Physics::PrismaticJoint::ScalarDelete(unsigned char flags)
{
    this->PrismaticJoint::~PrismaticJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
