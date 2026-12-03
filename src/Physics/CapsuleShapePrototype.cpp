#include "Physics/CapsuleShapePrototype.h"
#include "Quaternion.h" // verified class header (tools/adopt.py)

class Axis3
{
  public:
    float x, y, z, w;
    Axis3(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    __forceinline operator const float *() const
    {
        return &x;
    }
};

class __declspec(align(16)) AlignedQuaternion : public Quaternion
{
};

// From
// src/Physics/0x005AF440_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x005AF440
Physics::CapsuleShapePrototype::CapsuleShapePrototype()
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, 1.5f, 1.0f),
                     *reinterpret_cast<const Vec4f *>(
                         AlignedQuaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation)))
{
    radius = 1.0f;
    height = 1.0f;
}

const float Physics::CapsuleShapePrototype::s_capsuleAxisRotation = -1.5707964f;

// Folded with Physics::BoxShapePrototype::GetMemoryFootprint (0x0052D490).
void Physics::CapsuleShapePrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0xf0;
    *extra = 0;
}
