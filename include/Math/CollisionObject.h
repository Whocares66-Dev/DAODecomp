#pragma once
#include <xmmintrin.h>
namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    __m128 r0, r1, r2, r3;
    float* InverseRigid(float* out);
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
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
    void* operator=(void* source);
    union {
        __m128 m[16];
        struct { Matrix4x4f matA, inv, matB, invB; };
    };
    float aabbMin[4];
    float aabbMax[4];
    int f150, f154, f158;
};
}
