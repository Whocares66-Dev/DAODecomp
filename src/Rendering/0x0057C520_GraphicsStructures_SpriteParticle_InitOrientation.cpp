// Candidate for 0x0057C520 GraphicsStructures::SpriteParticle::InitOrientation.
#include <xmmintrin.h>
#include <intrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

// Keep the particle SIMD storage aligned while using the verified vector type.
typedef __declspec(align(16)) Math::Vector4f ParticleVector4f;

// These out-of-line helpers are not declared by Quaternion.h.
extern "C" float* FUN_00451960();
extern "C" void* FUN_004EDE20();
extern "C" float* FUN_0057C4F0();
extern "C" Vector3* FUN_00451AF0(Vector3* out, const Vector3* a, const Vector3* b);
extern "C" void FUN_0057BDF0(const Vector3& a, const Vector3& b, float* outA, float* outB);
extern "C" Vector3* FUN_0053DFA0(Vector3* __restrict out, const Vector3* v, const Vector3* axis, float angle);

#pragma comment(linker, "/alternatename:_FUN_00451960=?UnitX@Vector3@@SAPAMXZ")
#pragma comment(linker, "/alternatename:_FUN_004EDE20=?UnitY@Vector3@@SAPAXXZ")
#pragma comment(linker, "/alternatename:_FUN_0057C4F0=?UnitZ@Vector3@@SAPAMXZ")
#pragma comment(linker, "/alternatename:_FUN_00451AF0=?Cross@Vector3@@SAPAV1@PAV1@PBV1@1@Z")
#pragma comment(linker, "/alternatename:_FUN_0057BDF0=?NormalizedPair@Vector3@@SAXABV1@0PAM1@Z")
#pragma comment(linker, "/alternatename:_FUN_0053DFA0=?RotateAboutAxis@Vector3@@SAPAV1@PAV1@PBV1@1M@Z")

__forceinline const Vector3& Neg(ParticleVector4f& out, const Vector3& v) {
    out.x=-v.x; out.y=-v.y; out.z=-v.z;
    return (const Vector3&)out;
}
extern double g_randomScale15;

namespace GraphicsStructures {
extern unsigned int ParticleRandomSeedSpread;

class SpriteParticle {
public:
    void InitOrientation(void* a, void* params, float base, float range, void* frame);
    ParticleVector4f position;
    ParticleVector4f velocity;
    float age;
    float inverseLife;
    float scale;
    float rotationSpeed;
    float flipbookPosition;
    char pad34[0x0C];
    ParticleVector4f axisA;
    ParticleVector4f axisB;
    ParticleVector4f normal;
    float roll;
    bool movementSpreadDisabled;
    bool touchedWorld;
};
}

// FUNCTION: 0x0057C520
void GraphicsStructures::SpriteParticle::InitOrientation(void* a0, void* params, float base, float range, void* frame)
{
    float* a = (float*)a0;
    struct Locals { ParticleVector4f tmp, neg, diff, rotate, y, x, cross4, cross3, inner; } l;
    ParticleRandomSeedSpread = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
    int r = (int)((ParticleRandomSeedSpread >> 0x10) & 0x7fff);
    float t = (float)((double)r * g_randomScale15 - 1.0);
    roll = t * range + base;

    ParticleVector4f res;
    switch (((int*)params)[1]) {
    case 0: {
        ParticleVector4f& tmp = l.tmp;
        tmp.x = -a[8];
        tmp.y = -a[9];
        tmp.z = -a[10];
        *(__m128*)&axisA = *(__m128*)&tmp;
        *(__m128*)&axisB = *(__m128*)(a + 12);
        tmp.x = -a[4];
        tmp.y = -a[5];
        tmp.z = -a[6];
        *(__m128*)&res = *(__m128*)&tmp;
        break;
    }
    case 1: {
        Quaternion* q = (Quaternion*)frame;
        q->GetXAxis((float*)&l.x);
        *(__m128*)&axisA = *(__m128*)&l.x;
        q->GetYAxis((float*)&l.y);
        *(__m128*)&axisB = *(__m128*)&l.y;
        q->GetZAxis((float*)&l.diff);
        *(__m128*)&res = *(__m128*)&l.diff;
        break;
    }
    case 2: {
        *(__m128*)&axisA = *(__m128*)FUN_00451960();
        *(__m128*)&axisB = *(__m128*)FUN_004EDE20();
        *(__m128*)&res = *(__m128*)FUN_0057C4F0();
        break;
    }
    case 3: {
        FUN_0057BDF0(Neg(l.neg, (const Vector3&)velocity), *FUN_00451AF0((Vector3*)&l.inner, &Neg(l.tmp, (const Vector3&)velocity), (const Vector3*)(a + 4)), &axisA.x, &axisB.x);
        *(__m128*)&res = *(__m128*)FUN_00451AF0((Vector3*)&l.cross4, (const Vector3*)&axisA, (const Vector3*)&axisB);
        break;
    }
    case 4: {
        ParticleVector4f& diff = l.diff;
        *(__m128*)&diff = _mm_sub_ps(*(__m128*)&position, *(__m128*)a);
        const Vector3& nz = Neg(l.neg, *(const Vector3*)FUN_0057C4F0());
        FUN_0057BDF0(Neg(l.tmp, *(const Vector3*)FUN_0057C4F0()), *FUN_00451AF0((Vector3*)&l.cross3, &nz, (const Vector3*)&diff), &axisA.x, &axisB.x);
        *(__m128*)&res = *(__m128*)FUN_00451AF0((Vector3*)&l.rotate, (const Vector3*)&axisA, (const Vector3*)&axisB);
        break;
    }
    default:
        goto done;
    }
    *(__m128*)&normal = *(__m128*)&res;
done:
    if (roll != 0.0f) {
        float* p1 = (float*)FUN_0053DFA0((Vector3*)&l.rotate, (Vector3*)&axisA, (Vector3*)&normal, roll);
        *(__m128*)&axisA = *(__m128*)p1;
        _ReadWriteBarrier();
        float* p2 = (float*)FUN_0053DFA0((Vector3*)&l.rotate, (Vector3*)&axisB, (Vector3*)&normal, (volatile float&)roll);
        *(__m128*)&axisB = *(__m128*)p2;
    }
}

