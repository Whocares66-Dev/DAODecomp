// The original translation unit of the object 0x0057BD40..0x0057CB20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ParticleRandom.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "Math/MathEpsilon.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "GraphicsStructures/EmitterUpdateTask.h"
#include "Math/Vector3f.h"
#include "Math/Vector3Scale.h"
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodePointLight.h"

extern const double g_randomScale15;

extern const float kParticleGravity = -9.8f; // 0x00AFA644

extern const float DAT_00AFA650;

namespace GraphicsStructures
{
static unsigned int ParticleRandomSeedSpread; // 0x00C31FC4
} // namespace GraphicsStructures

// The XYZ routines return the address of the xyz member of an aligned Vector3f.
static inline __m128 LoadAlignedXYZ(const Vector3 *v)
{
    return _mm_load_ps(&v->x);
}

static inline const Vector3 &Negate(Vector3 &out, const Vector3f &v)
{
    out.x = -v.x;
    out.y = -v.y;
    out.z = -v.z;
    return out;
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
    : axisAVector(Vector3f::Uninitialized), axisBVector(Vector3f::Uninitialized), normalVector(Vector3f::Uninitialized)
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
    __m128 values;
    values.m128_f32[0] = lengthSqA;
    values.m128_f32[1] = lengthSqB;
    values.m128_f32[2] = 1.0f;
    values.m128_f32[3] = 1.0f;
    const __m128 lengthsSquared = _mm_load_ps(values.m128_f32);
    const __m128 inverseLengths = _mm_rsqrt_ps(lengthsSquared);
    __m128 factors;
    _mm_store_ps(factors.m128_f32, inverseLengths);

    const float invLengthA = factors.m128_f32[0];
    values.m128_f32[0] = invLengthA * a.x;
    values.m128_f32[1] = invLengthA * a.y;
    values.m128_f32[2] = invLengthA * a.z;
    _mm_store_ps(outA, values);

    const float invLengthB = factors.m128_f32[1];
    values.m128_f32[0] = b.x * invLengthB;
    values.m128_f32[1] = b.y * invLengthB;
    values.m128_f32[2] = b.z * invLengthB;
    _mm_store_ps(outB, values);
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
    struct
    {
        Vector3f delta;
        Math::Vector4f intermediateVelocity;
    } motion;

    if (frame->inheritsMotion && dt > Math::EPSILON)
    {
        Vector3f rotatedPosition;
        Vector3f rotatedVelocity;
        Vector3f relativePosition(_mm_sub_ps(position.simd, frame->previousInheritPosition.v));
        frame->previousInheritRotationConjugate.RotateTwoVectors(relativePosition.xyz, velocity.xyz,
                                                                 rotatedPosition.xyz, rotatedVelocity.xyz);
        frame->inheritRotation.RotateTwoVectors(rotatedPosition.xyz, rotatedVelocity.xyz, position.xyz, velocity.xyz);
        position.simd = _mm_add_ps(frame->inheritPosition.v, position.simd);
    }

    {
        const Math::Vector4f initialVelocity(velocity.simd);
        float accelerationStep = settings->acceleration * dt;
        float halfAccelerationStep = accelerationStep * 0.5;
        Math::Vector4f forceStep;
        Vector3::Scale3(&forceStep, &settings->worldAcceleration, dt);
        Vector3::Scale3(&motion.intermediateVelocity, &forceStep, 0.5f);
        const Vector3f initialPosition(position);
        Vector3::Scale3(&motion.delta.xyzw, &initialVelocity, accelerationStep);

        __m128 halfAcceleration = motion.intermediateVelocity.v;
        velocity.simd = _mm_add_ps(_mm_add_ps(velocity.simd, motion.delta.simd), forceStep.v);
        Vector3::Scale3(&motion.delta.xyzw, &initialVelocity, halfAccelerationStep);
        motion.intermediateVelocity.v = _mm_add_ps(motion.delta.simd, halfAcceleration);

        Vector3::Scale3(&motion.delta.xyzw, &motion.intermediateVelocity, dt);
        motion.intermediateVelocity.v = _mm_add_ps(velocity.simd, motion.delta.simd);
        Vector3::Scale3(&motion.delta.xyzw, &motion.intermediateVelocity, dt);
        float currentAge = age;
        position.simd = _mm_add_ps(initialPosition.simd, motion.delta.simd);

        float previousAge = currentAge - dt;
        const Math::Vector4f gravityStep(0.0f, 0.0f,
                                         (currentAge * currentAge - previousAge * previousAge) * 0.5 *
                                             kParticleGravity * settings->gravityMultiplier);
        position.simd = _mm_add_ps(position.simd, gravityStep.v);
    }

    if (!settings->options.hasTarget)
        return;

    Vector3f direction(_mm_sub_ps(settings->targetPosition.v, position.simd));
    const Vector3f &offset = direction;
    double y = offset.y, x = offset.x, z = offset.z;
    float lengthSquared = x * x + y * y + z * z;
    const Vector3 &fallbackVelocity = velocity.xyz;
    const bool tooClose = DAT_00AFA650 > lengthSquared;
    if (tooClose)
    {
        Vector3f temp(Vector3f::Uninitialized);
        direction.simd = LoadAlignedXYZ(Vector3::Normalized(&temp.xyz, fallbackVelocity));
    }
    else
    {
        float inverseLength = FastInvSqrt(lengthSquared);
        const Vector3f factors(inverseLength, inverseLength, inverseLength);
        direction.simd = _mm_mul_ps(factors.simd, direction.simd);
    }

    if (settings->targetRadius == -1.0f)
    {
        Vector3f delta(Vector3f::Uninitialized);
        Vector3::Scale3(&delta.xyzw, &direction.xyzw, settings->targetAttraction * dt);
        position.simd = (delta + position).simd;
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
            Vector3f delta(Vector3f::Uninitialized);
            Vector3::Scale3(&delta.xyzw, &direction.xyzw,
                            dt * ((1.0f - distance * inverseRadius) * settings->targetAttraction));
            position.simd = (delta + position).simd;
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

static inline int SpreadSample(unsigned seed)
{
    return (seed >> 16) & 0x7fff;
}
static inline float SignedSpread(unsigned seed)
{
    int sample = SpreadSample(seed);
    return sample * g_randomScale15 - 1.0;
}

// FUNCTION: 0x0057C340
void GraphicsStructures::SpriteParticle::ApplyMovementSpread(EmitterParameters *params, EmitterUpdateContext *,
                                                             float dt)
{
    unsigned int seed = NextParticleSeed(ParticleRandomSeedSpread);
    int draw = SpreadSample(seed);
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
            seed = NextParticleSeed(seed);
            ParticleRandomSeedSpread = seed;
            float angle = SignedSpread(seed) * params->movementSpreadX;
            Math::Vector4f out;
            velocity.simd = Vector3::RotateAboutAxis(&out, &velocity.xyzw, &firstAxis.xyzw, angle)->v;
        }
        if (params->movementSpreadY != 0.0f)
        {
            seed = NextParticleSeed(ParticleRandomSeedSpread);
            ParticleRandomSeedSpread = seed;
            float angle = SignedSpread(seed) * params->movementSpreadY;
            Math::Vector4f out;
            velocity.simd = Vector3::RotateAboutAxis(&out, &velocity.xyzw, &secondAxis.xyzw, angle)->v;
        }
    }
}

// FUNCTION: 0x0057C4F0 Vector3f::UnitZ

// FUNCTION: 0x0057C520
void GraphicsStructures::SpriteParticle::InitOrientation(EmitterUpdateContext *context, EmitterParameters *params,
                                                         float base, float range, Quaternion *frame)
{
    struct
    {
        Vector3f axis;
        Vector3 negativeAxis;
    } vectors = {Vector3f(Vector3f::Uninitialized), Vector3()};
    Vector3f axisDirection(Vector3f::Uninitialized);
    Vector3f rotatedAxis(Vector3f::Uninitialized);
    Vector3f velocityNormal(Vector3f::Uninitialized);
    Vector3f originAxis(Vector3f::Uninitialized);
    Vector3f velocityAxis(Vector3f::Uninitialized);

    ParticleRandomSeedSpread = NextParticleSeed(ParticleRandomSeedSpread);
    roll = SignedSpread(ParticleRandomSeedSpread) * range + base;

    switch (params->orientationMode)
    {
    case 0: {
        Negate(vectors.axis.xyz, context->cameraUp);
        axisA = vectors.axis.simd;
        axisB = context->cameraRight.simd;
        Negate(vectors.axis.xyz, context->cameraForward);
        normal = vectors.axis.simd;
        break;
    }
    case 1: {
        Math::Vector4f frameY;
        Math::Vector4f frameX;
        frame->GetXAxis(&frameX);
        axisA = frameX.v;
        frame->GetYAxis(&frameY);
        axisB = frameY.v;
        frame->GetZAxis(&axisDirection.xyz);
        normal = axisDirection.simd;
        break;
    }
    case 2: {
        axisA = Vector3f::UnitX().simd;
        axisB = Vector3::UnitY()->simd;
        normal = Vector3f::UnitZ().simd;
        break;
    }
    case 3: {
        Vector3::NormalizedPair(
            Negate(vectors.negativeAxis, velocity),
            *Vector3::Cross(&velocityAxis.xyz, &Negate(vectors.axis.xyz, velocity), &context->cameraForward.xyz),
            axisA.m128_f32, axisB.m128_f32);
        normal = LoadAlignedXYZ(Vector3::Cross(&velocityNormal.xyz, &axisAVector.xyz, &axisBVector.xyz));
        break;
    }
    case 4: {
        axisDirection.simd = _mm_sub_ps(position.simd, context->cameraPosition.simd);
        const Vector3 &down = Negate(vectors.negativeAxis, Vector3f::UnitZ());
        Vector3::NormalizedPair(Negate(vectors.axis.xyz, Vector3f::UnitZ()),
                                *Vector3::Cross(&originAxis.xyz, &down, &axisDirection.xyz), axisA.m128_f32,
                                axisB.m128_f32);
        normal = LoadAlignedXYZ(Vector3::Cross(&rotatedAxis.xyz, &axisAVector.xyz, &axisBVector.xyz));
        break;
    }
    }
    if (roll != 0.0f)
    {
        const Math::Vector4f &spinAxis = normalVector.xyzw;
        _mm_store_ps(axisA.m128_f32,
                     Vector3::RotateAboutAxis(&rotatedAxis.xyzw, &axisAVector.xyzw, &spinAxis, roll)->v);
        axisB = Vector3::RotateAboutAxis(&rotatedAxis.xyzw, &axisBVector.xyzw, &spinAxis, roll)->v;
    }
}

static __forceinline bool AlignParticleAxes(GraphicsStructures::SpriteParticle &p,
                                            const GraphicsStructures::EmitterUpdateContext &context,
                                            Vector3f &direction, __m128 &axis, float dt)
{
    Math::Vector4f spinAxesRight;
    Math::Vector4f spinAxesUp;
    Math::Vector4f rotatedA;
    Math::Vector4f rotatedB;
    Vector3f inner(Vector3f::Uninitialized);
    Vector3f side(Vector3f::Uninitialized);
    float angle = dt * p.rotationSpeed * p.s_twoPi;
    if (angle != 0.0f)
    {
        p.axisA = Vector3::RotateAboutAxis(&spinAxesRight, &p.axisAVector.xyzw, &p.normalVector.xyzw, angle)->v;
        p.axisB = Vector3::RotateAboutAxis(&spinAxesUp, &p.axisBVector.xyzw, &p.normalVector.xyzw, angle)->v;
        Vector3f basis(Vector3f::Uninitialized);
        Vector3::Cross(&basis.xyz, &direction.xyz,
                       Vector3::Cross(&inner.xyz, &direction.xyz, &context.cameraForward.xyz));
        Quaternion rotation = Quaternion::FromTo(axis.m128_f32, &basis.x);
        axis = basis.simd;
        p.axisA = Quaternion::RotateVector(&rotatedA, &rotation, &p.axisAVector.xyz)->v;
        p.axisB = Quaternion::RotateVector(&rotatedB, &rotation, &p.axisBVector.xyz)->v;
    }
    else
    {
        Vector3f basis(Vector3f::Uninitialized);
        Negate(basis.xyz, direction);
        Negate(direction.xyz, direction);
        Vector3f difference(_mm_sub_ps(p.position.simd, context.cameraPosition.simd));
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
    Math::Vector4f cameraAxesRight;
    Vector3f unitVelocity(Vector3f::Uninitialized);
    Math::Vector4f fixedAxesUp;
    Math::Vector4f cameraAxesUp;

    switch (settings.orientationMode)
    {
    case 0: {
        Vector3f tmp(-context.cameraUp.x, -context.cameraUp.y, -context.cameraUp.z);
        axisA = tmp.simd;
        _mm_store_ps(axisB.m128_f32, context.cameraRight.simd);
        if (roll == 0.0f)
            return;
        tmp = Vector3f(-context.cameraForward.x, -context.cameraForward.y, -context.cameraForward.z);
        axis = tmp.simd;
        _mm_store_ps(axisA.m128_f32,
                     Vector3::RotateAboutAxis(&cameraAxesRight, &axisAVector.xyzw, &normalVector.xyzw, roll)->v);
        axisB = Vector3::RotateAboutAxis(&cameraAxesUp, &axisBVector.xyzw, &normalVector.xyzw, roll)->v;
        break;
    }
    case 1:
    case 2: {
        float angle = delta;
        if (angle == 0.0f)
            return;
        axisA = Vector3::RotateAboutAxis(&fixedAxesRight, &axisAVector.xyzw, &normalVector.xyzw, angle)->v;
        axisB = Vector3::RotateAboutAxis(&fixedAxesUp, &axisBVector.xyzw, &normalVector.xyzw, angle)->v;
        break;
    }
    case 3:
    case 4: {
        Vector3f direction = settings.orientationMode == 3 ? *Vector3::Normalized(&unitVelocity.xyz, velocity.xyz)
                                                           : Vector3f::UnitZ().xyz;
        bool aligned = AlignParticleAxes(*this, context, direction, axis, dt);
        if (!aligned)
            return;
        break;
    }
    default:
        return;
    }
    Vector3::NormalizedPair(axisAVector.xyz, axisBVector.xyz, axisA.m128_f32, axisB.m128_f32);
}

// folded in the exe with Stub::NoOp (0x005BDCF0)
GraphicsStructures::SpriteParticle::~SpriteParticle()
{
}
