#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

struct AlignedRollAxis {
    union { __m128 value; struct { float x, y, z, w; }; };
    AlignedRollAxis() {}
    AlignedRollAxis(const AlignedRollAxis& other) : value(other.value) {}
};

struct EmitterParams {
    char pad[0xc0];
    Vector3 axis;
};

extern const double g_randomScale15;

namespace GraphicsStructures {
extern unsigned int MeshParticleRandomSeed;

class __declspec(align(16)) MeshParticle {
public:
    void InitRoll(void* unused, const EmitterParams* params, float base, float range, const Quaternion* emitterRotation);

    Math::Vector4f position;      // +0x00
    Math::Vector4f velocity;      // +0x10
    float age;                    // +0x20
    float inverseLife;            // +0x24
    float scale;                  // +0x28
    float rotationSpeed;          // +0x2C
    float flipbookPosition;       // +0x30
    int pad0[3];                  // +0x34
    Math::Vector4f spinAxis;      // +0x40
    float spinAngle;              // +0x50
    bool movementSpreadDisabled;  // +0x54
    int pad1[2];                  // +0x58
};
}

// FUNCTION: 0x005AC9A0
void GraphicsStructures::MeshParticle::InitRoll(void* unused, const EmitterParams* params, float base, float range, const Quaternion* emitterRotation)
{
    AlignedRollAxis r;
    AlignedRollAxis axis = *reinterpret_cast<const AlignedRollAxis*>(Quaternion::RotateVector(reinterpret_cast<Vector3*>(&r), emitterRotation, &params->axis));
    MeshParticleRandomSeed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    unsigned int uVar5 = MeshParticleRandomSeed >> 0x10;
    _mm_store_ps(&spinAxis.x, axis.value);
    float t = (float)((double)(int)(uVar5 & 0x7fff) * g_randomScale15 - 1.0);
    spinAngle = t * range + base;
}
