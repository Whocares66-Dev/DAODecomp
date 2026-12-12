#pragma once
#include "Math/Vector4f.h"

#include <dao_x87.h>
#include <math.h>
#include <xmmintrin.h>

#include "Math/Vector3.h"
#include "Math/Float4.h"
#include "Math/VectorUA4f.h"

struct __declspec(align(16)) AxisVector3
{
    float x, y, z;
};

// The shared storage is inferred. The rotation statics at 0x00C2BEC8 and
// 0x00C2BEEC use the same unaligned copy as VectorUA4f (0x00933D70) and
// register empty destructors. The lightmap static in Object::SetLightmapOnMeshNodes (0x00545A90)
// requires the same storage without a destructor.
class Quaternion : public Math::VectorUA4f
{
  public:
    // 0x004CB640: cdecl, writes the product through out and returns it (callers
    // chain the result, pass a named local or another function's dead slot as
    // out); one form in the exe
    static Quaternion *Multiply(Quaternion *out, const Quaternion &a, const Quaternion &b);
    // 0x004CBC10: cdecl, the identity in out, then SlerpImpl 0x004CBAA0 (ecx = a,
    // edx = b, t on the stack); returns out
    static Quaternion *__cdecl Slerp(Quaternion *out, const Quaternion *a, const Quaternion *b, float t);
    template <class V> static V *RotateVector(V *out, const Quaternion *q, const V *v); // 0x004CB6D0, xyz only
    // The same function, its result in a 16-aligned vector read back with movaps
    // (SoundEmitter::SetFromRotation 0x007CD400).
    static __forceinline Math::Vector4f *RotateVector(Math::Vector4f *out, const Quaternion *q, const Vector3 *v)
    {
        return reinterpret_cast<Math::Vector4f *>(RotateVector(reinterpret_cast<Vector3 *>(out), q, v));
    }
    // 0x004CB800: x87 member reads, the result built in a local and stored with a
    // plain (integer) copy: a trivially assigned, 4-aligned 4-float, Math::Float4
    // (not Vector4f, whose operator= is out of line)
    static Math::Float4 *RotateVector4(Math::Float4 *out, const Quaternion *q, const Math::Float4 *v);
    Quaternion *FromAxisAngle(const float *axis, float angle);
    Quaternion *Conjugate(Quaternion *__restrict out);
    template <class V> V *GetXAxis(V *out) const; // 0x004CBCE0, writes xyz only
    template <class V> V *GetYAxis(V *out) const; // 0x004CBD30, writes xyz only
    template <class V> V *GetZAxis(V *out) const; // 0x004CBD80, writes xyz only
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
    Quaternion(float x_, float y_, float z_, float w_)
    {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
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
    static float Roll(Quaternion q);
    void RotateTwoVectors(const Vector3 &in0, const Vector3 &in1, Vector3 &out0, Vector3 &out1);
    void Normalize();
    Quaternion Negate();
    explicit Quaternion(const float (&components)[4]) throw() : Math::VectorUA4f(components)
    {
    }
    explicit Quaternion(bool unitW);  // 0x004CC060
    static const Quaternion *Zero();  // 0x004CBFE0
    static const Quaternion *UnitW(); // 0x004CC020
};
