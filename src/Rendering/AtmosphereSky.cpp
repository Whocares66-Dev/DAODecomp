#include "AtmosphereSky.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Quaternion.h"
#include <math.h>
#include <string.h>

template <class T> static inline void SetVector(T &out, float x, float y, float z, float w)
{
    out.x = x;
    out.y = y;
    out.z = z;
    out.w = w;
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
    EC::ChunkManager *chunkManager;
    Math::Vector4f broadcast;
    Math::Vector4f angular;
    Math::Vector4f weighted, mie;
    Math::Vector4f rotated, ray;
    Math::Vector4f cross, normal;
    Math::Vector4f result;
    if (dirty)
    {
        chunkManager = layout;
    }
    else
    {
        chunkManager = layout;
        if (fabs(time - m88) < 0.001f)
            return;
    }
    float rayScale = m44;
    SetVector(ray, 6.95e-6f, 1.18e-5f, 2.44e-5f, 0);
    ScaleIn(ray, rayScale, broadcast);
    const float piCubed = pow(3.1415927410125732, 3.0);
    const float concentration = (m38 * 6.544000148773193 - 6.510000228881836) * 9.99999983775159e-18;
    const float factor = concentration * 0.4339999854564667 * 4.0 * piCubed;

    angular.x = pow(1538461.5f, 2.0f);
    angular.y = pow(1754386.0f, 2.0f);
    angular.z = pow(2105263.25f, 2.0f);
    SetVector(mie, angular.x, angular.y, angular.z, 0);
    ScaleIn(mie, 0.67f, broadcast);
    ScaleTo(weighted, mie, factor, broadcast);
    ScaleTo(mie, weighted, m40, broadcast);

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
    float minimumFog = m24 * m0c;
    float fog = time * (m0c - minimumFog) + minimumFog;
    m88 = time;
    SetVector(vf0, fogColor.r, fogColor.g, fogColor.b, fog * fog);
    SetVector(v100, 1.0f - m10, m4c, m14 * 0.017453279346227646, m18);
    SetVector(v110, m78, m80, m1c * m1c, 1.0f - m20);

    if (chunkManager)
    {
        Math::Vector4f &dir = weighted;
        Math::Vector4f &side = angular;
        Math::Vector4f &up = broadcast;
        up.x = -chunkManager->sunlightDirection.x;
        up.y = -chunkManager->sunlightDirection.y;
        up.z = -chunkManager->sunlightDirection.z;
        Vector3::Normalized(&dir, &up);
        const Vector3f &z = Vector3f::UnitZ();
        up.x = z.y * dir.z - z.z * dir.y;
        up.y = dir.x * z.z - z.x * dir.z;
        up.z = dir.y * z.x - z.y * dir.x;
        Vector3::Normalized(&side, &up);

        SetXYZ(cross, side.z * dir.y - side.y * dir.z, side.x * dir.z - dir.x * side.z,
               dir.x * side.y - side.x * dir.y);
        Vector3::Normalized(&up, &cross);
        Math::Matrix4x4f rotation;
        Math::Matrix4x4f::FromAxisAngle(&rotation, &dir.x, m7c);
        Quaternion &orientation = reinterpret_cast<Quaternion &>(result);
        orientation.FromAxisAngle(&dir.x, -m7c);
        Math::Vector4f &normalDir = normal;
        Math::Vector4f &rotatedSide = cross;
        Vector3::Normalized(&normalDir, &dir);
        Vector3::Normalized(&rotatedSide, Quaternion::RotateVector(&rotated, &orientation, &side));
        SetXYZ(rotated, rotatedSide.z * normalDir.y - rotatedSide.y * normalDir.z,
               rotatedSide.x * normalDir.z - normalDir.x * rotatedSide.z,
               normalDir.x * rotatedSide.y - rotatedSide.x * normalDir.y);

        const Math::Vector4f *sunUp = Vector3::Normalized(&normalDir, &rotated);
        Math::Point4f &sunDirection = v160;
        memcpy(&sunDirection, sunUp, sizeof(float) * 3);
        sunDirection.w = 1.0f;

        const float inverseScale = 1.0f / m74;
        SetXYZ(rotated, inverseScale, inverseScale, inverseScale);
        side.v = _mm_mul_ps(side.v, rotated.v);
        SetXYZ(rotated, inverseScale, inverseScale, inverseScale);
        up.v = _mm_mul_ps(up.v, rotated.v);
        SetXYZ(rotated, inverseScale, inverseScale, inverseScale);
        dir.v = _mm_mul_ps(dir.v, rotated.v);
        const float m[16] = {side.x, side.y, side.z, 0.5f, up.x, up.y, up.z, 0.5f, dir.x, dir.y, dir.z, 0, 0, 0, 0, 1};
        Math::Matrix4x4f matrix;
        skyMatrix = (matrix = m);
        skyMatrix = *Math::Matrix4x4f::Multiply(&matrix, &skyMatrix, &rotation);
        dirty = 0;
    }
    else
    {
        SetVector(v110, 0.0f, 0.0f, 0.0f, 0.0f);
        skyMatrix = *Math::Matrix4x4f::GetIdentity();
        Math::Point4f &sunDirection = v160;
        SetVector(sunDirection, 0.0f, 1.0f, 0.0f, 0.0f);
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

    skyMatrix = *Math::Matrix4x4f::GetIdentity();
    Math::Vector4f up(0.0f, 1.0f, 0.0f);
    Math::Point4f &sunUp = v160;
    memcpy(&sunUp, &up, sizeof(float) * 3);
    sunUp.w = 1.0f;
    m74 = 10.0f;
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
