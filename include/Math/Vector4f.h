#pragma once
// Math::Vector4f, as the exe has it (evidence: dev/2026-11-23-math-types.md).
// - 16 bytes, 16-aligned through its __m128: every instruction-backed Vector4f
// member in structs.csv sits on a 16-byte
//   offset (152 of 152), and its users load it with movaps and align their
//   frames (and esp,-16).
// - The default constructor is trivial (see below).
// - The (x, y, z) constructor sets only x, y and z (Math::AABB::AABB 0x00451C10
// zeroes only those of its members).
// - The copy constructor is inline and member-wise (fld/fstp):
// RemoteMaterial::RemoteMaterial 0x00542F70 copies its tint
//   so; with it, 840 of the 949 functions reaching this header match, against
//   838 with the implicit one.
// - operator= is a plain inline member, a memcpy behind a self check. Under
// /Ob1 most callers inline it
//   (ICameraInternal::ProjectToScreen, Object::GetSnapToPointPosition); its
//   out-of-line COMDAT copy is 0x00461FA0, which
//   LightManagerDefault::ChooseForMoving, CRoom::LoadRml and ReadPHYJoint call.
//   Members copied with a bare movaps (MovementPath::SetStart) are another
//   type, Pathfinding::Vector4f.
#include <xmmintrin.h>
#include <string.h>

struct Vector3;

namespace Math
{
struct Float4;

class Vector4f
{
  public:
    union {
        __m128 v;
        struct
        {
            float x, y, z, w;
        };
    };

    // Trivial: members and locals of 34 units across seven subsystems are built
    // with no call (helper H3's probe), as are AnimBase::SetPosition's local and
    // AABB's members. 0x00462180 ((0,0,0,1), reached through the vector
    // constructor iterator for 16-byte elements) is another type's constructor.
    __forceinline Vector4f()
    {
    }
    __forceinline explicit Vector4f(__m128 value) : v(value)
    {
    }
    __forceinline Vector4f(float x_, float y_, float z_)
    {
        x = x_;
        y = y_;
        z = z_;
    }
    __forceinline Vector4f(float x_, float y_, float z_, float w_)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
    __forceinline Vector4f(const Vector4f &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
    }
    inline Vector4f &operator=(const Vector4f &other)
    { // out of line: 0x00461FA0 (COMDAT)
        if (this != &other)
            memcpy((void *)this, (const void *)&other, sizeof(*this));
        return *this;
    }

    // The first three floats as the plain 3-vector (Vector3 is 12 bytes at offset 0 of this object): the 3-vector
    // API takes const Vector3 &, and the exe passes the same address.
    __forceinline operator const Vector3 &() const
    {
        return *reinterpret_cast<const Vector3 *>(this);
    }
    __forceinline operator Vector3 &()
    {
        return *reinterpret_cast<Vector3 *>(this);
    }

    // The 3-vector members on the first three floats (defined in Math/Vector3Decl.h, which has Vector3 complete)
    float *CopyXYZ(const void *src);
    void *FromHomogeneous(void *v);
    void *FromVector4Homogeneous(void *v);
    bool IsZeroXYZ() const;
    bool NotEquals3(void *other);

    static float __cdecl Distance(const Vector4f &a,
                                  const Vector4f &b);                // 0x004519D0
    static float __cdecl Dot4(const Vector4f &a, const Vector4f &b); // 0x004D4950
    static float __cdecl DistanceSquared(const Vector4f *a,
                                         const Vector4f *b);                                    // 0x0045B080
    static __declspec(noalias) float __cdecl DistanceSquaredXY(const float *a, const float *b); // 0x004EADF0
    static float __cdecl Distance2D(const Vector4f *a,
                                    const Vector4f *b); // 0x0067A000
    static const Vector4f *__cdecl GetOrigin();         // 0x00456320
    // (0, 0, 0, 1), built once (its static 0x00C1EEF0 is 16-aligned, guard 0x00C1EF00). The out-of-line copy is
    // 0x00461FD0; ObjectAttachDependency's constructor and LightManagerDefault::GetSun inline it.
    static const Vector4f *__cdecl UnitW()
    {
        static Vector4f s_vector(0.0f, 0.0f, 0.0f, 1.0f);
        return &s_vector;
    }
    // (0, 0, 1, 0), built once (guard 0x00C31990). The out-of-line copy is 0x0053DD30; ReadRmlHeader and the
    // IRoomLayout constructor inline it.
    static const Vector4f *__cdecl UnitZW()
    {
        static Vector4f s_vector(0.0f, 0.0f, 1.0f, 0.0f);
        return &s_vector;
    }
    static float *__cdecl ScaledXYZ(float *out, const float *v,
                                    float s);                        // 0x00462010
    static Vector4f __cdecl ScaledXYZ(const Vector4f &v, float s);   // 0x00462010
    static float *__cdecl NormalizedXYZ(float *out, const float *v); // 0x00462060
    static Vector4f *__cdecl Cross(Vector4f *out, const Vector4f *a,
                                   const Vector4f *b); // 0x004CB510
    static Vector4f *__cdecl AddHomogeneous(Vector4f *out, const Vector4f *a,
                                            const Vector4f *b); // 0x004D46C0
    static Vector4f __cdecl AddHomogeneous(const Vector4f &a,
                                           const Vector4f &b); // 0x004D46C0
    static Vector4f *__cdecl SubHomogeneous(Vector4f *out, const Vector4f *a,
                                            const Vector4f *b); // 0x004D4750
    static Vector4f __cdecl SubHomogeneous(const Vector4f &a,
                                           const Vector4f &b); // 0x004D4750
    static Vector4f *__cdecl DivideXYZ(Vector4f *out, const Vector4f *v,
                                       float s); // 0x004D4820
    static Vector4f *__cdecl Scaled_cdecl(Vector4f *out, float scalar,
                                          const Vector4f *v); // 0x00810F10
    static Vector4f *__cdecl Copy(Vector4f *dst,
                                  const Vector4f *src); // 0x008377B0

    Vector4f *NormalizedW(const float *source);                    // 0x00452EF0
    Vector4f *NormalizeW();                                        // 0x004D4650
    void DivideInPlace(float s);                                   // 0x004D4210
    Vector4f *DivideByW();                                         // 0x004D4E10
    Vector4f *SetFromVector3W(const float *xyz, float w);          // 0x004D4E90
    void Saturate();                                               // 0x0053DD70
    Float4 Scaled(float s) const;                                  // 0x0053DEC0
    Vector4f *AddHomogeneous(const Vector4f *other);               // 0x00568D30
    Vector4f *DividedByScalar(Vector4f *out, float divisor) const; // 0x00810ED0
    Vector4f *Add(Vector4f *result, const Vector4f *other) const;  // 0x00A38A20
};

} // namespace Math

#include "Math/Vector3Decl.h"
