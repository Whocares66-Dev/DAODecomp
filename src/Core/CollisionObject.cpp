#include "Math/AABB.h"

#include "Math/Matrix4x4f.h"

namespace Math
{
struct __declspec(align(16)) Matrix4x4fOut
{
    float f[16];
};
} // namespace Math

namespace Math
{
} // namespace Math

namespace Geometry
{
bool __cdecl ClipSegmentToAABB(float *a, float *b, float *mn, float *mx, void *hit, int unk);
}

// From src/Core/0x00451C60_Math_CollisionObject_CollisionObject.cpp
// Emit the shared inline destructor for independent byte verification.
// FUNCTION: 0x00451C60 Math::CollisionObject::~CollisionObject
#pragma inline_depth(0)
void DestroyCollisionObject(Math::CollisionObject *object)
{
    object->Math::CollisionObject::~CollisionObject();
}
#pragma inline_depth()

// From src/Core/0x004522E0_Math_CollisionObject_operator.cpp
namespace Math
{

extern __declspec(selectany) CollisionObject &(CollisionObject::*const g_emit_CollisionObject_assign)(
    const CollisionObject &) = &CollisionObject::operator=;

} // namespace Math

// From src/Core/0x004D2A60_Math_CollisionObject_SetMatrixA.cpp
namespace Math
{

} // namespace Math

// From src/Core/0x004D2AD0_Math_CollisionObject_SetMatrixB.cpp
namespace Math
{

} // namespace Math

// From src/Core/0x004D31C0_Math_CollisionObject_IntersectSegment.cpp
namespace Math
{

} // namespace Math

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Math::CollisionObject::vf08()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Math::CollisionObject::vf04(void *)
{
}
