#include "AtmosphereSky.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Quaternion.h"
#include <math.h>
#include <string.h>
#include "dao_vc8_intrin.h"

template <class T> static inline void SetVector(T &out, float x, float y, float z, float w)
{
    out.x = x;
    out.y = y;
    out.z = z;
    out.w = w;
}

static inline void CopyRows(Math::Matrix4x4f &out, const Math::Matrix4x4f &in)
{
    out.row[0] = in.row[0];
    out.row[1] = in.row[1];
    out.row[2] = in.row[2];
    out.row[3] = in.row[3];
}

static inline void ScaleAxis(Math::Vector4f &axis, float scale, Math::Vector4f &factors)
{
    factors.x = scale;
    factors.y = scale;
    factors.z = scale;
    axis.v = _mm_mul_ps(axis.v, factors.v);
}

static inline void ScaleIn(Math::Vector4f &a, float s, Math::Vector4f &b)
{
    SetVector(b, s, s, s, 1);
    a.v = _mm_mul_ps(a.v, b.v);
}

static inline void ScaleTo(Math::Vector4f &out, const Math::Vector4f &a, float s, Math::Vector4f &b)
{
    SetVector(out, a.x, a.y, a.z, a.w);
    ScaleIn(out, s, b);
}

static inline void ScaleToAngular(Math::Vector4f &out, const Math::Vector4f &a, float s, Math::Vector4f &b)
{
    SetVector(out, a.x, a.y, a.z, a.w);
    __m128 lhs = _mm_load_ps(&out.x);
    SetVector(b, s, s, s, 1);
    out.v = _mm_mul_ps(b.v, lhs);
}

// Recompute copies one component at a time after the self check.
// A single 16-byte memcpy changes the SIMD registers at +0x76B.
static inline void CopyVector(Math::Vector4f &a, const Math::Vector4f *b)
{
    if (&a != b)
    {
        a.v.m128_u32[0] = b->v.m128_u32[0];
        a.v.m128_u32[1] = b->v.m128_u32[1];
        a.v.m128_u32[2] = b->v.m128_u32[2];
        a.v.m128_u32[3] = b->v.m128_u32[3];
    }
}

// FUNCTION: 0x0055BFA0
void AtmosphereSky::Recompute(EC::ChunkManager *volatile layout, float time, float airIndex, float molecularDensity,
                              float scatteringParameter)
{
    EC::ChunkManager *owner;
    Math::Vector4f broadcast;
    Math::Vector4f angular;
    struct
    {
        Math::Vector4f weighted, mie;
    } weightedMie;
    Math::Vector4f &weighted = weightedMie.weighted;
    Math::Vector4f &mie = weightedMie.mie;
    struct
    {
        Math::Vector4f rotated, ray;
    } rotatedRay;
    Math::Vector4f &rotated = rotatedRay.rotated;
    Math::Vector4f &ray = rotatedRay.ray;
    struct
    {
        Math::Vector4f cross, normal;
    } crossNormal;
    Math::Vector4f &cross = crossNormal.cross;
    Math::Vector4f &normal = crossNormal.normal;
    Math::Vector4f result;
    Math::Vector4f &scaled = weighted;
    if (dirty)
    {
        owner = layout;
    }
    else
    {
        owner = layout;
        if (fabs(time - m88) < 0.001f)
            return;
    }
    float rayScale = m44;
    SetVector(ray, 6.95e-6f, 1.18e-5f, 2.44e-5f, 0);
    ScaleIn(ray, rayScale, broadcast);
    float pi3 = (float)pow(3.1415927410125732, 3.0);
    float concentration = (float)((m38 * 6.544000148773193 - 6.510000228881836) * 9.99999983775159e-18);
    float factor = (float)(concentration * 0.4339999854564667 * 4.0 * pi3);

    Math::Vector4f &waves = angular;
    waves.x = pow(1538461.5f, 2.0f);
    waves.y = pow(1754386.0f, 2.0f);
    waves.z = pow(2105263.25f, 2.0f);
    Math::Vector4f &wavelengths = mie;
    SetVector(wavelengths, waves.x, waves.y, waves.z, 0);
    ScaleIn(wavelengths, 0.67f, broadcast);
    ScaleTo(scaled, wavelengths, factor, broadcast);
    ScaleTo(mie, scaled, m40, broadcast);

    SetVector(v90, m50 * m50 + 1.0, m50 + m50, m3c, m48);
    ScaleToAngular(angular, ray, 3.0f, broadcast);
    CopyVector(vc0, Math::Vector4f::DivideXYZ(&result, &angular, 50.26548385620117f));
    vc0.w = sunColor.b * m34;
    ScaleToAngular(angular, mie, 1.0f - m50 * m50, broadcast);
    CopyVector(vb0, Math::Vector4f::DivideXYZ(&result, &angular, 12.566370964050293f));
    vb0.w = sunColor.g * m34;
    CopyVector(va0, Math::Vector4f::AddHomogeneous(&result, &ray, &mie));
    va0.w = sunColor.r * m34;

    SetVector(vd0, m54, m58, m5c, m60);
    SetVector(ve0, cloudColor.r, cloudColor.g, cloudColor.b, m64);
    float low = m24 * m0c;
    float f = time * (m0c - low) + low;
    m88 = time;
    SetVector(vf0, fogColor.r, fogColor.g, fogColor.b, f * f);
    SetVector(v100, 1.0f - m10, m4c, (float)(m14 * 0.017453279346227646), m18);
    SetVector(v110, m78, m80, m1c * m1c, 1.0f - m20);

    if (owner)
    {
        Math::Vector4f &dir = scaled;
        Math::Vector4f &side = angular;
        Math::Vector4f &up = broadcast;
        Math::Vector4f &directionInput = up;
        directionInput.x = -owner->sunlightDirection.x;
        directionInput.y = -owner->sunlightDirection.y;
        directionInput.z = -owner->sunlightDirection.z;
        Vector3::Normalized(&dir, &directionInput);
        const Vector3f &z = Vector3f::UnitZ();
        directionInput.x = z.y * dir.z - z.z * dir.y;
        directionInput.y = dir.x * z.z - z.x * dir.z;
        directionInput.z = dir.y * z.x - z.y * dir.x;
        Vector3::Normalized(&side, &directionInput);

        Math::Vector4f &cross3 = cross;
        cross3.x = side.z * dir.y - side.y * dir.z;
        cross3.y = side.x * dir.z - dir.x * side.z;
        cross3.z = dir.x * side.y - side.x * dir.y;
        Vector3::Normalized(&up, &cross3);
        struct
        {
            Math::Matrix4x4f rotation, product;
        } matrices;
        Math::Matrix4x4f &rotation = matrices.rotation;
        Math::Matrix4x4f::FromAxisAngle(&rotation, &dir.x, m7c);
        Quaternion &orientation = reinterpret_cast<Quaternion &>(result);
        orientation.FromAxisAngle(&dir.x, -m7c);
        Math::Vector4f &normalDir = normal;
        Math::Vector4f &rotatedSide = cross3;
        Math::Vector4f &perpendicular = rotated;
        Vector3::Normalized(&normalDir, &dir);
        Vector3::Normalized(&rotatedSide, Quaternion::RotateVector(&perpendicular, &orientation, &side));
        perpendicular.x = rotatedSide.z * normalDir.y - rotatedSide.y * normalDir.z;
        perpendicular.y = rotatedSide.x * normalDir.z - normalDir.x * rotatedSide.z;
        perpendicular.z = normalDir.x * rotatedSide.y - rotatedSide.x * normalDir.y;

        const Math::Vector4f *sunUp = Vector3::Normalized(&normalDir, &perpendicular);
        const unsigned *xyz = sunUp->v.m128_u32;
        v160.v.m128_u32[0] = xyz[0];
        v160.v.m128_u32[1] = xyz[1];
        static_cast<volatile unsigned &>(v160.v.m128_u32[2]) = xyz[2];
        v160.w = 1.0f;

        const float inverseScale = 1.0f / static_cast<volatile float &>(m74);
        ScaleAxis(angular, inverseScale, rotated);
        ScaleAxis(broadcast, inverseScale, rotated);
        ScaleAxis(weighted, inverseScale, rotated);
        const float m[16] = {side.x, side.y, side.z, 0.5f, up.x, up.y, up.z, 0.5f, dir.x, dir.y, dir.z, 0, 0, 0, 0, 1};
        Math::Matrix4x4f &matrix = matrices.product;
        Math::Matrix4x4f &base = (matrix = m);
        Math::Matrix4x4f &output = *reinterpret_cast<Math::Matrix4x4f *>(&v120);
        CopyRows(output, base);
        CopyRows(output, *Math::Matrix4x4f::Multiply(&matrix, &output, &rotation));
        dirty = 0;
    }
    else
    {
        SetVector(v110, 0.0f, 0.0f, 0.0f, 0.0f);
        const Math::Matrix4x4f *id = Math::Matrix4x4f::GetIdentity();
        _mm_store_ps(v120.m128_f32, _mm_load_ps(id->row[0].m128_f32));
        _mm_store_ps(v130.m128_f32, _mm_load_ps(id->row[1].m128_f32));
        _mm_store_ps(v140.m128_f32, _mm_load_ps(id->row[2].m128_f32));
        _mm_store_ps(v150.m128_f32, _mm_load_ps(id->row[3].m128_f32));
        v160.x = 0;
        v160.y = 1;
        v160.z = 0;
        v160.w = 0;
        _WriteBarrier();
        dirty = 0;
    }
}

// FUNCTION: 0x0055C910
void AtmosphereSky::SetDefaults(int preset)
{
    sunColor.b = 1.0f;
    sunColor.g = 1.0f;
    sunColor.r = 1.0f;
    m34 = 2.0f;
    m38 = 1.0f;
    m3c = 1.0f;
    m40 = 1.0f;
    m44 = 1.0f;
    m48 = 1.0f;
    m4c = 1.0f;
    m50 = -0.5f;
    cloudColor.b = 1.0f;
    cloudColor.g = 1.0f;
    cloudColor.r = 1.0f;
    m54 = 1.0f;
    m58 = 0.2f;
    m5c = -120.0f;
    m60 = 2.0f;
    m64 = 2.0f;
    fogColor.b = 1.0f;
    fogColor.g = 1.0f;
    fogColor.r = 1.0f;
    m1c = 0.0f;
    m0c = 0.0f;
    m14 = 0.0f;
    m10 = 1.0f;
    m20 = 1.0f;
    m18 = 1.0f;
    m24 = 0.2f;

    const __m128 *id = Math::Matrix4x4f::GetIdentity()->row;
    Math::Vector4f up;
    _mm_store_ps(v120.m128_f32, _mm_load_ps(id[0].m128_f32));
    up.x = 0.0f;
    up.y = 1.0f;
    _mm_store_ps(v130.m128_f32, _mm_load_ps(id[1].m128_f32));
    up.z = 0.0f;
    _mm_store_ps(v140.m128_f32, _mm_load_ps(id[2].m128_f32));
    _mm_store_ps(v150.m128_f32, _mm_load_ps(id[3].m128_f32));
    memcpy(&v160, &up, sizeof(float) * 3);
    v160.w = 1.0f;
    static_cast<volatile float &>(m74) = 10.0f;
    m78 = 0.0f;
    m80 = 0.0f;
    m7c = 0.0f;

    switch (preset)
    {
    case 3:
        m34 = 7.0f;
        m40 = 20.0f;
        break;
    case 1:
        m34 = 1.0f;
        break;
    case 0:
        m4c = 0.0f;
        break;
    case 2:
        m34 = 7.0f;
        m3c = 2.0f;
        break;
    default:
        m34 = 2.0f;
        break;
    }

    m88 = 0.0f;
    dirty = 1;
    Recompute(0, 0.0f, 1.0003000497817993f, 2.544999973274718e+25f, 0.0035000001080334187f);
    dirty = 1;
}
