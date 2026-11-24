#pragma once
#include "Math/Vector4f.h"

#include <xmmintrin.h>
#include <string.h>
#include <math.h>
#include <dao_x87.h>

namespace Math {

class Matrix4x4f {
public:
    __forceinline Matrix4x4f(const float* src) {
        *this = *(const Matrix4x4f*)src;
    }
    __forceinline Matrix4x4f& operator=(const Matrix4x4f& src);
    static Matrix4x4f* __cdecl Multiply(Matrix4x4f* out, Matrix4x4f* a, Matrix4x4f* b);
    static void* __cdecl GetIdentity();
    static void __cdecl OrthographicOffCenter(float* out, float left, float right, float bottom, float top, float zNear, float zFar);
    static void __stdcall Inverse(float* out, float* in);
    Matrix4x4f& operator=(const float* src);
    static void* GetZero(void);
    void ToQuaternion(float* out, float scale);
    static float* __cdecl OrthoOffCenterLH(float* out, float l, float r, float b, float t, float zn, float zf);
    void SetRow(unsigned int row, float* v);
    static void __cdecl MultiplyVector4(float* out, float* matrix, float* v);
    Matrix4x4f* Transpose(Matrix4x4f* out);

    float* InverseRigid(float* out);

    static void __cdecl FromQuaternion(float* out, const float* quaternion);
    static float* __cdecl PerspectiveFovRH(float* out, float fovY, float aspect, float zn, float zf);

    static float* __cdecl FromScale(float* out, float* scale);

    static float* __cdecl FromTranslation(float* out, float* translation);

    static Matrix4x4f TranslationFromVector4(const Vector4f& v);
    static float* __cdecl FromAxisAngle(float* out, float* axis, float angle);
    static void __cdecl FromQuaternionTranslation(float* out, float* q, float* t);
    static Matrix4x4f* __cdecl FromQuaternionTranslationScale(Matrix4x4f* out, const float* q, const float* translation, const float* scale);

    float* InverseScaled(float* out, float* scale);
    void GetTranslationDivW(float* out);
    void RotateAxis(float angleDegrees, float x, float y, float z);
    __declspec(noinline) Matrix4x4f();
    Matrix4x4f Multiply3x3(const Matrix4x4f& right) const;
    void RotateX(float degrees);
    void RotateY(float degrees);
    void RotateZ(float degrees);
    // 16 floats, 4-aligned and trivially copyable: RotateX/Y/Z 0x00A56900.. keep a local in an unaligned frame, and
    // Object::UpdateTransforms copies a local with rep movsd (16 dwords). operator= 0x00451B30 copies with __m128 casts.
    struct Row { float x, y, z, w; };
    __forceinline float* Floats() { return m; }
    __forceinline const float* Floats() const { return m; }
    union { struct { Row row0, row1, row2, row3; }; float v[16]; float m[16]; };
};
}





