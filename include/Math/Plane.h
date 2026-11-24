#pragma once
// Math::Plane as the exe has it (dev/2026-11-23-math-types.md): polymorphic (vftable 0x00AE70E4), 0x20 bytes, its
// normal and distance one 16-aligned Vector4f at +0x10 (x, y, z the normal, w the distance at +0x1C). The setters
// store the normal with one 16-byte move and then the distance, and the default constructor makes (0, 0, 1) with
// distance 0 (0x004D4250).
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <math.h>
#include "Math/Vector4f.h"

namespace Math {
struct Vector3;

class Plane {
public:
    virtual ~Plane();                                                                      // 0x00451CA0
    Plane();                                                                               // 0x004D4250
    Plane(const Vector3* point, const Vector3* normal);                                    // 0x004D4270
    float SignedDistance(const Vector3* p) const;                                          // 0x004D42D0
    bool IntersectSegment(const Vector3* start, const Vector3* end, Vector3* out, bool clamp) const;  // 0x004D4300
    void SetFromPointNormal(const Vector3* point, const Vector3* src);                     // 0x004D4450
    void SetFromNormalDistance(const void* normal, float d, bool normalise);              // 0x004D44A0

    Vector4f normal;  // +0x10: x, y, z the normal, w the distance
};
}
