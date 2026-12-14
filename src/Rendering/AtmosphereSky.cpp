#include "AtmosphereSky.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "Math/MathPi.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Quaternion.h"
#include <math.h>
#include <new>
#include <string.h>

static inline void SetVector(Math::Vector4f &out, float x, float y, float z, float w)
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
    SetVector(b, s, s, s, 1);
    out.v = _mm_mul_ps(b.v, out.v);
}

static inline void CopyVector(Math::Vector4f &out, const Math::Vector4f *source)
{
    out = *source;
}

template <class V> static inline void CrossXYZ(Math::Vector4f &out, const V &dir, const Math::Vector4f &side)
{
    SetXYZ(out, side.z * dir.y - side.y * dir.z, side.x * dir.z - dir.x * side.z, dir.x * side.y - side.x * dir.y);
}

static inline void SetSunDirection(Math::Point4f &out, const Math::Vector4f &direction)
{
    memcpy(&out, &direction, sizeof(float) * 3);
    out.w = 1.0f;
}

// FUNCTION: 0x0055BFA0
void AtmosphereSky::Recompute(EC::ChunkManager *volatile layout, float fogBlend, float airIndex, float molecularDensity,
                              float scatteringParameter)
{
    EC::ChunkManager *chunkManager;
    Math::Vector4f broadcast;
    Math::Vector4f angular;
    Math::Vector4f weighted, mie;
    Math::Vector4f rotated, ray;
    Math::Vector4f cross, normalDir;
    Math::Vector4f result;
    if (dirty)
    {
        chunkManager = layout;
    }
    else
    {
        chunkManager = layout;
        if (fabs(fogBlend - lastFogBlend) < 0.001f)
            return;
    }
    float rayScale = rayleighMultiplier;
    SetVector(ray, 6.95e-6f, 1.18e-5f, 2.44e-5f, 0);
    ScaleIn(ray, rayScale, broadcast);
    const double pi = Math::PI;
    const float piCubed = pow(pi, 3.0);
    const double densitySlope = 6.544f;
    const double densityOffset = 6.51f;
    const float concentration = (turbidity * densitySlope - densityOffset) * 1.0e-17f;
    const double mieCoefficient = 0.434f;
    const float factor = concentration * mieCoefficient * 4.0 * piCubed;

    angular.x = pow(1538461.5f, 2.0f);
    angular.y = pow(1754386.0f, 2.0f);
    angular.z = pow(2105263.25f, 2.0f);
    SetVector(mie, angular.x, angular.y, angular.z, 0);
    ScaleIn(mie, 0.67f, broadcast);
    ScaleTo(weighted, mie, factor, broadcast);
    ScaleTo(mie, weighted, mieMultiplier, broadcast);

    SetVector(phaseParameters, phaseEccentricity * phaseEccentricity + 1.0, phaseEccentricity + phaseEccentricity,
              earthReflectance, distanceMultiplier);
    ScaleToAngular(angular, ray, 3.0f, broadcast);
    CopyVector(rayleighAngular, Math::Vector4f::DivideXYZ(&result, &angular, 16.0f * Math::PI));
    rayleighAngular.w = sunColor.b * sunIntensity;
    ScaleToAngular(angular, mie, 1.0f - phaseEccentricity * phaseEccentricity, broadcast);
    CopyVector(mieAngular, Math::Vector4f::DivideXYZ(&result, &angular, 4.0f * Math::PI));
    mieAngular.w = sunColor.g * sunIntensity;
    CopyVector(extinction, Math::Vector4f::AddHomogeneous(&result, &ray, &mie));
    extinction.w = sunColor.r * sunIntensity;

    SetVector(cloudShape, cloudDensity, cloudSharpness, cloudDepth, cloudRangeMultiplier1);
    SetVector(cloudColorRange, cloudColor.r, cloudColor.g, cloudColor.b, cloudRangeMultiplier2);
    float minimumFog = fogTacticalMultiplier * fogIntensity;
    float fog = fogBlend * (fogIntensity - minimumFog) + minimumFog;
    lastFogBlend = fogBlend;
    SetVector(fogColorDensity, fogColor.r, fogColor.g, fogColor.b, fog * fog);
    const double radiansPerDegree = 0.01745328f;
    SetVector(v100, 1.0f - fogCap, atmosphereAlpha, fogZenith * radiansPerDegree, m18);
    SetVector(v110, moonAlpha, moonCloudAlpha, fogWaterIntensity * fogWaterIntensity, 1.0f - fogWaterCap);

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
        CrossXYZ(up, z, dir);
        Vector3::Normalized(&side, &up);

        CrossXYZ(cross, dir, side);
        Vector3::Normalized(&up, &cross);
        Math::Matrix4x4f rotation;
        Math::Matrix4x4f::FromAxisAngle(&rotation, &dir.x, moonRotation);
        // The moon rotation reuses the aligned storage of the last scattering result.
        Quaternion *orientation = new (&result) Quaternion;
        orientation->FromAxisAngle(&dir.x, -moonRotation);
        Vector3::Normalized(&normalDir, &dir);
        Vector3::Normalized(&cross, Quaternion::RotateVector(&rotated, orientation, &side));
        CrossXYZ(rotated, normalDir, cross);

        SetSunDirection(v160, *Vector3::Normalized(&normalDir, &rotated));

        const float inverseScale = 1.0f / moonScale;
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
    }
    else
    {
        SetVector(v110, 0.0f, 0.0f, 0.0f, 0.0f);
        skyMatrix = *Math::Matrix4x4f::GetIdentity();
        SetVector(v160, 0.0f, 1.0f, 0.0f, 0.0f);
    }
    dirty = 0;
}

// FUNCTION: 0x0055C910
void AtmosphereSky::SetDefaults(int preset)
{
    sunColor.b = 1.0f;
    sunColor.g = 1.0f;
    sunColor.r = 1.0f;
    sunIntensity = 2.0f;
    turbidity = 1.0f;
    earthReflectance = 1.0f;
    mieMultiplier = 1.0f;
    rayleighMultiplier = 1.0f;
    distanceMultiplier = 1.0f;
    atmosphereAlpha = 1.0f;
    phaseEccentricity = -0.5f;
    cloudColor.b = 1.0f;
    cloudColor.g = 1.0f;
    cloudColor.r = 1.0f;
    cloudDensity = 1.0f;
    cloudSharpness = 0.2f;
    cloudDepth = -120.0f;
    cloudRangeMultiplier1 = 2.0f;
    cloudRangeMultiplier2 = 2.0f;
    fogColor.b = 1.0f;
    fogColor.g = 1.0f;
    fogColor.r = 1.0f;
    fogWaterIntensity = 0.0f;
    fogIntensity = 0.0f;
    fogZenith = 0.0f;
    fogCap = 1.0f;
    fogWaterCap = 1.0f;
    m18 = 1.0f;
    fogTacticalMultiplier = 0.2f;

    skyMatrix = *Math::Matrix4x4f::GetIdentity();
    SetSunDirection(v160, Math::Vector4f(0.0f, 1.0f, 0.0f));
    moonScale = 10.0f;
    moonAlpha = 0.0f;
    moonCloudAlpha = 0.0f;
    moonRotation = 0.0f;

    switch (preset)
    {
    case 3:
        sunIntensity = 7.0f;
        mieMultiplier = 20.0f;
        break;
    case 1:
        sunIntensity = 1.0f;
        break;
    case 0:
        atmosphereAlpha = 0.0f;
        break;
    case 2:
        sunIntensity = 7.0f;
        earthReflectance = 2.0f;
        break;
    default:
        sunIntensity = 2.0f;
        break;
    }

    lastFogBlend = 0.0f;
    dirty = 1;
    Recompute(0, 0.0f, 1.0003f, 2.545e+25f, 0.0035f);
    dirty = 1;
}
