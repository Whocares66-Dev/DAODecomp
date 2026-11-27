#include "VC8StringOperations.h"
#include "Physics/PrismaticJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PrismaticJointPrototype::GetMemoryFootprint(int* size, int* other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x005AF380
Physics::PrismaticJointPrototype::PrismaticJointPrototype() : JointPrototype() {}

inline Physics::PrismaticJointPrototype::PrismaticJointPrototype(const ECBase::ECString& name)
    : JointPrototype(name) {}

inline Physics::PrismaticJointPrototype::~PrismaticJointPrototype() {}

// FUNCTION: 0x00836FE0
Physics::JointPrototype* Physics::PrismaticJointPrototype::Clone()
{
    JointPrototype* result = new PrismaticJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}
