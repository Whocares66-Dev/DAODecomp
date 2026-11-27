#include "Physics/PointInPlaneJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PointInPlaneJointPrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x005AF2E0
Physics::PointInPlaneJointPrototype::PointInPlaneJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x005AF300 Physics::PointInPlaneJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x00836E80
Physics::JointPrototype* Physics::PointInPlaneJointPrototype::Clone()
{
    JointPrototype* n = new PointInPlaneJointPrototype(L"");
    CopyCommonFieldsTo(n);
    return n;
}
