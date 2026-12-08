#pragma once
#include "Math/Vector4f.h"

#include <dao_x87.h>
#include <math.h>
#include <xmmintrin.h>

#include "Math/Vector3.h"
#include "Math/Float4.h"

struct __declspec(align(16)) AxisVector3
{
    float x, y, z;
};

class Quaternion
{
  public:
    // 0x004CB640: cdecl, writes the product through out and returns it (callers
    // chain the result, pass a named local or another function's dead slot as
    // out); one form in the exe
    static Quaternion *Multiply(Quaternion *out, const Quaternion &a, const Quaternion &b);
    // 0x004CBC10: cdecl, the identity in out, then SlerpImpl 0x004CBAA0 (ecx = a,
    // edx = b, t on the stack); returns out
    static Quaternion *__cdecl Slerp(Quaternion *out, const Quaternion *a, const Quaternion *b, float t);
    static Vector3 *RotateVector(Vector3 *out, const Quaternion *q, const Vector3 *v);
    // The same function, its result in a 16-aligned vector read back with movaps
    // (CutscenePlayer::~CutscenePlayer 0x007E10A0).
    template <class A, class B>
    static __forceinline A *RotateVector(A *out, const Quaternion *q, const B *v)
    {
        typedef char sized[(sizeof(A) >= 12 && sizeof(B) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(
            RotateVector(reinterpret_cast<Vector3 *>(out), q, reinterpret_cast<const Vector3 *>(v)));
    }
    // 0x004CB800: x87 member reads, the result built in a local and stored with a
    // plain (integer) copy: a trivially assigned, 4-aligned 4-float, Math::Float4
    // (not Vector4f, whose operator= is out of line)
    static Math::Float4 *RotateVector4(Math::Float4 *out, const Quaternion *q, const Math::Float4 *v);
    Quaternion *FromAxisAngle(const float *axis, float angle);
    Quaternion *Conjugate(Quaternion *__restrict out);
    Vector3 *GetXAxis(Vector3 *out);
    Vector3 *GetYAxis(Vector3 *out);
    Vector3 *GetZAxis(Vector3 *out);
    // The same on a 16-byte vector object whose first three floats are x, y, z (Math::Vector4f, Vector3f).
    template <class A> __forceinline A *GetXAxis(A *out)
    {
        typedef char sized[(sizeof(A) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(GetXAxis(reinterpret_cast<Vector3 *>(out)));
    }
    template <class A> __forceinline A *GetYAxis(A *out)
    {
        typedef char sized[(sizeof(A) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(GetYAxis(reinterpret_cast<Vector3 *>(out)));
    }
    template <class A> __forceinline A *GetZAxis(A *out)
    {
        typedef char sized[(sizeof(A) >= 12) ? 1 : -1];
        return reinterpret_cast<A *>(GetZAxis(reinterpret_cast<Vector3 *>(out)));
    }
    static Quaternion *__cdecl FromDirectionZUp(Quaternion *out, const Math::Vector4f *dir);
    Quaternion()
    {
    }
    Quaternion(const Quaternion &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
    }
    ~Quaternion()
    {
    }
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w)
    {
    }
    static Quaternion FromTo(const Vector3 *from, const Vector3 *to);
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static float Yaw(Quaternion *q);
    static float Pitch(Quaternion *q);
    Quaternion &operator=(const Quaternion &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    AxisVector3 GetXAxis();
    static float Roll(Quaternion q);
    void RotateTwoVectors(const Vector3 &in0, const Vector3 &in1, Vector3 &out0, Vector3 &out1);
    void Normalize();
    Quaternion Negate();
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
    float w; // +0xC
};
