#include "../../include/Physics/SphereShapePrototype.h"

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};

void* operator_new(unsigned int size);

// From src/Physics/0x0052D430_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x0052D430
Physics::SphereShapePrototype::SphereShapePrototype(float r)
    : Physics::ShapePrototype(1, Vec4(0.0f, 0.0f, 0.0f, 1.0f), Vec4(0.0f, 0.0f, 0.0f, 1.0f))
{
    this->radius = r;
}

// From src/Physics/0x0052D4B0_Physics_SphereShapePrototype_scalardeletingdestructor.cpp
// FUNCTION: 0x0052D4B0
Physics::SphereShapePrototype* Physics::SphereShapePrototype::ScalarDelete(unsigned int flags)
{
    this->SphereShapePrototype::~SphereShapePrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/Physics/0x005AF4C0_Physics_SphereShapePrototype_SphereShapePrototype.cpp
// FUNCTION: 0x005AF4C0
Physics::SphereShapePrototype::SphereShapePrototype()
    : ShapePrototype(1, Vec4(0, 0, 0, 1), Vec4(0, 0, 0, 1))
{
    unkE0 = 1.0f;
}

// From src/Physics/0x0081BA70_Physics_SphereShapePrototype_Clone.cpp
// FUNCTION: 0x0081BA70
void* Physics::SphereShapePrototype::Clone()
{
    Physics::SphereShapePrototype* dest = new Physics::SphereShapePrototype(0.0f);
    CopyCommonFieldsTo(dest);
    dest->unkE0 = this->unkE0;
    return dest;
}
