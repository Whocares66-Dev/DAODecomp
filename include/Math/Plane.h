#pragma once
#include <xmmintrin.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <math.h>
namespace Math {
struct __declspec(align(16)) Vector4 { float x, y, z, w; };
struct __declspec(align(16)) Vector3 {
    float x, y, z;
    static Vector4* Normalized(void* out, const Vector3* v);
};
struct N3 { float v[3]; N3(float z = 1) { v[0]=0; v[1]=0; v[2]=z; } };
class Plane {
public:
    virtual ~Plane();
    Plane();
    Plane(const Vector3* point, const Vector3* normal);
    float SignedDistance(const Vector3* p) const;
    bool IntersectSegment(const Vector3* start, const Vector3* end, Vector3* out, bool clamp) const;
    void SetFromPointNormal(const Vector3* point, const Vector3* src);
    void SetFromNormalDistance(const void* normal, float d, bool normalise);
    char pad0[12];
    N3 n;
    float distance;
};
}

