// Candidate for 0x0057C520 GraphicsStructures::SpriteParticle::InitOrientation.
#include <xmmintrin.h>
#include <intrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class __declspec(align(16)) Vector3 {
public:
    float x, y, z, w;
    static float* UnitX();
    static void* UnitY();
    static float* UnitZ();
    static Vector3* Cross(Vector3* out, const Vector3* a, const Vector3* b);
    static void NormalizedPair(const Vector3& a, const Vector3& b, float* outA, float* outB);
    __forceinline Vector3 operator-() const { Vector3 v; v.x=-x; v.y=-y; v.z=-z; return v; }
    static Vector3* RotateAboutAxis(Vector3* __restrict out, const Vector3* v, const Vector3* axis, float angle);
};

__forceinline const Vector3& Neg(Math::Vector4f& out, const Vector3& v) {
    out.x=-v.x; out.y=-v.y; out.z=-v.z;
    return (const Vector3&)out;
}
class Quaternion {
public:
    void GetXAxis(float* out);
    void GetYAxis(float* out);
    void GetZAxis(float* out);
};

extern double g_randomScale15;

namespace GraphicsStructures {
extern unsigned int ParticleRandomSeedSpread;

class SpriteParticle {
public:
    void InitOrientation(void* a, void* params, float base, float range, void* frame);
    Math::Vector4f position;
    Math::Vector4f velocity;
    float age;
    float inverseLife;
    float scale;
    float rotationSpeed;
    float flipbookPosition;
    char pad34[0x0C];
    Math::Vector4f axisA;
    Math::Vector4f axisB;
    Math::Vector4f normal;
    float roll;
    bool movementSpreadDisabled;
    bool touchedWorld;
};
}

// FUNCTION: 0x0057C520
void GraphicsStructures::SpriteParticle::InitOrientation(void* a0, void* params, float base, float range, void* frame)
{
    float* a = (float*)a0;
    struct Locals { Math::Vector4f tmp, neg, diff, rotate, y, x, cross4, cross3, inner; } l;
    ParticleRandomSeedSpread = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
    int r = (int)((ParticleRandomSeedSpread >> 0x10) & 0x7fff);
    float t = (float)((double)r * g_randomScale15 - 1.0);
    roll = t * range + base;

    Math::Vector4f res;
    switch (((int*)params)[1]) {
    case 0: {
        Math::Vector4f& tmp = l.tmp;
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
        *(__m128*)&axisA = *(__m128*)Vector3::UnitX();
        *(__m128*)&axisB = *(__m128*)Vector3::UnitY();
        *(__m128*)&res = *(__m128*)Vector3::UnitZ();
        break;
    }
    case 3: {
        Vector3::NormalizedPair(Neg(l.neg, (const Vector3&)velocity), *Vector3::Cross((Vector3*)&l.inner, &Neg(l.tmp, (const Vector3&)velocity), (const Vector3*)(a + 4)), &axisA.x, &axisB.x);
        *(__m128*)&res = *(__m128*)Vector3::Cross((Vector3*)&l.cross4, (const Vector3*)&axisA, (const Vector3*)&axisB);
        break;
    }
    case 4: {
        Math::Vector4f& diff = l.diff;
        *(__m128*)&diff = _mm_sub_ps(*(__m128*)&position, *(__m128*)a);
        const Vector3& nz = Neg(l.neg, *(const Vector3*)Vector3::UnitZ());
        Vector3::NormalizedPair(Neg(l.tmp, *(const Vector3*)Vector3::UnitZ()), *Vector3::Cross((Vector3*)&l.cross3, &nz, (const Vector3*)&diff), &axisA.x, &axisB.x);
        *(__m128*)&res = *(__m128*)Vector3::Cross((Vector3*)&l.rotate, (const Vector3*)&axisA, (const Vector3*)&axisB);
        break;
    }
    default:
        goto done;
    }
    *(__m128*)&normal = *(__m128*)&res;
done:
    if (roll != 0.0f) {
        float* p1 = (float*)Vector3::RotateAboutAxis((Vector3*)&l.rotate, (Vector3*)&axisA, (Vector3*)&normal, roll);
        *(__m128*)&axisA = *(__m128*)p1;
        _ReadWriteBarrier();
        float* p2 = (float*)Vector3::RotateAboutAxis((Vector3*)&l.rotate, (Vector3*)&axisB, (Vector3*)&normal, (volatile float&)roll);
        *(__m128*)&axisB = *(__m128*)p2;
    }
}

