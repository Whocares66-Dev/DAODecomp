// The original translation unit of the object 0x0057BD40..0x0057CB20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/SpriteParticle.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "dao_vc8_intrin.h"

namespace Math
{
float FastSqrtNoRefine(float);

}

extern const double g_randomScale15;

extern const float kParticleGravity = -9.8f; // 0x00AFA644

extern const double g_particleGravity = -9.8f; // 0x00AFA648

extern const float DAT_00AFA650;

namespace GraphicsStructures
{
unsigned int ParticleRandomSeedSpread;

}

static __forceinline const Vector3 &Negate(Math::Vector4f &out, const Vector3 &v)
{
    out.x = -v.x;
    out.y = -v.y;
    out.z = -v.z;
    return reinterpret_cast<const Vector3 &>(out);
}

static __forceinline Vector3 &AsVector3(__m128 &v);

static __forceinline const Vector3 &AsVector3(const __m128 &v)
{
    return reinterpret_cast<const Vector3 &>(v);
}

static __forceinline const Vector3f &AsVector3f(const Math::Vector4f &v)
{
    return reinterpret_cast<const Vector3f &>(v);
}

static __forceinline void ScaleXYZ(Vector3f &scaled, const Math::Vector4f &v, float scale)
{
    scaled.x = v.x * scale;
    scaled.y = v.y * scale;
    scaled.z = v.z * scale;
}

static __forceinline float FastInvSqrt(const float &x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

static __forceinline float FastRcp(const float &x)
{
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&x)));
    return r;
}

static __forceinline float Len2(Vector3 v)
{
    return v.y * v.y + v.x * v.x + v.z * v.z;
}

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

// FUNCTION: 0x0057BD40
GraphicsStructures::SpriteParticle::SpriteParticle()
{
    position.m128_f32[0] = 0.0f;
    position.m128_f32[1] = 0.0f;
    position.m128_f32[2] = 0.0f;
    velocity.m128_f32[0] = 0.0f;
    velocity.m128_f32[1] = 0.0f;
    velocity.m128_f32[2] = 0.0f;
    age = 0.0f;
    inverseLife = 0.0f;
    scale = 0.0f;
    rotationSpeed = 0.0f;
    flipbookPosition = 0.0f;
    axisA.m128_f32[0] = 0.0f;
    axisA.m128_f32[1] = 0.0f;
    axisA.m128_f32[2] = 0.0f;
    axisB.m128_f32[0] = 0.0f;
    axisB.m128_f32[1] = 0.0f;
    axisB.m128_f32[2] = 0.0f;
    normal.m128_f32[0] = 0.0f;
    normal.m128_f32[1] = 0.0f;
    normal.m128_f32[2] = 0.0f;
    roll = 0.0f;
    static_cast<volatile bool &>(movementSpreadDisabled) = false;
    static_cast<volatile unsigned char &>(touchedWorld) = 0;
}

// FUNCTION: 0x0057BD90
void GraphicsStructures::SpriteParticle::GetAxisA(Vector3f &out)
{
    out.simd = axisA;
}

// FUNCTION: 0x0057BDB0
void GraphicsStructures::SpriteParticle::GetAxisB(Vector3f &out)
{
    out.simd = axisB;
}

// FUNCTION: 0x0057BDD0
void GraphicsStructures::SpriteParticle::GetNormal(Vector3f &out)
{
    out.simd = normal;
}

// FUNCTION: 0x0057BDF0
inline __declspec(noinline) void __cdecl Vector3::NormalizedPair(const Vector3 &a, const Vector3 &b, float *outA,
                                                                 float *outB)
{
    const float lengthSqA = a.Dot(a);
    const float lengthSqB = b.Dot(b);
    float *const normalA = outA;
    float *const normalB = outB;
    __m128 v;
    v.m128_f32[0] = lengthSqA;
    v.m128_f32[1] = lengthSqB;
    v.m128_f32[2] = 1.0f;
    v.m128_f32[3] = 1.0f;
    __m128 w;
    _mm_store_ps(w.m128_f32, _mm_rsqrt_ps(_mm_load_ps(v.m128_f32)));

    const float invLengthA = w.m128_f32[0];
    v.m128_f32[0] = invLengthA * a.x;
    v.m128_f32[1] = invLengthA * a.y;
    v.m128_f32[2] = invLengthA * a.z;
    _mm_store_ps(normalA, v);

    const float invLengthB = w.m128_f32[1];
    v.m128_f32[0] = b.x * invLengthB;
    v.m128_f32[1] = b.y * invLengthB;
    v.m128_f32[2] = b.z * invLengthB;
    _mm_store_ps(normalB, v);
}

// From src/Core/0x0057BEC0_Vector3_Normalized.cpp
// FUNCTION: 0x0057BEC0
inline __declspec(noinline) Vector3 *__cdecl Vector3::Normalized(Vector3 *out, const Vector3 &in)
{
    float len2 = in.x * in.x + in.y * in.y + in.z * in.z;
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&len2)));
    float ty = in.y * r;
    float tz = in.z * r;
    out->x = in.x * r;
    out->y = ty;
    out->z = tz;
    return out;
}

// FUNCTION: 0x0057BF30
void GraphicsStructures::SpriteParticle::Update(void *emitter, void *params, float dt)
{
    EmitterUpdateContext *frame = static_cast<EmitterUpdateContext *>(emitter);
    const EmitterParameters *settings = static_cast<const EmitterParameters *>(params);
    float zero = 0.0f;
    Math::Vector4f direction;
    struct
    {
        Vector3f delta;
        Math::Vector4f sum;
    } motion;
    Math::Vector4f initialVelocity;

    if (frame->inheritsMotion && dt > 1e-6f)
    {
        Math::Vector4f rotatedPosition;
        Math::Vector4f rotatedVelocity;
        Math::Vector4f relPos;
        __m128 previousOrigin = frame->previousInheritPosition.v;
        rotatedPosition.x = zero;
        rotatedPosition.y = zero;
        rotatedPosition.z = zero;
        rotatedVelocity.x = zero;
        rotatedVelocity.y = zero;
        rotatedVelocity.z = zero;
        relPos.v = _mm_sub_ps(position, previousOrigin);
        frame->previousInheritRotationConjugate.RotateTwoVectors(
            AsVector3(relPos.v), AsVector3(velocity), AsVector3(rotatedPosition.v), AsVector3(rotatedVelocity.v));
        frame->inheritRotation.RotateTwoVectors(AsVector3(rotatedPosition.v), AsVector3(rotatedVelocity.v),
                                                AsVector3(position), AsVector3(velocity));
        position = _mm_add_ps(frame->inheritPosition.v, position);
    }

    {
        Math::Vector4f forceStep;
        Math::Vector4f savedPos;

        initialVelocity.v = velocity;
        float accelerationStep = settings->acceleration * dt;
        float halfAccelerationStep = accelerationStep * 0.5;
        forceStep.x = settings->worldAccelerationX * dt;
        forceStep.y = settings->worldAccelerationY * dt;
        forceStep.z = settings->worldAccelerationZ * dt;
        motion.sum.x = forceStep.x * 0.5;
        motion.sum.y = forceStep.y * 0.5;
        motion.sum.z = forceStep.z * 0.5;
        savedPos.x = position.m128_f32[0];
        savedPos.y = position.m128_f32[1];
        savedPos.z = position.m128_f32[2];
        ScaleXYZ(motion.delta, initialVelocity, accelerationStep);

        __m128 halfAcceleration = motion.sum.v;
        velocity = _mm_add_ps(_mm_add_ps(velocity, motion.delta.simd), forceStep.v);
        ScaleXYZ(motion.delta, initialVelocity, halfAccelerationStep);
        motion.sum.v = _mm_add_ps(motion.delta.simd, halfAcceleration);

        ScaleXYZ(motion.delta, motion.sum, dt);
        motion.sum.v = _mm_add_ps(velocity, motion.delta.simd);
        ScaleXYZ(motion.delta, motion.sum, dt);
        float currentAge = age;
        position = _mm_add_ps(_mm_load_ps(&savedPos.x), motion.delta.simd);

        float previousAge = currentAge - dt;
        Math::Vector4f gravityVec;
        gravityVec.x = zero;
        gravityVec.y = zero;
        gravityVec.z = (currentAge * currentAge - previousAge * previousAge) * 0.5 * g_particleGravity *
                       settings->gravityMultiplier;
        position = _mm_add_ps(position, gravityVec.v);
    }

    if (!(settings->flags1 & 0x40))
        return;

    direction.v = _mm_sub_ps(settings->v50.v, position);
    const Math::Vector4f &dirRef = direction;
    double y = dirRef.y, x = dirRef.x, z = dirRef.z;
    float lengthSquared = (float)(x * x + y * y + z * z);
    struct
    {
        const float *lengthSquared;
        const Vector3 *fallback;
    } target = {&lengthSquared, &AsVector3(velocity)};
    if (DAT_00AFA650 > *target.lengthSquared)
    {
        Math::Vector4f temp;
        direction.v = *reinterpret_cast<const __m128 *>(Vector3::Normalized(&AsVector3(temp.v), *target.fallback));
    }
    else
    {
        float inverseLength = FastInvSqrt(*target.lengthSquared);
        Math::Vector4f factors;
        factors.x = inverseLength;
        factors.y = inverseLength;
        factors.z = inverseLength;
        direction.v = _mm_mul_ps(factors.v, direction.v);
    }

    if (settings->targetRadius == -1.0f)
    {
        position = (AsVector3f(direction).ScaledDirection(settings->targetAttraction * dt) + Vector3f(position)).simd;
    }
    else
    {
        float radiusSquared = settings->targetRadius;
        radiusSquared = radiusSquared * radiusSquared;
        if (radiusSquared > lengthSquared)
        {
            float radius = settings->targetRadius;
            float rcp = FastRcp(radius);
            double distance = Math::FastSqrtNoRefine(lengthSquared);
            float estimate = rcp;
            float inverseRadius = (2.0 - estimate * radius) * estimate;
            position = (AsVector3f(direction).ScaledDirection(
                            dt * ((1.0f - distance * inverseRadius) * settings->targetAttraction)) +
                        Vector3f(position))
                           .simd;
        }
    }

    if (settings->flags2 & 1)
    {
        const Vector3 &speed = AsVector3(velocity);
        double vy = speed.y, vx = speed.x, vz = speed.z;
        float speedSquared = (float)(vx * vx + vy * vy + vz * vz);
        float timeSquared = dt * dt;
        if (lengthSquared < timeSquared * speedSquared)
            age = -1.0f;
    }
}

// FUNCTION: 0x0057C340
void GraphicsStructures::SpriteParticle::ApplyMovementSpread(void *parameters, void *, float dt)
{
    EmitterParameters *params = static_cast<EmitterParameters *>(parameters);
    unsigned int seed = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
    int r = (int)((seed >> 16) & 0x7fff);
    ParticleRandomSeedSpread = seed;
    float rnd = (float)((double)r * 3.0518509447574615e-05);
    float prod = params->invMovementSpreadUpdateDelay * dt;
    if (rnd <= prod)
    {
        Math::Vector4f axis(0.0f, 0.0f, 0.0f);
        Math::Vector4f secondAxis(0.0f, 0.0f, 0.0f);
        switch (params->orientationMode)
        {
        case 0:
        case 1:
        case 2:
            axis.v = axisA;
            secondAxis.v = axisB;
            break;
        case 3:
        case 4:
            axis.v = normal;
            secondAxis.v = axisB;
            break;
        }
        if (params->movementSpreadX != 0.0f)
        {
            seed = seed * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpread = seed;
            float t = (float)((double)(int)((seed >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
            float angle = t * params->movementSpreadX;
            Math::Vector4f out;
            Vector3 *res =
                Vector3::RotateAboutAxis(&AsVector3(out.v), &AsVector3(this->velocity), &AsVector3(axis.v), angle);
            velocity = *reinterpret_cast<const __m128 *>(res);
        }
        if (params->movementSpreadY != 0.0f)
        {
            unsigned int s = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpread = s;
            float t = (float)((double)(int)((s >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
            float angle = t * params->movementSpreadY;
            Math::Vector4f out;
            Vector3 *res = Vector3::RotateAboutAxis(&AsVector3(out.v), &AsVector3(this->velocity),
                                                    &AsVector3(secondAxis.v), angle);
            velocity = *reinterpret_cast<const __m128 *>(res);
        }
    }
}

// FUNCTION: 0x0057C4F0 Vector3f::UnitZ

// Preserve the out-of-line axis vector accessors used by InitOrientation.
#pragma inline_depth(0)

// FUNCTION: 0x0057C520
void GraphicsStructures::SpriteParticle::InitOrientation(void *a0, void *parameters, float base, float range,
                                                         void *frame)
{
    float *a = static_cast<float *>(a0);
    EmitterParameters *params = static_cast<EmitterParameters *>(parameters);
    struct Locals
    {
        Math::Vector4f tmp, neg, diff, rotate, y, x, cross4, cross3, inner;
    } l;
    ParticleRandomSeedSpread = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
    int r = (int)((ParticleRandomSeedSpread >> 0x10) & 0x7fff);
    float t = (float)((double)r * g_randomScale15 - 1.0);
    roll = t * range + base;

    Math::Vector4f res;
    switch (params->orientationMode)
    {
    case 0: {
        Math::Vector4f &tmp = l.tmp;
        tmp.x = -a[8];
        tmp.y = -a[9];
        tmp.z = -a[10];
        axisA = tmp.v;
        axisB = *(__m128 *)(a + 12);
        tmp.x = -a[4];
        tmp.y = -a[5];
        tmp.z = -a[6];
        res.v = tmp.v;
        break;
    }
    case 1: {
        Quaternion *q = static_cast<Quaternion *>(frame);
        q->GetXAxis(reinterpret_cast<Vector3 *>(&l.x));
        axisA = l.x.v;
        q->GetYAxis(&AsVector3(l.y.v));
        axisB = l.y.v;
        q->GetZAxis(&AsVector3(l.diff.v));
        res.v = l.diff.v;
        break;
    }
    case 2: {
        axisA = *(__m128 *)((Vector3 *)&Vector3f::UnitX());
        axisB = *(__m128 *)Vector3::UnitY();
        res.v = Vector3f::UnitZ().simd;
        break;
    }
    case 3: {
        Vector3::NormalizedPair(
            Negate(l.neg, (const Vector3 &)velocity),
            *Vector3::Cross((Vector3 *)&l.inner, &Negate(l.tmp, (const Vector3 &)velocity), (const Vector3 *)(a + 4)),
            axisA.m128_f32, axisB.m128_f32);
        res.v = *(__m128 *)Vector3::Cross((Vector3 *)&l.cross4, (const Vector3 *)&axisA, (const Vector3 *)&axisB);
        break;
    }
    case 4: {
        Math::Vector4f &diff = l.diff;
        const __m128 origin = _mm_load_ps(a);
        diff.v = _mm_sub_ps(position, origin);
        const Vector3 &nz = Negate(l.neg, *(const Vector3 *)&Vector3f::UnitZ());
        Vector3::NormalizedPair(Negate(l.tmp, *(const Vector3 *)&Vector3f::UnitZ()),
                                *Vector3::Cross((Vector3 *)&l.cross3, &nz, (const Vector3 *)&diff), axisA.m128_f32,
                                axisB.m128_f32);
        res.v = *(__m128 *)Vector3::Cross((Vector3 *)&l.rotate, (const Vector3 *)&axisA, (const Vector3 *)&axisB);
        break;
    }
    default:
        goto done;
    }
    normal = res.v;
done:
    if (roll != 0.0f)
    {
        float *p1 =
            (float *)Vector3::RotateAboutAxis((Vector3 *)&l.rotate, (Vector3 *)&axisA, (Vector3 *)&normal, roll);
        axisA = *(__m128 *)p1;
        _ReadWriteBarrier();
        float *p2 = (float *)Vector3::RotateAboutAxis((Vector3 *)&l.rotate, (Vector3 *)&axisB, (Vector3 *)&normal,
                                                      (volatile float &)roll);
        axisB = *(__m128 *)p2;
    }
}

#pragma inline_depth()

static __forceinline Vector3 *VectorOutput(Math::Vector4f &v)
{
    return &AsVector3(v.v);
}

static __forceinline const __m128 &AsSimd(const Vector3 *v)
{
    return *reinterpret_cast<const __m128 *>(v);
}

static __forceinline bool AlignParticleAxes(GraphicsStructures::SpriteParticle &p,
                                            const GraphicsStructures::EmitterUpdateContext &context, Vector3 &direction,
                                            __m128 *axis, float dt, Math::Vector4f &basis,
                                            Math::Vector4f &spinAxesRight, Math::Vector4f &spinAxesUp,
                                            Math::Vector4f &inner, Math::Vector4f &rotatedA, Math::Vector4f &rotatedB,
                                            Math::Vector4f &side);

// FUNCTION: 0x0057C7B0
void GraphicsStructures::SpriteParticle::UpdateOrientation(void *updateContext, void *params, float dt)
{
    rotationSpeed *= 1.0f;
    const EmitterParameters &settings = *static_cast<const EmitterParameters *>(params);
    const EmitterUpdateContext &context = *static_cast<const EmitterUpdateContext *>(updateContext);
    if (!movementSpreadDisabled && (settings.movementSpreadX != 0.0f || settings.movementSpreadY != 0.0f))
        ApplyMovementSpread(params, updateContext, dt);
    const float &acceleration = settings.rotationalAcceleration;
    if (acceleration != 0.0f)
        rotationSpeed += acceleration * dt;
    __m128 *axis = &normal;
    double delta = dt * rotationSpeed * s_twoPi;
    roll += delta;

    Math::Vector4f fixedAxesRight;
    Math::Vector4f spinAxesRight;
    Math::Vector4f spinAxesUp;
    Math::Vector4f cameraAxesRight;
    Math::Vector4f inner;
    Math::Vector4f unitVelocity;
    Math::Vector4f rotatedA;
    Math::Vector4f fixedAxesUp;
    Math::Vector4f rotatedB;
    Math::Vector4f cameraAxesUp;
    Math::Vector4f side;
    Math::Vector4f basis;

    switch (settings.orientationMode)
    {
    case 0: {
        Vector3f tmp(-context.vectors[2].x, -context.vectors[2].y, -context.vectors[2].z);
        _mm_store_ps(axisA.m128_f32, tmp.simd);
        _mm_store_ps(axisB.m128_f32, context.vectors[3].v);
        if (roll == 0.0f)
            return;
        tmp = Vector3f(-context.vectors[1].x, -context.vectors[1].y, -context.vectors[1].z);
        *axis = tmp.simd;
        _mm_store_ps(axisA.m128_f32, AsSimd(Vector3::RotateAboutAxis(VectorOutput(cameraAxesRight), &AsVector3(axisA),
                                                                     &AsVector3(*axis), roll)));
        axisB =
            AsSimd(Vector3::RotateAboutAxis(VectorOutput(cameraAxesUp), &AsVector3(axisB), &AsVector3(*axis), roll));
        break;
    }
    case 1:
    case 2: {
        float angle = static_cast<float>(delta);
        if (angle == 0.0f)
            return;
        _mm_store_ps(axisA.m128_f32, AsSimd(Vector3::RotateAboutAxis(VectorOutput(fixedAxesRight), &AsVector3(axisA),
                                                                     &AsVector3(*axis), angle)));
        axisB =
            AsSimd(Vector3::RotateAboutAxis(VectorOutput(fixedAxesUp), &AsVector3(axisB), &AsVector3(*axis), angle));
        break;
    }
    case 3:
    case 4: {
        __declspec(align(16)) Vector3 direction =
            settings.orientationMode == 3 ? *Vector3::Normalized(VectorOutput(unitVelocity), AsVector3(velocity))
                                          : AsVector3(Vector3f::UnitZ().simd);
        bool aligned = AlignParticleAxes(*this, context, direction, axis, dt, basis, spinAxesRight, spinAxesUp, inner,
                                         rotatedA, rotatedB, side);
        if (!aligned)
            return;
        break;
    }
    default:
        return;
    }
    Vector3::NormalizedPair(AsVector3(axisA), AsVector3(axisB), axisA.m128_f32, axisB.m128_f32);
}

static __forceinline Vector3 &AsVector3(__m128 &v)
{
    return reinterpret_cast<Vector3 &>(v);
}

static __forceinline bool AlignParticleAxes(GraphicsStructures::SpriteParticle &p,
                                            const GraphicsStructures::EmitterUpdateContext &context, Vector3 &direction,
                                            __m128 *axis, float dt, Math::Vector4f &basis,
                                            Math::Vector4f &spinAxesRight, Math::Vector4f &spinAxesUp,
                                            Math::Vector4f &inner, Math::Vector4f &rotatedA, Math::Vector4f &rotatedB,
                                            Math::Vector4f &side)
{
    float angle = dt * p.rotationSpeed * p.s_twoPi;
    if (angle != 0.0f)
    {
        p.axisA = AsSimd(
            Vector3::RotateAboutAxis(VectorOutput(spinAxesRight), &AsVector3(p.axisA), &AsVector3(*axis), angle));
        p.axisB =
            AsSimd(Vector3::RotateAboutAxis(VectorOutput(spinAxesUp), &AsVector3(p.axisB), &AsVector3(*axis), angle));
        Vector3::Cross(VectorOutput(basis), &direction,
                       Vector3::Cross(VectorOutput(inner), &direction, &AsVector3(context.vectors[1].v)));
        Quaternion rotation = Quaternion::FromTo(&AsVector3(*axis), &AsVector3(basis.v));
        *axis = basis.v;
        p.axisA = Quaternion::RotateVector(&rotatedA, &rotation, &AsVector3(p.axisA))->v;
        p.axisB = Quaternion::RotateVector(&rotatedB, &rotation, &AsVector3(p.axisB))->v;
    }
    else
    {
        basis.x = -direction.x;
        basis.y = -direction.y;
        basis.z = -direction.z;
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
        __m128 origin = context.vectors[0].v;
        __m128 pos = p.position;
        Vector3f difference(_mm_sub_ps(pos, origin));
        Vector3::NormalizedPair(direction,
                                *Vector3::Cross(VectorOutput(side), &AsVector3(basis.v), &AsVector3(difference.simd)),
                                p.axisA.m128_f32, p.axisB.m128_f32);
        return false;
    }
    return true;
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
GraphicsStructures::SpriteParticle::~SpriteParticle()
{
}
