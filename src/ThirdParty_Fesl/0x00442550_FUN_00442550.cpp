#include "Physics/SphereShapePrototype.h"

// FUNCTION: 0x00442550
Physics::SphereShapePrototype* Physics::SphereShapePrototype::ScalarDelete(unsigned int flags)
{
    this->SphereShapePrototype::~SphereShapePrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}
