#pragma once
// Vector3f: a 16-aligned 3-vector, 16 bytes. Its default constructor zeroes x,
// y and z. The name is INFERRED: nothing in the exe names the type
// (dev/2026-11-23-math-types.md).
// - Its constructor is out of line at 0x00451950 (fldz into x, y, z; nothing to
// the fourth float). All 11 references
//   pass it to the vector constructor iterator with element size 0x10. Callers:
//   GraphicsStructures::Array<Vector3f>:: operator= 0x00A59E50 and SetCapacity
//   0x0053F150, FixedArray<Vector3f> 0x0074BF00, CCTrigger,
//   GeodesicSphere and others.
// - Members built (0, 0, 0) inline are not evidence of this type: Vector4f(0,
// 0, 0) gives the same bytes.
// - The plain Vector3 is a separate 12-byte type (Math/Vector3.h).
// - Math::VectorXYZ4f (Math/VectorXYZ4f.h) has the same copy constructor (x, y, z through x87) and assignment
//   (bare movaps) but a trivial default constructor; with a trivial one here, 92 functions in 51 units differ
//   (constructors and locals that the exe zeroes).

#include <xmmintrin.h>
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <math.h>

namespace Math
{
class VectorUA4f;
}

struct __declspec(align(16)) Vector3f
{
    union {
        struct
        {
            Vector3 xyz;
        };
        struct
        {
            float x, y, z;
        };
        struct
        {
            // GetVector callers pass the aligned slot directly to CreateVisual and SetVector.
            Math::Vector4f xyzw;
        };
        __m128 simd;
    };

    Vector3f()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    } // 0x00451950 out of line
    // Gff4::BlockRef::GetListElementVector3 supplies all three coordinates.
    enum Initialization
    {
        Uninitialized
    };
    explicit Vector3f(Initialization)
    {
    }
    Vector3f(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    Vector3f(__m128 a) : simd(a)
    {
    }
    Vector3f &operator=(const Vector3f &o)
    {
        simd = o.simd;
        return *this;
    }
    Vector3f operator+(const Vector3f &o) const
    {
        return Vector3f(_mm_add_ps(simd, o.simd));
    }
    Vector3f operator-(const Vector3f &o) const
    {
        return Vector3f(_mm_sub_ps(simd, o.simd));
    }
    Vector3f operator*(const float &s) const
    {
        return Vector3f(x * s, y * s, z * s);
    }
    friend Vector3f operator*(const float &factor, const Vector3f &v)
    {
        const float scale = factor;
        return v * scale;
    }
    Vector3f operator-() const
    {
        return Vector3f(-x, -y, -z);
    }
    Vector3f Cross(const Vector3f &o) const
    {
        return Vector3f(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x);
    }
    float Dot(const Vector3f &o) const
    {
        return x * o.x + y * o.y + z * o.z;
    }

    // 16-aligned guarded statics, copied with movaps by the XMLToGff4Converter
    // joint readers: Zero 0x00465770 (static 0x00C1EF40, guard 0x00C1EF50),
    // UnitX 0x00451960 (0x00C1E870, guard 0x00C1E880), UnitZ (0x00C1EED0).
    // Their out-of-line copies are called where the compiler did not inline them.
    static const Vector3f &Zero()
    {
        static Vector3f s_vector;
        return s_vector;
    }
    static const Vector3f &UnitX()
    {
        static Vector3f s_vector(1.0f, 0.0f, 0.0f);
        return s_vector;
    }
    static const Vector3f &UnitZ()
    {
        static Vector3f s_vector(0.0f, 0.0f, 1.0f);
        return s_vector;
    }
    // From a Vector3: ObjectNode's constructor builds its 16-aligned
    // unk120/unk130 from Vector3f::Zero()'s static.
    Vector3f(const Vector3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    Vector3f(const Vector3f &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }

    // x, y and z of a homogeneous 4-vector divided by its w; returns this. Both calls run it on an Array<Vector3f>
    // element (ReadSpawnVolumeMeshData 0x0058FAA3, ObjectNodeEmitterBlueprint::FinishLoading 0x0056220A, through
    // the 16-byte element accessor 0x005728B0).
    Vector3f *FromVector4Homogeneous(const Math::VectorUA4f *v); // 0x004D45A0
};

// GOG stores XYZ at 0x00C30260, with the initialization guard at +0x10.
// The sprite and age map code load the full 16-byte vector.
inline Vector3f *Vector3::UnitY()
{
    static Vector3f s_vector(0.0f, 1.0f, 0.0f);
    return &s_vector;
}

inline Vector3f Vector3::Normalized(const Vector3f &v)
{
    const float lenSq = v.x * v.x + v.y * v.y + v.z * v.z;
    if (lenSq <= 0.000001f)
    {
        const Vector3f &axis = Vector3f::UnitX();
        return Vector3f(axis.x, axis.y, axis.z);
    }
    const float inverseLength = 1.0f / sqrtf(lenSq);
    return Vector3f(v.x * inverseLength, v.y * inverseLength, v.z * inverseLength);
}

// The GOG out-of-line body reads just xyz, even when passed a homogeneous vector.
template <class V> float Vector3::Magnitude(const V &v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
