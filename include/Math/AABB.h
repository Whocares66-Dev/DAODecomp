#pragma once
#include <xmmintrin.h>

namespace Math {
// The shared CollisionObject header is not verified and includes derived fields.
class CollisionObject {
public:
    virtual ~CollisionObject();
    virtual void vf04(void* arg);
    virtual int vf08();
    virtual bool vf0C(void* a, void* b, void* c) = 0;
    virtual bool FUN_004D31C0(void* from, void* to, void* hit, void* params, void* p5) = 0;
    virtual void SetMatrixA(void* matrix);
    virtual void SetMatrixB(void* matrix);
    void* operator=(void* source);
    // Four 64-byte matrices at +0x10. Integer storage preserves the stack-buffer
    // classification of the original callers while retaining 16-byte alignment.
    __declspec(align(16)) int matrices[64];
};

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
    virtual bool FUN_004D31C0(void* from, void* to, void* hit, void* params, void* p5);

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
