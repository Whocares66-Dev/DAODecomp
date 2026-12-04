#pragma once
#include "Math/Vector4f.h"

#include <xmmintrin.h>

namespace Math
{
__declspec(align(16)) class Sphere
{
  public:
    virtual ~Sphere()
    {
    }
    Sphere();
    void SetCenterRadius(const void *centerRadius);
    void Set(const __m128 *c, const float *r);
    Sphere &operator=(const Sphere &other);
    Sphere(const void *center, const void *radius);
    void TransformPositionInPlace(float *matrix); // 0x004D4FF0: the center through a 4x4 matrix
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
    float radius; // +0x20 own, 5 files
};
} // namespace Math
