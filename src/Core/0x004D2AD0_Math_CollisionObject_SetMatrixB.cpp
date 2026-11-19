#include <xmmintrin.h>

namespace Math {

struct __declspec(align(16)) Matrix4x4f {
    __m128 r0, r1, r2, r3;
    float* InverseRigid(float* out);
};

class CollisionObject {
public:
    virtual ~CollisionObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void* from, void* to, void* hit, void* params, void* p5) = 0;
    virtual void SetMatrixA(void* matrix);
    virtual void SetMatrixB(void* matrix);
    char pad0[0x90 - 0x1c];
    Matrix4x4f matA;   // +0x90
    Matrix4x4f inv;    // +0xd0
};

// FUNCTION: 0x004D2AD0
void CollisionObject::SetMatrixB(void* matrix) {
    Matrix4x4f* src = (Matrix4x4f*)matrix;
    Matrix4x4f* d = &matA;
    d->r0 = src->r0;
    d->r1 = src->r1;
    d->r2 = src->r2;
    d->r3 = src->r3;
    int buf[16];
    Matrix4x4f* p = (Matrix4x4f*)d->InverseRigid((float*)buf);
    inv.r0 = p->r0;
    inv.r1 = p->r1;
    inv.r2 = p->r2;
    inv.r3 = p->r3;
}

}
