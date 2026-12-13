#include "PCH/CorePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include <dao_x87.h>
#include <xmmintrin.h>

// FUNCTION: 0x00451990 Vector3::Magnitude
template float Vector3::Magnitude(const Math::Vector4f &);

// Scale only xyz. The explicit destinations and aligned return values share
// the same out-of-line body in the executable.
template <class V> V *Vector3::Scale3(V *out, const V *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}

template Vector3 *Vector3::Scale3(Vector3 *, const Vector3 *, float);
template Math::Vector4f *Vector3::Scale3(Math::Vector4f *, const Math::Vector4f *, float);

Math::Vector4f __cdecl Vector3::Scale3(const Math::Vector4f &v, float s)
{
    return Math::Vector4f(v.x * s, v.y * s, v.z * s);
}

Math::Vector4f __cdecl Vector3::Scale3(const Vector3f &v, float s)
{
    return Math::Vector4f(v.x * s, v.y * s, v.z * s);
}

// FUNCTION: 0x004EADB0
float Vector3::LengthSquared2D(const Math::Vector4f *vec)
{
    const Vector3f t(vec->x, vec->y, 0.0f);
    return t.Dot(t);
}

// FUNCTION: 0x004EADF0
float __cdecl Math::Vector4f::DistanceSquaredXY(const Vector4f *a, const Vector4f *b)
{
    Vector4f d;
    d.v = _mm_sub_ps(a->v, b->v);
    d.z = 0.0f;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

// The three destinations share the same xyz writes. ApplyRootMotion reuses its aligned rotation temporary.
template <class V> V *Vector3::FromAngle(V *out, float angle)
{
    float c;
    float t = -angle * 0.017453279346227646;
    DAO_SinCos(t, &angle, &c);
    out->x = angle;
    out->y = c;
    out->z = 0.0f;
    return out;
}

// FUNCTION: 0x004EAE30 Vector3::FromAngle
template Math::Vector4f *Vector3::FromAngle(Math::Vector4f *, float);
template Vector3 *Vector3::FromAngle(Vector3 *, float);
template Quaternion *Vector3::FromAngle(Quaternion *, float);
