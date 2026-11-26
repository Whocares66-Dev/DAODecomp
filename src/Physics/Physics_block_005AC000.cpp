#include "Physics/FixedJointPrototype.h"
#include "Physics/JointPrototype.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PointOnLineJointPrototype.h"

// From src/Physics/0x005AF270_Physics_FixedJointPrototype_FixedJointPrototype.cpp
// FUNCTION: 0x005AF270
Physics::FixedJointPrototype::FixedJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x005AF2B0 Physics::FixedJointPrototype::`scalar deleting destructor'

// From src/Physics/0x005AF290_Physics_JointPrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x005AF290
void Physics::JointPrototype::GetMemoryFootprint(int* size, int* second)
{
    *size = 0xa0;
    *second = 0;
}

// From src/Physics/0x005AF2E0_Physics_PointInPlaneJointPrototype_PointInPlaneJointPrototype.cpp
// FUNCTION: 0x005AF2E0
Physics::PointInPlaneJointPrototype::PointInPlaneJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x005AF300 Physics::PointInPlaneJointPrototype::`scalar deleting destructor'

// From src/Physics/0x005AF330_Physics_PointOnLineJointPrototype_PointOnLineJointPrototype.cpp
// FUNCTION: 0x005AF330
Physics::PointOnLineJointPrototype::PointOnLineJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this file.
// FUNCTION: 0x005AF350 Physics::PointOnLineJointPrototype::`scalar deleting destructor'
