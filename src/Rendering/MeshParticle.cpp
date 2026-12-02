#include "GraphicsStructures/MeshParticle.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"

extern const double g_randomScale15;

namespace GraphicsStructures
{
unsigned int MeshParticleRandomSeed;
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
    Math::Vector4f r;
    const Math::Vector4f axis(*reinterpret_cast<const __m128 *>(Quaternion::RotateVector(
        reinterpret_cast<Vector3 *>(&r), emitterRotation, reinterpret_cast<const Vector3 *>(&emitterParams->vC0))));
    MeshParticleRandomSeed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    unsigned int uVar5 = MeshParticleRandomSeed >> 0x10;
    _mm_store_ps(&spinAxis.x, axis.v);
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
        pq = reinterpret_cast<FromToWithResult>(static_cast<Quaternion (*)(const Vector3 *, const Vector3 *)>(
            &Quaternion::FromTo))(&q, (const Vector3 *)dir, (const Vector3 *)&velocity.x);
    }
    else
    {
        pq = reinterpret_cast<FromToWithResult>(static_cast<Quaternion (*)(const Vector3 *, const Vector3 *)>(
            &Quaternion::FromTo))(&q, (Vector3 *)&Vector3f::UnitZ(), (const Vector3 *)dir);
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

// The component pointers preserve the x87 operand load order.
static __forceinline Math::Vector4f FirstSpreadAxis(const Math::Vector4f &direction, const Math::Vector4f &velocity,
                                                    const float *directionZ, const float *velocityY,
                                                    const float *velocityZ)
{
    Math::Vector4f axis;
    axis.x = direction.y * velocity.z - direction.z * velocity.y;
    axis.y = velocityY[-1] * directionZ[0] - velocityY[1] * directionZ[-2];
    axis.z = velocityZ[-1] * directionZ[-2] - velocityZ[-2] * direction.y;
    return Math::Vector4f(axis.v);
}

static __forceinline Math::Vector4f CrossSpreadAxis(const Math::Vector4f &velocity, const Math::Vector4f &axis)
{
    Math::Vector4f cross;
    cross.x = velocity.y * axis.z - velocity.z * axis.y;
    cross.y = velocity.z * axis.x - velocity.x * axis.z;
    cross.z = velocity.x * axis.y - velocity.y * axis.x;
    return Math::Vector4f(cross.v);
}

// FUNCTION: 0x005ACB00
void GraphicsStructures::MeshParticle::ApplyMovementSpread(const EmitterParameters *parameters,
                                                           const EmitterUpdateContext *__restrict emitter, float dt)
{
    unsigned int seed = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
    MeshParticleRandomSeed = seed;
    int sample = (seed >> 16) & 0x7fff;
    float roll = (float)((double)sample * 3.0518509447574615e-05);
    float chance = parameters->invMovementSpreadUpdateDelay * dt;
    if (roll <= chance)
    {
        Math::Vector4f *v = &velocity;
        Math::Vector4f firstAxis;
        Math::Vector4f secondAxis;
        Math::Vector4f rotated;
        firstAxis.v = FirstSpreadAxis(emitter->vectors[1], *v, &emitter->vectors[1].v.m128_f32[2], &v->v.m128_f32[1],
                                      &v->v.m128_f32[2])
                          .v;
        secondAxis.v = CrossSpreadAxis(*v, firstAxis).v;

        if (parameters->movementSpreadX != 0.0f)
        {
            unsigned int next = seed * 0x343fd + 0x269ec3;
            MeshParticleRandomSeed = next;
            int bits = (next >> 16) & 0x7fff;
            float angle = (float)((double)bits * g_randomScale15 - 1.0) * parameters->movementSpreadX;
            Vector3 *result =
                Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&rotated), reinterpret_cast<const Vector3 *>(v),
                                         reinterpret_cast<const Vector3 *>(&firstAxis), angle);
            v->v = *reinterpret_cast<const __m128 *>(result);
        }
        if (parameters->movementSpreadY != 0.0f)
        {
            unsigned int next = MeshParticleRandomSeed * 0x343fd + 0x269ec3;
            MeshParticleRandomSeed = next;
            int bits = (next >> 16) & 0x7fff;
            float angle = (float)((double)bits * g_randomScale15 - 1.0) * parameters->movementSpreadY;
            Vector3 *result =
                Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&rotated), reinterpret_cast<const Vector3 *>(v),
                                         reinterpret_cast<const Vector3 *>(&secondAxis), angle);
            v->v = *reinterpret_cast<const __m128 *>(result);
        }
    }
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
            ApplyMovementSpread(parameters, static_cast<EmitterUpdateContext *>(emitter), dt);
        }
    }
    if (parameters->rotationalAcceleration != 0.0f)
    {
        rotationSpeed = rotationSpeed + parameters->rotationalAcceleration * dt;
    }
    spinAngle = dt * rotationSpeed * 6.283185482025146484375f + spinAngle;
}
#pragma float_control(pop)

const double g_randomScale15 = 0.00006103702f;
