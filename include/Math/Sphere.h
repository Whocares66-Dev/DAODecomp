#pragma once
#include "Math/Vector4f.h"

#include <xmmintrin.h>

namespace Math
{
class Matrix4x4f;
__declspec(align(16)) class Sphere
{
  public:
    virtual ~Sphere()
    {
    }
    // Out of line (0x004D4F40) and plain: a caller cannot tell whether the constructor keeps `this`, so a local
    // sphere counts as live to the end of its scope. The unused local of the ribbon's Fill (0x005850E0 /
    // 0x00585940) gets its stack slot from that; declared noalias it is packed above the call temporaries.
    // GrowBoundsByInstance 0x00532120 (NONMATCHING, 3 bytes longer) does not need more knowledge of this
    // constructor: it needs the body of Vector3::Normalized, called between its two reads of the local sphere.
    Sphere();
    void SetCenterRadius(const Vector4f *centerRadius);
    __declspec(noalias) void Set(const __m128 *c, const float *r);
    __declspec(noalias) Sphere &operator=(const Sphere &other);
    // 0x00559FF0: out of line in CVirtualMachineCommands::GETCLUSTERCENTER, inline in its other callers.
    Sphere(const Vector4f &c, const float &r)
    {
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
        radius = r;
    }
    void TransformPositionInPlace(const Matrix4x4f &matrix); // 0x004D4FF0: the center through a 4x4 matrix
    // Inline: ObjectNode::BakeWorldPlacement 0x0055E730 stores the vftable,
    // copies c.x/y/z into +0x10/+0x14/+0x18 and zeroes +0x20 after operator
    // new(0x30), with no constructor call.
    __forceinline Sphere(const Vector4f &c)
    {
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
        radius = 0.0f;
    }
    Vector4f center;
    float radius; // +0x20
};
} // namespace Math
