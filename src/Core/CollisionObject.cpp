// The original translation unit of the object 0x00451C60..0x00451CB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/AABB.h"
#include "Math/Matrix4x4f.h"

namespace Math
{
struct __declspec(align(16)) Matrix4x4fOut
{
    float f[16];
};

} // namespace Math

namespace Geometry
{
bool __cdecl ClipSegmentToAABB(float *a, float *b, float *mn, float *mx, void *hit, int unk);

}

#include "Math/Plane.h"

namespace Math
{
struct __declspec(align(16)) Vector4
{
    float x, y, z, w;
};

struct __declspec(align(16)) Vector3
{
    float x, y, z;
    static Vector4 *Normalized(void *out, const Vector3 *v);
};

} // namespace Math

using Math::Plane;

using Math::Vector3;

using namespace Math;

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

}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Math::CollisionObject::vf08()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Math::CollisionObject::vf04(void *)
{
}

// From src/Core/0x00451CA0_Math_Plane_Plane.cpp
// FUNCTION: 0x00451CA0
inline __declspec(noinline) Math::Plane::~Plane()
{
}

void dao_emit_Plane_dtor(Math::Plane *p)
{
    p->Math::Plane::~Plane();
}
