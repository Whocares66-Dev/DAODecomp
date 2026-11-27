#include "Physics/PointOnLineJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PointOnLineJointPrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x005AF330
Physics::PointOnLineJointPrototype::PointOnLineJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x005AF350 Physics::PointOnLineJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x00836F30
Physics::JointPrototype* Physics::PointOnLineJointPrototype::Clone()
{
    JointPrototype* r = new PointOnLineJointPrototype(L"");
    this->CopyCommonFieldsTo(r);
    return r;
}
