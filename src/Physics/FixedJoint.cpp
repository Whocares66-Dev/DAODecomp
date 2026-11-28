#include "Physics/FixedJoint.h"

void __cdecl operator delete(void *) throw();

// From src/Physics/0x00832020_Physics_FixedJoint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x00832020
FixedJoint *FixedJoint::ScalarDelete(unsigned char flags)
{
    this->FixedJoint::~FixedJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics
