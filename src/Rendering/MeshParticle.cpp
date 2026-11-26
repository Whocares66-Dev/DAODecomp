#include "GraphicsStructures/MeshParticle.h"
#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"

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
}

__forceinline float Dot(const Math::Vector4f& a, const Math::Vector4f& b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}


// From src/Rendering/0x005AC9A0_GraphicsStructures_MeshParticle_InitRoll.cpp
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

// From src/Rendering/0x005ACA20_GraphicsStructures_MeshParticle_GetOrientation.cpp
// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(float* outQuat, const float* dir)
{
    float len2 = Dot(velocity, velocity);
    Quaternion q;
    Quaternion local_10;
    typedef Quaternion* (__cdecl *FromToWithResult)(Quaternion*, const Vector3*, const Vector3*);
    Quaternion* pq;
    if (len2 > 0.0f) {
        pq = reinterpret_cast<FromToWithResult>(&Quaternion::FromTo)(&q, (const Vector3*)dir, (const Vector3*)&velocity.x);
    } else {
        pq = reinterpret_cast<FromToWithResult>(&Quaternion::FromTo)(&q, Vector3::UnitZ(), (const Vector3*)dir);
    }
    outQuat[0] = pq->x;
    outQuat[1] = pq->y;
    outQuat[2] = pq->z;
    outQuat[3] = pq->w;
    Quaternion* b = q.FromAxisAngle(&spinAxis.x, spinAngle);
    Quaternion* m = Quaternion::Multiply(&local_10, *(Quaternion*)outQuat, *b);
    outQuat[0] = m->x;
    outQuat[1] = m->y;
    outQuat[2] = m->z;
    outQuat[3] = m->w;
}
