#include "GraphicsStructures/MeshParticle.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "GraphicsStructures/EmitterParameters.h"

extern const float DAT_00AFDD34;
extern const double g_particleGravity;

static __forceinline Vector3 *AsVector3(Math::Vector4f &v)
{
    return reinterpret_cast<Vector3 *>(&v);
}

static __forceinline __m128 AddVectors(const Math::Vector4f &a, const Math::Vector4f &b)
{
    __m128 result = _mm_load_ps(&a.x);
    result = _mm_add_ps(result, b.v);
    return result;
}

static __forceinline float VectorLength(const Math::Vector4f &v)
{
    double y = v.y;
    double x = v.x;
    double z = v.z;
    return sqrtf(float(x * x + y * y + z * z));
}

static __forceinline const __m128 &RotateParticleVector(Math::Vector4f &out, const Quaternion &rotation,
                                                        Math::Vector4f &vector)
{
    return *reinterpret_cast<const __m128 *>(Quaternion::RotateVector(AsVector3(out), &rotation, AsVector3(vector)));
}

static __forceinline Math::Vector4f ScaleXYZVal(const Math::Vector4f &v, float scale)
{
    Math::Vector4f out;
    out.x = v.x * scale;
    out.y = v.y * scale;
    out.z = v.z * scale;
    return out;
}

// FUNCTION: 0x005AC5E0
void GraphicsStructures::MeshParticle::Update(const EmitterUpdateContext *emitter, const EmitterParameters *properties,
                                              float dt)
{
    struct
    {
        Math::Vector4f offset;
        Math::Vector4f forceStep;
    } work;
    Math::Vector4f midpoint;

    if (emitter->inheritsMotion && DAT_00AFDD34 < dt)
    {
        work.offset.v = _mm_sub_ps(position.v, emitter->previousInheritPosition.v);
        position.v = RotateParticleVector(midpoint, emitter->previousInheritRotationConjugate, work.offset);
        position.v = _mm_add_ps(emitter->inheritPosition.v,
                                RotateParticleVector(work.offset, emitter->inheritRotation, position));
        velocity.v = RotateParticleVector(work.offset, emitter->previousInheritRotationConjugate, velocity);
        velocity.v = RotateParticleVector(work.offset, emitter->inheritRotation, velocity);
    }

    {
        Math::Vector4f oldVelocity(velocity.v);
        float accelerationStep = properties->acceleration * dt;
        float halfAccelerationStep = accelerationStep * 0.5;
        work.forceStep.x = properties->unkA0 * dt;
        work.forceStep.y = properties->unkA4 * dt;
        work.forceStep.z = properties->unkA8 * dt;
        midpoint.x = work.forceStep.x * 0.5;
        midpoint.y = work.forceStep.y * 0.5;
        midpoint.z = work.forceStep.z * 0.5;
        work.offset.x = position.x;
        work.offset.y = position.y;
        work.offset.z = position.z;
        velocity.v = _mm_add_ps(AddVectors(oldVelocity, ScaleXYZVal(oldVelocity, accelerationStep)), work.forceStep.v);
        midpoint.v = _mm_add_ps(ScaleXYZVal(oldVelocity, halfAccelerationStep).v, midpoint.v);
        midpoint.v = _mm_add_ps(velocity.v, ScaleXYZVal(midpoint, dt).v);
        __m128 newPosition = AddVectors(work.offset, ScaleXYZVal(midpoint, dt));
        float currentAge = age;
        position.v = newPosition;
        float previousAge = currentAge - dt;
        work.offset.x = 0.0f;
        work.offset.y = 0.0f;
        work.offset.z = (currentAge * currentAge - previousAge * previousAge) * 0.5 * g_particleGravity *
                        properties->gravityMultiplier;
        position.v = _mm_add_ps(newPosition, work.offset.v);
    }

    if (properties->flags1 & 0x40)
    {
        work.forceStep.v = _mm_sub_ps(properties->v50.v, position.v);
        float distance = VectorLength(work.forceStep);
        __m128 direction;
        if (DAT_00AFDD34 > distance)
        {
            direction = Vector3::Normalized(&work.offset, &velocity)->v;
        }
        else
        {
            float inverseDistance = 1.0f / distance;
            work.offset.x = inverseDistance;
            work.offset.y = inverseDistance;
            work.offset.z = inverseDistance;
            direction = _mm_mul_ps(_mm_load_ps(&work.offset.x), work.forceStep.v);
        }
        work.forceStep.v = direction;
        if (properties->targetRadius == -1.0f)
        {
            float s = properties->targetAttraction * dt;
            __m128 start = _mm_load_ps(&position.x);
            work.offset.x = static_cast<volatile float &>(work.forceStep.x) * s;
            work.offset.y = static_cast<volatile float &>(work.forceStep.y) * s;
            work.offset.z = work.forceStep.z * s;
            position.v = _mm_add_ps(start, work.offset.v);
        }
        else if (properties->targetRadius > distance)
        {
            float s = (1.0f - distance / properties->targetRadius) * properties->targetAttraction * dt;
            __m128 start = _mm_load_ps(&position.x);
            work.offset.x = s * work.forceStep.x;
            work.offset.y = static_cast<volatile float &>(work.forceStep.y) * s;
            work.offset.z = s * work.forceStep.z;
            position.v = _mm_add_ps(start, work.offset.v);
        }
        if (properties->flags2 & 1)
        {
            const Vector3 *velocity3 = AsVector3(velocity);
            if (distance <
                sqrtf((velocity3->y * velocity3->y + velocity3->x * velocity3->x) + velocity3->z * velocity3->z) * dt)
            {
                age = -1.0f;
            }
        }
    }
}

const double g_particleGravity = -9.8f;
