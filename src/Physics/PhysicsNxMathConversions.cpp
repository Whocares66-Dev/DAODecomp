// The original translation unit of the object 0x00837A00..0x00837C00.

#ifndef WIN32
#define WIN32
#endif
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
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "EC/WDObject.h"
class NxQuat;

namespace Physics
{
NxQuat *__cdecl ToNxQuat(NxQuat *out, float *in);
NxVec3 __cdecl ToNxVec3(const float *v);
NxExtendedVec3 *__cdecl ToNxExtendedVec3(NxExtendedVec3 *out, const float *in);
float *__cdecl ToNxVec3FromDoubles(float *out, const double *src);
float *__cdecl ToNxVec3FromVector4(float *dst, const float *vector4);
NxMat34 __cdecl ToNxMat34(const float *src);
Math::Matrix4x4f *__cdecl FromNxMat34(Math::Matrix4x4f *outMatrix, const NxMat34 *nxMat34);
} // namespace Physics

// FUNCTION: 0x00837A00
NxQuat *__cdecl Physics::ToNxQuat(NxQuat *out, float *in)
{
    const float *src = in;
    NxQuat *q = out;
    NxVec3 v;
    v.x = src[0];
    v.y = src[1];
    v.z = src[2];
    q->x = v.x;
    q->y = v.y;
    q->z = v.z;
    q->w = src[3];
    return out;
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
float *__cdecl Physics::ToNxVec3FromDoubles(float *out, const double *src)
{
    float *__restrict d = out;
    const double *__restrict s = src;
    d[0] = (float)s[0];
    d[1] = (float)s[1];
    d[2] = (float)s[2];
    return out;
}

// FUNCTION: 0x00837AA0
float *__cdecl Physics::ToNxVec3FromVector4(float *dst, const float *vector4)
{
    Math::VectorUA4f local(vector4);
    local.DivideByW();
    dst[0] = local.x;
    dst[1] = local.y;
    dst[2] = local.z;
    return dst;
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
Math::Matrix4x4f *__cdecl Physics::FromNxMat34(Math::Matrix4x4f *outMatrix, const NxMat34 *nxMat34)
{
    const Math::Matrix4x4f *id = Math::Matrix4x4f::GetIdentity();
    Math::Matrix4x4f *__restrict out = outMatrix;
    const float *__restrict src = (const float *)nxMat34;
    float *dst = outMatrix->m;
    out->row[0] = id->row[0];
    out->row[1] = id->row[1];
    out->row[2] = id->row[2];
    out->row[3] = id->row[3];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[3];
    dst[5] = src[4];
    dst[6] = src[5];
    dst[8] = src[6];
    dst[9] = src[7];
    dst[10] = src[8];
    dst[3] = src[9];
    dst[7] = src[10];
    dst[11] = src[11];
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
