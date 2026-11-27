#include "Physics/CylindricalJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::CylindricalJointPrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = sizeof(*this);
    *other = 0;
}

namespace Physics {

// FUNCTION: 0x00832C00
CylindricalJointPrototype::CylindricalJointPrototype()
{
}

// FUNCTION: 0x00832C20 Physics::CylindricalJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x00832C50
CylindricalJointPrototype::CylindricalJointPrototype(const ECBase::ECString& name)
    : JointPrototype(name)
{
}

// FUNCTION: 0x00832CD0
JointPrototype* CylindricalJointPrototype::Clone()
{
    CylindricalJointPrototype* result = new CylindricalJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

}
