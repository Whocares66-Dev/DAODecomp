#pragma once
// Math::Plane as the exe has it (dev/2026-11-23-math-types.md): polymorphic
// (vftable 0x00AE70E4), 0x20 bytes, its normal and distance one 16-aligned
// Vector4f at +0x10 (x, y, z the normal, w the distance at +0x1C). The setters
// store the normal with one 16-byte move and then the distance, and the default
// constructor makes (0, 0, 1) with distance 0 (0x004D4250).
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
#include <math.h>
#include "Math/Vector4f.h"
#include "Math/Vector3Decl.h"

namespace Math
{
class Plane
{
  public:
    // 0x00451CA0: expanded at every call; only unwind funclets and vector destructors reach the copy
    virtual ~Plane()
    {
    }
    Plane();                                            // 0x004D4250
    Plane(const Vector4f *point, const ::Vector3f *normal); // 0x004D4270
    float SignedDistance(const Vector4f *p) const;          // 0x004D42D0
    bool IntersectSegment(const Vector4f *start, const Vector4f *end, Vector4f *out,
                          bool clamp) const; // 0x004D4300
    void SetFromPointNormal(const ::Vector3f *point,
                            const ::Vector3 *src); // 0x004D4450
    void SetFromNormalDistance(const void *normal, float d,
                               bool normalise); // 0x004D44A0

    Vector4f normal; // +0x10: x, y, z the normal, w the distance
};
} // namespace Math
