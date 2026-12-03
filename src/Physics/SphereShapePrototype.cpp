#include "Physics/SphereShapePrototype.h"

// From
// src/Physics/0x005AF4C0_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x005AF4C0
Physics::SphereShapePrototype::SphereShapePrototype() : ShapePrototype(1, Vec4f(0, 0, 0, 1), Vec4f(0, 0, 0, 1))
{
    unkE0 = 1.0f;
}

// From src/Physics/0x0081BA70_Physics_SphereShapePrototype_Clone.cpp
// FUNCTION: 0x0081BA70
Physics::ShapePrototype *Physics::SphereShapePrototype::Clone()
{
    Physics::SphereShapePrototype *dest = new Physics::SphereShapePrototype(0.0f);
    CopyCommonFieldsTo(dest);
    dest->unkE0 = this->unkE0;
    return dest;
}
