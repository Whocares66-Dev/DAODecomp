#include <xmmintrin.h>

namespace Math {

struct Vec4 {
    float x, y, z, w;
};

struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f* NormalizeW();
};

struct Matrix4x4f {
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};

}

namespace Geometry {
bool __cdecl ClipSegmentToAABB(float* a, float* b, float* mn, float* mx, void* hit, int unk);
}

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
    __m128 m[16];   // +0x10: m[0..3] matrix A, m[4..7] matrix B
    float aabbMin[4];   // +0x110
    float aabbMax[4];   // +0x120
};

// FUNCTION: 0x004D31C0
bool CollisionObject::IntersectSegment(void* from, void* to, void* hit, void* params, void* p5) {
    struct { Vec4 b, a, q, c; } v;
    Vector4f p;
    p.x = ((float*)from)[0]; p.y = ((float*)from)[1]; p.z = ((float*)from)[2]; p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.a.x, (float*)&m[4], &p.x);
    p.x = ((float*)to)[0]; p.y = ((float*)to)[1]; p.z = ((float*)to)[2]; p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.b.x, (float*)&m[4], &p.x);
    float invB = (v.b.w != 0.0f) ? 1.0f / v.b.w : 1.0f;

    v.q.x = v.b.x * invB; v.q.y = v.b.y * invB; v.q.z = v.b.z * invB;
    float invA = (v.a.w != 0.0f) ? 1.0f / v.a.w : 1.0f;
    p.x = v.a.x * invA; p.y = v.a.y * invA; p.z = v.a.z * invA;
    bool ok = Geometry::ClipSegmentToAABB(&p.x, &v.q.x, aabbMin, aabbMax, hit, 0);
    if (ok) {
        v.q.x = ((float*)hit)[0]; v.q.y = ((float*)hit)[1]; v.q.z = ((float*)hit)[2]; v.q.w = 1.0f;

        float* result = Matrix4x4f::MultiplyVector4(&v.c.x, (float*)&m[0], &v.q.x);
        p.x = result[0]; p.y = result[1]; p.z = result[2]; p.w = result[3];
        p.NormalizeW();
        *(__m128*)hit = *(__m128*)&p;
        if (params == 0 || ((char*)params)[6] != 1) {
            *(__m128*)to = *(__m128*)&p;
        }
    }
    return ok;
}

}



