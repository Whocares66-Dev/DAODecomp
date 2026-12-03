#include "Physics/BoxShapePrototype.h"

struct Vec3T
{
    float x, y, z;
    int w;
    Vec3T(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    float *p()
    {
        return &x;
    }
};

// From src/Physics/0x005AF3D0_Physics_BoxShapePrototype_BoxShapePrototype.cpp
// FUNCTION: 0x005AF3D0
Physics::BoxShapePrototype::BoxShapePrototype()
    : Physics::ShapePrototype(2, Vec4f(0.0f, 0.0f, 0.0f, 1.0f), Vec4f(0.0f, 0.0f, 0.0f, 1.0f))
{
    float *dims = reinterpret_cast<float *>(&this->vec0E0);
    dims[0] = 1.0f;
    dims[1] = 1.0f;
    dims[2] = 1.0f;
}
