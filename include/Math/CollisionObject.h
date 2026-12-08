#pragma once
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"

namespace Math
{
class CollisionObject
{
  public:
    __forceinline CollisionObject()
    {
    }
    virtual ~CollisionObject()
    {
    }
    virtual void vf04(void *arg);
    virtual int vf08();
    virtual bool vf0C(void *a, void *b, void *c) = 0;
    virtual bool IntersectSegment(const Vector4f *from, Vector4f *to, Vector4f *hit, void *params, void *p5) = 0;
    virtual void SetMatrixA(const Matrix4x4f *matrix);
    virtual void SetMatrixB(const Matrix4x4f *matrix);
    CollisionObject &operator=(const CollisionObject &source);
    // Four 64-byte matrices at +0x10: the world transform and its inverse, then the same for the second pair.
    Matrix4x4f matrices[4];
};
} // namespace Math
