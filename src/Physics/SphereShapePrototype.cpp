#include "Physics/SphereShapePrototype.h"

// From
// src/Physics/0x005AF4C0_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x005AF4C0
Physics::SphereShapePrototype::SphereShapePrototype() : ShapePrototype(1, Vec4f(0, 0, 0, 1), Vec4f(0, 0, 0, 1))
{
    unkE0 = 1.0f;
}

// Folded with Physics::BoxShapePrototype::GetMemoryFootprint (0x0052D490).
void Physics::SphereShapePrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0xf0;
    *extra = 0;
}
