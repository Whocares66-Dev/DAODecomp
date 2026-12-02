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

    // inline, not forced: the compiler's choice. RigidBodyPrototype's constructor
    // 0x0081BFA0 expands it; in CCCreature::CreateCoarseSelectionActor 0x006A1730
    // it stays a call to the out-of-line copy 0x00465770.
    static const Vector3 &Zero(); // 0x00465770, 0x004D4F10
    static inline Vector3 *UnitX()
    {
        static Vector3 s_vector(1.0f, 0.0f, 0.0f);
        return &s_vector;
    } // 0x00451960
    static inline Vector3 *UnitY()
    {
        static Vector3 s_vector(0.0f, 1.0f, 0.0f);
        return &s_vector;
    } // 0x004EDE20
    static inline Vector3 *UnitZ()
    {
        static Vector3 s_vector(0.0f, 0.0f, 1.0f);
        return &s_vector;
    } // 0x0057C4F0

    static Vector3 *Normalized(Vector3 *__restrict out,
                               const Vector3 *v);  // 0x00451A30 (also 0x0057BEC0)
    static Vector3f Normalized(const Vector3f &v); // 0x00451A30, aligned input and result
    static void __cdecl NormalizedPair(const Vector3 &a, const Vector3 &b, float *outA, float *outB); // 0x0057BDF0
    static Vector3 __cdecl Normalized(const Vector3 &v); // 0x00451A30 (return-by-value ABI)
    static bool Equals(const Vector3 *a,
                       const Vector3 *b); // 0x004D4EB0 (bool: NotEquals 0x004D4EF0 tests al)
    static Vector3 *NormalizedOrXAxis(Vector3 *out,
                                      const Vector3 *in); // 0x004EDE50
    static float ToAngle(const Vector3 &v);               // 0x004EE570
    static float Elevation(const Vector3 *v);             // 0x004EE5A0
    // The same three on the x, y, z of a 16-aligned Math::Vector4f in place
    // (CCCreature::UpdateMovement 0x006BB98A/0x006BBACF/0x006BBADD pass &frame.direction).
    static Math::Vector4f *Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v); // 0x00451A30
    static float ToAngle(const Math::Vector4f &v);                                              // 0x004EE570
    static float ToAngle(const Vector3f &v);                                                    // 0x004EE570
    static float Elevation(const Math::Vector4f *v);                                            // 0x004EE5A0
    static Vector3 *__cdecl ProjectOnto(Vector3 *__restrict out, const Vector3 *a,
                                        const Vector3 *b); // 0x0076EA20
    void *CopyXYZ(void *src);                              // 0x004D4580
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
    static void *DivideScalar(void *out, void *v, float s);  // 0x004D47E0
    static void *Scale3(void *out, const float *v, float s); // 0x008D8B00
    // The same, return-by-value ABI, its result a 16-aligned vector read with movaps
    // (CCCreature::UpdateTerrainTilt 0x006A7520: the result temporaries share the
    // slots of dead locals, which an explicit out cannot reproduce)
    static Math::Vector4f __cdecl Scale3(const float *v, float s);    // 0x008D8B00
    static Math::Vector4f __cdecl Scale3(const Vector3f &v, float s); // 0x008D8B00
    static float __cdecl Dot3(const float *a, const float *b);        // 0x008D8B60
    static void *FromSpherical(void *out, float r, float a, float b); // 0x004D4990
    static void *FromSphericalVector(void *out, void *v);             // 0x004D4A10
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
                                    float angle); // 0x0053DFA0
    static Vector3f RotateAboutAxis(const Vector3f &v, const Vector3 &axis,
                                    float angle);                // 0x0053DFA0 (return-by-value ABI, CCArea::FanSearch)
    static float *Lerp(float *out, float *a, float *b, float t); // 0x005B0DB0
    static float Length2D(float *v);                             // 0x00679FB0
    bool IsZeroXYZ() const;                                      // 0x0062EA50
    bool NotEquals3(void *other);                                // 0x00764500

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
#ifdef DAO_VECTOR3_EQUALS_VECTOR3F // HACK(0x004EED50)
    // The same on 16-aligned Vector3f, returning int: Geometry::NearestPointOnSegment 0x004EED76 tests eax.
    // Opt-in: one more member here flips register ties in declaration-count-sensitive functions
    // (Store::Store 0x007ED830, BuildPrimitiveBlueprint 0x00557590; dev/LINKING.md).
    static int __cdecl Equals(const Vector3f *a, const Vector3f *b); // 0x004D4EB0
#endif
};
