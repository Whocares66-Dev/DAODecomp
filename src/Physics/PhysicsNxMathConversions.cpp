// The original translation unit of the object 0x00837A00..0x00837BF0.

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
    return NxVec3(v);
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
NxExtendedVec3 __cdecl Physics::ToNxExtendedVec3(const float *in)
{
    return NxExtendedVec3(in[0], in[1], in[2]);
}

// FUNCTION: 0x00837A80
Math::Vector4f __cdecl Physics::ToNxVec3FromDoubles(const NxExtendedVec3 &src)
{
    return Math::Vector4f(static_cast<float>(src.x), static_cast<float>(src.y), static_cast<float>(src.z));
}

// FUNCTION: 0x00837AA0
NxVec3 __cdecl Physics::ToNxVec3FromVector4(const Math::VectorUA4f &vector4)
{
    Math::VectorUA4f local(vector4);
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
Math::Matrix4x4f __cdecl Physics::FromNxMat34(const NxMat34 &nxMat34)
{
    Math::Matrix4x4f outMatrix;
    outMatrix = *Math::Matrix4x4f::GetIdentity();
    nxMat34.M.getRowMajorStride4(outMatrix.m);
    outMatrix.m03 = nxMat34.t.x;
    outMatrix.m13 = nxMat34.t.y;
    outMatrix.m23 = nxMat34.t.z;
    return outMatrix;
}
