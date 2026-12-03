#include "Physics/SphereShapePrototype.h"

// From
// src/Physics/0x005AF4C0_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x005AF4C0
Physics::SphereShapePrototype::SphereShapePrototype() : ShapePrototype(1, Vec4f(0, 0, 0, 1), Vec4f(0, 0, 0, 1))
{
    unkE0 = 1.0f;
}
