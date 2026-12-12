// The original translation unit of the object 0x005AC5A0..0x005ACD50 (MeshParticle).

#include "PCH/GraphicsPCH.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"

extern const double g_randomScale15;

namespace GraphicsStructures
{
unsigned int MeshParticleRandomSeed;
} // namespace GraphicsStructures

inline float Dot(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

extern const float DAT_00AFDD34;

// The rotation routines read the first three lanes of an aligned vector.
static inline const Vector3 *AsVector3(const __m128 &v)
{
    return reinterpret_cast<const Vector3 *>(&v);
}

static inline __m128 AddVectors(const Math::Vector4f &a, const Math::Vector4f &b)
{
    __m128 result = _mm_load_ps(&a.x);
    result = _mm_add_ps(result, b.v);
    return result;
}

static inline void ScaleXYZInto(Math::Vector4f &out, const Math::Vector4f &v, float scale)
{
    out.x = v.x * scale;
    out.y = v.y * scale;
    out.z = v.z * scale;
}

static inline float VectorLength(const Math::Vector4f &v)
{
    double y = v.y;
    double x = v.x;
    double z = v.z;
    return sqrtf(float(x * x + y * y + z * z));
}

static inline const __m128 &RotateParticleVector(Math::Vector4f &out, const Quaternion &rotation,
                                                 const Math::Vector4f &vector)
{
    return Quaternion::RotateVector(&out, &rotation, AsVector3(vector.v))->v;
}

static inline Math::Vector4f ScaleXYZVal(const Math::Vector4f &v, float scale)
{
    Math::Vector4f out;
    ScaleXYZInto(out, v, scale);
    return out;
}

static inline unsigned NextParticleSeed(unsigned seed)
{
    return seed * 0x343fd + 0x269ec3;
}

static inline float SignedSpread(unsigned seed)
{
    int sample = (seed >> 16) & 0x7fff;
    return static_cast<float>(sample * g_randomScale15 - 1.0);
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
    Math::Vector4f midpoint;

    if (emitter->inheritsMotion && DAT_00AFDD34 < dt)
    {
        offset.v = _mm_sub_ps(position.v, emitter->previousInheritPosition.v);
        position.v = RotateParticleVector(midpoint, emitter->previousInheritRotationConjugate, offset);
        position.v =
            _mm_add_ps(emitter->inheritPosition.v, RotateParticleVector(offset, emitter->inheritRotation, position));
        velocity.v = RotateParticleVector(offset, emitter->previousInheritRotationConjugate, velocity);
        velocity.v = RotateParticleVector(offset, emitter->inheritRotation, velocity);
    }

    {
        Math::Vector4f forceStep;
        Math::Vector4f oldVelocity(velocity.v);
        float accelerationStep = properties->acceleration * dt;
        float halfAccelerationStep = accelerationStep * 0.5;
        forceStep.x = properties->worldAccelerationX * dt;
        forceStep.y = properties->worldAccelerationY * dt;
        forceStep.z = properties->worldAccelerationZ * dt;
        midpoint.x = forceStep.x * 0.5;
        midpoint.y = forceStep.y * 0.5;
        midpoint.z = forceStep.z * 0.5;
        offset.x = position.x;
        offset.y = position.y;
        offset.z = position.z;
        velocity.v = _mm_add_ps(AddVectors(oldVelocity, ScaleXYZVal(oldVelocity, accelerationStep)), forceStep.v);
        midpoint.v = _mm_add_ps(ScaleXYZVal(oldVelocity, halfAccelerationStep).v, midpoint.v);
        midpoint.v = _mm_add_ps(velocity.v, ScaleXYZVal(midpoint, dt).v);
        __m128 newPosition = AddVectors(offset, ScaleXYZVal(midpoint, dt));
        float currentAge = age;
        position.v = newPosition;
        float previousAge = currentAge - dt;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = (currentAge * currentAge - previousAge * previousAge) * 0.5 * -9.8f * properties->gravityMultiplier;
        position.v = _mm_add_ps(newPosition, offset.v);
    }

    if (properties->flags1 & 0x40)
    {
        Math::Vector4f forceStep;
        forceStep.v = _mm_sub_ps(properties->v50.v, position.v);
        float distance = VectorLength(forceStep);
        __m128 direction;
        if (DAT_00AFDD34 > distance)
        {
            direction = Vector3::Normalized(&offset, &velocity)->v;
        }
        else
        {
            float inverseDistance = 1.0f / distance;
            offset.x = inverseDistance;
            offset.y = inverseDistance;
            offset.z = inverseDistance;
            direction = _mm_mul_ps(_mm_load_ps(&offset.x), forceStep.v);
        }
        forceStep.v = direction;
        if (properties->targetRadius == -1.0f)
        {
            __m128 start = position.v;
            ScaleXYZInto(offset, forceStep, properties->targetAttraction * dt);
            position.v = _mm_add_ps(start, offset.v);
        }
        else if (properties->targetRadius > distance)
        {
            __m128 start = position.v;
            ScaleXYZInto(offset, forceStep,
                         (1.0f - distance / properties->targetRadius) * properties->targetAttraction * dt);
            position.v = _mm_add_ps(start, offset.v);
        }
        if (properties->flags2 & 1)
        {
            const Math::Vector4f &speed = velocity;
            if (distance < sqrtf((speed.y * speed.y + speed.x * speed.x) + speed.z * speed.z) * dt)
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
    const Math::Vector4f axis(RotateParticleVector(rotated, *emitterRotation, params->vC0));
    MeshParticleRandomSeed = NextParticleSeed(MeshParticleRandomSeed);
    float t = SignedSpread(MeshParticleRandomSeed);
    spinAxis.v = axis.v;
    spinAngle = t * range + base;
}

// FUNCTION: 0x005ACA20
void GraphicsStructures::MeshParticle::GetOrientation(Quaternion *outQuat, const Math::Vector4f *direction)
{
    float len2 = Dot(velocity, velocity);
    if (len2 > 0.0f)
    {
        *outQuat = Quaternion::FromTo(AsVector3(direction->v), AsVector3(velocity.v));
    }
    else
    {
        *outQuat = Quaternion::FromTo(AsVector3(Vector3f::UnitZ().simd), AsVector3(direction->v));
    }
    Quaternion result;
    *outQuat = *Quaternion::Multiply(&result, *outQuat, *Quaternion().FromAxisAngle(&spinAxis.x, spinAngle));
}

// The component pointers preserve the x87 operand load order.
static inline Math::Vector4f FirstSpreadAxis(const Math::Vector4f &direction, const Math::Vector4f &velocity,
                                             const float *directionZ, const float *velocityY, const float *velocityZ)
{
    Math::Vector4f axis;
    axis.x = direction.y * velocity.z - direction.z * velocity.y;
    axis.y = velocityY[-1] * directionZ[0] - velocityY[1] * directionZ[-2];
    axis.z = velocityZ[-1] * directionZ[-2] - velocityZ[-2] * direction.y;
    return Math::Vector4f(axis.v);
}

static inline Math::Vector4f CrossSpreadAxis(const Math::Vector4f &velocity, const Math::Vector4f &axis)
{
    Math::Vector4f cross;
    cross.x = velocity.y * axis.z - velocity.z * axis.y;
    cross.y = velocity.z * axis.x - velocity.x * axis.z;
    cross.z = velocity.x * axis.y - velocity.y * axis.x;
    return Math::Vector4f(cross.v);
}

// RotateAboutAxis writes XYZ into the aligned output and returns that buffer.
static inline const __m128 &RotateVelocity(Math::Vector4f &out, const Math::Vector4f &velocity,
                                           const Math::Vector4f &axis, const float &angle)
{
    Vector3 *xyz = reinterpret_cast<Vector3 *>(&out);
    const Vector3 *rotated = Vector3::RotateAboutAxis(xyz, AsVector3(velocity.v), AsVector3(axis.v), angle);
    return *reinterpret_cast<const __m128 *>(rotated);
}

// FUNCTION: 0x005ACB00
void GraphicsStructures::MeshParticle::ApplyMovementSpread(const EmitterParameters *parameters,
                                                           const EmitterUpdateContext *__restrict emitter, float dt)
{
    unsigned int seed = NextParticleSeed(MeshParticleRandomSeed);
    MeshParticleRandomSeed = seed;
    const double unitScale = 1.0f / 32767.0f;
    double sample = static_cast<int>((seed >> 16) & 0x7fff);
    float roll = static_cast<float>(sample * unitScale);
    float chance = parameters->invMovementSpreadUpdateDelay * dt;
    if (roll <= chance)
    {
        Math::Vector4f &speed = velocity;
        Math::Vector4f firstAxis;
        Math::Vector4f secondAxis;
        Math::Vector4f rotated;
        firstAxis.v = FirstSpreadAxis(emitter->vectors[1], speed, &emitter->vectors[1].v.m128_f32[2],
                                      &speed.v.m128_f32[1], &speed.v.m128_f32[2])
                          .v;
        secondAxis.v = CrossSpreadAxis(speed, firstAxis).v;

        if (parameters->movementSpreadX != 0.0f)
        {
            unsigned int next = NextParticleSeed(seed);
            MeshParticleRandomSeed = next;
            float angle = SignedSpread(next) * parameters->movementSpreadX;
            speed.v = RotateVelocity(rotated, speed, firstAxis, angle);
        }
        if (parameters->movementSpreadY != 0.0f)
        {
            unsigned int next = NextParticleSeed(MeshParticleRandomSeed);
            MeshParticleRandomSeed = next;
            float angle = SignedSpread(next) * parameters->movementSpreadY;
            speed.v = RotateVelocity(rotated, speed, secondAxis, angle);
        }
    }
}

// FUNCTION: 0x005ACCE0
void GraphicsStructures::MeshParticle::UpdateSpinAndMovementSpread(const EmitterUpdateContext *emitter,
                                                                   const EmitterParameters *params, float dt)
{
    const EmitterParameters *parameters = params;
    if (!movementSpreadDisabled)
    {
        if (parameters->movementSpreadX != 0.0f || parameters->movementSpreadY != 0.0f)
        {
            ApplyMovementSpread(parameters, emitter, dt);
        }
    }
    if (parameters->rotationalAcceleration != 0.0f)
    {
        rotationSpeed = rotationSpeed + parameters->rotationalAcceleration * dt;
    }
    double turn = dt * rotationSpeed;
    spinAngle = turn * s_twoPi + spinAngle;
}

float GraphicsStructures::MeshParticle::s_twoPi = 6.2831855f;

const double g_randomScale15 = 0.00006103702f;

GraphicsStructures::MeshParticle::~MeshParticle()
{
}
