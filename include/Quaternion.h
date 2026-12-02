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
    static Math::Vector4f *RotateVector(Math::Vector4f *out, const Quaternion *q, const Vector3 *v); // 0x004CB6D0
    // ... and of a 16-aligned Vector3f (SpawnVolumeSphere::Sample 0x0053E380 rotates Vector3f::UnitZ())
    static Math::Vector4f *RotateVector(Math::Vector4f *out, const Quaternion *q, const Vector3f *v); // 0x004CB6D0
    // 0x004CB800: x87 member reads, the result built in a local and stored with a
    // plain (integer) copy: a trivially assigned, 4-aligned 4-float, Math::Float4
    // (not Vector4f, whose operator= is out of line)
    static Math::Float4 *RotateVector4(Math::Float4 *out, const Quaternion *q, const Math::Float4 *v);
    Quaternion *FromAxisAngle(const float *axis, float angle);
    Quaternion *Conjugate(Quaternion *__restrict out);
    void GetXAxis(float *out);
    void GetYAxis(float *out);
    void GetZAxis(float *out);
    Vector3 *GetXAxis(Vector3 *out);
    Vector3 *GetYAxis(Vector3 *out);
    Vector3 *GetZAxis(Vector3 *out);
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
    // The same function on a 16-aligned 3-vector (CCCreature::UpdateTerrainTilt 0x006A7520:
    // its ground-sample normals, and CCObject::groundVector)
    static Quaternion FromTo(const Vector3 *from, const Vector3f *to);       // 0x004EDF80
    static Quaternion FromTo(const Vector3 *from, const Math::Vector4f *to); // 0x004EDF80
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
    static Quaternion *FromYawPitchRoll(Quaternion *__restrict out, float x, float y, float z);
    void RotateTwoVectors(const Vector3 &in0, const Vector3 &in1, Vector3 &out0, Vector3 &out1);
    void Normalize();
    Quaternion Negate();
    float x; // +0x0 own, 7 files; also: ? x (own, 75 files), ? v (used, 2 files)
    float y; // +0x4 own, 21 files; also: ? y (own, 61 files)
    float z; // +0x8 own, 21 files; also: float x, y, z (own, 9 files), float x,y,
             // z (own, 1 files), ? z (own, 51 files)
    float w; // +0xC own, 34 files [width from tsv]; also: float w (own, 22
             // files), ? w (own, 23 files), float x,y,z, w (used, 2 files)
};
