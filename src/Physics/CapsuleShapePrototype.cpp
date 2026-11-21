#include "../../include/Physics/CapsuleShapePrototype.h"

class Axis3 {
public:
    float x, y, z, w;
    Axis3(float a, float b, float c) : x(a), y(b), z(c) {}
};

__declspec(align(16)) class Quaternion {
public:
    float x, y, z, w;
    Quaternion() {}
    Quaternion* FromAxisAngle(const Axis3& axis, float angle);
};

void* __cdecl operator_new(unsigned int size);

// From src/Physics/0x0052D380_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x0052D380
Physics::CapsuleShapePrototype::CapsuleShapePrototype(float radius, float height)
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, height * 0.5 + radius, 1.0f),
                     *Quaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation))
{
    field_0xE0 = radius;
    field_0xE4 = height;
}

// From src/Physics/0x005AF440_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x005AF440
Physics::CapsuleShapePrototype::CapsuleShapePrototype()
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, 1.5f, 1.0f),
                     *Quaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation))
{
    field_0xE0 = 1.0f;
    field_0xE4 = 1.0f;
}

// From src/Physics/0x0081B9D0_Physics_CapsuleShapePrototype_Clone.cpp
// FUNCTION: 0x0081B9D0
Physics::CapsuleShapePrototype* Physics::CapsuleShapePrototype::Clone()
{
    CapsuleShapePrototype* dest = new CapsuleShapePrototype(0.0f, 0.0f);
    CopyCommonFieldsTo(dest);
    dest->field_0xE0 = field_0xE0;
    dest->field_0xE4 = field_0xE4;
    return dest;
}
