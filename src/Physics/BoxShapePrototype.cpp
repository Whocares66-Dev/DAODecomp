#include "../../include/Physics/BoxShapePrototype.h"

__declspec(align(16)) struct Vec4T {
    float x, y, z, w;
    Vec4T(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    float* p() { return &x; }
};

struct Vec3T {
    float x, y, z;
    int w;
    Vec3T(float a, float b, float c) : x(a), y(b), z(c) {}
    float* p() { return &x; }
};

// From src/Physics/0x0052D2E0_Physics_BoxShapePrototype_BoxShapePrototype.cpp
// FUNCTION: 0x0052D2E0
Physics::BoxShapePrototype::BoxShapePrototype(float* src)
    : Physics::ShapePrototype(2, Vec4T(0.0f, 0.0f, 0.0f, 1.0f).p(), Vec4T(0.0f, 0.0f, 0.0f, 1.0f).p())
{
    unkE0 = src[0];
    unkE4 = src[1];
    unkE8 = src[2];
}

// From src/Physics/0x0052D490_Physics_BoxShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x0052D490
void Physics::BoxShapePrototype::GetMemoryFootprint(unsigned int* size, unsigned int* extra)
{
    *size = 0xf0;
    *extra = 0;
}

// From src/Physics/0x005AF3D0_Physics_BoxShapePrototype_BoxShapePrototype.cpp
// FUNCTION: 0x005AF3D0
Physics::BoxShapePrototype::BoxShapePrototype()
    : Physics::ShapePrototype(2, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    this->unkE0 = 1.0f;
    this->unkE4 = 1.0f;
    this->unkE8 = 1.0f;
}

// From src/Physics/0x0081B930_Physics_BoxShapePrototype_Clone.cpp
// FUNCTION: 0x0081B930
Physics::BoxShapePrototype* Physics::BoxShapePrototype::Clone()
{
    BoxShapePrototype* dest = new BoxShapePrototype(Vec3T(0.0f, 0.0f, 0.0f).p());
    CopyCommonFieldsTo(dest);
    *(__m128*)&dest->vec0E0 = *(__m128*)&this->vec0E0;
    return dest;
}

