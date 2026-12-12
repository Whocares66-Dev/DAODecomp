#pragma once
#include "Math/Vector4f.h"

#include <xmmintrin.h>
#include <string.h>
#include <math.h>
#include <dao_x87.h>

namespace Math
{

class Matrix4x4f
{
  public:
    // Inline; its out-of-line COMDAT copy is 0x00451B30 (aligned frame, four
    // movaps).
    inline Matrix4x4f &operator=(const Matrix4x4f &s)
    {
        row[0] = s.row[0];
        row[1] = s.row[1];
        row[2] = s.row[2];
        row[3] = s.row[3];
        return *this;
    }
    __forceinline Matrix4x4f(const float *src)
    {
        *this = *(const Matrix4x4f *)src;
    }
    static Matrix4x4f *__cdecl Multiply(Matrix4x4f *out, Matrix4x4f *a, Matrix4x4f *b);
    static Matrix4x4f *__cdecl GetIdentity();
    static void __cdecl OrthographicOffCenter(Matrix4x4f *out, float left, float right, float bottom, float top,
                                              float zNear, float zFar);
    void Inverse(float *out,
                 float *in); // 0x004662D0: __thiscall ret 8, this unused
                             // (UpdateUmbraCamera loads ecx before the call)
    Matrix4x4f &operator=(const float *src);
    static Matrix4x4f *GetZero(void);
    float *ToQuaternion(float *out,
                        float scale); // returns out (ICameraInternal::GetOrientation
                                      // tail-returns eax)
    static float *__cdecl OrthoOffCenterLH(float *out, float l, float r, float b, float t, float zn, float zf);
    void SetRow(unsigned int row, float *v);
    static float *__cdecl MultiplyVector4(float *out, float *matrix,
                                          float *v); // 0x004D3730, returns out
    Matrix4x4f *Transpose(Matrix4x4f *out);

    Matrix4x4f *InverseRigid(Matrix4x4f *out);

    static void __cdecl FromQuaternion(float *out, const float *quaternion);
    static float *__cdecl PerspectiveFovRH(float *out, float fovY, float aspect, float zn, float zf);

    static Matrix4x4f *__cdecl FromScale(Matrix4x4f *out, float *scale);

    static Matrix4x4f *__cdecl FromTranslation(Matrix4x4f *out, float *translation);

    static Matrix4x4f TranslationFromVector4(const Vector4f &v);
    static float *__cdecl FromAxisAngle(float *out, float *axis, float angle);
    static void __cdecl FromQuaternionTranslation(float *out, float *q, float *t);
    static Matrix4x4f *__cdecl FromQuaternionTranslationScale(Matrix4x4f *out, const float *q, const float *translation,
                                                              const float *scale);

    Matrix4x4f *InverseScaled(Matrix4x4f *out, float *scale);
    void GetTranslationDivW(float *out);
    // 16-aligned, with a trivial default constructor:
    // ObjectNodeCloth::UpdateWorldTransform 0x005637B0 keeps three in an aligned
    // frame and builds them with no call or store; Object::UpdateTransforms
    // copies one with rep movsd. operator= 0x00451B30 copies with movaps. The
    // 4-aligned matrix with the (.., 1.1, ..) constructor 0x00A55F00 is the wind
    // code's Matrix4x4fUA.
    __forceinline Matrix4x4f()
    {
    }
    struct Row
    {
        float x, y, z, w;
    };
    __forceinline float *Floats()
    {
        return m;
    }
    __forceinline const float *Floats() const
    {
        return m;
    }
    union {
        struct
        {
            Row row0, row1, row2, row3;
        };
        struct
        {
            float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
        };
        float v[16];
        float m[16];
        __m128 row[4];
    };
};
} // namespace Math

// Free functions defined in Matrix4x4f.cpp, declared here once for all users.
namespace Gff4
{
void SwapMatrix4x4fArray(void *, int);
} // namespace Gff4
