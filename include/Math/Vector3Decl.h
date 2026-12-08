#pragma once
// Vector3: the engine's plain 3-vector, 12 bytes, 4-aligned (the library names
// its members Vector3::, global). Evidence (dev/2026-11-23-math-types.md):
// - Size 12, alignment 4: Vector3::Zero 0x004D4F10's guarded static is
// 0x00C2C028..0x00C2C033 (8 mod 16), with its guard
//   at 0x00C2C034, right after 12 bytes. structs.csv has a Vector3 member at
//   AnimBase +0x1C.
// - No destructor: Zero, UnitX, UnitY and UnitZ register no atexit.
// - The default constructor is empty: over the 157 units reaching this header,
// 239 functions match with it and 229
//   with a zeroing one (which gains none). Zero builds its static (0, 0, 0)
//   explicitly, as UnitX/UnitY/UnitZ do theirs.
// - The float constructor stores x, y, z in order (UnitX/UnitY/UnitZ's
// statics).
// - CopyXYZ 0x004D4580 copies x, y and z with fld/fstp and returns this.
// - The 16-byte, 16-aligned 3-vector of the stride-0x10 arrays
// (Endian::SwapVector3Array 0x004D45F0, the vector
//   constructor iterator callers of 0x00451950) is Vector3f (Math/Vector3f.h),
//   not this type.
// Members are declared here as their users move onto this header; each with its
// address.

struct Vector3f;
namespace Math
{
class Vector4f;
}

struct Vector3
{
    float x, y, z;

    __forceinline Vector3()
    {
    }
    __forceinline Vector3(const Vector3 &o) : x(o.x), y(o.y), z(o.z)
    {
    }
    __forceinline Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_)
    {
    }

    // the 12-byte zero vector (static 0x00C2C028), always called out of line; the
    // 16-byte one (0x00465770, inlined or called) is Vector3f::Zero
    static const Vector3 &Zero(); // 0x004D4F10
    static inline Vector3 *UnitY()
    {
        __declspec(align(16)) static Vector3 s_vector(0.0f, 1.0f, 0.0f);
        return &s_vector;
    } // 0x004EDE20

    static Vector3 *Normalized(Vector3 *__restrict out,
                               const Vector3 *v); // 0x00451A30
    static Vector3 *__cdecl Normalized(Vector3 *out,
                                       const Vector3 &v); // 0x0057BEC0 (rsqrtss, SpriteParticle)
    static Vector3f Normalized(const Vector3f &v);        // 0x00451A30, aligned input and result
    static void __cdecl NormalizedPair(const Vector3 &a, const Vector3 &b, float *outA, float *outB); // 0x0057BDF0
    static Vector3 __cdecl Normalized(const Vector3 &v); // 0x00451A30 (return-by-value ABI)
    static bool Equals(const Vector3 *a,
                       const Vector3 *b); // 0x004D4EB0 (bool: NotEquals 0x004D4EF0 tests al)
    static Vector3 *NormalizedOrXAxis(Vector3 *out,
                                      const Vector3 *in); // 0x004EDE50
    static float ToAngle(const Vector3 &v);               // 0x004EE570
    static float Elevation(const Vector3 *v);             // 0x004EE5A0
    // The same on the x, y, z of a 16-aligned Math::Vector4f in place
    // (CCCreature::UpdateMovement 0x006BB98A/0x006BBACF/0x006BBADD pass &frame.direction).
    static Math::Vector4f *Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v); // 0x00451A30
    static Vector3 *__cdecl ProjectOnto(Vector3 *__restrict out, const Vector3 *a,
                                        const Vector3 *b); // 0x0076EA20
    float *CopyXYZ(const void *src);                              // 0x004D4580
    __forceinline float Dot(const Vector3 &o) const
    {
        return x * o.x + y * o.y + z * o.z;
    } // inline (Length2D)

    // Out-of-line members, each with the signature its own file
    // (src/Core/0x..._Vector3_*.cpp) compiles to:
    static float Magnitude(const Vector3 &v); // 0x00451990
    static Vector3 *Cross(Vector3 *out, const Vector3 *a,
                          const Vector3 *b);                 // 0x00451AF0 (plain ret; returns out in eax)
    void *FromHomogeneous(void *v);                          // 0x004CB4D0
    void *FromVector4Homogeneous(void *v);                   // 0x004D45A0
    static Math::Vector4f *DivideScalar(Math::Vector4f *out, const Math::Vector4f *v, float s);  // 0x004D47E0
    static void *Scale3(void *out, const float *v, float s); // 0x008D8B00
    // The same, return-by-value ABI, its result a 16-aligned vector read with movaps
    // (CCCreature::UpdateTerrainTilt 0x006A7520: the result temporaries share the
    // slots of dead locals, which an explicit out cannot reproduce)
    static Math::Vector4f __cdecl Scale3(const float *v, float s);    // 0x008D8B00
    static Math::Vector4f __cdecl Scale3(const Vector3f &v, float s); // 0x008D8B00
    static float __cdecl Dot3(const float *a, const float *b);        // 0x008D8B60
    static Math::Vector4f *FromSpherical(Math::Vector4f *out, float r, float a, float b); // 0x004D4990
    static Math::Vector4f *FromSphericalVector(Math::Vector4f *out, const Math::Vector4f *v);           // 0x004D4A10
    static Vector3f __cdecl ToSpherical(const Math::Vector4f *v);     // 0x004D4A40
    static float __cdecl AngleBetweenUnit(void *a, void *b);          // 0x004D4B80
    static float AngleBetweenUnitDegrees(void *a, void *b);           // 0x004D4BF0
    static float __cdecl AngleBetweenRadians(const void *a,
                                             const void *b);       // 0x004D4C20
    static float AngleBetween(const Vector3 *a, const Vector3 *b); // 0x004D4C90
    static float SignedAngleBetweenRadians(void *a, void *b);      // 0x004D4CC0
    static float SignedAngleBetween(void *a, void *b);             // 0x004D4D10
    static bool NotEquals(const Vector3 *a, const Vector3 *b);     // 0x004D4EF0
    static float LengthSquared2D(float *vec);                      // 0x004EADB0
    static float *FromAngle(float *out,
                            float angle); // 0x004EAE30 (eax holds out at its ret)
    static Vector3 *RotateAboutAxis(Vector3 *__restrict out, const Vector3 *v, const Vector3 *axis,
                                    float angle);                // 0x0053DFA0
    static float *Lerp(float *out, float *a, float *b, float t); // 0x005B0DB0
    static float Length2D(float *v);                             // 0x00679FB0
    bool IsZeroXYZ() const;                                      // 0x0062EA50
    bool NotEquals3(void *other);                                // 0x00764500


    // The 3-vector API on any 12-byte-or-larger vector object whose first three floats are x, y, z (Math::Vector4f,
    // Vector3f): the exe has one body per function, called with the object's address (Normalized 0x00451A30 is
    // reached with a Vector3, a Vector3f and a Vector4f alike). The conversion is stated once here.
    template <class A, class B> static __forceinline A *Normalized(A *out, const B *v)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(Normalized(reinterpret_cast<Vector3 *>(out), reinterpret_cast<const Vector3 *>(v)));
    }
    template <class A, class B> static __forceinline A *NormalizedOrXAxis(A *out, const B *in)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(
            NormalizedOrXAxis(reinterpret_cast<Vector3 *>(out), reinterpret_cast<const Vector3 *>(in)));
    }
    template <class A, class B, class C> static __forceinline A *Cross(A *out, const B *a, const C *b)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12 && sizeof(C) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(Cross(reinterpret_cast<Vector3 *>(out), reinterpret_cast<const Vector3 *>(a),
                                           reinterpret_cast<const Vector3 *>(b)));
    }
    template <class A, class B, class C> static __forceinline A *ProjectOnto(A *__restrict out, const B *a, const C *b)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12 && sizeof(C) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(ProjectOnto(reinterpret_cast<Vector3 *>(out), reinterpret_cast<const Vector3 *>(a),
                                                 reinterpret_cast<const Vector3 *>(b)));
    }
    template <class A, class B> static __forceinline float AngleBetween(const A *a, const B *b)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12) ? 1 : -1];
        return AngleBetween(reinterpret_cast<const Vector3 *>(a), reinterpret_cast<const Vector3 *>(b));
    }
    template <class A, class B> static __forceinline bool Equals(const A *a, const B *b)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12) ? 1 : -1];
        return Equals(reinterpret_cast<const Vector3 *>(a), reinterpret_cast<const Vector3 *>(b));
    }
    template <class A, class B> static __forceinline bool NotEquals(const A *a, const B *b)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12) ? 1 : -1];
        return NotEquals(reinterpret_cast<const Vector3 *>(a), reinterpret_cast<const Vector3 *>(b));
    }
    template <class A> static __forceinline float Elevation(const A *v)
    {
        typedef char sized[(sizeof(A) >= 12) ? 1 : -1];
        return Elevation(reinterpret_cast<const Vector3 *>(v));
    }
    template <class A, class B, class C>
    static __forceinline A *RotateAboutAxis(A *__restrict out, const B *v, const C *axis, float angle)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12 && sizeof(C) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(RotateAboutAxis(reinterpret_cast<Vector3 *>(out), reinterpret_cast<const Vector3 *>(v),
                                                     reinterpret_cast<const Vector3 *>(axis), angle));
    }

    // Inline helpers some callers use to order their stores (no out-of-line copy
    // in the exe):
    __forceinline void SetX(float value)
    {
        x = value;
    }
    __forceinline void SetYZ(float y_, float z_)
    {
        y = y_;
        z = z_;
    }
};

#include "Math/Vector4f.h"

namespace Math
{
__forceinline float *Vector4f::CopyXYZ(const void *src)
{
    return reinterpret_cast<::Vector3 *>(this)->CopyXYZ(src);
}
__forceinline void *Vector4f::FromHomogeneous(void *v)
{
    return reinterpret_cast<::Vector3 *>(this)->FromHomogeneous(v);
}
__forceinline void *Vector4f::FromVector4Homogeneous(void *v)
{
    return reinterpret_cast<::Vector3 *>(this)->FromVector4Homogeneous(v);
}
__forceinline bool Vector4f::IsZeroXYZ() const
{
    return reinterpret_cast<const ::Vector3 *>(this)->IsZeroXYZ();
}
__forceinline bool Vector4f::NotEquals3(void *other)
{
    return reinterpret_cast<::Vector3 *>(this)->NotEquals3(other);
}
} // namespace Math
