// The original translation unit of the object 0x0057BD40..0x0057CB20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/SpriteParticle.h"
#include "Math/MathEpsilon.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodePointLight.h"

extern const double g_randomScale15;

extern const float kParticleGravity = -9.8f; // 0x00AFA644

extern const float DAT_00AFA650;

namespace GraphicsStructures
{
unsigned int ParticleRandomSeedSpread;
} // namespace GraphicsStructures

// SpriteParticle stores aligned XYZ vectors as __m128. The shared vector routines
// operate on the first three components and return their output pointer.
static inline Vector3 &AsVector3(__m128 &v)
{
    return reinterpret_cast<Vector3 &>(v);
}

static inline const Vector3 &AsVector3(const __m128 &v)
{
    return reinterpret_cast<const Vector3 &>(v);
}

static inline Vector3 *VectorOutput(Math::Vector4f &v)
{
    return &AsVector3(v.v);
}

// The call sites read aligned output buffers or the 16-aligned UnitY constant.
static inline Vector3f LoadAlignedXYZ(const Vector3 *v)
{
    return Vector3f(_mm_load_ps(&v->x));
}

static inline const Vector3 &Negate(Vector3 &out, const Vector3 &v)
{
    out.x = -v.x;
    out.y = -v.y;
    out.z = -v.z;
    return out;
}

static inline void ScaleXYZ(Vector3f &scaled, const Math::Vector4f &v, float scale)
{
    scaled.x = v.x * scale;
    scaled.y = v.y * scale;
    scaled.z = v.z * scale;
}

static inline float FastInvSqrt(const float &x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

static inline float FastRcp(const float &x)
{
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&x)));
    return r;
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
    for (int i = 0; i < 3; ++i)
    {
        axes[i].m128_f32[0] = 0.0f;
        axes[i].m128_f32[1] = 0.0f;
        axes[i].m128_f32[2] = 0.0f;
    }
    roll = 0.0f;
    movementSpreadDisabled = false;
    touchedWorld = 0;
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

// FUNCTION: 0x0057BEC0
inline __declspec(noinline) Vector3 *__cdecl Vector3::Normalized(Vector3 *out, const Vector3 &in)
{
    float len2 = in.x * in.x + in.y * in.y + in.z * in.z;
    float r = FastInvSqrt(len2);
    float ty = in.y * r;
    float tz = in.z * r;
    out->x = in.x * r;
    out->y = ty;
    out->z = tz;
    return out;
}

// FUNCTION: 0x0057BF30
void GraphicsStructures::SpriteParticle::Update(EmitterUpdateContext *frame, EmitterParameters *settings, float dt)
{
    float zero = 0.0f;
    struct
    {
        Vector3f delta;
        Math::Vector4f sum;
    } motion;
    Math::Vector4f initialVelocity;

    if (frame->inheritsMotion && dt > Math::EPSILON)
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
        gravityVec.z = (currentAge * currentAge - previousAge * previousAge) * 0.5 * kParticleGravity *
                       settings->gravityMultiplier;
        position = _mm_add_ps(position, gravityVec.v);
    }

    if (!(settings->flags1 & 0x40))
        return;

    Vector3f direction(_mm_sub_ps(settings->v50.v, position));
    const Vector3f &offset = direction;
    double y = offset.y, x = offset.x, z = offset.z;
    float lengthSquared = static_cast<float>(x * x + y * y + z * z);
    struct
    {
        const float &lengthSquared;
        const Vector3 &fallback;
    } target = {lengthSquared, AsVector3(velocity)};
    if (DAT_00AFA650 > target.lengthSquared)
    {
        Math::Vector4f temp;
        const Vector3 *unit = Vector3::Normalized(VectorOutput(temp), target.fallback);
        direction.simd = _mm_load_ps(&unit->x);
    }
    else
    {
        float inverseLength = FastInvSqrt(target.lengthSquared);
        Math::Vector4f factors;
        factors.x = inverseLength;
        factors.y = inverseLength;
        factors.z = inverseLength;
        direction.simd = _mm_mul_ps(factors.v, direction.simd);
    }

    if (settings->targetRadius == -1.0f)
    {
        position = (direction.ScaledDirection(settings->targetAttraction * dt) + Vector3f(position)).simd;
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
            float inverseRadius = (2.0 - rcp * radius) * rcp;
            position =
                (direction.ScaledDirection(dt * ((1.0f - distance * inverseRadius) * settings->targetAttraction)) +
                 Vector3f(position))
                    .simd;
        }
    }

    if (settings->flags2 & 1)
    {
        const Vector3 &speed = AsVector3(velocity);
        double vy = speed.y, vx = speed.x, vz = speed.z;
        float speedSquared = static_cast<float>(vx * vx + vy * vy + vz * vz);
        float timeSquared = dt * dt;
        if (lengthSquared < timeSquared * speedSquared)
            age = -1.0f;
    }
}

// RotateAboutAxis returns its aligned output buffer. Keep the SIMD reference
// for the two in-place velocity updates.
static inline const __m128 &AlignedVelocity(const Vector3 *v)
{
    return *reinterpret_cast<const __m128 *>(v);
}

static inline float SignedSpread(unsigned seed)
{
    int sample = (seed >> 16) & 0x7fff;
    const double scale = 2.0f / 32767.0f;
    return static_cast<float>(sample * scale - 1.0);
}

static inline unsigned NextSpreadSeed(unsigned seed)
{
    return seed * 0x343fd + 0x269ec3;
}

// FUNCTION: 0x0057C340
void GraphicsStructures::SpriteParticle::ApplyMovementSpread(EmitterParameters *params, EmitterUpdateContext *,
                                                             float dt)
{
    unsigned int seed = NextSpreadSeed(ParticleRandomSeedSpread);
    int draw = (seed >> 16) & 0x7fff;
    ParticleRandomSeedSpread = seed;
    const double unitScale = 1.0f / 32767.0f;
    float probabilitySample = static_cast<float>(draw * unitScale);
    float probability = params->invMovementSpreadUpdateDelay * dt;
    if (probabilitySample <= probability)
    {
        Vector3f firstAxis;
        Vector3f secondAxis;
        switch (params->orientationMode)
        {
        case 0:
        case 1:
        case 2:
            firstAxis.simd = axisA;
            secondAxis.simd = axisB;
            break;
        case 3:
        case 4:
            firstAxis.simd = normal;
            secondAxis.simd = axisB;
            break;
        }
        if (params->movementSpreadX != 0.0f)
        {
            seed = NextSpreadSeed(seed);
            ParticleRandomSeedSpread = seed;
            float angle = SignedSpread(seed) * params->movementSpreadX;
            Math::Vector4f out;
            Vector3 *res =
                Vector3::RotateAboutAxis(VectorOutput(out), &AsVector3(velocity), &AsVector3(firstAxis.simd), angle);
            velocity = AlignedVelocity(res);
        }
        if (params->movementSpreadY != 0.0f)
        {
            seed = NextSpreadSeed(ParticleRandomSeedSpread);
            ParticleRandomSeedSpread = seed;
            float angle = SignedSpread(seed) * params->movementSpreadY;
            Math::Vector4f out;
            Vector3 *res =
                Vector3::RotateAboutAxis(VectorOutput(out), &AsVector3(velocity), &AsVector3(secondAxis.simd), angle);
            velocity = AlignedVelocity(res);
        }
    }
}

// FUNCTION: 0x0057C4F0 Vector3f::UnitZ

// FUNCTION: 0x0057C520
void GraphicsStructures::SpriteParticle::InitOrientation(EmitterUpdateContext *context, EmitterParameters *params,
                                                         float base, float range, Quaternion *frame)
{
    // The shared XYZ routines write Vector3 results. Their SIMD consumers read
    // one aligned register per output, including the unused fourth lane.
    struct OrientationVectors
    {
        __declspec(align(16)) Vector3 tmp, neg;
        Math::Vector4f diff;
        __declspec(align(16)) Vector3 rotate, frameY, frameX, velocityNormal, originAxis, velocityAxis;
    } vectors;
    ParticleRandomSeedSpread = NextSpreadSeed(ParticleRandomSeedSpread);
    int sample = (ParticleRandomSeedSpread >> 16) & 0x7fff;
    float t = static_cast<float>(sample * g_randomScale15 - 1.0);
    roll = t * range + base;

    Math::Vector4f orientationNormal;
    switch (params->orientationMode)
    {
    case 0: {
        Vector3 &tmp = vectors.tmp;
        tmp.x = -context->vectors[2].x;
        tmp.y = -context->vectors[2].y;
        tmp.z = -context->vectors[2].z;
        axisA = LoadAlignedXYZ(&tmp).simd;
        axisB = context->vectors[3].v;
        tmp.x = -context->vectors[1].x;
        tmp.y = -context->vectors[1].y;
        tmp.z = -context->vectors[1].z;
        orientationNormal.v = LoadAlignedXYZ(&tmp).simd;
        break;
    }
    case 1: {
        frame->GetXAxis(&vectors.frameX);
        axisA = LoadAlignedXYZ(&vectors.frameX).simd;
        frame->GetYAxis(&vectors.frameY);
        axisB = LoadAlignedXYZ(&vectors.frameY).simd;
        frame->GetZAxis(VectorOutput(vectors.diff));
        orientationNormal.v = vectors.diff.v;
        break;
    }
    case 2: {
        axisA = Vector3f::UnitX().simd;
        axisB = LoadAlignedXYZ(Vector3::UnitY()).simd;
        orientationNormal.v = Vector3f::UnitZ().simd;
        break;
    }
    case 3: {
        Vector3::NormalizedPair(Negate(vectors.neg, AsVector3(velocity)),
                                *Vector3::Cross(&vectors.velocityAxis, &Negate(vectors.tmp, AsVector3(velocity)),
                                                &AsVector3(context->vectors[1].v)),
                                axisA.m128_f32, axisB.m128_f32);
        orientationNormal.v =
            LoadAlignedXYZ(Vector3::Cross(&vectors.velocityNormal, &AsVector3(axisA), &AsVector3(axisB))).simd;
        break;
    }
    case 4: {
        Math::Vector4f &diff = vectors.diff;
        const __m128 origin = _mm_load_ps(&context->vectors[0].x);
        diff.v = _mm_sub_ps(position, origin);
        const Vector3 &nz = Negate(vectors.neg, AsVector3(Vector3f::UnitZ().simd));
        Vector3::NormalizedPair(Negate(vectors.tmp, AsVector3(Vector3f::UnitZ().simd)),
                                *Vector3::Cross(&vectors.originAxis, &nz, &AsVector3(diff.v)), axisA.m128_f32,
                                axisB.m128_f32);
        orientationNormal.v =
            LoadAlignedXYZ(Vector3::Cross(&vectors.rotate, &AsVector3(axisA), &AsVector3(axisB))).simd;
        break;
    }
    default:
        goto done;
    }
    normal = orientationNormal.v;
done:
    if (roll != 0.0f)
    {
        _mm_store_ps(axisA.m128_f32, LoadAlignedXYZ(Vector3::RotateAboutAxis(&vectors.rotate, &AsVector3(axisA),
                                                                             &AsVector3(normal), roll))
                                         .simd);
        axisB =
            LoadAlignedXYZ(Vector3::RotateAboutAxis(&vectors.rotate, &AsVector3(axisB), &AsVector3(normal), roll)).simd;
    }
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
        p.axisA = LoadAlignedXYZ(Vector3::RotateAboutAxis(VectorOutput(spinAxesRight), &AsVector3(p.axisA),
                                                          &AsVector3(*axis), angle))
                      .simd;
        p.axisB = LoadAlignedXYZ(
                      Vector3::RotateAboutAxis(VectorOutput(spinAxesUp), &AsVector3(p.axisB), &AsVector3(*axis), angle))
                      .simd;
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

// FUNCTION: 0x0057C7B0
void GraphicsStructures::SpriteParticle::UpdateOrientation(EmitterUpdateContext *updateContext,
                                                           EmitterParameters *params, float dt)
{
    const EmitterParameters &settings = *params;
    const EmitterUpdateContext &context = *updateContext;
    if (!movementSpreadDisabled && (settings.movementSpreadX != 0.0f || settings.movementSpreadY != 0.0f))
        ApplyMovementSpread(params, updateContext, dt);
    const float &acceleration = settings.rotationalAcceleration;
    const bool accelerating = acceleration != 0.0f;
    if (accelerating)
        rotationSpeed += acceleration * dt;
    __m128 &axis = normal;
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
        axis = tmp.simd;
        _mm_store_ps(axisA.m128_f32, LoadAlignedXYZ(Vector3::RotateAboutAxis(VectorOutput(cameraAxesRight),
                                                                             &AsVector3(axisA), &AsVector3(axis), roll))
                                         .simd);
        axisB = LoadAlignedXYZ(
                    Vector3::RotateAboutAxis(VectorOutput(cameraAxesUp), &AsVector3(axisB), &AsVector3(axis), roll))
                    .simd;
        break;
    }
    case 1:
    case 2: {
        float angle = static_cast<float>(delta);
        if (angle == 0.0f)
            return;
        _mm_store_ps(axisA.m128_f32,
                     LoadAlignedXYZ(Vector3::RotateAboutAxis(VectorOutput(fixedAxesRight), &AsVector3(axisA),
                                                             &AsVector3(axis), angle))
                         .simd);
        axisB = LoadAlignedXYZ(
                    Vector3::RotateAboutAxis(VectorOutput(fixedAxesUp), &AsVector3(axisB), &AsVector3(axis), angle))
                    .simd;
        break;
    }
    case 3:
    case 4: {
        __declspec(align(16)) Vector3 direction =
            settings.orientationMode == 3 ? *Vector3::Normalized(VectorOutput(unitVelocity), AsVector3(velocity))
                                          : AsVector3(Vector3f::UnitZ().simd);
        bool aligned = AlignParticleAxes(*this, context, direction, &axis, dt, basis, spinAxesRight, spinAxesUp, inner,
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

// folded in the exe with Stub::NoOp (0x005BDCF0)
GraphicsStructures::SpriteParticle::~SpriteParticle()
{
}
