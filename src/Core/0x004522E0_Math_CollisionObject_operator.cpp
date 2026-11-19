#include <xmmintrin.h>

namespace Math {

class CollisionObject {
public:
    virtual ~CollisionObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void* from, void* to, void* hit, void* params, void* p5) = 0;
    virtual void SetMatrixA(void* matrix);
    virtual void SetMatrixB(void* matrix);
    void* operator=(void* source);
    __m128 m[16];   // +0x10
};

// FUNCTION: 0x004522E0
void* CollisionObject::operator=(void* source) {
    CollisionObject* src = (CollisionObject*)source;
    m[0] = src->m[0];
    m[1] = src->m[1];
    m[2] = src->m[2];
    m[3] = src->m[3];
    m[4] = src->m[4];
    m[5] = src->m[5];
    m[6] = src->m[6];
    m[7] = src->m[7];
    m[8] = src->m[8];
    m[9] = src->m[9];
    m[10] = src->m[10];
    m[11] = src->m[11];
    m[12] = src->m[12];
    m[13] = src->m[13];
    m[14] = src->m[14];
    m[15] = src->m[15];
    return this;
}

}
