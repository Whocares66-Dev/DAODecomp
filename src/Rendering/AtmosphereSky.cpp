#include "AtmosphereSky.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"

// FUNCTION: 0x0055C910
void AtmosphereSky::SetDefaults(int preset)
{
    m30 = 1.0f;
    m2c = 1.0f;
    m28 = 1.0f;
    m34 = 2.0f;
    m38 = 1.0f;
    m3c = 1.0f;
    m40 = 1.0f;
    m44 = 1.0f;
    m48 = 1.0f;
    m4c = 1.0f;
    m50 = -0.5f;
    m70 = 1.0f;
    m6c = 1.0f;
    m68 = 1.0f;
    m54 = 1.0f;
    m58 = 0.2f;
    m5c = -120.0f;
    m60 = 2.0f;
    m64 = 2.0f;
    m08 = 1.0f;
    m04 = 1.0f;
    m00 = 1.0f;
    m1c = 0.0f;
    m0c = 0.0f;
    m14 = 0.0f;
    m10 = 1.0f;
    m20 = 1.0f;
    m18 = 1.0f;
    m24 = 0.2f;

    const __m128 *id = static_cast<const __m128 *>(Math::Matrix4x4f::GetIdentity());
    Math::Vector4f up;
    _mm_store_ps(reinterpret_cast<float *>(&v120), _mm_load_ps(reinterpret_cast<const float *>(&id[0])));
    up.x = 0.0f;
    up.y = 1.0f;
    _mm_store_ps(reinterpret_cast<float *>(&v130), _mm_load_ps(reinterpret_cast<const float *>(&id[1])));
    up.z = 0.0f;
    _mm_store_ps(reinterpret_cast<float *>(&v140), _mm_load_ps(reinterpret_cast<const float *>(&id[2])));
    _mm_store_ps(reinterpret_cast<float *>(&v150), _mm_load_ps(reinterpret_cast<const float *>(&id[3])));
    memcpy(&v160, &up, sizeof(float) * 3);
    v160.w = 1.0f;
    static_cast<volatile float &>(m74) = 10.0f;
    m78 = 0.0f;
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

#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Quaternion.h"
#include <math.h>
#include <intrin.h>

template <class T> static __forceinline void SetVector(T &out, float x, float y, float z, float w)
{
    out.x = x;
    out.y = y;
    out.z = z;
    out.w = w;
}

static __forceinline void CopyRows(Math::Matrix4x4f &out, const Math::Matrix4x4f &in)
{
    out.row[0] = in.row[0];
    out.row[1] = in.row[1];
    out.row[2] = in.row[2];
    out.row[3] = in.row[3];
}

static __forceinline void scaleAxis(Math::Vector4f &axis, float scale, Math::Vector4f &factors)
{
    factors.x = scale;
    factors.y = scale;
    factors.z = scale;
    *(__m128 *)&axis = _mm_mul_ps(*(__m128 *)&axis, *(__m128 *)&factors);
}

static __forceinline void scaleIn(Math::Vector4f &a, float s, Math::Vector4f &b)
{
    SetVector(b, s, s, s, 1);
    *(__m128 *)&a = _mm_mul_ps(*(__m128 *)&a, *(__m128 *)&b);
}

static __forceinline void scaleTo(Math::Vector4f &out, const Math::Vector4f &a, float s, Math::Vector4f &b)
{
    SetVector(out, a.x, a.y, a.z, a.w);
    scaleIn(out, s, b);
}

static __forceinline void scaleToAngular(Math::Vector4f &out, const Math::Vector4f &a, float s, Math::Vector4f &b)
{
    SetVector(out, a.x, a.y, a.z, a.w);
    __m128 lhs = _mm_load_ps(&out.x);
    SetVector(b, s, s, s, 1);
    *(__m128 *)&out = _mm_mul_ps(*(__m128 *)&b, lhs);
}

static __forceinline void copy4(AtmosphereVec4 &a, const Math::Vector4f *b)
{
    if ((const void *)&a != b)
    {
        ((int *)&a)[0] = ((const int *)b)[0];
        ((int *)&a)[1] = ((const int *)b)[1];
        ((int *)&a)[2] = ((const int *)b)[2];
        ((int *)&a)[3] = ((const int *)b)[3];
    }
}

// From src/Rendering/0x0055BFA0_AtmosphereSky_Recompute.cpp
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
    scaleIn(ray, rayScale, broadcast);
    float pi3 = (float)pow(3.1415927410125732, 3.0);
    float concentration = (float)((m38 * 6.544000148773193 - 6.510000228881836) * 9.99999983775159e-18);
    float factor = (float)(concentration * 0.4339999854564667 * 4.0 * pi3);

    Vector3 &waves = (Vector3 &)angular;
    waves.x = pow(1538461.5f, 2.0f);
    waves.y = pow(1754386.0f, 2.0f);
    waves.z = pow(2105263.25f, 2.0f);
    Math::Vector4f &wavelengths = mie;
    SetVector(wavelengths, waves.x, waves.y, waves.z, 0);
    scaleIn(wavelengths, 0.67f, broadcast);
    scaleTo(scaled, wavelengths, factor, broadcast);
    scaleTo(mie, scaled, m40, broadcast);

    SetVector(v90, m50 * m50 + 1.0, m50 + m50, m3c, m48);
    scaleToAngular(angular, ray, 3.0f, broadcast);
    copy4(vc0, Math::Vector4f::DivideXYZ((Math::Vector4f *)&result, (Math::Vector4f *)&angular, 50.26548385620117f));
    vc0.w = m30 * m34;
    scaleToAngular(angular, mie, 1.0f - m50 * m50, broadcast);
    copy4(vb0, Math::Vector4f::DivideXYZ((Math::Vector4f *)&result, (Math::Vector4f *)&angular, 12.566370964050293f));
    vb0.w = m2c * m34;
    copy4(va0,
          Math::Vector4f::AddHomogeneous((Math::Vector4f *)&result, (Math::Vector4f *)&ray, (Math::Vector4f *)&mie));
    va0.w = m28 * m34;

    SetVector(vd0, m54, m58, m5c, m60);
    SetVector(ve0, m68, m6c, m70, m64);
    float low = m24 * m0c;
    float f = time * (m0c - low) + low;
    m88 = time;
    SetVector(vf0, m00, m04, m08, f * f);
    SetVector(v100, 1.0f - m10, m4c, (float)(m14 * 0.017453279346227646), m18);
    SetVector(v110, m78, m80, m1c * m1c, 1.0f - m20);

    if (owner)
    {
        Vector3 &dir = (Vector3 &)scaled;
        Vector3 &side = (Vector3 &)angular;
        Vector3 &up = (Vector3 &)broadcast;
        Vector3 &directionInput = up;
        directionInput.x = -owner->sunlightDirection.x;
        directionInput.y = -owner->sunlightDirection.y;
        directionInput.z = -owner->sunlightDirection.z;
        Vector3::Normalized(&dir, &directionInput);
        Vector3 *z = (Vector3 *)&Vector3f::UnitZ();
        directionInput.x = z->y * dir.z - z->z * dir.y;
        directionInput.y = dir.x * z->z - z->x * dir.z;
        directionInput.z = dir.y * z->x - z->y * dir.x;
        Vector3::Normalized(&side, &directionInput);

        Vector3 &cross3 = (Vector3 &)cross;
        cross3.x = side.z * dir.y - side.y * dir.z;
        cross3.y = side.x * dir.z - dir.x * side.z;
        cross3.z = dir.x * side.y - side.x * dir.y;
        Vector3::Normalized(&up, &cross3);
        struct
        {
            Math::Matrix4x4f rotation, product;
        } matrices;
        Math::Matrix4x4f &rotation = (Math::Matrix4x4f &)matrices.rotation;
        Math::Matrix4x4f::FromAxisAngle(rotation.v, &dir.x, m7c);
        Quaternion &orientation = (Quaternion &)result;
        orientation.FromAxisAngle(&dir.x, -m7c);
        Vector3 &normalDir = (Vector3 &)normal;
        Vector3 &rotatedSide = cross3;
        Vector3 &perpendicular = (Vector3 &)rotated;
        Vector3::Normalized(&normalDir, &dir);
        Vector3::Normalized(&rotatedSide, Quaternion::RotateVector(&perpendicular, &orientation, &side));
        perpendicular.x = rotatedSide.z * normalDir.y - rotatedSide.y * normalDir.z;
        perpendicular.y = rotatedSide.x * normalDir.z - normalDir.x * rotatedSide.z;
        perpendicular.z = normalDir.x * rotatedSide.y - rotatedSide.x * normalDir.y;

        const Vector3 *normal = Vector3::Normalized(&normalDir, &perpendicular);
        const unsigned *xyz = (const unsigned *)normal;
        *(unsigned *)&v160.x = xyz[0];
        *(unsigned *)&v160.y = xyz[1];
        *(volatile unsigned *)&v160.z = xyz[2];
        v160.w = 1.0f;

        float inverseScale = 1.0f / (volatile float &)m74;
        scaleAxis(angular, inverseScale, rotated);
        scaleAxis(broadcast, inverseScale, rotated);
        scaleAxis(weighted, inverseScale, rotated);
        struct
        {
            float xx, xy, xz, xw, yx, yy, yz, yw, zx, zy, zz, zw, wx, wy, wz, ww;
        } m = {side.x, side.y, side.z, 0.5f, up.x, up.y, up.z, 0.5f, dir.x, dir.y, dir.z, 0, 0, 0, 0, 1};
        Math::Matrix4x4f &matrix = (Math::Matrix4x4f &)matrices.product;
        Math::Matrix4x4f &base = (matrix = (float *)&m);
        Math::Matrix4x4f &output = *(Math::Matrix4x4f *)(&v120);
        CopyRows(output, base);
        CopyRows(output, *Math::Matrix4x4f::Multiply(&matrix, &output, &rotation));
        dirty = 0;
    }
    else
    {
        SetVector(v110, 0.0f, 0.0f, 0.0f, 0.0f);
        __m128 *id = (__m128 *)Math::Matrix4x4f::GetIdentity();
        _mm_store_ps((float *)&v120, _mm_load_ps((float *)(id + 0)));
        _mm_store_ps((float *)&v130, _mm_load_ps((float *)(id + 1)));
        _mm_store_ps((float *)&v140, _mm_load_ps((float *)(id + 2)));
        _mm_store_ps((float *)&v150, _mm_load_ps((float *)(id + 3)));
        v160.x = 0;
        v160.y = 1;
        v160.z = 0;
        v160.w = 0;
        _WriteBarrier();
        dirty = 0;
    }
}
