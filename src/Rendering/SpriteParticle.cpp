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

// The XYZ routines return the address of the xyz member of an aligned Vector3f.
static inline __m128 LoadAlignedXYZ(const Vector3 *v)
{
    return _mm_load_ps(&v->x);
}

static inline const Vector3 &Negate(Vector3 &out, const __m128 &v)
{
    out.x = -v.m128_f32[0];
    out.y = -v.m128_f32[1];
    out.z = -v.m128_f32[2];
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
inline void __cdecl Vector3::NormalizedPair(const Vector3 &a, const Vector3 &b, float *outA, float *outB)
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
inline Vector3 *__cdecl Vector3::Normalized(Vector3 *out, const Vector3 &in)
{
    float len2 = in.Dot(in);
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
        Math::Vector4f intermediateVelocity;
    } motion;
    Math::Vector4f initialVelocity;

    if (frame->inheritsMotion && dt > Math::EPSILON)
    {
        Vector3f rotatedPosition(Vector3f::Uninitialized);
        Vector3f rotatedVelocity(Vector3f::Uninitialized);
        Vector3f relativePosition(Vector3f::Uninitialized);
        __m128 previousOrigin = frame->previousInheritPosition.v;
        rotatedPosition.x = zero;
        rotatedPosition.y = zero;
        rotatedPosition.z = zero;
        rotatedVelocity.x = zero;
        rotatedVelocity.y = zero;
        rotatedVelocity.z = zero;
        relativePosition.simd = _mm_sub_ps(position.simd, previousOrigin);
        frame->previousInheritRotationConjugate.RotateTwoVectors(relativePosition.xyz, velocity.xyz,
                                                                 rotatedPosition.xyz, rotatedVelocity.xyz);
        frame->inheritRotation.RotateTwoVectors(rotatedPosition.xyz, rotatedVelocity.xyz, position.xyz, velocity.xyz);
        position.simd = _mm_add_ps(frame->inheritPosition.v, position.simd);
    }

    {
        Math::Vector4f forceStep;
        Math::Vector4f initialPosition;

        initialVelocity.v = velocity.simd;
        float accelerationStep = settings->acceleration * dt;
        float halfAccelerationStep = accelerationStep * 0.5;
        forceStep.x = settings->worldAcceleration.x * dt;
        forceStep.y = settings->worldAcceleration.y * dt;
        forceStep.z = settings->worldAcceleration.z * dt;
        motion.intermediateVelocity.x = forceStep.x * 0.5;
        motion.intermediateVelocity.y = forceStep.y * 0.5;
        motion.intermediateVelocity.z = forceStep.z * 0.5;
        initialPosition.x = position.x;
        initialPosition.y = position.y;
        initialPosition.z = position.z;
        ScaleXYZ(motion.delta, initialVelocity, accelerationStep);

        __m128 halfAcceleration = motion.intermediateVelocity.v;
        velocity.simd = _mm_add_ps(_mm_add_ps(velocity.simd, motion.delta.simd), forceStep.v);
        ScaleXYZ(motion.delta, initialVelocity, halfAccelerationStep);
        motion.intermediateVelocity.v = _mm_add_ps(motion.delta.simd, halfAcceleration);

        ScaleXYZ(motion.delta, motion.intermediateVelocity, dt);
        motion.intermediateVelocity.v = _mm_add_ps(velocity.simd, motion.delta.simd);
        ScaleXYZ(motion.delta, motion.intermediateVelocity, dt);
        float currentAge = age;
        position.simd = _mm_add_ps(_mm_load_ps(&initialPosition.x), motion.delta.simd);

        float previousAge = currentAge - dt;
        Math::Vector4f gravityStep;
        gravityStep.x = zero;
        gravityStep.y = zero;
        gravityStep.z = (currentAge * currentAge - previousAge * previousAge) * 0.5 * kParticleGravity *
                        settings->gravityMultiplier;
        position.simd = _mm_add_ps(position.simd, gravityStep.v);
    }

    if (!settings->options.hasTarget)
        return;

    Vector3f direction(_mm_sub_ps(settings->targetPosition.v, position.simd));
    const Vector3f &offset = direction;
    double y = offset.y, x = offset.x, z = offset.z;
    float lengthSquared = x * x + y * y + z * z;
    struct
    {
        const float &lengthSquared;
        const Vector3 &fallback;
    } target = {lengthSquared, velocity.xyz};
    if (DAT_00AFA650 > target.lengthSquared)
    {
        Vector3f temp(Vector3f::Uninitialized);
        const Vector3 *unit = Vector3::Normalized(&temp.xyz, target.fallback);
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
        position.simd = (direction.ScaledDirection(settings->targetAttraction * dt) + Vector3f(position.simd)).simd;
    }
    else
    {
        float radiusSquared = settings->targetRadius;
        radiusSquared = radiusSquared * radiusSquared;
        if (radiusSquared > lengthSquared)
        {
            float radius = settings->targetRadius;
            float reciprocal = FastRcp(radius);
            double distance = Math::FastSqrtNoRefine(lengthSquared);
            float inverseRadius = (2.0 - reciprocal * radius) * reciprocal;
            position.simd =
                (direction.ScaledDirection(dt * ((1.0f - distance * inverseRadius) * settings->targetAttraction)) +
                 Vector3f(position.simd))
                    .simd;
        }
    }

    if (settings->options.killParticleWhenTargetHit)
    {
        const Vector3 &currentVelocity = velocity.xyz;
        double vy = currentVelocity.y, vx = currentVelocity.x, vz = currentVelocity.z;
        float speedSquared = vx * vx + vy * vy + vz * vz;
        float timeSquared = dt * dt;
        if (lengthSquared < timeSquared * speedSquared)
            age = -1.0f;
    }
}

static inline float SignedSpread(unsigned seed)
{
    int sample = (seed >> 16) & 0x7fff;
    const double scale = 2.0f / 32767.0f;
    return sample * scale - 1.0;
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
    float probabilitySample = draw * unitScale;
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
            velocity.simd = Vector3::RotateAboutAxis(&out, &velocity.xyz, &firstAxis, angle)->v;
        }
        if (params->movementSpreadY != 0.0f)
        {
            seed = NextSpreadSeed(ParticleRandomSeedSpread);
            ParticleRandomSeedSpread = seed;
            float angle = SignedSpread(seed) * params->movementSpreadY;
            Math::Vector4f out;
            velocity.simd = Vector3::RotateAboutAxis(&out, &velocity.xyz, &secondAxis, angle)->v;
        }
    }
}

// FUNCTION: 0x0057C4F0 Vector3f::UnitZ

// FUNCTION: 0x0057C520
void GraphicsStructures::SpriteParticle::InitOrientation(EmitterUpdateContext *context, EmitterParameters *params,
                                                         float base, float range, Quaternion *frame)
{
    struct OrientationVectors
    {
        Vector3f axis, negativeAxis, axisDirection, rotatedAxis;
        Math::Vector4f frameY, frameX;
        Vector3f velocityNormal, originAxis, velocityAxis;
        OrientationVectors()
            : axis(Vector3f::Uninitialized), negativeAxis(Vector3f::Uninitialized),
              axisDirection(Vector3f::Uninitialized), rotatedAxis(Vector3f::Uninitialized),
              velocityNormal(Vector3f::Uninitialized), originAxis(Vector3f::Uninitialized),
              velocityAxis(Vector3f::Uninitialized)
        {
        }
    } vectors;
    ParticleRandomSeedSpread = NextSpreadSeed(ParticleRandomSeedSpread);
    int sample = (ParticleRandomSeedSpread >> 16) & 0x7fff;
    float rollSample = sample * g_randomScale15 - 1.0;
    roll = rollSample * range + base;

    Math::Vector4f orientationNormal;
    switch (params->orientationMode)
    {
    case 0: {
        Negate(vectors.axis.xyz, context->cameraUp.simd);
        axisA = vectors.axis.simd;
        axisB = context->cameraRight.simd;
        Negate(vectors.axis.xyz, context->cameraForward.simd);
        orientationNormal.v = vectors.axis.simd;
        break;
    }
    case 1: {
        frame->GetXAxis(&vectors.frameX);
        axisA = vectors.frameX.v;
        frame->GetYAxis(&vectors.frameY);
        axisB = vectors.frameY.v;
        frame->GetZAxis(&vectors.axisDirection.xyz);
        orientationNormal.v = vectors.axisDirection.simd;
        break;
    }
    case 2: {
        axisA = Vector3f::UnitX().simd;
        axisB = Vector3::UnitY()->simd;
        orientationNormal.v = Vector3f::UnitZ().simd;
        break;
    }
    case 3: {
        Vector3::NormalizedPair(Negate(vectors.negativeAxis.xyz, velocity.simd),
                                *Vector3::Cross(&vectors.velocityAxis.xyz, &Negate(vectors.axis.xyz, velocity.simd),
                                                &context->cameraForward.xyz),
                                axisA.m128_f32, axisB.m128_f32);
        orientationNormal.v = LoadAlignedXYZ(Vector3::Cross(&vectors.velocityNormal.xyz, &axisAXYZ, &axisBXYZ));
        break;
    }
    case 4: {
        const __m128 origin = _mm_load_ps(&context->cameraPosition.x);
        vectors.axisDirection.simd = _mm_sub_ps(position.simd, origin);
        const Vector3 &down = Negate(vectors.negativeAxis.xyz, Vector3f::UnitZ().simd);
        Vector3::NormalizedPair(Negate(vectors.axis.xyz, Vector3f::UnitZ().simd),
                                *Vector3::Cross(&vectors.originAxis.xyz, &down, &vectors.axisDirection.xyz),
                                axisA.m128_f32, axisB.m128_f32);
        orientationNormal.v = LoadAlignedXYZ(Vector3::Cross(&vectors.rotatedAxis.xyz, &axisAXYZ, &axisBXYZ));
        break;
    }
    default:
        goto done;
    }
    normal = orientationNormal.v;
done:
    if (roll != 0.0f)
    {
        _mm_store_ps(axisA.m128_f32,
                     LoadAlignedXYZ(Vector3::RotateAboutAxis(&vectors.rotatedAxis.xyz, &axisAXYZ, &normalXYZ, roll)));
        axisB = LoadAlignedXYZ(Vector3::RotateAboutAxis(&vectors.rotatedAxis.xyz, &axisBXYZ, &normalXYZ, roll));
    }
}

static __forceinline bool AlignParticleAxes(GraphicsStructures::SpriteParticle &p,
                                            const GraphicsStructures::EmitterUpdateContext &context,
                                            Vector3f &direction, __m128 *axis, float dt, Vector3f &basis,
                                            Math::Vector4f &spinAxesRight, Math::Vector4f &spinAxesUp, Vector3f &inner,
                                            Math::Vector4f &rotatedA, Math::Vector4f &rotatedB, Vector3f &side)
{
    float angle = dt * p.rotationSpeed * p.s_twoPi;
    if (angle != 0.0f)
    {
        p.axisA = Vector3::RotateAboutAxis(&spinAxesRight, &p.axisAXYZ, &p.normalXYZ, angle)->v;
        p.axisB = Vector3::RotateAboutAxis(&spinAxesUp, &p.axisBXYZ, &p.normalXYZ, angle)->v;
        Vector3::Cross(&basis.xyz, &direction.xyz,
                       Vector3::Cross(&inner.xyz, &direction.xyz, &context.cameraForward.xyz));
        Quaternion rotation = Quaternion::FromTo(axis->m128_f32, &basis.x);
        *axis = basis.simd;
        p.axisA = Quaternion::RotateVector(&rotatedA, &rotation, &p.axisAXYZ)->v;
        p.axisB = Quaternion::RotateVector(&rotatedB, &rotation, &p.axisBXYZ)->v;
    }
    else
    {
        basis.x = -direction.x;
        basis.y = -direction.y;
        basis.z = -direction.z;
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
        Vector3f difference = p.position - context.cameraPosition;
        Vector3::NormalizedPair(direction.xyz, *Vector3::Cross(&side.xyz, &basis.xyz, &difference.xyz),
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
    Vector3f inner(Vector3f::Uninitialized);
    Vector3f unitVelocity(Vector3f::Uninitialized);
    Math::Vector4f rotatedA;
    Math::Vector4f fixedAxesUp;
    Math::Vector4f rotatedB;
    Math::Vector4f cameraAxesUp;
    Vector3f side(Vector3f::Uninitialized);
    Vector3f basis(Vector3f::Uninitialized);

    switch (settings.orientationMode)
    {
    case 0: {
        Vector3f tmp(-context.cameraUp.x, -context.cameraUp.y, -context.cameraUp.z);
        _mm_store_ps(axisA.m128_f32, tmp.simd);
        _mm_store_ps(axisB.m128_f32, context.cameraRight.simd);
        if (roll == 0.0f)
            return;
        tmp = Vector3f(-context.cameraForward.x, -context.cameraForward.y, -context.cameraForward.z);
        axis = tmp.simd;
        _mm_store_ps(axisA.m128_f32, Vector3::RotateAboutAxis(&cameraAxesRight, &axisAXYZ, &normalXYZ, roll)->v);
        axisB = Vector3::RotateAboutAxis(&cameraAxesUp, &axisBXYZ, &normalXYZ, roll)->v;
        break;
    }
    case 1:
    case 2: {
        float angle = delta;
        if (angle == 0.0f)
            return;
        _mm_store_ps(axisA.m128_f32, Vector3::RotateAboutAxis(&fixedAxesRight, &axisAXYZ, &normalXYZ, angle)->v);
        axisB = Vector3::RotateAboutAxis(&fixedAxesUp, &axisBXYZ, &normalXYZ, angle)->v;
        break;
    }
    case 3:
    case 4: {
        Vector3f direction = settings.orientationMode == 3 ? *Vector3::Normalized(&unitVelocity.xyz, velocity.xyz)
                                                           : Vector3f::UnitZ().xyz;
        bool aligned = AlignParticleAxes(*this, context, direction, &axis, dt, basis, spinAxesRight, spinAxesUp, inner,
                                         rotatedA, rotatedB, side);
        if (!aligned)
            return;
        break;
    }
    default:
        return;
    }
    Vector3::NormalizedPair(axisAXYZ, axisBXYZ, axisA.m128_f32, axisB.m128_f32);
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
GraphicsStructures::SpriteParticle::~SpriteParticle()
{
}
