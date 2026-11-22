#include "../../include/Physics/PulleyJoint.h"

void __cdecl operator delete(void*);

// From src/Physics/0x008320E0_Physics_PulleyJoint_scalardeletingdestructor.cpp
// FUNCTION: 0x008320E0
Physics::PulleyJoint* Physics::PulleyJoint::ScalarDelete(unsigned char flags)
{
    this->PulleyJoint::~PulleyJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
