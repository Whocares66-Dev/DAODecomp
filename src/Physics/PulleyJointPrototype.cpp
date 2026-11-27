#include "Physics/PulleyJointPrototype.h"

namespace Physics {

// FUNCTION: 0x00830D40
unsigned int PulleyJointPrototype::GetFlags() const
{
    return flags & 3;
}

// The executable folds this override with ShapePrototype::GetMemoryFootprint at 0x008323E0.
void PulleyJointPrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x00832920
PulleyJointPrototype::PulleyJointPrototype()
{
    distance = 0.0f;
    flags = 0;
    stiffness = 1.0f;
    ratio = 1.0f;
}

// FUNCTION: 0x00832980 Physics::PulleyJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x008329B0
PulleyJointPrototype::PulleyJointPrototype(const ECBase::ECString& name)
    : JointPrototype(name)
{
    distance = 0.0f;
    flags = 0;
    stiffness = 1.0f;
    ratio = 1.0f;
}

// FUNCTION: 0x00833250
PulleyJointPrototype* PulleyJointPrototype::Clone()
{
    PulleyJointPrototype* dest = new PulleyJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->pulleyA = pulleyA;
    dest->pulleyB = pulleyB;
    dest->distance = distance;
    dest->stiffness = stiffness;
    dest->ratio = ratio;
    dest->flags = flags;
    dest->motor = motor;
    return dest;
}

}
