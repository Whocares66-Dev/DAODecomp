#include <xmmintrin.h>

namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void* from, void* to, void* hit, void* params, void* p5);
    virtual void SetMatrixA(void* matrix);
    virtual void SetMatrixB(void* matrix);
    void* operator=(void* source);
};

class AABB : public CollisionObject {
public:
    int pad0[(0x110 - 4) / 4];
    __m128 min;
    __m128 max;
    __m128 center;

    void* operator=(void* source);
};
}

// FUNCTION: 0x00452F40
void* Math::AABB::operator=(void* source)
{
    Math::AABB* s = (Math::AABB*)source;
    CollisionObject::operator=(source);
    min = s->min;
    max = s->max;
    center = s->center;
    return this;
}
