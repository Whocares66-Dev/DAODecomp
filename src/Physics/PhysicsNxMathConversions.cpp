// The original translation unit of the object 0x00837A00..0x00837C00.

#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxExtended.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "EC/WDObject.h"
#include "Physics/NxConversions.h"
#include "Quaternion.h"

// FUNCTION: 0x00837A00
NxQuat __cdecl Physics::ToNxQuat(const Quaternion &in)
{
    return NxQuat(NxVec3(in.x, in.y, in.z), in.w);
}

// FUNCTION: 0x00837A40
NxVec3 __cdecl Physics::ToNxVec3(const float *v)
{
    return NxVec3(v[0], v[1], v[2]);
}

namespace Physics
{
// Folded with ToNxVec3 at 0x00837A40 (the same 25-byte body): the spring triplet {spring, damper, targetValue}.
NxSpringDesc ToNxSpringDesc(const float *v)
{
    return NxSpringDesc(v[0], v[1], v[2]);
}

// Overload returning Vector3f (FromNxVec3): identical 25-byte body to Physics::ToNxVec3(const float *) (0x00837A40)
// so /OPT:ICF folds them together right at 0x00837A40.
Vector3f __cdecl ToNxVec3(const NxVec3 &v)
{
    return Vector3f(v.x, v.y, v.z);
}
} // namespace Physics

// FUNCTION: 0x00837A60
NxExtendedVec3 *__cdecl Physics::ToNxExtendedVec3(NxExtendedVec3 *out, const float *in)
{
    NxExtendedVec3 *__restrict d = out;
    const float *__restrict s = in;
    d->x = s[0];
    d->y = s[1];
    d->z = s[2];
    return out;
}

// FUNCTION: 0x00837A80
Math::Vector4f *__cdecl Physics::ToNxVec3FromDoubles(Math::Vector4f *__restrict out, const NxExtendedVec3 &src)
{
    out->x = static_cast<float>(src.x);
    out->y = static_cast<float>(src.y);
    out->z = static_cast<float>(src.z);
    return out;
}

// FUNCTION: 0x00837AA0
NxVec3 __cdecl Physics::ToNxVec3FromVector4(const Math::VectorUA4f &vector4)
{
    Math::VectorUA4f local(&vector4);
    local.DivideByW();
    return NxVec3(local.x, local.y, local.z);
}

// FUNCTION: 0x00837AE0
NxMat34 __cdecl Physics::ToNxMat34(const float *src)
{
    NxMat34 dest;
    dest.M.setRowMajorStride4(src);
    dest.t = NxVec3(src[3], src[7], src[11]);
    return dest;
}

// FUNCTION: 0x00837B70
Math::Matrix4x4f *__cdecl Physics::FromNxMat34(Math::Matrix4x4f *__restrict outMatrix, const NxMat34 *nxMat34)
{
    *outMatrix = *Math::Matrix4x4f::GetIdentity();
    float *dst = outMatrix->m;
    nxMat34->M.getRowMajorStride4(dst);
    dst[3] = nxMat34->t.x;
    dst[7] = nxMat34->t.y;
    dst[11] = nxMat34->t.z;
    return outMatrix;
}

// FUNCTION: 0x00837BF0
void EC::WDObject::SetId(unsigned int id)
{
    objectId = id;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::WDObject::vf00()
{
}
