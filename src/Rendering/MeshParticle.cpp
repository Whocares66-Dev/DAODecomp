// The original translation unit of the object 0x005AC5A0..0x005ACD50 (MeshParticle).

#include "PCH/GraphicsPCH.h"
#include "Math/Vector3f.h"
#include "Math/Vector3Scale.h"
#include "GraphicsStructures/ParticleRandom.h"
#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"

extern const double g_randomScale15 = 2.0f / 32767.0f; // 0x00AF7EB8
extern const float kMeshParticleEpsilon;

namespace GraphicsStructures
{
static unsigned int MeshParticleRandomSeed; // 0x00C323A4
} // namespace GraphicsStructures

inline float Dot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

static inline float VectorLength(const Math::Vector4f &v)
{
    double y = v.y;
    double x = v.x;
    double z = v.z;
    return sqrtf(float(x * x + y * y + z * z));
}

static inline float SignedSpread(unsigned seed)
{
    int sample = (seed >> 16) & 0x7fff;
    return sample * g_randomScale15 - 1.0;
}

// FUNCTION: 0x005AC5A0
GraphicsStructures::MeshParticle::MeshParticle()
    : position(0.0f, 0.0f, 0.0f), velocity(0.0f, 0.0f, 0.0f), age(0.0f), inverseLife(0.0f), scale(0.0f),
      rotationSpeed(0.0f), flipbookPosition(0.0f), spinAxis(0.0f, 0.0f, 0.0f)
{
    spinAngle = 0.0f;
    movementSpreadDisabled = false;
}

// FUNCTION: 0x005AC5E0
void GraphicsStructures::MeshParticle::Update(const EmitterUpdateContext *emitter, const EmitterParameters *properties,
                                              float dt)
{
    Math::Vector4f offset;
    Vector3f midpoint(Vector3f::Uninitialized);

    if (emitter->inheritsMotion && kMeshParticleEpsilon < dt)
    {
        offset.v = (Vector3f(position.v) - Vector3f(emitter->previousInheritPosition.v)).simd;
        position = *Quaternion::RotateVector(&midpoint.xyzw, &emitter->previousInheritRotationConjugate, &offset);
        position.v =
            _mm_add_ps(emitter->inheritPosition.v,
                       Quaternion::RotateVector<Math::Vector4f>(&offset, &emitter->inheritRotation, &position)->v);
        velocity =
            *Quaternion::RotateVector<Math::Vector4f>(&offset, &emitter->previousInheritRotationConjugate, &velocity);
        velocity = *Quaternion::RotateVector<Math::Vector4f>(&offset, &emitter->inheritRotation, &velocity);
    }

    {
        Vector3f forceStep(Vector3f::Uninitialized);
        const Vector3f oldVelocity(velocity.v);
        const float accelerationStep = properties->acceleration * dt;
        const float halfAccelerationStep = accelerationStep * 0.5f;
        Vector3::Scale3(&forceStep.xyzw, &properties->worldAcceleration, dt);
        Vector3::Scale3(&midpoint, &forceStep, 0.5f);
        SetXYZ(offset, position.x, position.y, position.z);
        velocity.v = (Vector3f(_mm_load_ps(&velocity.x)) + oldVelocity * accelerationStep + forceStep).simd;
        midpoint = oldVelocity * halfAccelerationStep + midpoint;
        midpoint = Vector3f(velocity.v) + midpoint * dt;
        const Vector3f newPosition = _mm_add_ps(_mm_load_ps(&offset.x), (midpoint * dt).simd);
        const float currentAge = age;
        position.v = newPosition.simd;
        const float previousAge = currentAge - dt;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = (currentAge * currentAge - previousAge * previousAge) * 0.5f * -9.8f * properties->gravityMultiplier;
        position.v = _mm_add_ps(newPosition.simd, offset.v);
    }

    if (properties->options.hasTarget)
    {
        Math::Vector4f direction(_mm_sub_ps(properties->targetPosition.v, position.v));
        float distance = VectorLength(direction);
        if (kMeshParticleEpsilon > distance)
        {
            direction.v = Vector3::Normalized(&offset, &velocity)->v;
        }
        else
        {
            const float inverseDistance = 1.0f / distance;
            offset.x = inverseDistance;
            offset.y = inverseDistance;
            offset.z = inverseDistance;
            direction.v = _mm_mul_ps(_mm_load_ps(&offset.x), direction.v);
        }
        if (properties->targetRadius == -1.0f)
        {
            Vector3::Scale3(&offset, &direction, properties->targetAttraction * dt);
            position.v = _mm_add_ps(position.v, offset.v);
        }
        else if (properties->targetRadius > distance)
        {
            Vector3::Scale3(&offset, &direction,
                            (1.0f - distance / properties->targetRadius) * properties->targetAttraction * dt);
            position.v = _mm_add_ps(position.v, offset.v);
        }
        if (properties->options.killParticleWhenTargetHit)
        {
            if (distance < VectorLength(velocity) * dt)
            {
                age = -1.0f;
            }
        }
    }
}

// FUNCTION: 0x005AC9A0
void GraphicsStructures::MeshParticle::InitRoll(const EmitterUpdateContext *, const EmitterParameters *params,
                                                float base, float range, const Quaternion *emitterRotation)
{
    Math::Vector4f rotated;
    const Math::Vector4f axis(Quaternion::RotateVector(&rotated, emitterRotation, &params->defaultTangent)->v);
    MeshParticleRandomSeed = NextParticleSeed(MeshParticleRandomSeed);
    float t = SignedSpread(MeshParticleRandomSeed);
    spinAxis = axis;
    spinAngle = t * range + base;
}

// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(Quaternion *outQuat, const Math::Vector4f *direction)
{
    if (Dot(velocity, velocity) > 0.0f)
    {
        *outQuat = Quaternion::FromTo(&direction->x, &velocity.x);
    }
    else
    {
        *outQuat = Quaternion::FromTo(&Vector3f::UnitZ().x, &direction->x);
    }
    Quaternion result;
    *outQuat = *Quaternion::Multiply(&result, *outQuat, *Quaternion().FromAxisAngle(&spinAxis.x, spinAngle));
}

// Passing the x components by reference preserves the x87 load order for the first cross product.
static inline Math::Vector4f FirstSpreadAxis(const Vector3f &direction, const Math::Vector4f &velocity,
                                             const float &velocityX, const float &directionX)
{
    Math::Vector4f cross;
    cross.x = direction.y * velocity.z - direction.z * velocity.y;
    cross.y = velocityX * direction.z - velocity.z * directionX;
    cross.z = velocity.y * direction.x - velocityX * direction.y;
    return Math::Vector4f(cross.v);
}

static inline Math::Vector4f CrossSpreadAxis(const Math::Vector4f &velocity, const Math::Vector4f &axis)
{
    Math::Vector4f cross;
    cross.x = velocity.y * axis.z - velocity.z * axis.y;
    cross.y = velocity.z * axis.x - velocity.x * axis.z;
    cross.z = velocity.x * axis.y - velocity.y * axis.x;
    return Math::Vector4f(cross.v);
}

// FUNCTION: 0x005ACB00
void GraphicsStructures::MeshParticle::ApplyMovementSpread(const EmitterParameters *parameters,
                                                           const EmitterUpdateContext *emitter, float dt)
{
    unsigned int seed = NextParticleSeed(MeshParticleRandomSeed);
    MeshParticleRandomSeed = seed;
    const float unitScale = 1.0f / 32767.0f;
    const int sample = (seed >> 16) & 0x7fff;
    float roll = sample * unitScale;
    float chance = parameters->invMovementSpreadUpdateDelay * dt;
    if (roll <= chance)
    {
        Math::Vector4f &speed = velocity;
        Math::Vector4f firstAxis;
        Math::Vector4f secondAxis;
        Math::Vector4f rotated;
        firstAxis.v = FirstSpreadAxis(emitter->cameraForward, velocity, velocity.x, emitter->cameraForward.x).v;
        secondAxis.v = CrossSpreadAxis(speed, firstAxis).v;

        if (parameters->movementSpreadX != 0.0f)
        {
            unsigned int next = NextParticleSeed(seed);
            MeshParticleRandomSeed = next;
            float angle = SignedSpread(next) * parameters->movementSpreadX;
            speed.v = Vector3::RotateAboutAxis(&rotated, speed, firstAxis, angle)->v;
        }
        if (parameters->movementSpreadY != 0.0f)
        {
            unsigned int next = NextParticleSeed(MeshParticleRandomSeed);
            MeshParticleRandomSeed = next;
            float angle = SignedSpread(next) * parameters->movementSpreadY;
            speed.v = Vector3::RotateAboutAxis(&rotated, speed, secondAxis, angle)->v;
        }
    }
}

// FUNCTION: 0x005ACCE0
void GraphicsStructures::MeshParticle::UpdateSpinAndMovementSpread(const EmitterUpdateContext *emitter,
                                                                   const EmitterParameters *parameters, float dt)
{
    if (!movementSpreadDisabled && (parameters->movementSpreadX != 0.0f || parameters->movementSpreadY != 0.0f))
    {
        ApplyMovementSpread(parameters, emitter, dt);
    }

    const float &rotationalAcceleration = parameters->rotationalAcceleration;
    if (rotationalAcceleration != 0.0f)
    {
        rotationSpeed += rotationalAcceleration * dt;
    }
    spinAngle += dt * rotationSpeed * s_twoPi;
}

float GraphicsStructures::MeshParticle::s_twoPi = 6.2831855f;

GraphicsStructures::MeshParticle::~MeshParticle()
{
}
