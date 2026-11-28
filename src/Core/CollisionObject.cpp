#include "Math/AABB.h"

namespace Math
{
struct __declspec(align(16)) Matrix4x4f
{
    __m128 r0, r1, r2, r3;
    float *InverseRigid(float *out);
    static float *__cdecl MultiplyVector4(float *out, float *matrix, float *v);
};
struct __declspec(align(16)) Matrix4x4fOut
{
    float f[16];
};
} // namespace Math

namespace Math
{
struct Vec4
{
    float x, y, z, w;
};
} // namespace Math

namespace Geometry
{
bool __cdecl ClipSegmentToAABB(float *a, float *b, float *mn, float *mx, void *hit, int unk);
}

// From src/Core/0x00451C60_Math_CollisionObject_CollisionObject.cpp
// FUNCTION: 0x00451C60
Math::CollisionObject::~CollisionObject()
{
}

// From src/Core/0x004522E0_Math_CollisionObject_operator.cpp
namespace Math
{
// FUNCTION: 0x004522E0
void *CollisionObject::operator=(void *source)
{
    CollisionObject *src = (CollisionObject *)source;
    __m128 *m = (__m128 *)matrices;
    __m128 *sm = (__m128 *)src->matrices;
    m[0] = sm[0];
    m[1] = sm[1];
    m[2] = sm[2];
    m[3] = sm[3];
    m[4] = sm[4];
    m[5] = sm[5];
    m[6] = sm[6];
    m[7] = sm[7];
    m[8] = sm[8];
    m[9] = sm[9];
    m[10] = sm[10];
    m[11] = sm[11];
    m[12] = sm[12];
    m[13] = sm[13];
    m[14] = sm[14];
    m[15] = sm[15];
    return this;
}

} // namespace Math

// From src/Core/0x004D2A60_Math_CollisionObject_SetMatrixA.cpp
namespace Math
{
// FUNCTION: 0x004D2A60
void CollisionObject::SetMatrixA(void *matrix)
{
    Matrix4x4f *src = (Matrix4x4f *)matrix;
    Matrix4x4f *d = (Matrix4x4f *)matrices;
    Matrix4x4f &inv = ((Matrix4x4f *)matrices)[1];
    d->r0 = src->r0;
    d->r1 = src->r1;
    d->r2 = src->r2;
    d->r3 = src->r3;
    int buf[16];
    Matrix4x4f *p = (Matrix4x4f *)d->InverseRigid((float *)buf);
    inv.r0 = p->r0;
    inv.r1 = p->r1;
    inv.r2 = p->r2;
    inv.r3 = p->r3;
}

} // namespace Math

// From src/Core/0x004D2AD0_Math_CollisionObject_SetMatrixB.cpp
namespace Math
{
// FUNCTION: 0x004D2AD0
void CollisionObject::SetMatrixB(void *matrix)
{
    Matrix4x4f *src = (Matrix4x4f *)matrix;
    Matrix4x4f *d = ((Matrix4x4f *)matrices) + 2;
    Matrix4x4f &invB = ((Matrix4x4f *)matrices)[3];
    d->r0 = src->r0;
    d->r1 = src->r1;
    d->r2 = src->r2;
    d->r3 = src->r3;
    int buf[16];
    Matrix4x4f *p = (Matrix4x4f *)d->InverseRigid((float *)buf);
    invB.r0 = p->r0;
    invB.r1 = p->r1;
    invB.r2 = p->r2;
    invB.r3 = p->r3;
}

} // namespace Math

// From src/Core/0x004D31C0_Math_CollisionObject_IntersectSegment.cpp
namespace Math
{
// FUNCTION: 0x004D31C0
bool AABB::IntersectSegment(void *from, void *to, void *hit, void *params, void *p5)
{
    struct
    {
        Vec4 b, a, q, c;
    } v;
    Vector4f p;
    p.x = ((float *)from)[0];
    p.y = ((float *)from)[1];
    p.z = ((float *)from)[2];
    p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.a.x, (float *)&matrices[16], &p.x);
    p.x = ((float *)to)[0];
    p.y = ((float *)to)[1];
    p.z = ((float *)to)[2];
    p.w = 1.0f;

    Matrix4x4f::MultiplyVector4(&v.b.x, (float *)&matrices[16], &p.x);
    float invB = (v.b.w != 0.0f) ? 1.0f / v.b.w : 1.0f;

    v.q.x = v.b.x * invB;
    v.q.y = v.b.y * invB;
    v.q.z = v.b.z * invB;
    float invA = (v.a.w != 0.0f) ? 1.0f / v.a.w : 1.0f;
    p.x = v.a.x * invA;
    p.y = v.a.y * invA;
    p.z = v.a.z * invA;
    bool ok = Geometry::ClipSegmentToAABB(&p.x, &v.q.x, &min.x, &max.x, hit, 0);
    if (ok)
    {
        v.q.x = ((float *)hit)[0];
        v.q.y = ((float *)hit)[1];
        v.q.z = ((float *)hit)[2];
        v.q.w = 1.0f;

        float *result = Matrix4x4f::MultiplyVector4(&v.c.x, (float *)matrices, &v.q.x);
        p.x = result[0];
        p.y = result[1];
        p.z = result[2];
        p.w = result[3];
        p.NormalizeW();
        *(__m128 *)hit = *(__m128 *)&p;
        if (params == 0 || ((char *)params)[6] != 1)
        {
            *(__m128 *)to = *(__m128 *)&p;
        }
    }
    return ok;
}

} // namespace Math
