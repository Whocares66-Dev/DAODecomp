#include "GraphicsStructures/SpriteParticle.h"
#include "GraphicsStructures/EmitterParameters.h"
#include "Quaternion.h"
#include <intrin.h>

extern double g_randomScale15;
namespace GraphicsStructures
{
extern unsigned int ParticleRandomSeedSpread;
}

static __forceinline const Vector3 &Negate(Math::Vector4f &out, const Vector3 &v)
{
    out.x = -v.x;
    out.y = -v.y;
    out.z = -v.z;
    return reinterpret_cast<const Vector3 &>(out);
}

// FUNCTION: 0x0053F380
float GraphicsStructures::SpriteParticle::GetPercentLifeElapsed()
{
    float r;
    if (inverseLife != -1.0f)
    {
        if (age < 0.0f)
            r = 1.0f;
        else
        {
            double p = (volatile float &)age * inverseLife;
            if (p >= 1.0f)
                r = 1.0f;
            else
                r = (float)p;
        }
    }
    else
        r = 0.0f;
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
        switch (params->unk04)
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
            Vector3 *res = Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&out), (Vector3 *)&this->velocity,
                                                    (Vector3 *)&axis, angle);
            velocity = *reinterpret_cast<const __m128 *>(res);
        }
        if (params->movementSpreadY != 0.0f)
        {
            unsigned int s = ParticleRandomSeedSpread * 0x343fd + 0x269ec3;
            ParticleRandomSeedSpread = s;
            float t = (float)((double)(int)((s >> 16) & 0x7fff) * 6.103701889514923e-05 - 1.0);
            float angle = t * params->movementSpreadY;
            Math::Vector4f out;
            Vector3 *res = Vector3::RotateAboutAxis(reinterpret_cast<Vector3 *>(&out), (Vector3 *)&this->velocity,
                                                    (Vector3 *)&secondAxis, angle);
            velocity = *reinterpret_cast<const __m128 *>(res);
        }
    }
}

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
    switch (params->unk04)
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
        Quaternion *q = (Quaternion *)frame;
        q->GetXAxis((float *)&l.x);
        axisA = l.x.v;
        q->GetYAxis((float *)&l.y);
        axisB = l.y.v;
        q->GetZAxis((float *)&l.diff);
        res.v = l.diff.v;
        break;
    }
    case 2: {
        axisA = *(__m128 *)Vector3::UnitX();
        axisB = *(__m128 *)Vector3::UnitY();
        res.v = *(__m128 *)Vector3::UnitZ();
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
        const Vector3 &nz = Negate(l.neg, *(const Vector3 *)Vector3::UnitZ());
        Vector3::NormalizedPair(Negate(l.tmp, *(const Vector3 *)Vector3::UnitZ()),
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
