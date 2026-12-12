#pragma once
// The PhysX conversion free functions at 0x00837A00..0x00837B70 (Physics' NxConversions object): the one
// declaration of each for every unit that calls them.

class NxVec3;
class NxQuat;
class NxMat34;
class NxExtendedVec3;
struct Vector3f;
class Quaternion;

namespace Math
{
class Matrix4x4f;
class Vector4f;
class VectorUA4f;
}

namespace Physics
{
NxQuat __cdecl ToNxQuat(const Quaternion &in);                                           // 0x00837A00
NxVec3 __cdecl ToNxVec3(const float *v);                                                 // 0x00837A40
NxExtendedVec3 *__cdecl ToNxExtendedVec3(NxExtendedVec3 *out, const float *in);          // 0x00837A60
Math::Vector4f *__cdecl ToNxVec3FromDoubles(Math::Vector4f *out, const NxExtendedVec3 &src); // 0x00837A80
NxVec3 __cdecl ToNxVec3FromVector4(const Math::VectorUA4f &vector4);                         // 0x00837AA0
NxMat34 __cdecl ToNxMat34(const float *src);                                             // 0x00837AE0
Math::Matrix4x4f *__cdecl FromNxMat34(Math::Matrix4x4f *outMatrix, const NxMat34 *nxMat34); // 0x00837B70
int __cdecl ToNxEnum(int *mode);                                                     // 0x00837690

// The Vector3f-returning twin of ToNxVec3: the same 25 bytes, so /OPT:ICF folds it into 0x00837A40.
Vector3f __cdecl ToNxVec3(const NxVec3 &v);
} // namespace Physics
