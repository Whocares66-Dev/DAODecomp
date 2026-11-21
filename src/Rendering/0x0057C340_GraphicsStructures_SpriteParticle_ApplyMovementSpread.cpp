// Candidate for 0x0057C340 GraphicsStructures::SpriteParticle::ApplyMovementSpread
#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0f), y(0.0f), z(0.0f) {}
};
}

namespace GraphicsStructures {
extern unsigned int ParticleRandomSeedSpread;

class SpriteParticle {
public:
    int pad0[4];
    Math::Vector4f velocity;
    int pad20[8];
    Math::Vector4f axisA;
    Math::Vector4f axisB;
    Math::Vector4f normal;
    void ApplyMovementSpread(void* params, void* unused, float dt) __restrict;
};
}

struct __declspec(align(16)) Vector3 { float x,y,z,w; static Vector3* RotateAboutAxis(Vector3*, const Vector3*, const Vector3*, float); };

// FUNCTION: 0x0057C340
void GraphicsStructures::SpriteParticle::ApplyMovementSpread(void* params, void* unused, float dt)
{
    unsigned int seed = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
    int r = (int)((seed >> 16) & 0x7fff);
    ParticleRandomSeedSpread = seed;
    float rnd = (float)((double)r * 3.0518509447574615e-05);
    float prod = *(float*)((char*)params + 0x4c) * dt;
    if (rnd <= prod) {
    Math::Vector4f axis;
    Math::Vector4f axisB;
    switch (*(int*)((char*)params + 4)) {
    case 0:
    case 1:
    case 2:
        *(__m128*)&axis = *(__m128*)&this->axisA;
        *(__m128*)&axisB = *(__m128*)&this->axisB;
        break;
    case 3:
    case 4:
        *(__m128*)&axis = *(__m128*)&this->normal;
        *(__m128*)&axisB = *(__m128*)&this->axisB;
        break;
    }
    if (*(float*)((char*)params + 0x44) != 0.0f) {
        seed = seed * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpread = seed;
        float t = (float)((double)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
        float angle = t * *(float*)((char*)params + 0x44);
        Vector3 out;
        Vector3* res = Vector3::RotateAboutAxis(&out, (Vector3*)&this->velocity, (Vector3*)&axis, angle);
        *(__m128*)&this->velocity = *(__m128*)res;
    }
    if (*(float*)((char*)params + 0x48) != 0.0f) {
        unsigned int s = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
        ParticleRandomSeedSpread = s;
        float t = (float)((double)(int)((s >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
        float angle = t * *(float*)((char*)params + 0x48);
        Vector3 out;
        Vector3* res = Vector3::RotateAboutAxis(&out, (Vector3*)&this->velocity, (Vector3*)&axisB, angle);
        *(__m128*)&this->velocity = *(__m128*)res;
    }
    }
}


