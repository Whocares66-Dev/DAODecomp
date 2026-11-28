#include "GraphicsStructures/MeshParticle.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "GraphicsStructures/EmitterParameters.h"

struct AlignedRollAxis
{
    union {
        __m128 value;
        struct
        {
            float x, y, z, w;
        };
    };
    AlignedRollAxis()
    {
    }
    AlignedRollAxis(const AlignedRollAxis &other) : value(other.value)
    {
    }
};

extern const double g_randomScale15;

namespace GraphicsStructures
{
extern unsigned int MeshParticleRandomSeed;
}

__forceinline float Dot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

// FUNCTION: 0x005AC5A0
GraphicsStructures::MeshParticle::MeshParticle()
    : position(0.0f, 0.0f, 0.0f), velocity(0.0f, 0.0f, 0.0f), age(0.0f), inverseLife(0.0f), scale(0.0f),
      rotationSpeed(0.0f), flipbookPosition(0.0f), spinAxis(0.0f, 0.0f, 0.0f)
{
    spinAngle = 0.0f;
    movementSpreadDisabled = false;
}

// From src/Rendering/0x005AC9A0_GraphicsStructures_MeshParticle_InitRoll.cpp
// FUNCTION: 0x005AC9A0
void GraphicsStructures::MeshParticle::InitRoll(void *unused, const EmitterParams *params, float base, float range,
                                                const Quaternion *emitterRotation)
{
    const EmitterParameters *emitterParams = reinterpret_cast<const EmitterParameters *>(params);
    AlignedRollAxis r;
    AlignedRollAxis axis = *reinterpret_cast<const AlignedRollAxis *>(Quaternion::RotateVector(
        reinterpret_cast<Vector3 *>(&r), emitterRotation, reinterpret_cast<const Vector3 *>(&emitterParams->vC0)));
    MeshParticleRandomSeed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    unsigned int uVar5 = MeshParticleRandomSeed >> 0x10;
    _mm_store_ps(&spinAxis.x, axis.value);
    float t = (float)((double)(int)(uVar5 & 0x7fff) * g_randomScale15 - 1.0);
    spinAngle = t * range + base;
}

// From
// src/Rendering/0x005ACA20_GraphicsStructures_MeshParticle_GetOrientation.cpp
// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(float *outQuat, const float *dir)
{
    float len2 = Dot(velocity, velocity);
    Quaternion q;
    Quaternion local_10;
    typedef Quaternion *(__cdecl * FromToWithResult)(Quaternion *, const Vector3 *, const Vector3 *);
    Quaternion *pq;
    if (len2 > 0.0f)
    {
        pq = reinterpret_cast<FromToWithResult>(&Quaternion::FromTo)(&q, (const Vector3 *)dir,
                                                                     (const Vector3 *)&velocity.x);
    }
    else
    {
        pq = reinterpret_cast<FromToWithResult>(&Quaternion::FromTo)(&q, Vector3::UnitZ(), (const Vector3 *)dir);
    }
    outQuat[0] = pq->x;
    outQuat[1] = pq->y;
    outQuat[2] = pq->z;
    outQuat[3] = pq->w;
    Quaternion *b = q.FromAxisAngle(&spinAxis.x, spinAngle);
    Quaternion *m = Quaternion::Multiply(&local_10, *(Quaternion *)outQuat, *b);
    outQuat[0] = m->x;
    outQuat[1] = m->y;
    outQuat[2] = m->z;
    outQuat[3] = m->w;
}

// Keep the spin multiplier as a 32-bit x87 operand.
#pragma float_control(precise, off, push)
// FUNCTION: 0x005ACCE0
void GraphicsStructures::MeshParticle::UpdateSpinAndMovementSpread(void *emitter, void *params, float dt)
{
    EmitterParameters *parameters = static_cast<EmitterParameters *>(params);
    if (!movementSpreadDisabled)
    {
        if (parameters->movementSpreadX != 0.0f || parameters->movementSpreadY != 0.0f)
        {
            ApplyMovementSpread(params, emitter, dt);
        }
    }
    if (parameters->rotationalAcceleration != 0.0f)
    {
        rotationSpeed = rotationSpeed + parameters->rotationalAcceleration * dt;
    }
    spinAngle = dt * rotationSpeed * 6.283185482025146484375f + spinAngle;
}
#pragma float_control(pop)
