#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    union {
        __m128 packed;
        struct { float x, y, z, w; };
        float component[4];
    };

    Vector4f() {}
    Vector4f(const Vector4f& other) : packed(other.packed) {}
    Vector4f& operator=(const Vector4f& other) {
        packed = other.packed;
        return *this;
    }
};
}

struct Vector3 {
    float x, y, z;
    static Vector3* __cdecl RotateAboutAxis(Vector3* __restrict out, const Vector3* v,
                                            const Vector3* axis, float angle);
};

static __forceinline Math::Vector4f cross(const Math::Vector4f& a, const Math::Vector4f& b)
{
    Math::Vector4f result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
    return result;
}

// Each pointer indexes the vector from the component named in the parameter.
static __forceinline Math::Vector4f firstSpreadAxis(const float* emitterZ,
                                                    const float* velocityY,
                                                    const float* velocityZ)
{
    Math::Vector4f axis;
    axis.x = emitterZ[-1] * velocityZ[0] - emitterZ[0] * velocityY[0];
    axis.y = velocityY[-1] * emitterZ[0] - velocityY[1] * emitterZ[-2];
    axis.z = velocityZ[-1] * emitterZ[-2] - velocityZ[-2] * emitterZ[-1];
    return axis;
}

extern const double g_randomScale15;

namespace GraphicsStructures {
extern unsigned MeshParticleRandomSeed;

class MeshParticle {
public:
    void ApplyMovementSpread(void* props, void* __restrict emitter, float dt) __restrict;

    Math::Vector4f position;
    Math::Vector4f velocity;
};
}

// FUNCTION: 0x005ACB00
void GraphicsStructures::MeshParticle::ApplyMovementSpread(void* props, void* __restrict emitter, float dt)
{
    unsigned seed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    MeshParticleRandomSeed = seed;
    int sample = (seed >> 16) & 0x7fff;
    float roll = (float)((double)sample * 3.0518509447574615e-05);
    float chance = *(float*)((char*)props + 0x4c) * dt;
    if (roll <= chance) {
        Math::Vector4f* v = &velocity;
        Math::Vector4f firstAxis;
        Math::Vector4f secondAxis;
        Math::Vector4f rotated;
        const Math::Vector4f* direction = (const Math::Vector4f*)((char*)emitter + 0x10);
        firstAxis = firstSpreadAxis(&direction->component[2], &v->component[1], &v->component[2]);
        secondAxis = cross(*v, firstAxis);

        if (*(float*)((char*)props + 0x44) != 0.0f) {
            unsigned next = seed * 0x343fd + 0x269ec3;
            MeshParticleRandomSeed = next;
            int bits = (next >> 16) & 0x7fff;
            float angle = (float)((double)bits * g_randomScale15 - 1.0) * *(float*)((char*)props + 0x44);
            Vector3* result = Vector3::RotateAboutAxis((Vector3*)&rotated, (const Vector3*)v,
                                                       (const Vector3*)&firstAxis, angle);
            v->packed = *(__m128*)result;
        }
        if (*(float*)((char*)props + 0x48) != 0.0f) {
            unsigned next = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
            MeshParticleRandomSeed = next;
            int bits = (next >> 16) & 0x7fff;
            float angle = (float)((double)bits * g_randomScale15 - 1.0) * *(float*)((char*)props + 0x48);
            Vector3* result = Vector3::RotateAboutAxis((Vector3*)&rotated, (const Vector3*)v,
                                                       (const Vector3*)&secondAxis, angle);
            v->packed = *(__m128*)result;
        }
    }
}
