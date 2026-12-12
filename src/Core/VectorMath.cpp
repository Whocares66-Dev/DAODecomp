// The original translation unit of the object 0x004D4580..0x004D4DD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/MathPi.h"
#include "Endian.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <string.h>
#include <dao_x87.h>
#include <math.h>
#include <ostream>
#include <xmmintrin.h>
#include "WideStringStream.h"

// FUNCTION: 0x004D4580
float *Math::Vector4f::CopyXYZ(const void *src)
{
    const float *s = static_cast<const float *>(src);
    x = s[0];
    y = s[1];
    z = s[2];
    return &x;
}

// FUNCTION: 0x004D45A0
Vector3f *Vector3f::FromVector4Homogeneous(const Math::VectorUA4f *v)
{
    Math::VectorUA4f local(v);
    local.DivideByW();
    x = local.x;
    y = local.y;
    z = local.z;
    return this;
}

// FUNCTION: 0x004D45E0
void __fastcall Endian::SwapVector3(void *value)
{
    SwapDWordArray(value, 3);
}

// Gff4 stores both vector kinds in 16-byte slots. The three-component
// swap advances past the fourth word without changing it.
// FUNCTION: 0x004D45F0
void Endian::SwapVector3Array(void *p, int count)
{
    if (count > 0)
    {
        Math::VectorUA4f *values = static_cast<Math::VectorUA4f *>(p);
        do
        {
            SwapVector3(values);
            ++values;
        } while (--count != 0);
    }
}

// FUNCTION: 0x004D4620
void Endian::SwapVector4Array(void *p, int count)
{
    if (count > 0)
    {
        Math::VectorUA4f *values = static_cast<Math::VectorUA4f *>(p);
        do
        {
            SwapVector4(values);
            ++values;
        } while (--count != 0);
    }
}

// FUNCTION: 0x004D4650
Math::Vector4f *Math::Vector4f::NormalizeW()
{
    float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float r = 1.0f / s;
    const Vector4f scale(r, r, r, r);
    v = _mm_mul_ps(v, scale.v);
    return this;
}

// FUNCTION: 0x004D46C0
Math::Vector4f *__cdecl Math::Vector4f::AddHomogeneous(Vector4f *out, const Vector4f *a, const Vector4f *b)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
    Vector4f other(b->x, b->y, b->z, b->w);
    out->NormalizeW();
    other.NormalizeW();
    const float maxW = out->w > other.w ? out->w : other.w;
    out->v = _mm_add_ps(out->v, other.v);
    out->w = maxW;
    return out;
}

// FUNCTION: 0x004D4750
Math::Vector4f *__cdecl Math::Vector4f::SubHomogeneous(Vector4f *out, const Vector4f *a, const Vector4f *b)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
    Vector4f other(b->x, b->y, b->z, b->w);
    out->NormalizeW();
    other.NormalizeW();
    const float maxW = out->w > other.w ? out->w : other.w;
    out->v = _mm_sub_ps(out->v, other.v);
    out->w = maxW;
    return out;
}

// FUNCTION: 0x004D47E0
Math::Vector4f *Vector3::DivideScalar(Math::Vector4f *out, const Math::Vector4f *v, float s)
{
    s = 1.0f / s;
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}

// FUNCTION: 0x004D4820
Math::Vector4f *__cdecl Math::Vector4f::DivideXYZ(Vector4f *out, const Vector4f *v, float s)
{
    float r = 1.0f / s;
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
    const Vector4f scale(r, r, r, 1.0f);
    out->v = _mm_mul_ps(out->v, scale.v);
    return out;
}

// FUNCTION: 0x004D4880
int __cdecl Math::VectorUA4f::EqualsHomogeneous(void *a, void *b)
{
    const VectorUA4f *va = static_cast<const VectorUA4f *>(a);
    const VectorUA4f *vb = static_cast<const VectorUA4f *>(b);
    Vector4f v0(va->x, va->y, va->z, va->w);
    Vector4f v1(vb->x, vb->y, vb->z, vb->w);
    v0.NormalizeW();
    v1.NormalizeW();
    if (v0.x == v1.x && v0.y == v1.y && v0.z == v1.z && v0.w == v1.w)
    {
        return 1;
    }
    return 0;
}

// FUNCTION: 0x004D4930
bool __cdecl Math::VectorUA4f::NotEqualsHomogeneous(void *a, void *b)
{
    return !static_cast<unsigned char>(EqualsHomogeneous(a, b));
}

// FUNCTION: 0x004D4950
float __cdecl Math::Vector4f::Dot4(const Vector4f &a, const Vector4f &b)
{
    Vector4f product;
    product.v = _mm_mul_ps(a.v, b.v);
    return product.x + product.y + product.z + product.w;
}

// FUNCTION: 0x004D4990
Math::Vector4f *Vector3::FromSpherical(Math::Vector4f *out, float r, float a, float b)
{
    float cosA;
    float sinA;
    float sinB;
    float cosB;
    DAO_SinCos(a, &sinA, &cosA);
    DAO_SinCos(b, &sinB, &cosB);
    const Vector3f inclination(sinB, sinB, cosB);
    out->x = cosA * r * inclination.x;
    out->y = sinA * r * inclination.y;
    out->z = r * inclination.z;
    return out;
}

// FUNCTION: 0x004D4A10
Math::Vector4f *Vector3::FromSphericalVector(Math::Vector4f *out, const Math::Vector4f *v)
{
    FromSpherical(out, v->x, v->y, v->z);
    return out;
}

// FUNCTION: 0x004D4A40
Vector3f __cdecl Vector3::ToSpherical(const Math::Vector4f *v)
{
    volatile float arg;
    float x = v->x;
    float y = v->y;
    float z = v->z;
    Vector3f out(0.0f, 0.0f, 0.0f);

    out.x = sqrtf(x * x + y * y + z * z);
    out.y = atan2f(y, x);
    out.z = 0.0f;
    if (out.x > 0.0f)
    {
        // Keep the original float rounding before comparing in double precision.
        arg = z / out.x;
        double c = arg;
        float lo = -1.0 > c ? -1.0f : static_cast<float>(c);
        if (1.0 < lo)
        {
            arg = 1.0f;
            volatile float angle = static_cast<float>(acos(static_cast<double>(arg)));
            out.z = angle;
            return out;
        }
        if (-1.0 > c)
        {
            arg = -1.0f;
            volatile float angle = static_cast<float>(acos(static_cast<double>(arg)));
            out.z = angle;
            return out;
        }
        volatile float angle = static_cast<float>(acos(c));
        out.z = angle;
    }
    return out;
}

// FUNCTION: 0x004D4B80
float __cdecl Vector3::AngleBetweenUnit(void *a, void *b)
{
    const Vector3 *va = static_cast<const Vector3 *>(a);
    const Vector3 *vb = static_cast<const Vector3 *>(b);
    float dot = va->y * vb->y + va->x * vb->x + va->z * vb->z;
    float ad = fabsf(dot);
    if (ad >= 1.0f)
    {
        return dot < 0.0f ? Math::PI : 0.0f;
    }
    return static_cast<float>(acos(static_cast<double>(dot)));
}

// FUNCTION: 0x004D4BF0
float Vector3::AngleBetweenUnitDegrees(void *a, void *b)
{
    return static_cast<float>(AngleBetweenUnit(a, b) * 57.29582595825195);
}

// FUNCTION: 0x004D4C20
template <class V> float __cdecl Vector3::AngleBetweenRadians(const V *a, const V *b)
{
    __declspec(align(16)) Vector3 va(a->x, a->y, 0.0f);
    __declspec(align(16)) Vector3 vb(b->x, b->y, 0.0f);
    __declspec(align(16)) Vector3 normalizedB;
    // The second normalization reuses vb after its components have been read.
    Vector3 *unitB = Normalized(&normalizedB, &vb);
    return AngleBetweenUnit(Normalized(&vb, &va), unitB);
}

template float __cdecl Vector3::AngleBetweenRadians(const Vector3 *, const Vector3 *);
template float __cdecl Vector3::AngleBetweenRadians(const Math::Vector4f *, const Math::Vector4f *);

// FUNCTION: 0x004D4C90
template <class V> float Vector3::AngleBetween(const V *a, const V *b)
{
    float r = AngleBetweenRadians(a, b);
    return static_cast<float>(r * 57.29582595825195);
}

template float Vector3::AngleBetween(const Vector3 *, const Vector3 *);
template float Vector3::AngleBetween(const Math::Vector4f *, const Math::Vector4f *);

// FUNCTION: 0x004D4CC0
float Vector3::SignedAngleBetweenRadians(void *a, void *b)
{
    float result = AngleBetweenUnit(a, b);
    const Vector3 *pa = static_cast<const Vector3 *>(a);
    const Vector3 *pb = static_cast<const Vector3 *>(b);
    float r = (pb->y * pa->x - pa->y * pb->x < 0.0) ? -result : result;
    return r;
}

// FUNCTION: 0x004D4D10
float Vector3::SignedAngleBetween(void *a, void *b)
{
    float r = SignedAngleBetweenRadians(a, b);
    return r * 57.29582595825195;
}

// FUNCTION: 0x004D4D40
WideStringStream &__cdecl operator<<(WideStringStream &stream, const Vector3 &vec)
{
    stream.stream << L"[";
    stream.stream << vec.x << L" ";
    stream.stream << vec.y << L" ";
    stream.stream << vec.z;
    stream.stream << L"]";
    return stream;
}

// Folded with 0x00933D70 in DAOrigins.exe (unaligned 4-dword copy constructor).
Math::VectorUA4f::VectorUA4f(const VectorUA4f &o)
{
    memcpy(this, &o, sizeof(*this));
}

// Folded with 0x00933D70 in DAOrigins.exe (element assignment in MeshLightmapRecord,
// HeadPreset::MaterialVector, ClothAttachment).
Math::VectorUA4f &Math::VectorUA4f::operator=(const VectorUA4f &o)
{
    memcpy(this, &o, sizeof(*this));
    return *this;
}

// FUNCTION: 0x00933D70
Math::VectorUA4f::VectorUA4f(const void *src)
{
    memcpy(this, src, sizeof(*this));
}
