#pragma once
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include "Math/CollisionObject.h"

namespace Math
{

// The address library calls slot 4 CollisionObject::IntersectSegment. The base
// table holds __purecall, and the AABB table supplies the segment test.
class AABB : public CollisionObject
{
  public:
    virtual bool vf0C(void *a, void *b, void *c);
    virtual bool IntersectSegment(const Vector4f *from, Vector4f *to, Vector4f *hit, void *params, void *p5);

    Vector4f min;
    Vector4f max;
    Vector4f center;

    virtual ~AABB()
    {
    }

    AABB();
    AABB(const ::Vector3f *points, unsigned int count) throw();
    AABB &operator=(const AABB &source);
    void UpdateCenter();
    float DistanceSquared(const Vector4f *p);
    void Merge(const Vector4f *min3, const Vector4f *max3);
    void GetCenter(Vector4f *out);
    static float s_infinity;
    void SetFromPoints(const void *points, unsigned int stride, unsigned int count);
};
} // namespace Math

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
