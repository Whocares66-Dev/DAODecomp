#include "../../include/Physics/CapsuleShapePrototype.h"
#include "Quaternion.h"  // verified class header (tools/adopt.py)

class Axis3 {
public:
    float x, y, z, w;
    Axis3(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline operator const float*() const { return &x; }
};

class __declspec(align(16)) AlignedQuaternion : public Quaternion {};

void* __cdecl operator_new(unsigned int size);

// From src/Physics/0x0052D380_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x0052D380
Physics::CapsuleShapePrototype::CapsuleShapePrototype(float radius, float height)
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, height * 0.5 + radius, 1.0f),
                     *AlignedQuaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation))
{
    field_0xE0 = radius;
    field_0xE4 = height;
}

// From src/Physics/0x005AF440_Physics_CapsuleShapePrototype_CapsuleShapePrototype.cpp
// FUNCTION: 0x005AF440
Physics::CapsuleShapePrototype::CapsuleShapePrototype()
    : ShapePrototype(3, Vec4f(0.0f, 0.0f, 1.5f, 1.0f),
                     *AlignedQuaternion().FromAxisAngle(Axis3(1.0f, 0.0f, 0.0f), s_capsuleAxisRotation))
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
