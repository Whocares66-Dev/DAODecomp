#pragma once
#include <xmmintrin.h>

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
    virtual bool IntersectSegment(float *from, void *to, void *hit, char *params, void *p5) = 0;
    virtual void SetMatrixA(void *matrix);
    virtual void SetMatrixB(void *matrix);
    CollisionObject &operator=(const CollisionObject &source);
    // Four 64-byte matrices at +0x10. Integer storage preserves the stack-buffer
    // classification of the original callers while retaining 16-byte alignment.
    union {
        __declspec(align(16)) int matrices[64];
        __m128 rows[16];
    };
};
} // namespace Math
