#include "../../include/Math/Matrix4x4f.h"

extern const float DAT_00af0df8[16];

struct Lanes4 {
    float x, y, z, w;
};

struct __declspec(align(16)) V3 { float x, y, z; };

static __forceinline float Dot(const Math::Vector4f& a, const Math::Vector4f& b)
{
    Math::Vector4f p;
    *(__m128*)&p = _mm_mul_ps(*(const __m128*)&a, *(const __m128*)&b);
    return p.x + p.y + p.z + p.w;
}

struct IdentityInit {
    IdentityInit() {}
};

// From src/Core/0x00451B30_Math_Matrix4x4f_operator.cpp
// FUNCTION: 0x00451B30
Math::Matrix4x4f& Math::Matrix4x4f::operator=(const Matrix4x4f& src)
{
    *(__m128*)&row0 = *(const __m128*)&src.row0;
    *(__m128*)&row1 = *(const __m128*)&src.row1;
    *(__m128*)&row2 = *(const __m128*)&src.row2;
    *(__m128*)&row3 = *(const __m128*)&src.row3;
    return *this;
}

// From src/Core/0x00451B60_Math_Matrix4x4f_Multiply.cpp
// FUNCTION: 0x00451B60
Math::Matrix4x4f* __cdecl Math::Matrix4x4f::Multiply(Matrix4x4f* out, Matrix4x4f* a, Matrix4x4f* b)
{
    int d = (int)out - (int)a;
    const __m128* pa = (const __m128*)a;
    const __m128* pb = (const __m128*)b;
    for (int i = 0; i < 4; ++i) {
        __m128* po = (__m128*)((char*)out + ((char*)pa - (char*)a));
        *po = _mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x00), pb[0]);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x55), pb[1]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xaa), pb[2]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xff), pb[3]), *po);
        pa = pa + 1;
    }
    return out;
}

// From src/Core/0x004524D0_Math_Matrix4x4f_OrthographicOffCenter.cpp
// FUNCTION: 0x004524D0
void __cdecl Math::Matrix4x4f::OrthographicOffCenter(float* out, float left, float right, float bottom, float top, float zNear, float zFar)
{
    float* id = (float*)GetIdentity();
    *(__m128*)&out[0] = *(__m128*)&id[0];
    *(__m128*)&out[4] = *(__m128*)&id[4];
    *(__m128*)&out[8] = *(__m128*)&id[8];
    *(__m128*)&out[12] = *(__m128*)&id[12];
    out[0] = (float)(2.0 / (right - left));
    out[5] = (float)(2.0 / (bottom - top));
    out[10] = (float)(1.0 / (zFar - zNear));
    out[3] = (float)-((left + right) / (right - left));
    out[7] = (float)-((top + bottom) / (bottom - top));
    out[11] = (float)(-zNear / (zFar - zNear));
    out[15] = 1.0f;
}

// From src/Core/0x004662D0_Math_Matrix4x4f_Inverse.cpp
// FUNCTION: 0x004662D0
void __stdcall Math::Matrix4x4f::Inverse(float* out, float* in)
{

float fVar2;

float fVar4;

float fVar6;

float fVar8;

float fVar10;

float fVar12;

float fVar14;

float fVar16;

float fVar18;

float fVar20;

float fVar22;

float fVar24;

float fVar26;

float fVar28;

float fVar30;

  

  float fVar1_0 = in[12];

  float fVar2_0 = in[13];

  float fVar3_0 = in[14];

  float fVar4_0 = in[15];

  float fVar5_0 = *in;

  float fVar6_0 = in[1];

  float fVar7_0 = in[2];

  float fVar8_0 = in[3];

  float fVar9_0 = in[4];

  float fVar10_0 = in[5];

  float fVar11_0 = in[6];

  float fVar12_0 = in[7];

  float fVar13_0 = in[8];

  float fVar14_0 = in[9];

  float fVar15_0 = in[10];

  float fVar16_0 = in[11];

  float fVar22_0 = fVar2_0 * fVar13_0 - fVar1_0 * fVar14_0;

  float fVar18_0 = fVar3_0 * fVar13_0 - fVar15_0 * fVar1_0;

  float fVar17_0 = fVar4_0 * fVar13_0 - fVar16_0 * fVar1_0;

  float fVar21_0 = fVar14_0 * fVar3_0 - fVar15_0 * fVar2_0;

  float fVar20_0 = fVar4_0 * fVar14_0 - fVar16_0 * fVar2_0;

  float fVar19_0 = fVar15_0 * fVar4_0 - fVar3_0 * fVar16_0;

  *out = (fVar10_0 * fVar19_0 - fVar11_0 * fVar20_0) + fVar12_0 * fVar21_0;

  out[4] = -(fVar18_0 * fVar12_0 + (fVar19_0 * fVar9_0 - fVar17_0 * fVar11_0));

  out[8] = (fVar20_0 * fVar9_0 - fVar17_0 * fVar10_0) + fVar22_0 * fVar12_0;

  out[12] = -((fVar21_0 * fVar9_0 - fVar18_0 * fVar10_0) + fVar22_0 * fVar11_0);

  float fVar24_0 = -((fVar6_0 * fVar19_0 - fVar7_0 * fVar20_0) + fVar8_0 * fVar21_0);

  out[1] = fVar24_0;

  float fVar29_0 = fVar18_0 * fVar8_0 + (fVar5_0 * fVar19_0 - fVar17_0 * fVar7_0);

  out[5] = fVar29_0;

  float fVar28_0 = -(fVar22_0 * fVar8_0 + (fVar20_0 * fVar5_0 - fVar17_0 * fVar6_0));

  out[9] = fVar28_0;

  float fVar21_1 = fVar22_0 * fVar7_0 + (fVar21_0 * fVar5_0 - fVar18_0 * fVar6_0);

  out[13] = fVar21_1;

  float fVar19_1 = fVar9_0 * fVar4_0 - fVar12_0 * fVar1_0;

  float fVar18_1 = fVar9_0 * fVar2_0 - fVar10_0 * fVar1_0;

  float fVar30_0 = fVar9_0 * fVar3_0 - fVar11_0 * fVar1_0;

  float fVar17_1 = fVar10_0 * fVar3_0 - fVar11_0 * fVar2_0;

  float fVar1_1 = fVar10_0 * fVar4_0 - fVar12_0 * fVar2_0;

  float fVar2_1 = fVar11_0 * fVar4_0 - fVar12_0 * fVar3_0;

  float fVar22_1 = fVar17_1 * fVar8_0 + (fVar2_1 * fVar6_0 - fVar1_1 * fVar7_0);

  out[2] = fVar22_1;

  float fVar20_1 = -(fVar30_0 * fVar8_0 + (fVar2_1 * fVar5_0 - fVar19_1 * fVar7_0));

  out[6] = fVar20_1;

  float fVar19_2 = fVar18_1 * fVar8_0 + (fVar1_1 * fVar5_0 - fVar19_1 * fVar6_0);

  out[10] = fVar19_2;

  float fVar17_2 = -(fVar18_1 * fVar7_0 + (fVar17_1 * fVar5_0 - fVar30_0 * fVar6_0));

  out[14] = fVar17_2;

  float fVar4_1 = fVar14_0 * fVar9_0 - fVar13_0 * fVar10_0;

  float fVar18_2 = fVar15_0 * fVar9_0 - fVar13_0 * fVar11_0;

  float fVar13_1 = fVar16_0 * fVar9_0 - fVar13_0 * fVar12_0;

  float fVar3_1 = fVar15_0 * fVar10_0 - fVar14_0 * fVar11_0;

  float fVar1_2 = fVar16_0 * fVar10_0 - fVar14_0 * fVar12_0;

  float fVar2_2 = fVar11_0 * fVar16_0 - fVar15_0 * fVar12_0;

  float fVar10_1 = -(fVar3_1 * fVar8_0 + (fVar2_2 * fVar6_0 - fVar1_2 * fVar7_0));

  out[3] = fVar10_1;

  float fVar9_1 = fVar18_2 * fVar8_0 + (fVar2_2 * fVar5_0 - fVar13_1 * fVar7_0);

  out[7] = fVar9_1;

  float fVar2_3 = -(fVar4_1 * fVar8_0 + (fVar1_2 * fVar5_0 - fVar6_0 * fVar13_1));

  out[11] = fVar2_3;

  float fVar3_2 = (fVar3_1 * fVar5_0 - fVar18_2 * fVar6_0) + fVar7_0 * fVar4_1;

  out[15] = fVar3_2;

  float fVar1_3 = (out[4]) * fVar6_0 + (*out) * fVar5_0 + (out[8]) * fVar7_0 + (out[12]) * fVar8_0;

  if (!(fVar1_3 == 1.0f)) {

    fVar1_3 = 1.0 / fVar1_3;

    *out = fVar1_3 * (*out);

    out[1] = fVar1_3 * fVar24_0;

    out[2] = fVar1_3 * fVar22_1;

    out[3] = fVar1_3 * fVar10_1;

    out[4] = fVar1_3 * (out[4]);

    out[5] = fVar1_3 * fVar29_0;

    out[6] = fVar1_3 * fVar20_1;

    out[7] = fVar1_3 * fVar9_1;

    out[8] = (out[8]) * fVar1_3;

    out[9] = fVar1_3 * fVar28_0;

    out[10] = fVar1_3 * fVar19_2;

    out[11] *= fVar1_3;

    out[12] = fVar1_3 * (out[12]);

    out[13] = fVar1_3 * fVar21_1;

    out[14] = fVar1_3 * fVar17_2;

    out[15] = fVar3_2 * fVar1_3;

    return;

  }

  return;

}

// From src/Core/0x004D3360_Math_Matrix4x4f_operator.cpp
// FUNCTION: 0x004D3360
Math::Matrix4x4f& Math::Matrix4x4f::operator=(const float* src)
{
    struct Mat4 { float m[16]; };
    *reinterpret_cast<Mat4*>(this) = *reinterpret_cast<const Mat4*>(src);
    return *this;
}

// From src/Core/0x004D33C0_Math_Matrix4x4f_GetZero.cpp
// FUNCTION: 0x004D33C0
void* Math::Matrix4x4f::GetZero(void)
{
    static float s_zero[16];
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        *(Matrix4x4f*)s_zero = DAT_00af0df8;
    }
    return &s_zero;
}

// From src/Core/0x004D33F0_Math_Matrix4x4f_ToQuaternion.cpp
// FUNCTION: 0x004D33F0
void Math::Matrix4x4f::ToQuaternion(float* out, float scale)
{
    int next[3];
    float q[4];
    float A[9];
    Matrix4x4f M = *this;
    float inv = 1.0f / scale;
    next[0] = 1;
    next[1] = 2;
    next[2] = 0;
    M.Floats()[0] = M.Floats()[0] * inv;
    M.Floats()[1] = M.Floats()[1] * inv;
    M.Floats()[2] = M.Floats()[2] * inv;
    M.Floats()[4] = M.Floats()[4] * inv;
    M.Floats()[5] = M.Floats()[5] * inv;
    M.Floats()[6] = M.Floats()[6] * inv;
    M.Floats()[8] = M.Floats()[8] * inv;
    M.Floats()[9] = M.Floats()[9] * inv;
    M.Floats()[10] = M.Floats()[10] * inv;
    A[0] = M.Floats()[0];
    A[3] = M.Floats()[1];
    A[6] = M.Floats()[2];
    A[1] = M.Floats()[4];
    A[4] = M.Floats()[5];
    A[7] = M.Floats()[6];
    A[2] = M.Floats()[8];
    A[5] = M.Floats()[9];
    A[8] = M.Floats()[10];

    float tr = (M.Floats()[5] + M.Floats()[0]) + M.Floats()[10];
    if (tr > 0.0) {
        float s = (float)sqrt(1.0 + (double)tr);
        out[3] = (float)(s * 0.5);
        float f = (float)(0.5 / s);
        out[0] = (M.Floats()[9] - M.Floats()[6]) * f;
        out[1] = (M.Floats()[2] - M.Floats()[8]) * f;
        out[2] = (M.Floats()[4] - M.Floats()[1]) * f;
        return;
    }
    int i = (M.Floats()[5] > M.Floats()[0]) ? 1 : 0;
    if (A[i * 4] < M.Floats()[10])
        i = 2;
    int j = next[i];
    int k = next[j];
    float s = (float)sqrt(1.0 + (double)(A[i * 4] - (A[k * 4] + A[j * 4])));
    q[i] = (float)(s * 0.5);
    if (s != 0.0f) s = (float)(0.5 / s);
    float f = s;
    q[3] = (A[j * 3 + k] - A[k * 3 + j]) * f;
    q[j] = (A[i * 3 + j] + A[j * 3 + i]) * f;
    q[k] = (A[i * 3 + k] + A[k * 3 + i]) * f;
    out[0] = q[0];
    out[1] = q[1];
    out[2] = q[2];
    out[3] = q[3];
}

// From src/Core/0x004D3650_Math_Matrix4x4f_OrthoOffCenterLH.cpp
// FUNCTION: 0x004D3650
float* __cdecl Math::Matrix4x4f::OrthoOffCenterLH(float* out, float l, float r, float b, float t, float zn, float zf)
{
    memset(out, 0, 0x40);
    out[0] = 2.0 / (r - l);
    out[5] = 2.0 / (t - b);
    out[10] = 1.0 / (zf - zn);
    out[3] = -((l + r) / (r - l));
    out[7] = -((b + t) / (b - t));
    out[11] = -zn / (zf - zn);
    out[15] = 1.0;
    return out;
}

// From src/Core/0x004D36E0_Math_Matrix4x4f_SetRow.cpp
// FUNCTION: 0x004D36E0
void Math::Matrix4x4f::SetRow(unsigned int row, float* v)
{
    float* d = &this->Floats()[row * 4];
    d[0] = v[0];
    d[1] = v[1];
    d[2] = v[2];
    d[3] = v[3];
}

// From src/Core/0x004D3730_Math_Matrix4x4f_MultiplyVector4.cpp
// FUNCTION: 0x004D3730
void __cdecl Math::Matrix4x4f::MultiplyVector4(float* out, float* matrix, float* v)
{
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 1.0f;
    union { __m128 m; Lanes4 l; } p;
    p.m = _mm_mul_ps(_mm_load_ps(matrix), _mm_load_ps(v));
    out[0] = p.l.x + p.l.y + p.l.z + p.l.w;
    p.m = _mm_mul_ps(_mm_load_ps(matrix + 4), _mm_load_ps(v));
    out[1] = p.l.x + p.l.y + p.l.z + p.l.w;
    p.m = _mm_mul_ps(_mm_load_ps(matrix + 8), _mm_load_ps(v));
    out[2] = p.l.x + p.l.y + p.l.z + p.l.w;
    p.m = _mm_mul_ps(_mm_load_ps(matrix + 12), _mm_load_ps(v));
    out[3] = p.l.x + p.l.y + p.l.z + p.l.w;
}

// From src/Core/0x004D37E0_Math_Matrix4x4f_Transpose.cpp
// FUNCTION: 0x004D37E0
Math::Matrix4x4f* Math::Matrix4x4f::Transpose(Matrix4x4f* out)
{
    float* s = (float*)this + 8;
    float* d = (float*)out + 2;
    int i = 4;
    V3 t;
    volatile float* pt = &t.x;
    (void)pt;
    while (i != 0) {
        d[-2] = s[-8];
        d[-1] = s[-4];
        d[0] = s[0];
        d[1] = s[4];
        d += 4;
        s += 1;
        --i;
    }
    return out;
}

// From src/Core/0x004D3830_Math_Matrix4x4f_InverseRigid.cpp
// FUNCTION: 0x004D3830
float* Math::Matrix4x4f::InverseRigid(float* out)
{
    __declspec(align(16)) Vector4f t;
    t.x = -row0.w;
    t.y = -row1.w;
    t.z = -row2.w;
    t.w = 1.0f;
    Transpose((Matrix4x4f*)out);
    Matrix4x4f* m = (Matrix4x4f*)out;
    __declspec(align(16)) Vector4f p;
    *(__m128*)&p = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(out));
    out[3] = p.x + p.y + p.z + p.w;
    *(__m128*)&p = _mm_mul_ps(*(const __m128*)&t.x, _mm_load_ps(out + 4));
    out[7] = p.x + p.y + p.z + p.w;
    *(__m128*)&p = _mm_mul_ps(_mm_load_ps(&t.x), _mm_load_ps(out + 8));
    out[11] = p.x + p.y + p.z + p.w;
    m->row3.x = 0.0f;
    m->row3.y = 0.0f;
    m->row3.z = 0.0f;
    return out;
}

// From src/Core/0x004D38E0_Math_Matrix4x4f_GetIdentity.cpp
// FUNCTION: 0x004D38E0
void* Math::Matrix4x4f::GetIdentity(void)
{
    static IdentityInit s_init;
    static bool s_built;
    static float s_identity[16];
    if (!s_built) {
        memset(s_identity, 0, 0x40);
        s_identity[0] = 1.0f;
        s_identity[5] = 1.0f;
        s_identity[10] = 1.0f;
        s_identity[15] = 1.0f;
        s_built = true;
    }
    return s_identity;
}

// From src/Core/0x004D3940_Math_Matrix4x4f_FromQuaternion.cpp
// FUNCTION: 0x004D3940
void __cdecl Math::Matrix4x4f::FromQuaternion(float* out, const float* quaternion)
{
    float x = quaternion[0];
    float y = quaternion[1];
    float z = quaternion[2];
    float w = quaternion[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out[0] = (float)(((sx + sw) - sy) - sz);
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = (float)(xy2 - z * w2);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = (float)(zx2 + yw2);
    out[3] = 0.0f;
    out[4] = (float)(z * w2 + xy2);
    double t = sw - sx;
    out[5] = (float)((t + sy) - sz);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = (float)(yz2 - xw2);
    out[7] = 0.0f;
    out[8] = (float)(zx2 - yw2);
    out[9] = (float)(xw2 + yz2);
    out[10] = (float)((t - sy) + sz);
    out[11] = 0.0f;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}

// From src/Core/0x004D3A60_Math_Matrix4x4f_PerspectiveFovRH.cpp
// FUNCTION: 0x004D3A60
float* __cdecl Math::Matrix4x4f::PerspectiveFovRH(float* out, float fovY, float aspect, float zn, float zf)
{
    fovY = (float)(fovY * 0.5);
    fovY = (float)tan(fovY);
    float cot = 1.0f / fovY;
    memset(out, 0, 0x40);
    out[0] = cot / aspect;
    out[5] = cot;
    out[10] = zf / (zn - zf);
    out[14] = -1.0f;
    out[11] = (zn * zf) / (zn - zf);
    return out;
}

// From src/Core/0x004D3AE0_Math_Matrix4x4f_FromScale.cpp
// FUNCTION: 0x004D3AE0
float* __cdecl Math::Matrix4x4f::FromScale(float* out, float* scale)
{
    Matrix4x4f* id = (Matrix4x4f*)GetIdentity();
    *(Matrix4x4f*)out = *id;
    out[0] = scale[0];
    out[5] = scale[1];
    out[10] = scale[2];
    return out;
}

// From src/Core/0x004D3B30_Math_Matrix4x4f_FromTranslation.cpp
// FUNCTION: 0x004D3B30
float* __cdecl Math::Matrix4x4f::FromTranslation(float* out, float* translation)
{
    Matrix4x4f* m = (Matrix4x4f*)out;
    *m = *(const Matrix4x4f*)GetIdentity();
    out[3] = translation[0];
    out[7] = translation[1];
    out[11] = translation[2];
    return out;
}

// From src/Core/0x004D3B80_Math_Matrix4x4f_TranslationFromVector4.cpp
// FUNCTION: 0x004D3B80
Math::Matrix4x4f Math::Matrix4x4f::TranslationFromVector4(const Vector4f& v)
{
    Matrix4x4f m((const float*)GetIdentity());
    float* f = &m.row0.x;
    f[3] = v.x / v.w;
    f[7] = v.y / v.w;
    f[11] = v.z / v.w;
    return m;
}

// From src/Core/0x004D3BD0_Math_Matrix4x4f_FromAxisAngle.cpp
// FUNCTION: 0x004D3BD0
float* __cdecl Math::Matrix4x4f::FromAxisAngle(float* out, float* axis, float angle)
{
    float s;
    float c;
    DAO_SinCos(angle, &s, &c);
    float t = 1.0f - c;
    float x = axis[0];
    float y = axis[1];
    float z = axis[2];
    out[0] = (float)(c + t * (float)(x * x));
    double xyt = (double)(y * (t * x));
    double zs = (double)(z * s);
    out[4] = (float)(xyt + zs);
    double xzt = (double)(z * (t * x));
    double ys = (double)(y * s);
    out[8] = (float)(xzt - ys);
    out[12] = 0.0f;
    out[1] = (float)(xyt - zs);
    out[5] = (float)(c + t * (float)(y * y));
    out[9] = (float)(x * s + y * t * z);
    out[13] = 0.0f;
    out[2] = (float)(xzt + ys);
    out[6] = (float)(y * t * z - x * s);
    out[10] = (float)(c + t * (float)(z * z));
    out[14] = 0.0f;
    out[3] = 0.0f;
    out[7] = 0.0f;
    out[11] = 0.0f;
    out[15] = 1.0f;
    return out;
}

// From src/Core/0x004D3D00_Math_Matrix4x4f_FromQuaternionTranslation.cpp
// FUNCTION: 0x004D3D00
void __cdecl Math::Matrix4x4f::FromQuaternionTranslation(float* out, float* q, float* t)
{
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    out[0] = (float)(((sx + sw) - sy) - sz);
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    out[1] = (float)(xy2 - z * w2);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    out[2] = (float)(zx2 + yw2);
    out[4] = (float)(z * w2 + xy2);
    double wwxx = sw - sx;
    out[5] = (float)((wwxx + sy) - sz);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    out[6] = (float)(yz2 - xw2);
    out[8] = (float)(zx2 - yw2);
    out[9] = (float)(xw2 + yz2);
    out[10] = (float)((wwxx - sy) + sz);
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[3] = t[0];
    out[7] = t[1];
    out[11] = t[2];
    out[15] = 1.0f;
}

// From src/Core/0x004D3E30_Math_Matrix4x4f_FromQuaternionTranslationScale.cpp
// FUNCTION: 0x004D3E30
Math::Matrix4x4f* __cdecl Math::Matrix4x4f::FromQuaternionTranslationScale(Matrix4x4f* out, const float* q, const float* translation, const float* scale)
{
    float* o = out->Floats();
    float x = q[0];
    float y = q[1];
    float z = q[2];
    float w = q[3];
    float sw = w * w;
    float sx = x * x;
    float sy = y * y;
    float sz = z * z;
    o[0] = (((sx + sw) - sy) - sz) * scale[0];
    double xy2 = x * 2.0 * y;
    double w2 = w * 2.0;
    o[1] = (float)((xy2 - z * w2) * scale[1]);
    double yw2 = y * w2;
    double zx2 = x * 2.0 * z;
    o[2] = (float)((zx2 + yw2) * scale[2]);
    o[4] = (float)((z * w2 + xy2) * scale[0]);
    double wwxx = sw - sx;
    o[5] = (float)(((wwxx + sy) - sz) * scale[1]);
    double yz2 = (y * 2.0f) * z;
    double xw2 = x * w2;
    o[6] = (float)((yz2 - xw2) * scale[2]);
    o[8] = (float)((zx2 - yw2) * scale[0]);
    o[9] = (float)((xw2 + yz2) * scale[1]);
    o[10] = (float)(((wwxx - sy) + sz) * scale[2]);
    o[12] = 0.0f;
    o[13] = 0.0f;
    o[14] = 0.0f;
    o[3] = translation[0];
    o[7] = translation[1];
    o[11] = translation[2];
    o[15] = 1.0f;
    return out;
}

// From src/Core/0x004D3F80_Math_Matrix4x4f_InverseScaled.cpp
// FUNCTION: 0x004D3F80
float* Math::Matrix4x4f::InverseScaled(float* out, float* scale)
{
    int tmp[16];
    float sx = 1.0f / scale[0];
    float sy = 1.0f / scale[1];
    float sz = 1.0f / scale[2];
    for (int i = 0; i < 4; ++i)
        ((__m128*)out)[i] = ((const __m128*)this)[i];
    out[0] = out[0] * sx;
    out[5] = out[5] * sy;
    out[10] = sz * out[10];
    Matrix4x4f* r = (Matrix4x4f*)((Matrix4x4f*)out)->InverseRigid((float*)tmp);
    for (int i = 0; i < 4; ++i)
        ((__m128*)out)[i] = ((const __m128*)r)[i];
    out[0] = out[0] * sx;
    out[5] = out[5] * sy;
    out[10] = out[10] * sz;
    out[3] = out[3] * sx;
    out[7] = out[7] * sy;
    out[11] = out[11] * sz;
    return out;
}

// From src/Core/0x0053CA70_Math_Matrix4x4f_GetTranslationDivW.cpp
// FUNCTION: 0x0053CA70
void Math::Matrix4x4f::GetTranslationDivW(float* out)
{
    float w = Floats()[15];
    float r;
    _mm_store_ss(&r, _mm_rcp_ss(_mm_load_ss(&w)));
    float f = (2.0 - r * w) * r;
    out[0] = f * Floats()[3];
    out[1] = Floats()[7] * f;
    out[2] = f * Floats()[11];
}

// From src/Core/0x00A55F00_Math_Matrix4x4f_Matrix4x4f.cpp
// FUNCTION: 0x00A55F00
Math::Matrix4x4f::Matrix4x4f()
{
    row0.x = 1.0f;
    row0.y = 0.0f;
    row0.z = 0.0f;
    row0.w = 0.0f;
    row1.x = 0.0f;
    row1.z = 0.0f;
    row1.w = 0.0f;
    row2.x = 0.0f;
    row2.y = 0.0f;
    row1.y = 1.0f;
    row2.z = 1.1f;
    row2.w = 0.0f;
    row3.x = 0.0f;
    row3.y = 0.0f;
    row3.z = 0.0f;
    row3.w = 1.0f;
}

// From src/Core/0x00A55F40_Math_Matrix4x4f_RotateAxis.cpp
// FUNCTION: 0x00A55F40
void Math::Matrix4x4f::RotateAxis(float angleDegrees, float x, float y, float z)
{
    float c;
    DAO_SinCos((float)(angleDegrees / 57.295780181884766), &angleDegrees, &c);
    float s = angleDegrees;
    float t = (float)(1.0 - c);
    Floats()[0] = t * x * x + c;
    Floats()[1] = t * x * y + s * z;
    Floats()[2] = t * x * z - s * y;
    Floats()[3] = 0.0f;
    Floats()[4] = t * x * y - s * z;
    Floats()[5] = t * y * y + c;
    Floats()[6] = t * y * z + s * x;
    Floats()[7] = 0.0f;
    Floats()[8] = t * x * z + s * y;
    Floats()[9] = t * y * z - s * x;
    Floats()[10] = t * z * z + c;
    Floats()[11] = 0.0f;
    Floats()[12] = 0.0f;
    Floats()[13] = 0.0f;
    Floats()[14] = 0.0f;
    Floats()[15] = 1.0f;
}

// From src/Core/0x00A56050_Math_Matrix4x4f_Multiply3x3.cpp
// FUNCTION: 0x00A56050
Math::Matrix4x4f Math::Matrix4x4f::Multiply3x3(const Matrix4x4f& right) const
{
    Matrix4x4f r;
    r.Floats()[0] = right.Floats()[0] * Floats()[0] + right.Floats()[4] * Floats()[1] + right.Floats()[8] * Floats()[2];
    r.Floats()[1] = right.Floats()[1] * Floats()[0] + right.Floats()[5] * Floats()[1] + Floats()[2] * right.Floats()[9];
    r.Floats()[2] = right.Floats()[2] * Floats()[0] + right.Floats()[6] * Floats()[1] + Floats()[2] * right.Floats()[10];
    r.Floats()[4] = Floats()[5] * right.Floats()[4] + Floats()[4] * right.Floats()[0] + right.Floats()[8] * Floats()[6];
    r.Floats()[5] = right.Floats()[5] * Floats()[5] + right.Floats()[1] * Floats()[4] + right.Floats()[9] * Floats()[6];
    r.Floats()[6] = right.Floats()[6] * Floats()[5] + right.Floats()[2] * Floats()[4] + right.Floats()[10] * Floats()[6];
    r.Floats()[8] = Floats()[9] * right.Floats()[4] + Floats()[8] * right.Floats()[0] + right.Floats()[8] * Floats()[10];
    r.Floats()[9] = Floats()[9] * right.Floats()[5] + Floats()[8] * right.Floats()[1] + right.Floats()[9] * Floats()[10];
    r.Floats()[10] = right.Floats()[6] * Floats()[9] + Floats()[8] * right.Floats()[2] + right.Floats()[10] * Floats()[10];
    return r;
}

// From src/Core/0x00A56900_Math_Matrix4x4f_RotateX.cpp
// FUNCTION: 0x00A56900
void Math::Matrix4x4f::RotateX(float degrees)
{
    Matrix4x4f m;
    float s, c;
    DAO_SinCos(degrees / 57.295780181884766, &s, &c);
    m.Floats()[0] = 1.0f;
    m.Floats()[1] = 0.0f;
    m.Floats()[2] = 0.0f;
    m.Floats()[4] = 0.0f;
    m.Floats()[5] = c;
    m.Floats()[6] = s;
    m.Floats()[8] = 0.0f;
    m.Floats()[9] = -s;
    m.Floats()[10] = c;
    struct Mat4 { float v[16]; };
    *(Mat4*)this = *(Mat4*)&m.Multiply3x3(*this);
}

// From src/Core/0x00A569B0_Math_Matrix4x4f_RotateY.cpp
// FUNCTION: 0x00A569B0
void Math::Matrix4x4f::RotateY(float degrees)
{
    Matrix4x4f m;
    float s, c;
    DAO_SinCos(degrees / 57.295780181884766, &s, &c);
    m.Floats()[0] = c;
    m.Floats()[1] = 0.0f;
    m.Floats()[2] = -s;
    m.Floats()[4] = 0.0f;
    m.Floats()[5] = 1.0f;
    m.Floats()[6] = 0.0f;
    m.Floats()[8] = s;
    m.Floats()[9] = 0.0f;
    m.Floats()[10] = c;
    struct Mat4 { float v[16]; };
    *(Mat4*)this = *(Mat4*)&m.Multiply3x3(*this);
}

// From src/Core/0x00A56A60_Math_Matrix4x4f_RotateZ.cpp
// FUNCTION: 0x00A56A60
void Math::Matrix4x4f::RotateZ(float degrees)
{
    Matrix4x4f m;
    float rad = degrees / 57.295780181884766;
    float s, c;
    DAO_SinCos(rad, &s, &c);
    m.Floats()[0] = c;
    m.Floats()[1] = s;
    m.Floats()[2] = 0.0f;
    m.Floats()[4] = -s;
    m.Floats()[5] = c;
    m.Floats()[6] = 0.0f;
    m.Floats()[8] = 0.0f;
    m.Floats()[9] = 0.0f;
    m.Floats()[10] = 1.0f;
    struct Mat4 { float v[16]; };
    *(Mat4*)this = *(Mat4*)&m.Multiply3x3(*this);
}







