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
// - CopyXYZ 0x004D4580 is Math::Vector4f's (Math/Vector4f.h): every caller runs it on a 16-byte vector.
// - FromVector4Homogeneous 0x004D45A0 is Vector3f's (Math/Vector3f.h): both callers run it on Array<Vector3f> elements.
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
    static const Vector3 &Zero();    // 0x004D4F10
    static inline Vector3f *UnitY(); // 0x004EDE20, movaps consumers use the full aligned vector

    static Vector3 *Normalized(Vector3 *__restrict out,
                               const Vector3 *v); // 0x00451A30
    static Vector3 *__cdecl Normalized(Vector3 *out,
                                       const Vector3 &v); // 0x0057BEC0 (rsqrtss, SpriteParticle)
    static Vector3f Normalized(const Vector3f &v);        // 0x00451A30, aligned input and result
    static void __cdecl NormalizedPair(const Vector3 &a, const Vector3 &b, float *outA, float *outB); // 0x0057BDF0
    static Vector3 __cdecl Normalized(const Vector3 &v);           // 0x00451A30 (return-by-value ABI)
    template <class V> static bool Equals(const V *a, const V *b); // 0x004D4EB0, xyz only
    template <class V> static Math::Vector4f *NormalizedOrXAxis(Math::Vector4f *out, const V *in); // 0x004EDE50
    template <class V> static float ToAngle(const V &v);                                           // 0x004EE570
    template <class V> static float Elevation(const V *v);                                         // 0x004EE5A0
    // The same on the x, y, z of a 16-aligned Math::Vector4f in place
    // (CCCreature::UpdateMovement 0x006BB98A/0x006BBACF/0x006BBADD pass &frame.direction).
    static Math::Vector4f *Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v); // 0x00451A30
    static Math::Vector4f *__cdecl ProjectOnto(Math::Vector4f *__restrict out, const Math::Vector4f *a,
                                               const Math::Vector4f *b); // 0x0076EA20
    __forceinline float Dot(const Vector3 &o) const
    {
        return x * o.x + y * o.y + z * o.z;
    } // inline (Length2D)

    // Out-of-line members, each with the signature its own file
    // (src/Core/0x..._Vector3_*.cpp) compiles to:
    template <class V> static float Magnitude(const V &v); // 0x00451990
    template <class Out, class Left, class Right>
    static Out *Cross(Out *out, const Left *a, const Right *b); // 0x00451AF0 (plain ret; returns out in eax)
    Vector3 *FromHomogeneous(const Math::Vector4f *v);          // 0x004CB4D0
    static Math::Vector4f *DivideScalar(Math::Vector4f *out, const Math::Vector4f *v, float s); // 0x004D47E0
    static void *Scale3(void *out, const float *v, float s);                                    // 0x008D8B00
    // The same, return-by-value ABI, its result a 16-aligned vector read with movaps
    // (CCCreature::UpdateTerrainTilt 0x006A7520: the result temporaries share the
    // slots of dead locals, which an explicit out cannot reproduce)
    static Math::Vector4f __cdecl Scale3(const float *v, float s);                            // 0x008D8B00
    static Math::Vector4f __cdecl Scale3(const Vector3f &v, float s);                         // 0x008D8B00
    static float __cdecl Dot3(const float *a, const float *b);                                // 0x008D8B60
    static Math::Vector4f *FromSpherical(Math::Vector4f *out, float r, float a, float b);     // 0x004D4990
    static Math::Vector4f *FromSphericalVector(Math::Vector4f *out, const Math::Vector4f *v); // 0x004D4A10
    static Vector3f __cdecl ToSpherical(const Math::Vector4f *v);                             // 0x004D4A40
    static float __cdecl AngleBetweenUnit(const float *a, const float *b);                    // 0x004D4B80
    static float AngleBetweenUnitDegrees(const float *a, const float *b);                     // 0x004D4BF0
    template <class V> static float __cdecl AngleBetweenRadians(const V *a, const V *b);      // 0x004D4C20
    template <class V> static float AngleBetween(const V *a, const V *b);                     // 0x004D4C90
    static float SignedAngleBetweenRadians(const float *a, const float *b);                   // 0x004D4CC0
    static float SignedAngleBetween(const float *a, const float *b);                          // 0x004D4D10
    template <class V> static bool NotEquals(const V *a, const V *b);                         // 0x004D4EF0
    static float LengthSquared2D(const Math::Vector4f *vec);                                  // 0x004EADB0
    static float *FromAngle(float *out,
                            float angle); // 0x004EAE30 (eax holds out at its ret)
    template <class Out, class V, class Axis>
    static Out *RotateAboutAxis(Out *__restrict out, const V *v, const Axis *axis, float angle); // 0x0053DFA0
    static Math::Vector4f *Lerp(Math::Vector4f *out, const Math::Vector4f *a, const Math::Vector4f *b,
                                float t);           // 0x005B0DB0
    static float Length2D(const Math::Vector4f *v); // 0x00679FB0
    bool IsZeroXYZ() const;                         // 0x0062EA50
    bool NotEquals3(const Vector3 *other) const;    // 0x00764500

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

// Sets the three components.
inline void SetVector3(Vector3 &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}
