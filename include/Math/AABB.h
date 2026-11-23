#pragma once
#include <xmmintrin.h>
#include "Math/CollisionObject.h"

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    Vector4f() {}
    explicit Vector4f(int) {}
    enum Init { ZeroXYZ };
    explicit Vector4f(Init) { x = 0.0f; y = 0.0f; z = 0.0f; }
    Vector4f* NormalizeW();
    void* NormalizedW(float* source);
    static float* NormalizedXYZ(float*, float*);
};

// The address library calls slot 4 CollisionObject::IntersectSegment. The base
// table holds __purecall, and the AABB table supplies the segment test.
class AABB : public CollisionObject {
public:
    virtual bool vf0C(void* a, void* b, void* c);
    virtual bool IntersectSegment(void* from, void* to, void* hit, void* params, void* p5);

    Vector4f min;
    Vector4f max;
    Vector4f center;

    AABB();
    AABB(void* points, unsigned int count) throw();
    void* operator=(void* source);
    void UpdateCenter();
    float DistanceSquared(const Vector4f* p);
    void Merge(float* min3, float* max3);
    void GetCenter(void* out);
    static float s_infinity;
    void SetFromPoints(void* points, unsigned int stride, unsigned int count);
};
}

inline Math::AABB::AABB()
{
    min.x = 0.0f;
    min.y = 0.0f;
    min.z = 0.0f;
    max.x = 0.0f;
    max.y = 0.0f;
    max.z = 0.0f;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
}
